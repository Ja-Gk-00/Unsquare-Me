#!/usr/bin/env python3
"""
run.py — TOML-driven runner for the tandem deduplication explorer.

Reads a config file, loads the database (or creates it), runs the
configured exploration phases in order, and saves everything on exit.

Usage:
    python run.py                    # uses ./config.toml
    python run.py my_config.toml     # custom config
    python run.py --help

The database persists between runs.  Each invocation picks up where
the last one left off — lengths already fully explored are skipped.
"""


import json
import os
import signal
import sys
import threading
import time
from pathlib import Path

import tomllib  # stdlib since Python 3.11

from tandem.storage import DeduplicationStorage
from tandem.graph import DeduplicationGraph
from tandem.strategy import (
    LayeredStrategy,
    RootExpansionStrategy,
    SamplingStrategy,
)
from tandem.analysis import Analysis


# ------------------------------------------------------------------ #
# Helpers                                                              #
# ------------------------------------------------------------------ #

def log(msg: str):
    ts = time.strftime("%H:%M:%S")
    print(f"[{ts}] {msg}", flush=True)


def _load_config(path: str) -> dict:
    """Load TOML config file."""
    with open(path, "rb") as f:
        return tomllib.load(f)


def _default_config() -> dict:
    """Return default config if no file is provided."""
    return {
        "general": {
            "db": "dedup.db",
            "threads": 0,
            "save_on_exit": True,
            "autosave_interval": 120,
        },
        "layered": {"enabled": True, "max_n": 16},
        "sampling": {
            "enabled": False,
            "lengths": [],
            "sample_size": 1000,
            "seed": None,
        },
        "root_expansion": {
            "enabled": False,
            "max_length": 16,
            "max_distance": None,
        },
        "upper_bounds": {"enabled": True, "pairs": [[8, 4], [10, 5], [12, 6]]},
        "constant": {"enabled": True},
        "output": {
            "print_f_table": True,
            "print_histograms": False,
            "print_bounds": True,
            "json_file": "",
        },
    }


# ------------------------------------------------------------------ #
# Autosave thread                                                      #
# ------------------------------------------------------------------ #

class AutoSaver:
    """Periodically saves the store in a background thread."""

    def __init__(self, store: DeduplicationStorage, interval: int):
        self.store = store
        self.interval = interval
        self._stop = threading.Event()
        self._thread = None

    def start(self):
        if self.interval <= 0:
            return
        self._thread = threading.Thread(target=self._run, daemon=True)
        self._thread.start()

    def stop(self):
        self._stop.set()
        if self._thread:
            self._thread.join(timeout=5)

    def _run(self):
        while not self._stop.wait(self.interval):
            try:
                self.store.save()
                log(f"  [autosave] database saved")
            except Exception as e:
                log(f"  [autosave] error: {e}")


# ------------------------------------------------------------------ #
# Main runner                                                          #
# ------------------------------------------------------------------ #

