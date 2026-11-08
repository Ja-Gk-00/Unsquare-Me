#!/usr/bin/env python3
"""
CLI for tandem duplication / deduplication analysis.

Commands:
    python main.py word <bits>             Analyze a single binary word
    python main.py explore <n>             Explore all 2^n words of length n
    python main.py explore-range <a> <b>   Explore lengths a..b
    python main.py f-table <max_n>         Compute f(n) table
    python main.py upper-bound <n> <m>     Compute f(n,m) upper bound
    python main.py lower-bounds            Show counting lower bounds
    python main.py de-bruijn <n>           De Bruijn sequence analysis
    python main.py report [--max-n N]      Full analysis report
    python main.py from-roots <max_len>    BFS from roots (duplication dir)
    python main.py layered <max_n>         Explore via LayeredStrategy (optimal)
    python main.py roots-expand <max_len>  Explore via RootExpansionStrategy
    python main.py sample <lengths...>     Estimate f(n)/n by sampling
    python main.py adaptive <max_n>        AdaptiveStrategy (exact + sampling)
    python main.py constant [--max-n N]    Estimate c_2 optimally
    python main.py stats                   Storage statistics
    python main.py interactive             Interactive REPL

Options:
    --db PATH           SQLite database path  (default: dedup.db)
    --threads N         Number of threads      (default: CPU count)
    --save / --no-save  Persist to DB after    (default: --save)
    --json FILE         Save results to JSON file
"""

import argparse
import json
import sys
import time

from tandem.binary import BinaryWord
from tandem.storage import DeduplicationStorage
from tandem.graph import DeduplicationGraph
from tandem.explorer import ParallelExplorer
from tandem.analysis import Analysis
from tandem.strategy import (
    LayeredStrategy, RootExpansionStrategy,
    SamplingStrategy, AdaptiveStrategy,
)


def _progress(msg):
    print(f"  {msg}", flush=True)


def _progress_count(done, total):
    pct = 100 * done / total if total else 100
    print(f"\r  {done:,}/{total:,} ({pct:.1f}%)", end="", flush=True)


def _save_json(args, result: dict):
    """Save result dict to JSON file if --json was specified."""
    if not args.json:
        return
    # Make all keys JSON-serializable
    def _sanitize(obj):
        if isinstance(obj, dict):
            return {str(k): _sanitize(v) for k, v in obj.items()}
        if isinstance(obj, (list, tuple)):
            return [_sanitize(v) for v in obj]
        if isinstance(obj, set):
            return sorted(obj)
        if isinstance(obj, float):
            return round(obj, 8)
        return obj

    data = _sanitize(result)
    with open(args.json, "w") as f:
        json.dump(data, f, indent=2, default=str)
    print(f"Results saved to {args.json}")


def cmd_word(args):
    s = args.word
    w = BinaryWord.from_str(s)
    store = DeduplicationStorage(args.db)
    graph = DeduplicationGraph(store)

    t0 = time.time()

    print(f"Word:         {w}")
    print(f"Length:       {w.n}")
    print(f"Weight:       {w.weight}")
    print(f"Square-free:  {w.is_square_free}")
    print(f"Complement:   {w.complement}")
    print(f"Reversal:     {w.reversal}")

    repeats = w.tandem_repeats()
    print(f"Tandem repeats ({len(repeats)}):")
    for i, p in repeats[:15]:
        print(f"  pos={i}, period={p}: "
              f"{BinaryWord(w.slice(i, i+p), p)}|{BinaryWord(w.slice(i+p, i+2*p), p)}")
    if len(repeats) > 15:
        print(f"  ... and {len(repeats) - 15} more")

    result = {
        "word": str(w),
        "length": w.n,
        "weight": w.weight,
        "square_free": w.is_square_free,
        "tandem_repeats": len(repeats),
    }

    if not w.is_square_free:
        dist, path = graph.bfs_to_root(w)
        print(f"\nf(s) = {dist}")
        print("Shortest path to root:")
        for step, p in enumerate(path):
            tag = " (root)" if p.is_square_free else ""
            print(f"  {step}: {p}{tag}")

        best_bound, best_k = w.best_kmer_lower_bound()
        print(f"\nk-mer lower bound: f(s) >= {best_bound:.2f}  (k={best_k})")

        result["distance"] = dist
        result["path"] = [str(p) for p in path]
        result["kmer_lower_bound"] = round(best_bound, 4)
        result["kmer_best_k"] = best_k

    dedups = w.all_deduplications()
    print(f"\nDeduplications ({len(dedups)}):")
    for d in dedups[:20]:
        print(f"  -> {d}")

    result["deduplications"] = len(dedups)
    result["time_seconds"] = round(time.time() - t0, 4)

    print(f"\nTime: {result['time_seconds']}s")

    if args.save:
        store.save()

    _save_json(args, {"command": "word", **result})


