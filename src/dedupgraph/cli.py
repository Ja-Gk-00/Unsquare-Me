"""Command line interface:  ``dedupgraph <command> ...``  (``--help`` for details)."""

from __future__ import annotations

import argparse
import json
import logging
import sys
import tempfile
import time
from collections.abc import Sequence
from pathlib import Path

from dedupgraph import __version__, analysis, audit, config, native, words
from dedupgraph.engine import Engine, EngineConfig, fmt_bytes, fmt_secs
from dedupgraph.graph import Graph
from dedupgraph.kernels import required_children
from dedupgraph.legacy import compare_with_legacy
from dedupgraph.storage import Store

log = logging.getLogger("dedupgraph")


def _setup_logging(verbose: bool) -> None:
    logging.basicConfig(
        level=logging.DEBUG if verbose else logging.INFO,
        format="%(asctime)s %(levelname)s %(message)s",
        datefmt="%H:%M:%S",
    )


def _parse_shards(spec: str | None) -> list[int] | None:
    if not spec:
        return None
    out: list[int] = []
    for part in spec.split(","):
        if ":" in part:
            a, b = part.split(":")
            out.extend(range(int(a), int(b)))
        else:
            out.append(int(part))
    return out


def _parse_ms(spec: str) -> list[int]:
    out: list[int] = []
    for part in spec.split(","):
        if ".." in part:
            a, b = part.split("..")
            out.extend(range(int(a), int(b) + 1))
        else:
            out.append(int(part))
    return out


def _engine(store: Store, args: argparse.Namespace) -> Engine:
    budget = int(args.memory_gb * (1 << 30)) if getattr(args, "memory_gb", 0) else None
    return Engine(
        store,
        EngineConfig(
            threads=args.threads,
            memory_budget=budget,
            fullscan=not getattr(args, "no_fullscan", False),
            mode=getattr(args, "mode", "auto"),
            backend=getattr(args, "backend", "native"),
            stage_bytes=int(getattr(args, "stage_gb", 150) * (1 << 30)),
        ),
    )


# ---------------------------------------------------------------------- commands


def cmd_init(args: argparse.Namespace) -> int:
    store = Store.create(
        args.store, alphabet=args.alphabet, shard_log2=args.shard_log2, codec=args.codec
    )
    print(
        f"created store at {store.root} (alphabet {store.alphabet}, "
        f"2^{store.shard_log2} words per shard, codec {store.codec})"
    )
    return 0


def cmd_compact(args: argparse.Namespace) -> int:
    store = Store.open(args.store)
    if args.codec:
        store.set_codec(args.codec)
    t0 = time.perf_counter()
    k, before, after = store.compact()
    ratio = before / after if after else 1.0
    print(
        f"re-encoded {k} shards with {store.codec}: {fmt_bytes(before)} -> {fmt_bytes(after)} "
        f"({ratio:.2f}x) in {fmt_secs(time.perf_counter() - t0)}"
    )
    return 0


