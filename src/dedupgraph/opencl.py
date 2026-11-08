"""OpenCL backend (GPUs of any vendor; CPUs through PoCL for testing).

Why OpenCL: one kernel source runs on NVIDIA (the ``nvidia.icd`` of the 580
driver), Intel and AMD GPUs and on CPUs, and it needs no CUDA toolkit.  The device
kernel (``native/kernel.cl``) is the grouped algorithm of the CPU kernel and
reads children through the same (p, j) segment table, so both resident and
gather mode work.  Statistics that do not need the move structure are computed
on the host from the produced values with the CPU code, i.e. identically.

Select a device with ``DEDUPGRAPH_OPENCL_DEVICE=<substring>`` (default: the first
GPU, else the first device).  ``dedupgraph gpu-info`` lists what OpenCL sees.
"""

from __future__ import annotations

import ctypes
import os
from collections.abc import Mapping
from pathlib import Path
from typing import Any

import numpy as np
import numpy.typing as npt

from dedupgraph import codec
from dedupgraph.kernels import ChildLayer, NativeBinaryKernel, required_children
from dedupgraph.native import Cancelled, KernelError, OverflowInLayer
from dedupgraph.stats import LayerStats

_SOURCE = Path(__file__).with_name("native") / "kernel.cl"
SEGJ = 64
SEG_DTYPE = np.dtype(
    [("off", "<u8"), ("start", "<u8"), ("len", "<u8"), ("arena", "<i4"), ("pad", "<i4")]
)
MAX_ARENAS = 4


class OpenCLUnavailable(RuntimeError):
    pass


def _cl() -> Any:
    try:
        import pyopencl as cl  # noqa: PLC0415  (optional dependency)
    except ImportError as exc:  # pragma: no cover - depends on the environment
        raise OpenCLUnavailable("pyopencl is not installed (uv sync --extra gpu)") from exc
    return cl


def devices() -> list[tuple[str, str, str, int, int]]:
    """(platform, device, type, global memory, max allocation) of every OpenCL device."""
    cl = _cl()
    out: list[tuple[str, str, str, int, int]] = []
    try:
        platforms = cl.get_platforms()
    except cl.Error:
        return out
    for p in platforms:
        for d in p.get_devices():
            out.append((p.name, d.name, cl.device_type.to_string(d.type), d.global_mem_size,
                        d.max_mem_alloc_size))  # fmt: skip
    return out


def _pick_device(want: str | None) -> Any:
    cl = _cl()
    try:
        devs = [d for p in cl.get_platforms() for d in p.get_devices()]
    except cl.Error as exc:
        raise OpenCLUnavailable(f"no OpenCL platform: {exc}") from exc
    if not devs:
        raise OpenCLUnavailable("no OpenCL device found")
    if want:
        hits = [d for d in devs if want.lower() in d.name.lower()]
        if not hits:
            raise OpenCLUnavailable(f"no OpenCL device matches {want!r}")
        return hits[0]
    gpus = [d for d in devs if d.type & cl.device_type.GPU]
    return (gpus or devs)[0]