def run(cfg: dict):
    gen = cfg.get("general", {})
    db_path = gen.get("db", "dedup.db")
    threads = gen.get("threads", 0)
    if threads <= 0:
        threads = os.cpu_count() or 4

    log(f"Database:  {db_path}")
    log(f"Threads:   {threads}")

    store = DeduplicationStorage(db_path)
    graph = DeduplicationGraph(store)
    analysis = Analysis(graph)

    # Show what we already have
    stats = store.statistics()
    if stats["total_explored"] > 0:
        log(f"Loaded {stats['total_explored']:,} existing words  "
            f"(fully explored: {stats['fully_explored']})")

    # Autosave
    autosaver = AutoSaver(store, gen.get("autosave_interval", 0))
    autosaver.start()

    # Handle Ctrl+C gracefully — save and exit
    def _sigint(sig, frame):
        log("\nInterrupted — saving database...")
        autosaver.stop()
        store.save()
        log("Saved.  Exiting.")
        sys.exit(0)

    signal.signal(signal.SIGINT, _sigint)

    results = {}
    t_total = time.time()

    # ---- Phase 1: Layered (exact) ----
    lcfg = cfg.get("layered", {})
    if lcfg.get("enabled", False):
        max_n = lcfg.get("max_n", 16)
        log(f"\n{'='*60}")
        log(f"Phase 1: LayeredStrategy  (exact, n=1..{max_n})")
        log(f"{'='*60}")

        strat = LayeredStrategy(store, num_threads=threads)
        r = strat.explore(max_n=max_n, progress_callback=lambda m: log(f"  {m}"))
        results["layered"] = r
        log(f"  Done in {r['time_seconds']}s.  "
            f"Words processed: {r['words_processed']:,}")

    # ---- Phase 2: Sampling ----
    scfg = cfg.get("sampling", {})
    if scfg.get("enabled", False):
        lengths = scfg.get("lengths", [])
        if lengths:
            sample_size = scfg.get("sample_size", 1000)
            seed = scfg.get("seed")
            log(f"\n{'='*60}")
            log(f"Phase 2: SamplingStrategy  (lengths={lengths}, "
                f"samples={sample_size})")
            log(f"{'='*60}")

            strat = SamplingStrategy(store, num_threads=threads)
            r = strat.explore(
                lengths=lengths,
                sample_size=sample_size,
                seed=seed,
                progress_callback=lambda m: log(f"  {m}"),
            )
            results["sampling"] = r
            log(f"  Done in {r['time_seconds']}s")

    # ---- Phase 3: Root expansion ----
    rcfg = cfg.get("root_expansion", {})
    if rcfg.get("enabled", False):
        max_length = rcfg.get("max_length", 16)
        max_distance = rcfg.get("max_distance")
        log(f"\n{'='*60}")
        log(f"Phase 3: RootExpansionStrategy  (max_len={max_length})")
        log(f"{'='*60}")

        strat = RootExpansionStrategy(store, num_threads=threads)
        r = strat.explore(
            max_length=max_length,
            max_distance=max_distance,
            progress_callback=lambda m: log(f"  {m}"),
        )
        results["root_expansion"] = r
        log(f"  Done in {r['time_seconds']}s.  "
            f"Discovered: {r['total_discovered']:,}")

    # ---- Phase 4: Upper bounds ----
    ucfg = cfg.get("upper_bounds", {})
    if ucfg.get("enabled", False):
        pairs = [tuple(p) for p in ucfg.get("pairs", [])]
        if pairs:
            log(f"\n{'='*60}")
            log(f"Phase 4: Upper bounds f(n,m)/(n-m)")
            log(f"{'='*60}")

            ub_results = {}
            for n, m in pairs:
                r = analysis.upper_bound_via_f_n_m(n, m)
                ub_results[(n, m)] = r
                log(f"  f({n},{m}) = {r['f_n_m']}  →  "
                    f"c_2 <= {r['bound_str']} = {r['bound']:.6f}")

            best = min(r["bound"] for r in ub_results.values())
            log(f"  Best upper bound: c_2 <= {best:.6f}")
            results["upper_bounds"] = ub_results

    # ---- Phase 5: Constant estimation ----
    ccfg = cfg.get("constant", {})
    if ccfg.get("enabled", False):
        log(f"\n{'='*60}")
        log(f"Phase 5: Duplication constant estimation")
        log(f"{'='*60}")

        f_table = store.f_table()
        if f_table:
            g_ratios = {n: (f + 2) / n for n, f in f_table.items()}
            fekete = min(g_ratios.values())
            best_fn_ratio = max(f / n for n, f in f_table.items() if n >= 4)

            log(f"  Theorem 1:    0.045 <= c_2 <= 2/5 = 0.4")
            log(f"  Fekete bound: inf g(n)/n = {fekete:.6f}")
            log(f"  Best f(n)/n:  {best_fn_ratio:.6f}")

            # Incorporate upper bounds from phase 4
            if "upper_bounds" in results:
                ub_best = min(r["bound"] for r in results["upper_bounds"].values())
                effective_upper = min(fekete, ub_best)
            else:
                effective_upper = fekete

            log(f"  Effective interval:  [{best_fn_ratio:.6f}, {effective_upper:.6f}]")
            results["constant"] = {
                "fekete": round(fekete, 8),
                "best_fn_ratio": round(best_fn_ratio, 8),
                "effective_upper": round(effective_upper, 8),
            }
        else:
            log("  No data to estimate constant (run layered phase first)")

    # ---- Output ----
    out_cfg = cfg.get("output", {})

    if out_cfg.get("print_f_table", True):
        f_table = store.f_table()
        if f_table:
            log(f"\n{Analysis.format_f_table(f_table)}")

    if out_cfg.get("print_histograms", False):
        for n in sorted(store.f_table().keys()):
            hist = store.distance_histogram(n)
            if hist:
                log(f"\n  Histogram n={n}: {dict(sorted(hist.items()))}")

    if out_cfg.get("print_bounds", True):
        log(f"\nCounting lower bounds (Theorem 6):")
        for lb in Analysis.lower_bound_table():
            log(f"  n={lb['n']:>5d}: f(n) >= {lb['lower_bound_f_n']:>4d}  "
                f"→ ratio >= {lb['ratio']:.4f}")

    json_file = out_cfg.get("json_file", "")
    if json_file:
        export = {
            "f_table": store.f_table(),
            "statistics": store.statistics(),
        }
        if "constant" in results:
            export["constant"] = results["constant"]
        if "sampling" in results and "estimates" in results["sampling"]:
            export["sampling"] = {
                str(k): v for k, v in results["sampling"]["estimates"].items()
            }
        with open(json_file, "w") as f:
            json.dump(export, f, indent=2, default=str)
        log(f"\nExported to {json_file}")

    # ---- Save ----
    autosaver.stop()
    elapsed = time.time() - t_total

    if gen.get("save_on_exit", True):
        log(f"\nSaving database to {db_path}...")
        store.save()
        log("Saved.")

    final_stats = store.statistics()
    log(f"\nTotal time: {elapsed:.1f}s")
    log(f"Total words in database: {final_stats['total_explored']:,}")
    log(f"Fully explored lengths:  {final_stats['fully_explored']}")


# ------------------------------------------------------------------ #
# Entry point                                                          #
# ------------------------------------------------------------------ #

def main():
    if len(sys.argv) > 1 and sys.argv[1] in ("-h", "--help"):
        print(__doc__)
        print("Default config path: ./config.toml")
        print("Usage:  python run.py [config.toml]")
        return

    config_path = sys.argv[1] if len(sys.argv) > 1 else "config.toml"

    if Path(config_path).exists():
        log(f"Loading config: {config_path}")
        cfg = _load_config(config_path)
    else:
        if config_path != "config.toml":
            raise SystemExit(f"Config file not found: {config_path}")
        log("No config.toml found — using defaults")
        cfg = _default_config()

    run(cfg)


if __name__ == "__main__":
    main()