def _plan_report(store: Store, n_max: int, m: int, budget: int) -> None:
    need = sum(-(-store.total_words(c) // 2) for c in required_children(n_max, m))
    target = -(-store.total_words(n_max) // 2)
    log.info(
        "memory plan for n=%d m=%d: children %s + target %s, budget %s",
        n_max,
        m,
        fmt_bytes(need),
        fmt_bytes(target),
        fmt_bytes(budget),
    )


def cmd_compute(args: argparse.Namespace) -> int:
    store = Store.open_or_create(
        args.store, alphabet=args.alphabet, shard_log2=args.shard_log2, cache_root=args.stage_dir
    )
    shards = _parse_shards(args.shards)
    with _engine(store, args) as eng:
        _plan_report(store, args.n, args.m, eng.budget)
        run = store.begin_run(
            " ".join(sys.argv),
            args.threads or native.load().max_threads,
            {"n": args.n, "m": args.m, "shards": args.shards},
        )
        t0 = time.perf_counter()
        status = "failed"
        try:
            if shards is not None:
                eng.build(args.n - 1, args.m)
                eng.compute_layer(args.n, args.m, shards=shards, keep=False)
            else:
                eng.build(args.n, args.m)
            status = "ok"
        except KeyboardInterrupt:
            status = "interrupted"
            log.warning("interrupted — completed shards are saved; re-run to resume")
            return 130
        finally:
            store.end_run(run, status, {"seconds": time.perf_counter() - t0})
    table = store.value_table(args.m)
    label = "f(n)" if args.m == 0 else f"f(n,{args.m})"
    print(f"{label}: " + ", ".join(f"{n}:{v}" for n, v in table.items()))
    return 0


def cmd_fnm(args: argparse.Namespace) -> int:
    store = Store.open_or_create(
        args.store, alphabet=args.alphabet, shard_log2=args.shard_log2, cache_root=args.stage_dir
    )
    ms = _parse_ms(args.m)
    with _engine(store, args) as eng:
        for m in ms:
            if m >= args.n:
                continue
            run = store.begin_run(" ".join(sys.argv), args.threads, {"n": args.n, "m": m})
            try:
                eng.build(args.n, m)
                store.end_run(run, "ok")
            except KeyboardInterrupt:
                store.end_run(run, "interrupted")
                log.warning("interrupted — re-run to resume")
                return 130
            eng.cache.layers.clear()
            v = store.value_table(m).get(args.n)
            log.info(
                "f(%d, %d) = %s  ->  c2 <= %s/%d = %.5f",
                args.n,
                m,
                v,
                v,
                args.n - m,
                (v or 0) / (args.n - m),
            )
    for m in ms:
        if m < args.n:
            print(f"f({args.n},{m}) = {store.value_table(m).get(args.n)}")
    return 0


def cmd_run(args: argparse.Namespace) -> int:
    cfg = config.load(args.config)
    store = Store.open_or_create(
        cfg.store.path,
        alphabet=cfg.store.alphabet,
        shard_log2=cfg.store.shard_log2,
        cache_root=cfg.store.stage_dir or None,
    )
    budget = int(cfg.compute.memory_gb * (1 << 30)) or None
    ecfg = EngineConfig(
        threads=cfg.compute.threads,
        memory_budget=budget,
        fullscan=cfg.compute.fullscan,
        mode=cfg.compute.mode,
        backend=cfg.compute.backend,
        stage_bytes=int(cfg.store.stage_gb * (1 << 30)),
    )
    with Engine(store, ecfg) as eng:
        run = store.begin_run(f"run {args.config}", cfg.compute.threads)
        try:
            eng.build(cfg.pipeline.n_max, 0)
            eng.cache.layers.clear()
            for m in cfg.pipeline.fnm_m:
                n = cfg.pipeline.fnm_n_max or cfg.pipeline.n_max
                if m < n:
                    eng.build(n, m)
                    eng.cache.layers.clear()
            store.end_run(run, "ok")
        except KeyboardInterrupt:
            store.end_run(run, "interrupted")
            log.warning("interrupted — re-run to resume")
            return 130
    rep = analysis.report(store)
    if cfg.report.markdown:
        Path(cfg.report.markdown).write_text(analysis.render_markdown(rep))
    if cfg.report.json:
        Path(cfg.report.json).write_text(json.dumps(rep, indent=1, default=str))
    print(analysis.render_markdown(rep))
    return 0


def cmd_status(args: argparse.Namespace) -> int:
    store = Store.open(args.store)
    print(
        f"store {store.root}  alphabet={store.alphabet}  shard=2^{store.shard_log2} words  "
        f"codec={store.codec}  disk={fmt_bytes(store.disk_usage())}"
    )
    print(
        f"{'quantity':>9} {'n':>3} {'shards':>9} {'bits':>4} {'base':>4} {'size':>10} "
        f"{'max F':>5} {'min F':>5} {'time':>8}  state"
    )
    for rec in store.layers():
        done = len(store.done_shards(rec.n, rec.m, check_files=False))
        size = store.plan(rec.n, rec.m).payload_bytes()
        q = "f" if rec.m == 0 else f"f(.,{rec.m})"
        print(
            f"{q:>9} {rec.n:>3} {done:>4}/{rec.num_shards:<4} {rec.bits:>4} {rec.base:>4} "
            f"{fmt_bytes(size):>10} {'' if rec.max_value is None else rec.max_value:>5} "
            f"{'' if rec.min_value is None else rec.min_value:>5} "
            f"{fmt_secs(rec.seconds or 0):>8}  {'complete' if rec.complete else 'partial'}"
        )
    return 0


def cmd_report(args: argparse.Namespace) -> int:
    store = Store.open(args.store)
    rep = analysis.report(store)
    md = analysis.render_markdown(rep)
    if args.markdown:
        Path(args.markdown).write_text(md)
    if args.json:
        Path(args.json).write_text(json.dumps(rep, indent=1, default=str))
    print(md)
    return 0


def cmd_word(args: argparse.Namespace) -> int:
    store = Store.open(args.store)
    g = Graph(store, m=args.m)
    w = words.parse(args.word, store.alphabet)
    print(f"word      {words.fmt(w)}   (n={len(w)}, canonical index {words.index_of(w)[1]})")
    print(f"F         {g.value(w)}" + ("" if args.m == 0 else f"   (steps to length <= {args.m})"))
    if store.alphabet == 2:
        print(f"root      {words.fmt(words.binary_root(w))}")
    moves = g.children(w)
    print(f"moves     {len(moves)} classes, optimal: {len(g.optimal_moves(w))}")
    for move in moves:
        print(f"   (i={move.i:>2}, p={move.p:>2})  {move.describe(w)}  ->  F={move.value}")
    print("optimal path:")
    for cur, mv in g.shortest_path(w):
        print(f"   {mv.describe(cur) if mv else words.fmt(cur)}")
    return 0


def cmd_verify(args: argparse.Namespace) -> int:
    store = Store.open(args.store)
    t0 = time.perf_counter()
    problems = store.verify(deep=not args.shallow)
    for p in problems:
        print("PROBLEM:", p)
    print(
        f"{'OK' if not problems else 'FAILED'}: checked {len(store.layers())} layers in "
        f"{fmt_secs(time.perf_counter() - t0)}"
    )
    return 1 if problems else 0


def cmd_audit(args: argparse.Namespace) -> int:
    store = Store.open(args.store)
    reports = audit.audit_chain(store, args.n, args.m, samples=args.samples, threads=args.threads)
    bad = [p for r in reports for p in r.problems]
    for p in bad:
        print("PROBLEM:", p)
    words_total = sum(r.words_recomputed for r in reports)
    print(
        f"{'OK' if not bad else 'FAILED'}: layers {reports[0].n}..{reports[-1].n} (m={args.m}) "
        f"recomputed independently ({words_total:,} words), "
        f"{sum(r.samples_checked for r in reports)} naive samples, "
        f"{sum(r.certificates_checked for r in reports)} certificates"
    )
    return 1 if bad else 0


def cmd_rebuild(args: argparse.Namespace) -> int:
    store = Store.open(args.store)
    print(f"registered {store.rebuild_catalog()} shard files")
    return 0


def cmd_merge(args: argparse.Namespace) -> int:
    dst = Store.open(args.store)
    src = Store.open(args.source)
    print(f"copied {dst.merge_from(src, verify=not args.no_verify)} shards from {src.root}")
    return 0


def cmd_profile(args: argparse.Namespace) -> int:
    store = Store.open(args.store)
    prof = analysis.profile(store, args.n, args.feature, args.m)
    print(f"{args.feature:>8} {'words':>14} {'mean F':>8} {'max F':>6}")
    for k, row in prof.items():
        print(f"{k:>8} {row['words']:>14,} {row['mean']:>8.3f} {row['max']:>6}")
    return 0


def cmd_legacy_check(args: argparse.Namespace) -> int:
    store = Store.open(args.store)
    ok = True
    for n, result in compare_with_legacy(store, args.legacy, args.n_max):
        print(f"n={n:>2}: {result}")
        ok &= result.startswith("identical")
    return 0 if ok else 1


def cmd_bench(args: argparse.Namespace) -> int:
    with tempfile.TemporaryDirectory() as tmp:
        store = Store.create(Path(tmp) / "bench", shard_log2=args.shard_log2)
        with _engine(store, args) as eng:
            eng.build(args.n - 1)
            t0 = time.perf_counter()
            eng.compute_layer(args.n, keep=False)
            dt = time.perf_counter() - t0
    w = store.total_words(args.n)
    print(
        f"n={args.n}: {w:,} canonical words in {dt:.2f}s = {w / dt / 1e6:.1f} M words/s "
        f"(including CRC + write)"
    )
    return 0


def cmd_figures(args: argparse.Namespace) -> int:
    from dedupgraph.viz.report import build_report  # noqa: PLC0415  (optional dependency)

    store = Store.open(args.store)
    path = build_report(store, Path(args.out), profile_n=None if args.profile_n == 0 else
                        args.profile_n)  # fmt: skip
    print(f"report: {path}\nfigures: {Path(args.out) / 'figures'}")
    return 0


def cmd_gpu_info(args: argparse.Namespace) -> int:
    del args
    try:
        from dedupgraph import opencl  # noqa: PLC0415  (optional dependency)

        devs = opencl.devices()
    except Exception as exc:  # pyopencl missing or no ICD loader
        print(f"OpenCL unavailable: {exc}")
        return 1
    if not devs:
        print("no OpenCL devices (for NVIDIA the kernel module must be loaded: nvidia-smi)")
        return 1
    for plat, name, kind, mem, alloc in devs:
        print(
            f"{kind:>4}  {name}  [{plat}]  memory {fmt_bytes(mem)}, "
            f"max allocation {fmt_bytes(alloc)}"
        )
    return 0


def cmd_build_native(args: argparse.Namespace) -> int:
    path = native.build(force=args.force)
    lib = native.load()
    print(f"{path}  (threads available: {lib.max_threads}, max n: {lib.max_n})")
    return 0


# ---------------------------------------------------------------------- parser


def build_parser() -> argparse.ArgumentParser:
    p = argparse.ArgumentParser(prog="dedupgraph", description=__doc__)
    p.add_argument("--version", action="version", version=__version__)
    p.add_argument("-v", "--verbose", action="store_true")
    sub = p.add_subparsers(dest="command", required=True)

    def store_arg(sp: argparse.ArgumentParser) -> None:
        sp.add_argument("store", help="store directory")

    def compute_args(sp: argparse.ArgumentParser) -> None:
        sp.add_argument("--threads", type=int, default=0, help="0 = all hardware threads")
        sp.add_argument("--memory-gb", type=float, default=0.0, help="0 = 85%% of available RAM")
        sp.add_argument(
            "--no-fullscan", action="store_true", help="skip exact move statistics (~20%% faster)"
        )
        sp.add_argument(
            "--stage-dir",
            default=None,
            help="fast-tier directory (e.g. on NVMe) for child layers in gather mode; "
            "new layers are written through to it",
        )
        sp.add_argument("--stage-gb", type=float, default=150.0, help="fast-tier budget")
        sp.add_argument(
            "--backend",
            choices=["native", "opencl"],
            default="native",
            help="compute on the CPU (native) or on an OpenCL device (GPU)",
        )
        sp.add_argument(
            "--mode",
            choices=["auto", "resident", "gather"],
            default="auto",
            help="child data: whole layers in RAM, or per-shard gathered ranges (auto: "
            "gather when the child layers do not fit the memory budget)",
        )
        sp.add_argument("--alphabet", type=int, default=2, help="alphabet size for a new store")
        sp.add_argument(
            "--shard-log2", type=int, default=28, help="log2(words per shard) for a new store"
        )

    sp = sub.add_parser("init", help="create an empty store")
    store_arg(sp)
    sp.add_argument("--alphabet", type=int, default=2)
    sp.add_argument("--shard-log2", type=int, default=28)
    sp.add_argument(
        "--codec",
        choices=["zstd", "none"],
        default=None,
        help="payload codec (default zstd when available; none = mmap-able)",
    )
    sp.set_defaults(func=cmd_init)

    sp = sub.add_parser("compact", help="re-encode all shards with the store codec")
    store_arg(sp)
    sp.add_argument("--codec", choices=["zstd", "none"], help="switch the store codec first")
    sp.set_defaults(func=cmd_compact)

    sp = sub.add_parser("compute", help="compute layers 1..n (resumable)")
    store_arg(sp)
    sp.add_argument("--n", type=int, required=True)
    sp.add_argument("--m", type=int, default=0, help="0: f (root distance); >=3: f_m")
    sp.add_argument("--shards", help="only these shards of layer n, e.g. '0:16' (distributed)")
    compute_args(sp)
    sp.set_defaults(func=cmd_compute)

    sp = sub.add_parser("fnm", help="compute f(n, m) for several m (resumable)")
    store_arg(sp)
    sp.add_argument("--n", type=int, required=True)
    sp.add_argument("--m", required=True, help="e.g. '10..16' or '12,13'")
    compute_args(sp)
    sp.set_defaults(func=cmd_fnm)

    sp = sub.add_parser("run", help="run a TOML-configured pipeline")
    sp.add_argument("config")
    sp.set_defaults(func=cmd_run)

    sp = sub.add_parser("status", help="list layers and shards")
    store_arg(sp)
    sp.set_defaults(func=cmd_status)

    sp = sub.add_parser("report", help="tables, bounds and distributions")
    store_arg(sp)
    sp.add_argument("--markdown")
    sp.add_argument("--json")
    sp.set_defaults(func=cmd_report)

    sp = sub.add_parser("word", help="inspect one word: F, moves, an optimal path")
    store_arg(sp)
    sp.add_argument("word")
    sp.add_argument("--m", type=int, default=0)
    sp.set_defaults(func=cmd_word)

    sp = sub.add_parser("verify", help="check checksums and catalog consistency")
    store_arg(sp)
    sp.add_argument("--shallow", action="store_true", help="headers only (no payload CRC)")
    sp.set_defaults(func=cmd_verify)

    sp = sub.add_parser("audit", help="independent re-verification (scalar kernel + naive)")
    store_arg(sp)
    sp.add_argument("--n", type=int, required=True)
    sp.add_argument("--m", type=int, default=0)
    sp.add_argument("--samples", type=int, default=500, help="naive checks per layer")
    sp.add_argument("--threads", type=int, default=0)
    sp.set_defaults(func=cmd_audit)

    sp = sub.add_parser("rebuild-catalog", help="re-create the catalog from shard files")
    store_arg(sp)
    sp.set_defaults(func=cmd_rebuild)

    sp = sub.add_parser("merge", help="import shards computed in another store")
    store_arg(sp)
    sp.add_argument("source")
    sp.add_argument("--no-verify", action="store_true")
    sp.set_defaults(func=cmd_merge)

    sp = sub.add_parser("profile", help="mean/max F by #runs or Hamming weight")
    store_arg(sp)
    sp.add_argument("--n", type=int, required=True)
    sp.add_argument("--feature", choices=["runs", "weight"], default="runs")
    sp.add_argument("--m", type=int, default=0)
    sp.set_defaults(func=cmd_profile)

    sp = sub.add_parser("legacy-check", help="compare with the legacy SQLite database")
    store_arg(sp)
    sp.add_argument("legacy", help="path of the legacy dedup.db")
    sp.add_argument("--n-max", type=int, default=30)
    sp.set_defaults(func=cmd_legacy_check)

    sp = sub.add_parser("bench", help="benchmark one layer in a temporary store")
    sp.add_argument("--n", type=int, default=28)
    compute_args(sp)
    sp.set_defaults(func=cmd_bench)

    sp = sub.add_parser("figures", help="publication figures + self-contained HTML report")
    store_arg(sp)
    sp.add_argument("--out", default="findings", help="output directory")
    sp.add_argument(
        "--profile-n", type=int, default=30, help="layer streamed for the runs profile (0 = skip)"
    )
    sp.set_defaults(func=cmd_figures)

    sp = sub.add_parser("gpu-info", help="list OpenCL devices usable with --backend opencl")
    sp.set_defaults(func=cmd_gpu_info)

    sp = sub.add_parser("build-native", help="compile the native kernel")
    sp.add_argument("--force", action="store_true")
    sp.set_defaults(func=cmd_build_native)
    return p


def main(argv: Sequence[str] | None = None) -> int:
    args = build_parser().parse_args(argv)
    _setup_logging(args.verbose)
    try:
        return int(args.func(args))
    except KeyboardInterrupt:
        return 130


if __name__ == "__main__":
    sys.exit(main())