def cmd_explore(args):
    store = DeduplicationStorage(args.db)
    graph = DeduplicationGraph(store)
    explorer = ParallelExplorer(graph, num_threads=args.threads)

    n = args.n
    print(f"Exploring all 2^{n} = {1 << n:,} binary words of length {n}  "
          f"({args.threads} threads)...")

    t0 = time.time()
    result = explorer.explore_length(n, progress_callback=_progress_count)
    elapsed = time.time() - t0
    print()

    print(f"f({n}) = {result['f_n']}")
    print(f"Time:  {elapsed:.3f}s")
    print(f"\nDistance distribution:")
    for d in sorted(result["histogram"].keys()):
        cnt = result["histogram"][d]
        pct = 100 * cnt / result["count"]
        bar = "#" * int(pct)
        print(f"  d={d}: {cnt:>8,}  ({pct:5.1f}%) {bar}")

    result["time_seconds"] = round(elapsed, 4)

    if args.save:
        store.save()
        print(f"Saved to {args.db}")

    _save_json(args, {"command": "explore", "n": n, **result})


def cmd_explore_range(args):
    store = DeduplicationStorage(args.db)
    graph = DeduplicationGraph(store)
    explorer = ParallelExplorer(graph, num_threads=args.threads)

    t0 = time.time()
    table = explorer.explore_range(args.a, args.b, progress_callback=_progress)
    elapsed = time.time() - t0
    print(f"\n{Analysis.format_f_table(table)}")
    print(f"\nTime: {elapsed:.3f}s")

    if args.save:
        store.save()
        print(f"\nSaved to {args.db}")

    _save_json(args, {
        "command": "explore-range", "a": args.a, "b": args.b,
        "f_table": table, "time_seconds": round(elapsed, 4),
    })


def cmd_f_table(args):
    store = DeduplicationStorage(args.db)
    graph = DeduplicationGraph(store)

    t0 = time.time()
    table = graph.explore_up_to(args.max_n, progress_callback=_progress)
    elapsed = time.time() - t0
    print(f"\n{Analysis.format_f_table(table)}")

    print("\nf(n)/n trend:")
    for n in sorted(table.keys()):
        ratio = table[n] / n
        bar = "#" * int(ratio * 200)
        print(f"  n={n:3d}: {ratio:.5f} {bar}")

    print(f"\nTime: {elapsed:.3f}s")

    if args.save:
        store.save()

    _save_json(args, {
        "command": "f-table", "max_n": args.max_n,
        "f_table": table, "time_seconds": round(elapsed, 4),
    })


def cmd_upper_bound(args):
    store = DeduplicationStorage(args.db)
    graph = DeduplicationGraph(store)
    analysis = Analysis(graph)

    t0 = time.time()
    result = analysis.upper_bound_via_f_n_m(args.n, args.m, _progress)
    elapsed = time.time() - t0

    print(f"f({args.n}, {args.m}) = {result['f_n_m']}")
    print(f"Upper bound:  c_2 <= {result['bound_str']} = {result['bound']:.6f}")
    print(f"Time: {elapsed:.3f}s")

    if args.save:
        store.save()

    result["time_seconds"] = round(elapsed, 4)
    _save_json(args, {"command": "upper-bound", **result})


