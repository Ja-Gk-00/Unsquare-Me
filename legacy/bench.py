#!/usr/bin/env python3
"""
bench.py — Performance benchmark for the tandem deduplication explorer.

Identifies and benchmarks the 5 most computationally expensive functions:

  1. LayeredStrategy._process_range()  — hot inner loop (bit scan + child lookup)
  2. BinaryWord.is_square_free         — O(n^2) per word
  3. BinaryWord.all_deduplications()   — enumerate repeats, build children
  4. BinaryWord.tandem_repeats()       — find all (position, period) pairs
  5. DeduplicationStorage operations   — flat array read/write throughput

Usage:
    uv run python bench.py                  # run all benchmarks
    uv run python bench.py --max-n 16       # larger layered benchmark
    uv run python bench.py --only layered   # single benchmark
    uv run python bench.py --json bench.json  # save results
"""

import argparse
import json
import random
import statistics
import time
from typing import Dict, List

from tandem.binary import BinaryWord
from tandem.storage import DeduplicationStorage, UNEXPLORED
from tandem.strategy import LayeredStrategy


def _fmt_rate(count: int, elapsed: float) -> str:
    """Format count/elapsed as a human-readable rate."""
    if elapsed <= 0:
        return "inf"
    rate = count / elapsed
    if rate >= 1e6:
        return f"{rate / 1e6:.2f}M/s"
    if rate >= 1e3:
        return f"{rate / 1e3:.2f}K/s"
    return f"{rate:.1f}/s"


def _timeit(func, iterations: int = 1) -> float:
    """Run func `iterations` times and return total elapsed seconds."""
    t0 = time.perf_counter()
    for _ in range(iterations):
        func()
    return time.perf_counter() - t0


# ------------------------------------------------------------------ #
# Benchmark 1: LayeredStrategy._process_range                         #
# ------------------------------------------------------------------ #

def bench_layered(max_n: int = 18) -> Dict:
    """
    Benchmark the core layered computation for n=1..max_n.

    This is THE bottleneck: for each of 2^n words, scan all O(n^2)
    tandem-repeat positions and do O(1) child lookups.
    """
    print(f"\n{'='*60}")
    print(f"Benchmark 1: LayeredStrategy._process_range  (n=1..{max_n})")
    print(f"{'='*60}")

    store = DeduplicationStorage()  # in-memory, no DB
    strat = LayeredStrategy(store, num_threads=1)

    results = {}
    total_words = 0
    total_time = 0.0

    for n in range(1, max_n + 1):
        count = 1 << n
        t0 = time.perf_counter()
        f_n = strat._process_range(n, 0, count)
        elapsed = time.perf_counter() - t0
        store.mark_fully_explored(n)

        total_words += count
        total_time += elapsed
        rate = _fmt_rate(count, elapsed)

        results[n] = {
            "words": count,
            "f_n": f_n,
            "time_s": round(elapsed, 6),
            "rate": rate,
        }
        print(f"  n={n:2d}: {count:>10,} words  f({n})={f_n}  "
              f"{elapsed:8.4f}s  {rate}")

    print(f"\n  Total: {total_words:,} words in {total_time:.3f}s  "
          f"({_fmt_rate(total_words, total_time)} overall)")

    return {
        "name": "layered_process_range",
        "per_n": results,
        "total_words": total_words,
        "total_time_s": round(total_time, 4),
        "overall_rate": _fmt_rate(total_words, total_time),
    }


# ------------------------------------------------------------------ #
# Benchmark 2: BinaryWord.is_square_free                               #
# ------------------------------------------------------------------ #

def bench_is_square_free(max_n: int = 18) -> Dict:
    """
    Benchmark is_square_free for words of lengths 1..max_n.
    Uses all words for n <= 16, random sample of 10000 for larger n.
    """
    print(f"\n{'='*60}")
    print(f"Benchmark 2: BinaryWord.is_square_free  (n=1..{max_n})")
    print(f"{'='*60}")

    SAMPLE = 10_000
    rng = random.Random(42)
    results = {}
    total_words = 0
    total_time = 0.0

    for n in range(1, max_n + 1):
        full = 1 << n
        if full <= SAMPLE:
            words = [BinaryWord(v, n) for v in range(full)]
        else:
            words = [BinaryWord(rng.randint(0, full - 1), n) for _ in range(SAMPLE)]
        count = len(words)

        t0 = time.perf_counter()
        sf_count = sum(1 for w in words if w.is_square_free)
        elapsed = time.perf_counter() - t0

        total_words += count
        total_time += elapsed
        rate = _fmt_rate(count, elapsed)

        results[n] = {
            "words": count,
            "square_free": sf_count,
            "time_s": round(elapsed, 6),
            "rate": rate,
        }
        print(f"  n={n:2d}: {count:>10,} words  "
              f"sq-free={sf_count:>6}  {elapsed:8.4f}s  {rate}")

    print(f"\n  Total: {total_words:,} words in {total_time:.3f}s  "
          f"({_fmt_rate(total_words, total_time)})")

    return {
        "name": "is_square_free",
        "per_n": results,
        "total_words": total_words,
        "total_time_s": round(total_time, 4),
    }


