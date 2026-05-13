"""
Analysis — Duplication constant estimation and theorem verification.

Implements key results from Alon, Bruck, Hassidim, Jain (2017):

  Theorem 1:  0.045 <= c_2 <= 2/5
      The binary duplication constant c_2 = lim f(n)/n exists and is bounded.

  Theorem 5:  lim f_r(n)/n = c_2 for every binary root r.
      The constant does not depend on which root we measure distance to.

  Theorem 6:  c_2 >= 0.045  (counting lower bound).
      Uses the normal deduplication encoding (Claim 8) and a combinatorial
      counting argument.

  Claim 9:    c_2 <= f(n,m) / (n - m)  for any n > m.
      The upper bound comes from computing f(32,12) = 8 → c_2 <= 8/20 = 2/5.
      We verify this for smaller (n,m) pairs and extrapolate.

  Claim 10:   g(n) = f(n) + 2  is subadditive → Fekete's Lemma gives existence.

  Lemma 2:    f(s) >= N_k(s) / (k - 1)   (k-mer lower bound).

  Corollary 3: De Bruijn sequences have f(B) >= 2^n / (n-1) ≈ |B|/n.

Usage:
    >>> from tandem.storage import DeduplicationStorage
    >>> from tandem.graph import DeduplicationGraph
    >>> from tandem.analysis import Analysis
    >>> store = DeduplicationStorage("exploration.db")
    >>> graph = DeduplicationGraph(store)
    >>> analysis = Analysis(graph)
    >>> report = analysis.full_report(max_n=16)
    >>> print(Analysis.format_report(report))
"""


import math
from typing import Callable, Dict, List, Optional, Tuple, Union

from tqdm import tqdm

from tandem.binary import BinaryWord, BINARY_ROOT_SET
from tandem.graph import DeduplicationGraph
from tandem.storage import DeduplicationStorage
from tandem.strategy import LayeredStrategy, Strategy


# ====================================================================== #
# Module-level worker for f(n,m) multiprocessing                          #
# ====================================================================== #
# Must be top-level (not a method) so ProcessPoolExecutor can pickle it.