def cmd_f_n_m(args):
    """Compute f(n, m) from pre-computed layered data."""
    store = DeduplicationStorage(args.db)
    graph = DeduplicationGraph(store)
    analysis = Analysis(graph)

    n, m = args.n, args.m
    if n <= m:
        print(f"f({n}, {m}) = 0  (n <= m, already short enough)")
        _save_json(args, {"command": "f-n-m", "n": n, "m": m, "f_n_m": 0,
                          "time_seconds": 0})
        return

    # Check data availability
    stats = store.statistics()
    fully = stats["fully_explored"]
    max_explored = max(fully) if fully else 0
    if max_explored < n:
        print(f"Error: need layered data up to n={n}, but only have up to {max_explored}.")
        print(f"Run first:  python main.py layered {n}")
        return

    threads = getattr(args, "threads", 1) or 1
    print(f"Computing f({n}, {m}) from stored data  (lengths {m+1}..{n}, {threads} threads)...")
    t0 = time.time()
    f_n_m = analysis.compute_f_n_m(n, m, num_threads=threads)
    elapsed = time.time() - t0

    bound = f_n_m / (n - m)
    print(f"\n  f({n}, {m}) = {f_n_m}")
    print(f"  Upper bound:  c_2 <= {f_n_m}/{n - m} = {bound:.6f}")
    print(f"  Time: {elapsed:.3f}s")

    if args.save:
        store.save()

    _save_json(args, {
        "command": "f-n-m", "n": n, "m": m,
        "f_n_m": f_n_m, "bound": round(bound, 8),
        "bound_str": f"{f_n_m}/{n - m}",
        "time_seconds": round(elapsed, 4),
    })


def cmd_lower_bounds(args):
    t0 = time.time()
    results = Analysis.lower_bound_table()
    elapsed = time.time() - t0

    print("Counting lower bounds (Theorem 6):")
    print(f"  {'n':>6s}  {'f(n)>=':>7s}  {'ratio':>8s}")
    print("  " + "-" * 25)
    for r in results:
        print(f"  {r['n']:6d}  {r['lower_bound_f_n']:7d}  {r['ratio']:8.6f}")
    print(f"\nAsymptotic: c_2 >= 0.045")
    print(f"Time: {elapsed:.3f}s")

    _save_json(args, {
        "command": "lower-bounds",
        "bounds": results,
        "time_seconds": round(elapsed, 4),
    })


def cmd_de_bruijn(args):
    t0 = time.time()
    r = Analysis.de_bruijn_analysis(args.n)
    elapsed = time.time() - t0

    print(f"De Bruijn B(2, {args.n}):")
    print(f"  Length:       {r['length']}")
    print(f"  N_{args.n} (distinct {args.n}-mers): {r['N_n']}")
    print(f"  k-mer bound:  {r['formula']}")
    print(f"  Ratio:        {r['ratio_bound_over_L']:.6f}")
    if r["length"] <= 64:
        print(f"  Sequence:     {r['word_preview']}")
    print(f"Time: {elapsed:.3f}s")

    r["time_seconds"] = round(elapsed, 4)
    _save_json(args, {"command": "de-bruijn", **r})


def cmd_report(args):
    store = DeduplicationStorage(args.db)
    graph = DeduplicationGraph(store)
    analysis = Analysis(graph)

    t0 = time.time()
    report = analysis.full_report(max_n=args.max_n, progress_callback=_progress)
    elapsed = time.time() - t0
    print()
    print(Analysis.format_report(report))
    print(f"\nTotal time: {elapsed:.3f}s")

    if args.save:
        store.save()

    report["time_seconds"] = round(elapsed, 4)
    _save_json(args, {"command": "report", **report})


def cmd_from_roots(args):
    store = DeduplicationStorage(args.db)
    graph = DeduplicationGraph(store)

    print(f"BFS from roots up to length {args.max_len}...")
    t0 = time.time()
    result = graph.explore_from_roots(args.max_len)
    elapsed = time.time() - t0

    print(f"Total explored: {result['total_explored']:,}")
    print("By distance:")
    for d in sorted(result["by_distance"].keys()):
        print(f"  d={d}: {result['by_distance'][d]:,}")
    print(f"Time: {elapsed:.3f}s")

    if args.save:
        store.save()

    result["time_seconds"] = round(elapsed, 4)
    _save_json(args, {"command": "from-roots", **result})


def cmd_layered(args):
    """Explore via LayeredStrategy (optimal, zero redundancy)."""
    store = DeduplicationStorage(args.db)
    strat = LayeredStrategy(
        store, num_threads=args.threads,
        save_squares=args.save_squares,
    )

    sq_tag = "  [save-squares]" if args.save_squares else ""
    print(f"LayeredStrategy: exact f(n) for n=1..{args.max_n}  "
          f"({args.threads} threads){sq_tag}")
    result = strat.explore(max_n=args.max_n, progress_callback=_progress)

    print(f"\n{Analysis.format_f_table(result['f_table'])}")
    print(f"\nTime: {result['time_seconds']}s")
    print(f"Words processed: {result['words_processed']:,}")
    print(f"Redundant checks: {result['redundant_checks']}")

    if result.get("timing_per_n"):
        print(f"\nPer-length timing:")
        for n in sorted(result["timing_per_n"].keys()):
            t = result["timing_per_n"][n]
            words = 1 << n
            rate = words / t if t > 0 else float("inf")
            print(f"  n={n:2d}: {t:8.4f}s  ({words:>10,} words, "
                  f"{rate:>12,.0f} words/s)")

    if args.save:
        try:
            store.save()
            print(f"Saved to {args.db}")
        except Exception as exc:
            print(f"\n  WARNING: final save to {args.db} failed: {exc}")
            print(f"  The computed results above are still valid.")

    _save_json(args, {"command": "layered", **result})


