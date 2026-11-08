"""Layer-by-layer computation with checkpointing, bounded memory and overlapped I/O.

Pipeline for one layer (n, m)::

    plan shards ─► make child layers resident ─► for each missing shard:
         kernel (all cores, GIL released) ─► background writer: CRC, write tmp, fsync,
         rename, catalog insert  (overlaps with the next shard's compute)
    ─► finalize (aggregate shard statistics, mark complete)

* Checkpointing: the shard is the unit of work; an interrupted run resumes at the
  first missing shard.  Ctrl-C cancels the in-flight shard cleanly.
* Memory: child layers ``n-1 .. n-floor(n/2)`` (> m) must be resident; the target
  layer is kept in RAM when the budget allows (so it can serve as a child for
  n+1), otherwise it is streamed shard by shard through two rotating buffers.
* Overflow: if a value does not fit 4 bits, the layer is recomputed with 8 bits.
"""

from __future__ import annotations

import ctypes
import functools
import logging
import os
import random
import shutil
import threading
import time
from collections.abc import Callable, Iterable
from concurrent.futures import Future, ThreadPoolExecutor
from dataclasses import dataclass, field
from typing import Any

import numpy as np
import numpy.typing as npt

from dedupgraph import native
from dedupgraph.gather import Gathered, Gatherer, plan_shard
from dedupgraph.kernels import ChildLayer, Kernel, default_kernel, required_children
from dedupgraph.stats import LayerStats
from dedupgraph.storage import LayerPlan, Store, StoreError

log = logging.getLogger("dedupgraph")

GiB = 1 << 30
STAGE_MARGIN = 20 << 30  # keep this much free on the fast tier


def mem_available() -> int:
    try:
        with open("/proc/meminfo") as fh:
            for line in fh:
                if line.startswith("MemAvailable:"):
                    return int(line.split()[1]) * 1024
    except OSError:
        pass
    return 4 * GiB


def fmt_bytes(x: float) -> str:
    for unit in ("B", "KiB", "MiB", "GiB", "TiB"):
        if abs(x) < 1024 or unit == "TiB":
            return f"{x:.1f} {unit}" if unit != "B" else f"{int(x)} B"
        x /= 1024
    return f"{x:.1f} TiB"


def fmt_secs(s: float) -> str:
    s = max(0.0, s)
    if s < 60:
        return f"{s:.1f}s"
    if s < 3600:
        return f"{int(s // 60)}m{int(s % 60):02d}s"
    return f"{int(s // 3600)}h{int((s % 3600) // 60):02d}m"


class MemoryBudgetError(RuntimeError):
    pass


@dataclass
class LayerResult:
    n: int
    m: int
    stats: LayerStats
    seconds: float
    computed_shards: int
    cached: bool


@dataclass
class EngineConfig:
    threads: int = 0  # 0 = all hardware threads
    memory_budget: int | None = None  # bytes; None = 85% of MemAvailable at start
    fullscan: bool = True  # exact move statistics (~3% slower)
    report_every: float = 10.0  # seconds between progress lines
    verify_loads: bool = True  # CRC-check payloads when loading from disk
    mode: str = "auto"  # "resident" | "gather" | "auto" (gather when children exceed RAM)
    gather_whole_bytes: int = 256 << 20  # gather mode: child layers up to this stay whole
    backend: str = "native"  # "native" (C/OpenMP) | "opencl" (GPU, see dedupgraph.opencl)
    stage_bytes: int = 150 << 30  # fast-tier budget when the store has a cache_root


@dataclass
class _Resident:
    layers: dict[tuple[int, int], ChildLayer] = field(default_factory=dict)

    def bytes(self) -> int:
        return sum(c.raw.nbytes for c in self.layers.values())