def _f_n_m_range_shm(
    shm_names: dict, ln: int, m: int, start: int, end: int,
) -> None:
    """
    Process words val in [start, end) of length ln for the f(n,m)
    computation.  Reads child arrays and writes the target array via
    shared-memory buffers (looked up by name in *shm_names*).
    """
    from multiprocessing import shared_memory

    UNEXP = 255

    # Attach to the shared-memory blocks we need.
    target_shm = shared_memory.SharedMemory(name=shm_names[ln], create=False)
    target_buf = target_shm.buf

    # Pre-attach child blocks for all periods we'll access.
    child_shms = {}
    child_bufs = {}
    for p in range(1, ln // 2 + 1):
        child_n = ln - p
        if child_n > m and child_n not in child_bufs:
            shm = shared_memory.SharedMemory(
                name=shm_names[child_n], create=False,
            )
            child_shms[child_n] = shm
            child_bufs[child_n] = shm.buf

    p_masks = [(1 << p) - 1 for p in range(ln // 2 + 1)]

    try:
        for val in range(start, end):
            min_child = UNEXP
            has_repeat = False

            for p in range(1, ln // 2 + 1):
                mask = p_masks[p]
                child_n = ln - p

                for i in range(ln - 2 * p + 1):
                    left = (val >> (ln - i - p)) & mask
                    right = (val >> (ln - i - 2 * p)) & mask
                    if left != right:
                        continue

                    has_repeat = True

                    if child_n <= m:
                        min_child = 0
                        break

                    top = val >> (ln - i - p)
                    bot_len = ln - i - 2 * p
                    bot = val & ((1 << bot_len) - 1)
                    child_val = (top << bot_len) | bot

                    cd = child_bufs[child_n][child_val]
                    if cd < min_child:
                        min_child = cd
                        if min_child == 0:
                            break
                if min_child == 0:
                    break

            if not has_repeat:
                target_buf[val] = UNEXP
            else:
                target_buf[val] = min_child + 1
    finally:
        target_shm.close()
        for shm in child_shms.values():
            shm.close()


class Analysis:
    """
    Duplication constant analysis and theorem verification.
    """

    def __init__(self, graph: DeduplicationGraph):
        self.graph = graph
        self.store = graph.store

    # ------------------------------------------------------------------ #
    # Theorem 1 — bounds summary                                           #
    # ------------------------------------------------------------------ #

    @staticmethod
    def theorem1_bounds() -> Dict:
        """
        Theorem 1 (Alon et al. 2017):
            The binary duplication constant  c_2 = lim_{n→∞} f(n)/n  exists
            and satisfies  0.045 <= c_2 <= 2/5.

        Returns a summary dict.
        """
        return {
            "constant": "c_2",
            "definition": "lim f(n)/n  as  n → ∞",
            "lower_bound": 0.045,
            "upper_bound": 2 / 5,
            "upper_bound_fraction": "2/5",
            "upper_source": "f(32,12) = 8  →  8 / (32 - 12) = 2/5",
            "lower_source": "Counting argument (Theorem 6)",
            "existence": "Fekete's Lemma: g(n) = f(n) + 2 is subadditive (Claim 10)",
        }

    # ------------------------------------------------------------------ #
    # Upper bound via f(n, m)  —  Claim 9                                  #
    # ------------------------------------------------------------------ #

    def compute_f_n_m(self, n: int, m: int, num_threads: int = 1) -> int:
        """
        Compute f(n, m): the minimum t such that every binary word of
        length n can be reduced to length <= m in at most t steps.

        Requires that lengths m+1 .. n are fully explored in the store
        (i.e. the layered strategy has been run up to at least n).

        Uses fast flat-array DP — same inline bit-scan as the layered
        hot path.  No BinaryWord objects, no BFS.

        Args:
            num_threads: number of worker threads for the inner loop
                         within each length.  >1 splits the 2^ln word
                         space into chunks processed in parallel.

        Raises ValueError if the required data is not in the store.
        """
        if n <= m:
            return 0

        for ln in range(m + 1, n + 1):
            if not self.store.is_fully_explored(ln):
                raise ValueError(
                    f"Length {ln} is not fully explored. "
                    f"Run LayeredStrategy up to n={n} first."
                )

        return self._compute_f_n_m_flat(n, m, num_threads)

    def upper_bound_via_f_n_m(
        self, n: int, m: int,
        progress_callback: Optional[Callable[[str], None]] = None,
    ) -> Dict:
        """
        Compute the upper bound  c_2 <= f(n, m) / (n - m)  from Claim 9.

        f(n, m) = max over all binary words of length n of the minimum
        number of deduplications to reach length <= m.

        The paper shows f(32, 12) = 8, giving c_2 <= 8/20 = 2/5.

        Uses fast flat-array DP if data is available, falls back to
        BFS otherwise.
        """
        if progress_callback:
            progress_callback(f"Computing f({n}, {m})...")

        # Fast path: use flat-array DP if all lengths are explored
        result = self._compute_f_n_m_from_store(n, m)
        if result is not None:
            f_n_m = result
        else:
            f_n_m = self.graph.compute_f_n_m(n, m)

        bound = f_n_m / (n - m) if n > m else float("inf")

        return {
            "n": n,
            "m": m,
            "f_n_m": f_n_m,
            "bound": bound,
            "bound_str": f"{f_n_m}/{n - m}" if n > m else "inf",
        }

    def compute_upper_bound_table(
        self,
        pairs: Optional[List[Tuple[int, int]]] = None,
        progress_callback: Optional[Callable[[str], None]] = None,
    ) -> Dict:
        """
        Compute upper bounds for multiple (n, m) pairs.
        Default pairs: n = 4,6,...,16;  m = n // 2.
        """
        if pairs is None:
            pairs = [(n, n // 2) for n in range(4, 18, 2)]

        results = {}
        for n, m in pairs:
            r = self.upper_bound_via_f_n_m(n, m, progress_callback)
            results[(n, m)] = r

        best = min(r["bound"] for r in results.values())
        return {"pairs": results, "best_bound": best}

    # ------------------------------------------------------------------ #
    # Lower bound — Theorem 6 counting argument                            #
    # ------------------------------------------------------------------ #

    @staticmethod
    def lower_bound_counting(n: int) -> Dict:
        """
        Theorem 6 lower bound for binary alphabet.

        Sketch: every binary word of length n is reachable from one of 6 roots
        via a normal deduplication process of length f(s).  Each such process
        is uniquely encoded (Claim 8) by a binary string of length n - 1
        with at most f(s) ones plus auxiliary info.

        This means:  2^n  <=  6 * sum_{k=0}^{f(n)} C(n-1, k)

        We find the minimum f(n) satisfying this inequality.
        """
        target = (2 ** n) / 6.0
        cumsum = 0.0
        min_f = n - 1
        for k in range(n):
            cumsum += math.comb(n - 1, k)
            if cumsum >= target:
                min_f = k
                break

        ratio = min_f / n if n > 0 else 0.0
        return {
            "n": n,
            "lower_bound_f_n": min_f,
            "ratio": round(ratio, 6),
            "formula": f"2^{n} <= 6 * Σ_{{k=0}}^{{{min_f}}} C({n-1}, k)",
            "paper_asymptotic": "c_2 >= 0.045",
        }

    @staticmethod
    def lower_bound_table(lengths: Optional[List[int]] = None) -> List[Dict]:
        """Compute lower bounds for multiple lengths."""
        if lengths is None:
            lengths = [10, 20, 50, 100, 200, 500, 1000]
        return [Analysis.lower_bound_counting(n) for n in lengths]

    # ------------------------------------------------------------------ #
    # Subadditivity — Claim 10                                             #
    # ------------------------------------------------------------------ #

    def subadditivity_check(self, max_n: int) -> Dict:
        """
        Claim 10:  g(n) = f(n) + 2  is subadditive, i.e.,
            g(n + m) <= g(n) + g(m)  for all n, m.

        By Fekete's Lemma:  lim g(n)/n = inf g(n)/n  exists.
        Since g(n)/n → c_2, the constant exists.

        Computes f(n) for n = 1..max_n and verifies subadditivity.
        """
        f_table = self.graph.explore_up_to(max_n)
        g = {n: f_table[n] + 2 for n in f_table}

        violations = []
        for a in range(1, max_n + 1):
            for b in range(1, max_n + 1 - a):
                c = a + b
                if c in g and g[c] > g[a] + g[b]:
                    violations.append((a, b, g[c], g[a] + g[b]))

        g_ratios = {n: g[n] / n for n in g}
        inf_ratio = min(g_ratios.values()) if g_ratios else float("inf")

        return {
            "f_table": f_table,
            "g_table": g,
            "subadditive": len(violations) == 0,
            "violations": violations,
            "g_ratios": {n: round(r, 6) for n, r in g_ratios.items()},
            "infimum_g_over_n": round(inf_ratio, 6),
            "estimated_constant": round(inf_ratio, 6),
        }

    # ------------------------------------------------------------------ #
    # k-mer analysis — Lemma 2 / Corollary 3                              #
    # ------------------------------------------------------------------ #

    @staticmethod
    def de_bruijn_analysis(n: int) -> Dict:
        """
        Corollary 3:  For de Bruijn sequence B(2, n) of length L = 2^n + n - 1,
        N_n(B) = 2^n, so  f(B) >= 2^n / (n - 1) ≈ L / n.

        De Bruijn sequences are among the "hardest" words: high distance to root.
        """
        w = BinaryWord.de_bruijn(n)
        L = len(w)
        N_n = 2 ** n
        bound = N_n / (n - 1) if n > 1 else N_n

        return {
            "n": n,
            "length": L,
            "N_n": N_n,
            "kmer_bound": round(bound, 4),
            "ratio_bound_over_L": round(bound / L, 6) if L > 0 else 0,
            "formula": f"f(B) >= {N_n}/({n}-1) = {bound:.2f}",
            "word_preview": str(w) if L <= 64 else str(w)[:64] + "...",
        }

    # ------------------------------------------------------------------ #
    # Optimal duplication constant computation                             #
    # ------------------------------------------------------------------ #

    def estimate_constant(
        self,
        max_n: int = 20,
        num_threads: int = 1,
        progress_callback: Optional[Callable[[str], None]] = None,
    ) -> Dict:
        """
        Best-effort estimation of c_2 using all available methods.

        Combines:
          1. Exact f(n)/n from LayeredStrategy (zero-redundancy)
          2. g(n)/n = (f(n)+2)/n infimum (Fekete's Lemma)
          3. f(n,m)/(n-m) upper bounds for feasible (n,m) pairs
          4. Counting lower bounds (Theorem 6)

        Returns:
            {
                "c2_upper": best upper bound,
                "c2_lower": best lower bound from counting,
                "c2_fekete": infimum g(n)/n (best Fekete estimate),
                "c2_interval": (lower, upper),
                "f_table": {n: f(n)},
                "g_ratios": {n: g(n)/n},
                "upper_bounds": {(n,m): bound},
                "lower_bounds": {n: ratio},
            }
        """
        # Phase 1: exact f(n) via LayeredStrategy
        strat = LayeredStrategy(self.store, num_threads)
        result = strat.explore(
            max_n=max_n,
            progress_callback=progress_callback,
        )
        f_table = result["f_table"]

        # Phase 2: Fekete estimate — infimum of g(n)/n
        g_ratios = {}
        for n, fn in f_table.items():
            g_ratios[n] = (fn + 2) / n
        fekete = min(g_ratios.values()) if g_ratios else float("inf")

        # Phase 3: f(n,m) upper bounds
        # Choose the largest feasible (n,m) pairs.  Since we already have
        # all words up to max_n explored, we can compute f(n,m) cheaply
        # for n <= max_n by a single pass through the stored distances:
        #   f(n,m) = max over all val of "min steps from (val,n) to length<=m"
        # But with layered data, we can compute this more cleverly.
        upper_bounds: Dict[Tuple[int, int], float] = {}
        best_upper = float("inf")

        # For each fully explored n, compute f(n,m) for m = n//3, n//2
        for n in sorted(f_table.keys()):
            if n < 4:
                continue
            for denom in (2, 3):
                m = n // denom
                if m < 1 or m >= n:
                    continue
                f_n_m = self._compute_f_n_m_from_store(n, m)
                if f_n_m is not None:
                    bound = f_n_m / (n - m)
                    upper_bounds[(n, m)] = bound
                    if bound < best_upper:
                        best_upper = bound

        # Phase 4: counting lower bounds
        lower_bounds = {}
        best_lower = 0.0
        for n in [50, 100, 200, 500, 1000, 5000, 10000]:
            lb = self.lower_bound_counting(n)
            lower_bounds[n] = lb["ratio"]
            if lb["ratio"] > best_lower:
                best_lower = lb["ratio"]

        # Also get empirical lower bound from f(n)/n
        empirical_lower = max(
            (fn / n for n, fn in f_table.items() if n >= 4),
            default=0.0,
        )
        best_lower = max(best_lower, empirical_lower)

        return {
            "c2_upper": round(best_upper, 8),
            "c2_lower": round(best_lower, 8),
            "c2_fekete": round(fekete, 8),
            "c2_interval": (round(best_lower, 8), round(min(best_upper, fekete), 8)),
            "f_table": f_table,
            "g_ratios": {n: round(r, 8) for n, r in g_ratios.items()},
            "upper_bounds": {
                f"({n},{m})": round(b, 8) for (n, m), b in upper_bounds.items()
            },
            "lower_bounds": lower_bounds,
        }

    def _compute_f_n_m_from_store(self, n: int, m: int) -> Optional[int]:
        """
        Compute f(n, m) using stored data — fast flat-array version.

        f(n, m) = max over all words of length n of the minimum number
        of deduplication steps to reach length <= m.

        Requires that all lengths m+1 .. n are fully explored in the store
        (so that the layered data exists).  Uses the same inline bit-scan
        approach as LayeredStrategy._process_range for speed — no BinaryWord
        objects, no dicts, just integer arithmetic on flat bytearrays.

        For binary alphabet, square-free words have length <= 3, so for
        m >= 3 every word of length > m has at least one tandem repeat
        and can always be reduced.  For m < 3, square-free words of
        length > m are unreachable (distance = infinity); we cap at 255.
        """
        # Verify all needed lengths are fully explored
        for ln in range(m + 1, n + 1):
            if not self.store.is_fully_explored(ln):
                return None

        return self._compute_f_n_m_flat(n, m)

    def _compute_f_n_m_flat(
        self, n: int, m: int, num_threads: int = 1,
    ) -> int:
        """
        Fast f(n,m) computation on flat bytearrays.

        Builds temporary arrays fm[ln] for ln = m+1 .. n where
        fm[ln][val] = min steps from (val, ln) to any word of length <= m.

        Bottom-up: for each length ln, scan all tandem repeats inline,
        if a child has length <= m then cost = 1, otherwise look up
        fm[child_n][child_val] + 1.

        When num_threads > 1, the 2^ln words within each length are
        split into chunks processed in parallel via multiprocessing
        (bypasses the GIL for true CPU parallelism).  Shared-memory
        buffers let all workers read child arrays and write to the
        target array without serialisation overhead.
        """
        from concurrent.futures import ProcessPoolExecutor, as_completed
        from multiprocessing import shared_memory

        UNEXP = 255

        # Shared-memory blocks for each length.  Workers access them
        # by name — no pickling of bytearrays needed.
        shm_blocks: dict[int, shared_memory.SharedMemory] = {}
        shm_names: dict[int, str] = {}
        try:
            for ln in range(m + 1, n + 1):
                size = 1 << ln
                shm = shared_memory.SharedMemory(create=True, size=size)
                # Initialise to UNEXPLORED (0xff)
                shm.buf[:size] = b'\xff' * size
                shm_blocks[ln] = shm
                shm_names[ln] = shm.name

            # We create the pool once outside the length loop so we
            # don't pay fork overhead per-length.
            pool = None
            if num_threads > 1:
                pool = ProcessPoolExecutor(max_workers=num_threads)

            try:
                for ln in tqdm(
                    range(m + 1, n + 1),
                    desc=f"f({n},{m})",
                    unit="n",
                    dynamic_ncols=True,
                ):
                    total = 1 << ln

                    if pool is None or total < 512:
                        _f_n_m_range_shm(shm_names, ln, m, 0, total)
                    else:
                        chunk_size = max(256, total // (num_threads * 4))
                        chunks = [
                            (start, min(start + chunk_size, total))
                            for start in range(0, total, chunk_size)
                        ]
                        futures = [
                            pool.submit(
                                _f_n_m_range_shm, shm_names, ln, m, s, e,
                            )
                            for s, e in chunks
                        ]
                        for fut in as_completed(futures):
                            fut.result()
            finally:
                if pool is not None:
                    pool.shutdown(wait=False)

            # Read result from shared memory
            shm_n = shm_blocks[n]
            worst = 0
            buf = shm_n.buf
            for val in range(1 << n):
                d = buf[val]
                if d != UNEXP and d > worst:
                    worst = d
            return worst

        finally:
            for shm in shm_blocks.values():
                shm.close()
                shm.unlink()

    def constant_quick(self, max_n: int = 16, num_threads: int = 1) -> float:
        """
        Quick estimate of c_2: compute f(n) for n=1..max_n via
        LayeredStrategy, return infimum of g(n)/n.

        This is the tightest bound obtainable from exact data.
        """
        strat = LayeredStrategy(self.store, num_threads)
        result = strat.explore(max_n=max_n)
        f_table = result["f_table"]
        return min((f + 2) / n for n, f in f_table.items())

    # ------------------------------------------------------------------ #
    # Full report                                                          #
    # ------------------------------------------------------------------ #

    def full_report(
        self,
        max_n: int = 14,
        progress_callback: Optional[Callable[[str], None]] = None,
    ) -> Dict:
        """
        Comprehensive analysis report:
          1. f(n) table and f(n)/n ratios
          2. Subadditivity verification
          3. Upper bounds via f(n, m)
          4. Lower bounds via counting
          5. De Bruijn analysis
          6. Storage statistics
        """
        report: Dict = {}

        if progress_callback:
            progress_callback("Computing f(n) table and subadditivity...")
        sub = self.subadditivity_check(max_n)
        report["f_table"] = sub["f_table"]
        report["g_table"] = sub["g_table"]
        report["ratios"] = {n: round(sub["f_table"][n] / n, 6)
                            for n in sub["f_table"] if n > 0}
        report["subadditive"] = sub["subadditive"]
        report["estimated_constant"] = sub["estimated_constant"]

        if progress_callback:
            progress_callback("Computing upper bounds...")
        feasible_pairs = [(n, n // 2) for n in range(4, min(max_n + 1, 18), 2)]
        ub = self.compute_upper_bound_table(feasible_pairs, progress_callback)
        report["upper_bounds"] = {
            f"({r['n']},{r['m']})": {
                "f_n_m": r["f_n_m"],
                "bound": round(r["bound"], 6),
                "str": r["bound_str"],
            }
            for r in ub["pairs"].values()
        }
        report["best_upper_bound"] = round(ub["best_bound"], 6)

        if progress_callback:
            progress_callback("Computing lower bounds...")
        report["lower_bounds"] = Analysis.lower_bound_table()

        if progress_callback:
            progress_callback("De Bruijn analysis...")
        report["de_bruijn"] = [
            Analysis.de_bruijn_analysis(k)
            for k in range(2, min(8, max_n))
        ]

        report["theorem1"] = Analysis.theorem1_bounds()
        report["storage_stats"] = self.store.statistics()

        return report

    # ------------------------------------------------------------------ #
    # Formatting                                                           #
    # ------------------------------------------------------------------ #

    @staticmethod
    def format_f_table(f_table: Dict[int, int]) -> str:
        lines = ["  n   | f(n) | f(n)/n  | g(n)=f(n)+2 | g(n)/n"]
        lines.append("------|------|---------|-------------|-------")
        for n in sorted(f_table.keys()):
            fn = f_table[n]
            gn = fn + 2
            lines.append(
                f" {n:4d} | {fn:4d} | {fn/n:.5f} | {gn:11d} | {gn/n:.5f}"
            )
        return "\n".join(lines)

    @staticmethod
    def format_report(report: Dict) -> str:
        lines = []
        lines.append("=" * 64)
        lines.append("  BINARY DUPLICATION CONSTANT  c_2  ANALYSIS REPORT")
        lines.append("=" * 64)

        t1 = report.get("theorem1", {})
        lines.append(f"\nTheorem 1:  {t1.get('lower_bound')} <= c_2 <= {t1.get('upper_bound')}")
        lines.append(f"  Upper: {t1.get('upper_source')}")
        lines.append(f"  Lower: {t1.get('lower_source')}")
        lines.append(f"  Existence: {t1.get('existence')}")

        if "f_table" in report:
            lines.append(f"\n--- f(n) table ---")
            lines.append(Analysis.format_f_table(report["f_table"]))

        if "subadditive" in report:
            s = "VERIFIED" if report["subadditive"] else "VIOLATED"
            lines.append(f"\ng(n) subadditivity: {s}")
            lines.append(f"Estimated c_2 (infimum g(n)/n): {report.get('estimated_constant')}")

        if "upper_bounds" in report:
            lines.append(f"\n--- Upper bounds via f(n,m)/(n-m) ---")
            for key, val in report["upper_bounds"].items():
                lines.append(f"  f{key} = {val['f_n_m']}  →  c_2 <= {val['str']} = {val['bound']:.4f}")
            lines.append(f"  Best: c_2 <= {report.get('best_upper_bound')}")

        if "lower_bounds" in report:
            lines.append(f"\n--- Counting lower bounds (Theorem 6) ---")
            for lb in report["lower_bounds"]:
                lines.append(f"  n={lb['n']:5d}:  f(n) >= {lb['lower_bound_f_n']:4d}  "
                             f"→ ratio >= {lb['ratio']:.4f}")

        stats = report.get("storage_stats", {})
        lines.append(f"\nStorage: {stats.get('total_explored', 0)} words explored")
        lines.append(f"Fully explored lengths: {stats.get('fully_explored', [])}")
        lines.append("=" * 64)
        return "\n".join(lines)