def cmd_roots_expand(args):
    """Explore via RootExpansionStrategy."""
    store = DeduplicationStorage(args.db)
    strat = RootExpansionStrategy(store, num_threads=args.threads)

    max_dist = args.max_dist if hasattr(args, "max_dist") else None
    print(f"RootExpansionStrategy: max_length={args.max_len}"
          f"{f', max_distance={max_dist}' if max_dist else ''}  "
          f"({args.threads} threads)")

    result = strat.explore(
        max_length=args.max_len,
        max_distance=max_dist,
        progress_callback=_progress,
    )

    print(f"\nTotal discovered: {result['total_discovered']:,}")
    print(f"Redundant checks: {result['redundant_checks']:,}")
    print(f"Time: {result['time_seconds']}s")
    if result["f_table"]:
        print(f"\n{Analysis.format_f_table(result['f_table'])}")

    if args.save:
        store.save()
        print(f"Saved to {args.db}")

    _save_json(args, {"command": "roots-expand", **result})


def cmd_sample(args):
    """Estimate f(n)/n by sampling."""
    store = DeduplicationStorage(args.db)
    strat = SamplingStrategy(store, num_threads=args.threads)

    lengths = args.lengths
    print(f"SamplingStrategy: lengths={lengths}, "
          f"sample_size={args.sample_size}, seed={args.seed}")

    result = strat.explore(
        lengths=lengths,
        sample_size=args.sample_size,
        seed=args.seed,
        progress_callback=_progress,
    )

    print(f"\n  {'n':>4s}  {'max_f':>6s}  {'mean_f':>7s}  "
          f"{'max/n':>8s}  {'mean/n':>8s}  {'std':>6s}")
    print("  " + "-" * 45)
    for n, est in sorted(result["estimates"].items()):
        print(f"  {n:4d}  {est['max_f']:6d}  {est['mean_f']:7.2f}  "
              f"{est['ratio_max']:8.5f}  {est['ratio_mean']:8.5f}  "
              f"{est['std']:6.2f}")

    print(f"\nTime: {result['time_seconds']}s")

    if result.get("timing_per_n"):
        print(f"\nPer-length timing:")
        for n in sorted(result["timing_per_n"].keys()):
            print(f"  n={n}: {result['timing_per_n'][n]:.4f}s")

    if args.save:
        store.save()

    _save_json(args, {"command": "sample", **result})


def cmd_adaptive(args):
    """AdaptiveStrategy: exact for small n, sampling for large n."""
    store = DeduplicationStorage(args.db)
    strat = AdaptiveStrategy(
        store,
        num_threads=args.threads,
        exhaustive_limit=args.exact_limit,
        sample_size=args.sample_size,
    )

    print(f"AdaptiveStrategy: max_n={args.max_n}, "
          f"exact_limit={args.exact_limit}, "
          f"sample_size={args.sample_size}")

    result = strat.explore(max_n=args.max_n, progress_callback=_progress)

    if result["f_table"]:
        print(f"\n{Analysis.format_f_table(result['f_table'])}")
    print(f"\nTime: {result['time_seconds']}s")

    if args.save:
        store.save()

    _save_json(args, {"command": "adaptive", **result})