class Engine:
    def __init__(
        self, store: Store, config: EngineConfig | None = None, kernel: Kernel | None = None
    ) -> None:
        self.store = store
        self.config = config or EngineConfig()
        if kernel is None and self.config.backend == "opencl":
            from dedupgraph.opencl import OpenCLKernel  # noqa: PLC0415  (optional dependency)

            kernel = OpenCLKernel()
            log.info("OpenCL backend on %s", kernel.description)
        elif self.config.backend not in ("native", "opencl"):
            raise ValueError(f"unknown backend {self.config.backend!r}")
        self.kernel = kernel or default_kernel(store.alphabet)
        if self.kernel.alphabet != store.alphabet:
            raise ValueError("kernel alphabet does not match the store")
        self.budget = self.config.memory_budget or int(0.85 * mem_available())
        self.cache = _Resident()
        self.cancel = ctypes.c_int32(0)
        self.progress = ctypes.c_uint64(0)
        self._writer = ThreadPoolExecutor(max_workers=1, thread_name_prefix="dd-writer")
        self._prefetch = ThreadPoolExecutor(max_workers=1, thread_name_prefix="dd-gather")
        self._whole: dict[int, dict[int, ChildLayer]] = {}  # gather mode: m -> small layers
        self.on_layer: Callable[[LayerResult], None] | None = None

    def close(self) -> None:
        self._writer.shutdown(wait=True)
        self._prefetch.shutdown(wait=True)

    def __enter__(self) -> Engine:
        return self

    def __exit__(self, *exc: object) -> None:
        self.close()

    # ------------------------------------------------------------ residency

    def _evict_except(self, keep: set[tuple[int, int]]) -> None:
        for key in list(self.cache.layers):
            if key not in keep:
                del self.cache.layers[key]

    def _ensure_children(self, n: int, m: int) -> dict[int, ChildLayer]:
        need = required_children(n, m)
        keep = {(m, length) for length in need}
        self._evict_except(keep)
        sizes = {length: self.store.plan(length, m).payload_bytes() for length in need}
        if sum(sizes.values()) > self.budget:
            raise MemoryBudgetError(
                f"layer n={n} needs {fmt_bytes(sum(sizes.values()))} of resident child layers "
                f"but the memory budget is {fmt_bytes(self.budget)}"
            )
        out = {}
        for length in need:
            key = (m, length)
            if key not in self.cache.layers:
                if not self.store.is_complete(length, m):
                    raise StoreError(f"child layer n={length} m={m} is not complete")
                t0 = time.perf_counter()
                self.cache.layers[key] = self.store.load_layer(
                    length, m, verify=self.config.verify_loads
                )
                if sizes[length] >= 64 << 20:
                    log.info(
                        "loaded layer n=%d m=%d (%s) in %s",
                        length,
                        m,
                        fmt_bytes(sizes[length]),
                        fmt_secs(time.perf_counter() - t0),
                    )
            out[length] = self.cache.layers[key]
        return out

    def _stage_room(self, staged_total: int) -> int:
        """Bytes that may still be put on the fast tier (budget and free-space margin)."""
        assert self.store.cache_root is not None
        free = shutil.disk_usage(self.store.cache_root).free - STAGE_MARGIN
        return max(0, min(self.config.stage_bytes - staged_total, free))

    def _stage_children(self, n: int, m: int) -> int:
        """Fill the fast tier with the child data of (n, m) that saves the most archive
        reads.  A staged byte of child layer c saves reads in proportion to how often c is
        read per byte (estimated exactly from sampled shard plans), and that density is
        nearly equal across layers — so this is a fractional knapsack: stage by density,
        partially for the last layer that fits.  Unneeded staged layers are evicted
        first.  Returns the room left for writing the new layer through."""
        store = self.store
        need = [
            c for c in required_children(n, m)
            if store.plan(c, m).payload_bytes() > self.config.gather_whole_bytes
        ]  # fmt: skip
        keep = {(c, m) for c in need} | {(n, m)}
        staged = store.staged_layers()
        for key, size in sorted(staged.items(), key=lambda kv: -kv[1]):
            if key not in keep:
                store.unstage_layer(*key)
                del staged[key]
                log.info("unstaged layer n=%d m=%d (%s) from the fast tier", key[0], key[1],
                         fmt_bytes(size))  # fmt: skip
        if not need:
            return self._stage_room(sum(staged.values()))

        plan_n = store.plan(n, m)
        rng = random.Random(n * 1000 + m)
        sample = [rng.randrange(plan_n.num_shards) for _ in range(min(48, plan_n.num_shards))]
        reads: dict[int, float] = dict.fromkeys(need, 0.0)
        for sh in sample:
            gp = plan_shard(n, m, *plan_n.shard_range(sh), whole=set())
            for c, rs in gp.ranges.items():
                if c in reads:
                    reads[c] += sum(b - a for a, b in rs)

        def file_bytes(c: int) -> int:
            return sum((store.root / r.path).stat().st_size
                       for r in store.done_shards(c, m).values())  # fmt: skip

        sizes = {c: file_bytes(c) for c in need}
        order = sorted(need, key=lambda c: -reads[c] / max(sizes[c], 1))
        for c in order:
            room = self._stage_room(sum(staged.values()))
            missing = sizes[c] - staged.get((c, m), 0)
            if missing <= 0:
                continue
            if room <= 0:
                log.info("fast tier full: layer n=%d m=%d is read from the archive", c, m)
                continue
            t0 = time.perf_counter()
            copied = store.stage_layer(c, m, max_bytes=room)
            staged[(c, m)] = staged.get((c, m), 0) + copied
            if copied:
                part = "" if copied >= missing else f" ({100 * copied / missing:.0f}% of it)"
                log.info("staged layer n=%d m=%d on the fast tier: %s%s in %s", c, m,
                         fmt_bytes(copied), part, fmt_secs(time.perf_counter() - t0))  # fmt: skip
        return self._stage_room(sum(staged.values()))

    def _gatherer_if_needed(self, n: int, m: int, plan: LayerPlan) -> Gatherer | None:
        mode = self.config.mode
        if mode not in ("auto", "resident", "gather"):
            raise ValueError(f"unknown engine mode {mode!r}")
        if mode == "resident" or n < 8 or not getattr(self.kernel, "supports_segments", False):
            return None
        need = sum(self.store.plan(c, m).payload_bytes() for c in required_children(n, m))
        if mode == "auto" and need + 2 * plan.payload_bytes(0) <= self.budget:
            return None
        self._evict_except(set())
        for other in list(self._whole):
            if other != m:
                del self._whole[other]
        return Gatherer(self.store, n, m, whole_bytes=self.config.gather_whole_bytes,
                        whole_cache=self._whole.setdefault(m, {}))  # fmt: skip

    # ------------------------------------------------------------ kernel call

    def _run_kernel(self, report: Callable[[], None], **kwargs: object) -> LayerStats:
        lo, hi = kwargs["lo"], kwargs["hi"]
        if isinstance(lo, int) and isinstance(hi, int) and hi - lo <= 1 << 20:
            return self.kernel.compute(**kwargs)  # type: ignore[arg-type]  # milliseconds
        box: dict[str, object] = {}

        def target() -> None:
            try:
                box["stats"] = self.kernel.compute(**kwargs)  # type: ignore[arg-type]
            except BaseException as exc:  # pragma: no cover - re-raised below
                box["error"] = exc

        th = threading.Thread(target=target, name="dd-kernel", daemon=True)
        th.start()
        try:
            while th.is_alive():
                th.join(timeout=0.25)
                report()
        except KeyboardInterrupt:
            self.cancel.value = 1
            th.join()
            raise
        if "error" in box:
            raise box["error"]  # type: ignore[misc]
        return box["stats"]  # type: ignore[return-value]

    # ------------------------------------------------------------ one layer

    def compute_layer(
        self, n: int, m: int = 0, shards: Iterable[int] | None = None, keep: bool = True
    ) -> LayerResult:
        """Compute (the missing shards of) layer (n, m).  ``shards`` restricts the work
        to a subset — used for distributed runs; the layer is finalized only when
        every shard is present."""
        try:
            return self._compute_layer(n, m, None if shards is None else set(shards), keep)
        except native.OverflowInLayer:
            plan = self.store.plan(n, m)
            if plan.bits == 8:
                raise
            log.warning("layer n=%d m=%d overflows 4-bit storage; recomputing with 8 bits", n, m)
            self.store.reset_layer(n, m, bits=8)
            return self._compute_layer(n, m, None if shards is None else set(shards), keep)

    def _compute_layer(self, n: int, m: int, subset: set[int] | None, keep: bool) -> LayerResult:
        store = self.store
        plan = store.plan(n, m)
        if store.adopt_orphans(n, m):
            log.info("adopted orphan shard files for n=%d m=%d", n, m)
        done = store.done_shards(n, m)
        todo = [
            s for s in range(plan.num_shards) if s not in done and (subset is None or s in subset)
        ]
        if not todo:
            if len(done) == plan.num_shards and not store.is_complete(n, m):
                store.finalize_layer(n, m)
            if store.is_complete(n, m):
                return LayerResult(n, m, store.stats(n, m), 0.0, 0, False)
            return LayerResult(n, m, LayerStats(), 0.0, 0, False)

        t_layer = time.perf_counter()
        gatherer = self._gatherer_if_needed(n, m, plan)
        children: dict[int, ChildLayer] = {} if gatherer else self._ensure_children(n, m)
        resident = self.cache.bytes()
        full_bytes = plan.payload_bytes()
        whole = subset is None or set(range(plan.num_shards)) <= subset | set(done)
        keep_full = gatherer is None and keep and whole and resident + full_bytes <= self.budget
        target: npt.NDArray[np.uint8] | None = None
        if keep_full:
            target = np.empty(full_bytes, dtype=np.uint8)
            for s in done:
                off = plan.byte_offset(s)
                store.read_shard_into(plan, s, target[off : off + plan.payload_bytes(s)])
        else:
            shard_bytes = plan.payload_bytes(0)
            if resident + 2 * shard_bytes > self.budget:
                raise MemoryBudgetError(
                    f"not enough memory for two shard buffers of {fmt_bytes(shard_bytes)}"
                )
        pool: list[npt.NDArray[np.uint8]] = []
        pool_busy: list[Future[Any] | None] = []
        if target is None:
            for _ in range(2):
                pool.append(np.empty(plan.payload_bytes(0), dtype=np.uint8))
                pool_busy.append(None)

        words_todo = sum(plan.shard_range(s)[1] - plan.shard_range(s)[0] for s in todo)
        state = {"words_done": 0, "last": time.perf_counter(), "t0": time.perf_counter()}
        log.info(
            "layer n=%d m=%d: %d/%d shards to compute (%s words, %d-bit, base %d), %s",
            n,
            m,
            len(todo),
            plan.num_shards,
            f"{words_todo:,}",
            plan.bits,
            plan.base,
            "kept in RAM" if keep_full else "streamed",
        )
        write_through = False
        stage_left = 0
        if gatherer is not None:
            log.info("  gather mode: child layers are read per shard (only the ranges needed)")
            if store.cache_root is not None:
                room = self._stage_children(n, m)
                write_through = keep and room > 0
                stage_left = room
        gstate = {"bytes": 0, "secs": 0.0}

        def report(shard: int) -> None:
            now = time.perf_counter()
            if now - state["last"] < self.config.report_every:
                return
            state["last"] = now
            done_w = state["words_done"] + self.progress.value
            rate = done_w / max(now - state["t0"], 1e-9)
            eta = (words_todo - done_w) / rate if rate else float("inf")
            extra = ""
            if gatherer is not None and gstate["secs"]:
                extra = f"  gathered {fmt_bytes(gstate['bytes'])} " + (
                    f"({gstate['bytes'] / gstate['secs'] / 1e6:.0f} MB/s)"
                )
            log.info(
                "  n=%d m=%d shard %d/%d  %.1f%%  %.0f Mw/s  eta %s%s",
                n,
                m,
                shard + 1,
                plan.num_shards,
                100.0 * done_w / max(words_todo, 1),
                rate / 1e6,
                fmt_secs(eta),
                extra,
            )

        futures: list[Future[Any]] = []
        computed = 0
        pending: Future[Gathered] | None = None
        if gatherer is not None:
            pending = self._prefetch.submit(gatherer.gather, *plan.shard_range(todo[0]))
        try:
            for i, s in enumerate(todo):
                lo, hi = plan.shard_range(s)
                segments = None
                shard_children = children
                if gatherer is not None and pending is not None:
                    gat = pending.result()
                    pending = (
                        self._prefetch.submit(gatherer.gather, *plan.shard_range(todo[i + 1]))
                        if i + 1 < len(todo)
                        else None
                    )
                    shard_children, segments = gat.children, gat.segments
                    gstate["bytes"] += gat.nbytes
                    gstate["secs"] += gat.seconds
                nbytes = plan.payload_bytes(s)
                if target is not None:
                    off = plan.byte_offset(s)
                    out = target[off : off + nbytes]
                else:
                    slot = i % 2
                    busy = pool_busy[slot]
                    if busy is not None:
                        busy.result()
                    out = pool[slot][:nbytes]
                self.progress.value = 0
                self.cancel.value = 0
                t0 = time.perf_counter()
                st = self._run_kernel(
                    functools.partial(report, s),
                    n=n,
                    m=m,
                    lo=lo,
                    hi=hi,
                    children=shard_children,
                    out=out,
                    out_bits=plan.bits,
                    out_base=plan.base,
                    fullscan=self.config.fullscan,
                    threads=self.config.threads,
                    cancel=self.cancel,
                    progress=self.progress,
                    segments=segments,
                )
                del segments, shard_children
                secs = time.perf_counter() - t0
                state["words_done"] += hi - lo
                self.progress.value = 0
                shard_est = int(nbytes / 3.3) + 8192
                cache_it = write_through and stage_left >= shard_est
                if cache_it:
                    stage_left -= shard_est
                fut = self._writer.submit(store.write_shard, plan, s, out, st, secs, cache_it)
                futures.append(fut)
                if target is None:
                    pool_busy[i % 2] = fut
                computed += 1
        finally:
            if pending is not None:
                pending.cancel()
            for f in futures:
                f.result()  # surface write errors; never leave half-written shards
        elapsed = time.perf_counter() - t_layer

        if len(store.done_shards(n, m)) < plan.num_shards:
            return LayerResult(n, m, LayerStats(), elapsed, computed, False)
        stats = store.finalize_layer(n, m)
        cached = False
        if target is not None:
            self.cache.layers[(m, n)] = ChildLayer(target, plan.base, plan.bits, stats.min_value)
            cached = True
        rate = words_todo / max(elapsed, 1e-9)
        log.info(
            "layer n=%d m=%d done: max F = %d, min F = %d, %s in %s (%.0f Mw/s)",
            n,
            m,
            stats.max_value,
            stats.min_value,
            fmt_bytes(full_bytes),
            fmt_secs(elapsed),
            rate / 1e6,
        )
        if stats.bound_violations:
            raise RuntimeError(
                f"self-check failed in layer n={n}: F(w) > F(prefix)+1 "
                f"for {stats.bound_violations} words"
            )
        result = LayerResult(n, m, stats, elapsed, computed, cached)
        if self.on_layer:
            self.on_layer(result)
        return result

    # ------------------------------------------------------------ many layers

    def build(self, n_max: int, m: int = 0, n_min: int | None = None) -> list[LayerResult]:
        """Make every layer from the first one up to ``n_max`` complete (for quantity m)."""
        if self.store.alphabet == 2 and 0 < m < 3:
            raise ValueError(
                "for the binary alphabet f(n, m) requires m >= 3 "
                "(square-free words of length 2 and 3 never shrink)"
            )
        start = (m + 1) if m > 0 else 1
        first = max(start, n_min or start)
        for n in range(start, first):
            if not self.store.is_complete(n, m):
                raise StoreError(f"layer n={n} m={m} must exist before starting at {first}")
        results = []
        for n in range(first, n_max + 1):
            res = self.compute_layer(n, m, keep=n < n_max)
            results.append(res)
        return results

    @staticmethod
    def plan_memory(store: Store, n: int, m: int = 0) -> dict[str, int]:
        """Bytes needed to compute layer n: resident children and the target layer."""
        children = (
            sum(store.plan(c, m).payload_bytes() for c in required_children(n, m))
            if all(store.layer(c, m) for c in required_children(n, m))
            else sum(-(-store.total_words(c) // 2) for c in required_children(n, m))
        )
        return {"children": children, "target": -(-store.total_words(n) // 2)}


def default_threads() -> int:
    return os.cpu_count() or 1


__all__ = ["Engine", "EngineConfig", "LayerPlan", "LayerResult", "MemoryBudgetError"]