# ------------------------------------------------------------------ #
# Benchmark 3: BinaryWord.all_deduplications                          #
# ------------------------------------------------------------------ #

def bench_all_deduplications(max_n: int = 18) -> Dict:
    """
    Benchmark enumerating all deduplication children for each word.
    Uses all words for n <= 14, random sample of 5000 for larger n.
    """
    print(f"\n{'='*60}")
    print(f"Benchmark 3: BinaryWord.all_deduplications  (n=1..{max_n})")
    print(f"{'='*60}")

    SAMPLE = 5_000
    rng = random.Random(42)
    results = {}
    total_words = 0
    total_children = 0
    total_time = 0.0

    for n in range(1, max_n + 1):
        full = 1 << n
        if full <= SAMPLE:
            words = [BinaryWord(v, n) for v in range(full)]
        else:
            words = [BinaryWord(rng.randint(0, full - 1), n) for _ in range(SAMPLE)]
        count = len(words)

        t0 = time.perf_counter()
        child_count = 0
        for w in words:
            child_count += len(w.all_deduplications())
        elapsed = time.perf_counter() - t0

        total_words += count
        total_children += child_count
        total_time += elapsed
        rate = _fmt_rate(count, elapsed)

        results[n] = {
            "words": count,
            "total_children": child_count,
            "time_s": round(elapsed, 6),
            "rate": rate,
        }
        print(f"  n={n:2d}: {count:>10,} words  "
              f"children={child_count:>8}  {elapsed:8.4f}s  {rate}")

    print(f"\n  Total: {total_words:,} words, {total_children:,} children  "
          f"in {total_time:.3f}s")

    return {
        "name": "all_deduplications",
        "per_n": results,
        "total_words": total_words,
        "total_children": total_children,
        "total_time_s": round(total_time, 4),
    }


# ------------------------------------------------------------------ #
# Benchmark 4: BinaryWord.tandem_repeats                               #
# ------------------------------------------------------------------ #

def bench_tandem_repeats(max_n: int = 18) -> Dict:
    """
    Benchmark finding all tandem repeats for each word.
    Uses all words for n <= 14, random sample of 5000 for larger n.
    """
    print(f"\n{'='*60}")
    print(f"Benchmark 4: BinaryWord.tandem_repeats  (n=1..{max_n})")
    print(f"{'='*60}")

    SAMPLE = 5_000
    rng = random.Random(42)
    results = {}
    total_words = 0
    total_repeats = 0
    total_time = 0.0

    for n in range(1, max_n + 1):
        full = 1 << n
        if full <= SAMPLE:
            words = [BinaryWord(v, n) for v in range(full)]
        else:
            words = [BinaryWord(rng.randint(0, full - 1), n) for _ in range(SAMPLE)]
        count = len(words)

        t0 = time.perf_counter()
        rep_count = 0
        for w in words:
            rep_count += len(w.tandem_repeats())
        elapsed = time.perf_counter() - t0

        total_words += count
        total_repeats += rep_count
        total_time += elapsed
        rate = _fmt_rate(count, elapsed)

        results[n] = {
            "words": count,
            "total_repeats": rep_count,
            "time_s": round(elapsed, 6),
            "rate": rate,
        }
        print(f"  n={n:2d}: {count:>10,} words  "
              f"repeats={rep_count:>8}  {elapsed:8.4f}s  {rate}")

    print(f"\n  Total: {total_words:,} words, {total_repeats:,} repeats  "
          f"in {total_time:.3f}s")

    return {
        "name": "tandem_repeats",
        "per_n": results,
        "total_words": total_words,
        "total_repeats": total_repeats,
        "total_time_s": round(total_time, 4),
    }


# ------------------------------------------------------------------ #
# Benchmark 5: Storage operations                                      #
# ------------------------------------------------------------------ #