def cmd_constant(args):
    """Estimate c_2 optimally."""
    store = DeduplicationStorage(args.db)
    graph = DeduplicationGraph(store)
    analysis = Analysis(graph)

    print(f"Estimating c_2 with max_n={args.max_n}, "
          f"{args.threads} threads...")

    t0 = time.time()
    result = analysis.estimate_constant(
        max_n=args.max_n,
        num_threads=args.threads,
        progress_callback=_progress,
    )
    elapsed = time.time() - t0

    print(f"\n{'=' * 50}")
    print(f"  DUPLICATION CONSTANT  c_2  ESTIMATION")
    print(f"{'=' * 50}")
    print(f"  Theoretical:  0.045 <= c_2 <= 2/5 = 0.4")
    print(f"  Fekete (inf g(n)/n):  {result['c2_fekete']}")
    print(f"  Best upper (f(n,m)):  {result['c2_upper']}")
    print(f"  Best lower:           {result['c2_lower']}")
    print(f"  Interval:  [{result['c2_interval'][0]}, "
          f"{result['c2_interval'][1]}]")

    print(f"\n  f(n)/n ratios:")
    for n in sorted(result['f_table'].keys()):
        fn = result['f_table'][n]
        gn = fn + 2
        print(f"    n={n:3d}: f={fn:3d}, f/n={fn/n:.5f}, g/n={gn/n:.5f}")

    if result["upper_bounds"]:
        print(f"\n  f(n,m)/(n-m) upper bounds:")
        for key, val in sorted(result["upper_bounds"].items()):
            print(f"    f{key} ->  c_2 <= {val}")

    print(f"\n  Time: {elapsed:.3f}s")
    print(f"{'=' * 50}")

    if args.save:
        store.save()

    result["time_seconds"] = round(elapsed, 4)
    _save_json(args, {"command": "constant", **result})


def cmd_stats(args):
    store = DeduplicationStorage(args.db)
    stats = store.statistics()

    print(f"Database:           {args.db}")
    print(f"Total explored:     {stats['total_explored']:,}")
    print(f"Fully explored n:   {stats['fully_explored']}")
    print(f"Flat array lengths: {stats['flat_lengths']}")
    print(f"Sparse entries:     {stats['sparse_count']:,}")

    if stats["f_table"]:
        print(f"\nf(n) from storage:")
        for n in sorted(stats["f_table"].keys()):
            fn = stats["f_table"][n]
            print(f"  f({n}) = {fn}  (f/n = {fn/n:.5f})")

    _save_json(args, {"command": "stats", **stats})


def cmd_interactive(args):
    store = DeduplicationStorage(args.db)
    graph = DeduplicationGraph(store)
    analysis = Analysis(graph)

    print("Tandem Deduplication Explorer  (type 'help' for commands)")
    while True:
        try:
            line = input("tandem> ").strip()
        except (EOFError, KeyboardInterrupt):
            print()
            break
        if not line:
            continue

        parts = line.split()
        cmd = parts[0].lower()

        try:
            if cmd in ("quit", "exit", "q"):
                break
            elif cmd == "word" and len(parts) >= 2:
                w = BinaryWord.from_str(parts[1])
                print(f"  {w!r}  square-free={w.is_square_free}")
                if not w.is_square_free:
                    d, path = graph.bfs_to_root(w)
                    print(f"  f(s) = {d}:  {' -> '.join(str(p) for p in path)}")
            elif cmd == "f" and len(parts) >= 2:
                w = BinaryWord.from_str(parts[1])
                d, path = graph.bfs_to_root(w)
                print(f"  f({parts[1]}) = {d}")
            elif cmd == "explore" and len(parts) >= 2:
                n = int(parts[1])
                r = graph.explore_length(n)
                print(f"  f({n}) = {r['f_n']}")
            elif cmd == "table" and len(parts) >= 2:
                max_n = int(parts[1])
                t = graph.explore_up_to(max_n)
                print(Analysis.format_f_table(t))
            elif cmd == "at" and len(parts) >= 3:
                d, n = int(parts[1]), int(parts[2])
                vals = store.words_at_distance(d, n)
                print(f"  {len(vals)} words of length {n} at distance {d}:")
                for v in vals[:20]:
                    print(f"    {BinaryWord(v, n)}")
                if len(vals) > 20:
                    print(f"    ... ({len(vals) - 20} more)")
            elif cmd == "save":
                store.save()
                print("  Saved.")
            elif cmd == "stats":
                s = store.statistics()
                print(f"  {s['total_explored']} explored, "
                      f"fully: {s['fully_explored']}")
            elif cmd == "bounds":
                t1 = Analysis.theorem1_bounds()
                print(f"  {t1['lower_bound']} <= c_2 <= {t1['upper_bound']}")
            elif cmd == "help":
                print("  word <bits>    Analyze binary word")
                print("  f <bits>       Compute deduplication distance")
                print("  explore <n>    Explore all words of length n")
                print("  table <n>      f(n) table up to n")
                print("  at <d> <n>     Words of length n at distance d")
                print("  bounds         Show known bounds on c_2")
                print("  stats          Storage statistics")
                print("  save           Persist to database")
                print("  quit           Exit")
            else:
                print(f"  Unknown: {cmd}.  Type 'help'.")
        except Exception as e:
            print(f"  Error: {e}")

    if args.save:
        store.save()
    print("Goodbye.")