class OpenCLKernel:
    """Kernel protocol implementation on an OpenCL device (binary alphabet)."""

    name = "opencl"
    alphabet = 2
    supports_segments = True

    def __init__(
        self,
        device: str | None = None,
        local_size: int = 64,
        launch_groups: int = 1 << 20,
        max_alloc: int | None = None,
    ) -> None:
        cl = _cl()
        self.cl = cl
        self.device = _pick_device(device or os.environ.get("DEDUPGRAPH_OPENCL_DEVICE"))
        self.ctx = cl.Context([self.device])
        self.queue = cl.CommandQueue(self.ctx)
        self.program = cl.Program(self.ctx, _SOURCE.read_text()).build()
        self.kernel = cl.Kernel(self.program, "dd_group")
        self.local_size = local_size
        self.launch_groups = launch_groups
        self.max_alloc = int(max_alloc or self.device.max_mem_alloc_size)
        self.cpu = NativeBinaryKernel()
        self._arena_key: tuple[Any, ...] | None = None
        self._arenas: list[Any] = []
        self._layout: dict[int, tuple[int, int]] = {}

    @property
    def description(self) -> str:
        d = self.device
        return f"{d.name} ({d.platform.name}, {d.global_mem_size >> 20} MiB)"

    # ------------------------------------------------------------ arenas

    def _upload(self, buffers: list[npt.NDArray[np.uint8]]) -> dict[int, tuple[int, int]]:
        """Pack distinct host buffers into <= 4 device arenas; returns id -> (arena, off).
        Re-uses the previous upload when the same buffers are passed again (resident
        child layers stay on the device across shards)."""
        key = tuple((id(b), b.nbytes, b.ctypes.data) for b in buffers)
        if key == self._arena_key:
            return self._layout
        cl = self.cl
        groups: list[list[npt.NDArray[np.uint8]]] = [[]]
        sizes = [0]
        for b in sorted(buffers, key=lambda x: -x.nbytes):
            need = (b.nbytes + 7) & ~7
            if need > self.max_alloc:
                raise MemoryError(
                    f"a child segment of {b.nbytes} bytes exceeds the device "
                    f"allocation limit {self.max_alloc}; use gather mode"
                )
            slot = next((i for i, s in enumerate(sizes) if s + need <= self.max_alloc), None)
            if slot is None:
                if len(groups) == MAX_ARENAS:
                    raise MemoryError(
                        "child data does not fit 4 device allocations; "
                        "use gather mode / smaller shards"
                    )
                groups.append([])
                sizes.append(0)
                slot = len(groups) - 1
            groups[slot].append(b)
            sizes[slot] += need
        self._arenas = []
        layout: dict[int, tuple[int, int]] = {}
        for a, (grp, size) in enumerate(zip(groups, sizes, strict=True)):
            host = np.zeros(max(size, 8), dtype=np.uint8)
            off = 0
            for b in grp:
                host[off : off + b.nbytes] = b
                layout[id(b)] = (a, off)
                off += (b.nbytes + 7) & ~7
            self._arenas.append(
                cl.Buffer(
                    self.ctx, cl.mem_flags.READ_ONLY | cl.mem_flags.COPY_HOST_PTR, hostbuf=host
                )
            )
        while len(self._arenas) < MAX_ARENAS:
            self._arenas.append(self._arenas[0])
        self._arena_key = key
        self._layout = layout
        return layout

    # ------------------------------------------------------------ compute

    def compute(
        self,
        *,
        n: int,
        m: int,
        lo: int,
        hi: int,
        children: Mapping[int, ChildLayer],
        out: npt.NDArray[np.uint8],
        out_bits: int,
        out_base: int,
        fullscan: bool = True,
        threads: int = 0,
        cancel: ctypes.c_int32 | None = None,
        progress: ctypes.c_uint64 | None = None,
        segments: Mapping[tuple[int, int], Any] | None = None,
    ) -> LayerStats:
        kids = [children[c] for c in required_children(n, m)]
        gpu_ok = (n >= 12 and out_bits == 4 and lo % 16 == 0 and hi % 16 == 0
                  and all(k.bits == 4 for k in kids))  # fmt: skip
        if not gpu_ok:  # tiny layers, 8-bit layers, unaligned ranges: CPU
            return self.cpu.compute(
                n=n, m=m, lo=lo, hi=hi, children=children, out=out, out_bits=out_bits,
                out_base=out_base, fullscan=fullscan, threads=threads, cancel=cancel,
                progress=progress, segments=segments,
            )  # fmt: skip
        cl = self.cl
        segs: dict[tuple[int, int], Any] = dict(segments) if segments is not None else {}
        if segments is None:
            from dedupgraph.gather import Segment  # noqa: PLC0415  (avoid an import cycle)

            for c in required_children(n, m):
                p = n - c
                for j in range(0, n - 2 * p + 1):
                    segs[(p, j)] = Segment(children[c].raw, 0, 1 << (c - 1))
        distinct = {id(s.raw): s.raw for s in segs.values() if s.raw.nbytes}
        layout = self._upload(list(distinct.values()))
        table = np.zeros((n // 2 + 1) * SEGJ, dtype=SEG_DTYPE)
        for (p, j), sg in segs.items():
            if sg.raw.nbytes:
                a, off = layout[id(sg.raw)]
                table[p * SEGJ + j] = (off, sg.start, sg.length, a, 0)
        base = np.zeros(64, dtype=np.int32)
        zero = np.zeros(64, dtype=np.int32)
        for c in range(1, n):
            if m > 0 and c <= m:
                zero[c] = 1
            elif c in children:
                base[c] = children[c].base
        mf = cl.mem_flags
        d_table = cl.Buffer(self.ctx, mf.READ_ONLY | mf.COPY_HOST_PTR, hostbuf=table)
        d_base = cl.Buffer(self.ctx, mf.READ_ONLY | mf.COPY_HOST_PTR, hostbuf=base)
        d_zero = cl.Buffer(self.ctx, mf.READ_ONLY | mf.COPY_HOST_PTR, hostbuf=zero)
        nbytes = codec.payload_bytes(hi - lo, 4)
        d_out = cl.Buffer(self.ctx, mf.WRITE_ONLY, size=max(nbytes, 8))
        err = np.zeros(1, dtype=np.int32)
        d_err = cl.Buffer(self.ctx, mf.READ_WRITE | mf.COPY_HOST_PTR, hostbuf=err)
        ngroups = (hi - lo) // 16
        moves = np.zeros(64, dtype=np.uint64)
        optimal = np.zeros(64, dtype=np.uint64)
        step = self.launch_groups
        for g0 in range(0, ngroups, step):
            if cancel is not None and cancel.value:
                raise Cancelled(2, "cancelled")
            g1 = min(ngroups, g0 + step)
            cnt = g1 - g0
            nwg = -(-cnt // self.local_size)
            d_hm = cl.Buffer(self.ctx, mf.WRITE_ONLY, size=nwg * 64 * 4)
            d_ho = cl.Buffer(self.ctx, mf.WRITE_ONLY, size=nwg * 64 * 4)
            sub_out = d_out.get_sub_region(g0 * 8, cnt * 8) if g0 else d_out
            self.kernel(
                self.queue, (nwg * self.local_size,), (self.local_size,),
                np.int32(n), np.int32(m), np.uint64(lo + g0 * 16), np.uint64(cnt),
                np.int32(1 if fullscan else 0), np.int32(out_base), d_table, d_base, d_zero,
                *self._arenas, sub_out, d_err, d_hm, d_ho,
            )  # fmt: skip
            if fullscan:
                hm = np.empty(nwg * 64, dtype=np.uint32)
                ho = np.empty(nwg * 64, dtype=np.uint32)
                cl.enqueue_copy(self.queue, hm, d_hm)
                cl.enqueue_copy(self.queue, ho, d_ho)
                moves += hm.reshape(nwg, 64).sum(axis=0, dtype=np.uint64)
                optimal += ho.reshape(nwg, 64).sum(axis=0, dtype=np.uint64)
            self.queue.finish()
            if progress is not None:
                progress.value += cnt * 16
        cl.enqueue_copy(self.queue, out[:nbytes], d_out)
        cl.enqueue_copy(self.queue, err, d_err)
        self.queue.finish()
        if err[0] & 2:
            raise KernelError(6, f"child index outside the supplied segments (n={n})")
        if err[0] & 4:
            raise KernelError(4, f"square-free word longer than m={m}")
        if err[0] & 1:
            raise OverflowInLayer(1, f"value does not fit 4 bits in layer {n}")
        st = self.cpu.stats_from_values(
            n=n, m=m, lo=lo, hi=hi, children=children, values=out, out_bits=4,
            out_base=out_base, threads=threads, segments=segments,
        )  # fmt: skip
        if fullscan:
            st.moves.update({k: int(c) for k, c in enumerate(moves) if c})
            st.optimal.update({k: int(c) for k, c in enumerate(optimal) if c})
            st.has_moves = True
        return st