def bench_storage(n: int = 18) -> Dict:
    """
    Benchmark flat-array storage read/write throughput.
    """
    print(f"\n{'='*60}")
    print(f"Benchmark 5: DeduplicationStorage  (n={n}, {1 << n:,} entries)")
    print(f"{'='*60}")

    store = DeduplicationStorage()
    count = 1 << n

    # Write benchmark
    t0 = time.perf_counter()
    for v in range(count):
        store.set_distance(v, n, v % 10)
    write_time = time.perf_counter() - t0
    write_rate = _fmt_rate(count, write_time)
    print(f"  Write (set_distance):  {write_time:.4f}s  {write_rate}")

    # Read benchmark
    t0 = time.perf_counter()
    for v in range(count):
        store.get_distance(v, n)
    read_time = time.perf_counter() - t0
    read_rate = _fmt_rate(count, read_time)
    print(f"  Read  (get_distance):  {read_time:.4f}s  {read_rate}")

    # Direct flat-array access benchmark
    arr = store.get_flat_array(n)
    t0 = time.perf_counter()
    for v in range(count):
        _ = arr[v]
    direct_read_time = time.perf_counter() - t0
    direct_rate = _fmt_rate(count, direct_read_time)
    print(f"  Direct (arr[v]):       {direct_read_time:.4f}s  {direct_rate}")

    # Bulk write via direct array
    t0 = time.perf_counter()
    for v in range(count):
        arr[v] = v % 10
    direct_write_time = time.perf_counter() - t0
    dw_rate = _fmt_rate(count, direct_write_time)
    print(f"  Direct write:          {direct_write_time:.4f}s  {dw_rate}")

    speedup_read = read_time / direct_read_time if direct_read_time > 0 else 0
    speedup_write = write_time / direct_write_time if direct_write_time > 0 else 0
    print(f"\n  Direct vs method speedup: "
          f"read {speedup_read:.1f}x, write {speedup_write:.1f}x")

    return {
        "name": "storage_operations",
        "n": n,
        "count": count,
        "write_time_s": round(write_time, 4),
        "write_rate": write_rate,
        "read_time_s": round(read_time, 4),
        "read_rate": read_rate,
        "direct_read_time_s": round(direct_read_time, 4),
        "direct_read_rate": direct_rate,
        "direct_write_time_s": round(direct_write_time, 4),
        "direct_write_rate": dw_rate,
        "speedup_read": round(speedup_read, 1),
        "speedup_write": round(speedup_write, 1),
    }


# ------------------------------------------------------------------ #
# Main                                                                 #
# ------------------------------------------------------------------ #

BENCHMARKS = {
    "layered": bench_layered,
    "square-free": bench_is_square_free,
    "deduplications": bench_all_deduplications,
    "repeats": bench_tandem_repeats,
    "storage": bench_storage,
}


def main():
    p = argparse.ArgumentParser(
        description="Performance benchmarks for tandem deduplication",
        formatter_class=argparse.RawDescriptionHelpFormatter,
    )
    p.add_argument("--max-n", type=int, default=18,
                   help="Max word length for benchmarks (default: 18)")
    p.add_argument("--only", choices=list(BENCHMARKS.keys()),
                   help="Run only this benchmark")
    p.add_argument("--json", default=None, metavar="FILE",
                   help="Save results to JSON file")

    args = p.parse_args()

    print("Tandem Deduplication — Performance Benchmarks")
    print(f"Max word length: {args.max_n}")
    print(f"Python implementation (pure)")

    import sys
    print(f"Python: {sys.version}")

    t_total = time.perf_counter()
    results = {}

    if args.only:
        name = args.only
        fn = BENCHMARKS[name]
        if name == "storage":
            results[name] = fn(n=min(args.max_n, 20))
        else:
            results[name] = fn(max_n=args.max_n)
    else:
        for name, fn in BENCHMARKS.items():
            if name == "storage":
                results[name] = fn(n=min(args.max_n, 20))
            else:
                results[name] = fn(max_n=args.max_n)

    total_elapsed = time.perf_counter() - t_total

    print(f"\n{'='*60}")
    print(f"SUMMARY")
    print(f"{'='*60}")
    for name, r in results.items():
        t = r.get("total_time_s", r.get("write_time_s", 0))
        print(f"  {name:20s}  {t:8.3f}s")
    print(f"  {'TOTAL':20s}  {total_elapsed:8.3f}s")

    print(f"\nMost expensive functions (hot path):")
    print(f"  1. LayeredStrategy._process_range() — inner loop: bit scan + flat lookup")
    print(f"  2. BinaryWord.is_square_free        — O(n^2) repeat check per word")
    print(f"  3. BinaryWord.all_deduplications()  — enumerate children via repeat scan")
    print(f"  4. BinaryWord.tandem_repeats()      — find all (pos, period) pairs")
    print(f"  5. DeduplicationStorage.set_distance — lock + array write")
    print(f"\nNote: #1 already bypasses #2-#4 by inlining all bit ops.")
    print(f"For further speedup, compile _process_range to C/Cython.")

    if args.json:
        out = {
            "benchmarks": results,
            "total_time_s": round(total_elapsed, 4),
            "max_n": args.max_n,
            "python_version": sys.version,
        }
        with open(args.json, "w") as f:
            json.dump(out, f, indent=2, default=str)
        print(f"\nResults saved to {args.json}")


if __name__ == "__main__":
    main()