def main():
    p = argparse.ArgumentParser(
        description="Tandem deduplication analysis (binary alphabet)",
        formatter_class=argparse.RawDescriptionHelpFormatter,
    )
    p.add_argument("--db", default="dedup.db", help="SQLite database path")
    p.add_argument("--threads", type=int, default=16, help="Worker threads")
    p.add_argument("--save", dest="save", action="store_true", default=True)
    p.add_argument("--no-save", dest="save", action="store_false")
    p.add_argument("--json", default=None, metavar="FILE",
                   help="Save results to JSON file")

    sub = p.add_subparsers(dest="command")

    s = sub.add_parser("word", help="Analyze a single binary word")
    s.add_argument("word")

    s = sub.add_parser("explore", help="Explore all words of length n")
    s.add_argument("n", type=int)

    s = sub.add_parser("explore-range", help="Explore lengths a..b")
    s.add_argument("a", type=int)
    s.add_argument("b", type=int)

    s = sub.add_parser("f-table", help="Compute f(n) table")
    s.add_argument("max_n", type=int)

    s = sub.add_parser("upper-bound", help="Upper bound via f(n,m)")
    s.add_argument("n", type=int)
    s.add_argument("m", type=int)

    s = sub.add_parser("f-n-m", help="Compute f(n,m) from stored layered data")
    s.add_argument("n", type=int, help="Word length")
    s.add_argument("m", type=int, help="Target length (reduce to <= m)")

    sub.add_parser("lower-bounds", help="Counting lower bounds (Theorem 6)")

    s = sub.add_parser("de-bruijn", help="De Bruijn analysis")
    s.add_argument("n", type=int)

    s = sub.add_parser("report", help="Full analysis report")
    s.add_argument("--max-n", type=int, default=14)

    s = sub.add_parser("from-roots", help="BFS from roots")
    s.add_argument("max_len", type=int)

    s = sub.add_parser("layered", help="LayeredStrategy (optimal, zero redundancy)")
    s.add_argument("max_n", type=int)
    s.add_argument("--save-squares", action="store_true", default=False,
                   dest="save_squares",
                   help="Save tandem repeats per word for incremental detection "
                        "(trades memory for O(n) instead of O(n^2) per word)")

    s = sub.add_parser("roots-expand", help="RootExpansionStrategy")
    s.add_argument("max_len", type=int)
    s.add_argument("--max-dist", type=int, default=None, dest="max_dist")

    s = sub.add_parser("sample", help="SamplingStrategy for large n")
    s.add_argument("lengths", type=int, nargs="+")
    s.add_argument("--sample-size", type=int, default=1000)
    s.add_argument("--seed", type=int, default=None)

    s = sub.add_parser("adaptive", help="AdaptiveStrategy (exact + sampling)")
    s.add_argument("max_n", type=int)
    s.add_argument("--exact-limit", type=int, default=22)
    s.add_argument("--sample-size", type=int, default=5000)

    s = sub.add_parser("constant", help="Estimate c_2 optimally")
    s.add_argument("--max-n", type=int, default=18)

    sub.add_parser("stats", help="Storage statistics")
    sub.add_parser("interactive", help="Interactive REPL")

    args = p.parse_args()
    if not args.command:
        p.print_help()
        return

    if not hasattr(args, "threads") or args.threads is None:
        import os
        args.threads = os.cpu_count() or 4

    {
        "word": cmd_word,
        "explore": cmd_explore,
        "explore-range": cmd_explore_range,
        "f-table": cmd_f_table,
        "upper-bound": cmd_upper_bound,
        "f-n-m": cmd_f_n_m,
        "lower-bounds": cmd_lower_bounds,
        "de-bruijn": cmd_de_bruijn,
        "report": cmd_report,
        "from-roots": cmd_from_roots,
        "layered": cmd_layered,
        "roots-expand": cmd_roots_expand,
        "sample": cmd_sample,
        "adaptive": cmd_adaptive,
        "constant": cmd_constant,
        "stats": cmd_stats,
        "interactive": cmd_interactive,
    }[args.command](args)


if __name__ == "__main__":
    main()
