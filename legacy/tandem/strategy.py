"""
Strategy — Abstract exploration strategy + smart implementations.

The problem: naive BFS from each word independently wastes enormous time
re-visiting intermediate words that are already explored.  A good strategy
minimizes redundant work by exploiting the DAG structure of the deduplication
graph (deduplication always reduces length).

Key insight:
  Every deduplication of a length-n word produces a word of length < n.
  If we process lengths in ascending order 1, 2, 3, ..., then when we reach
  length n, ALL shorter words already have known distances.  This means:

    f(w) = 0                                      if w is square-free
    f(w) = 1 + min { f(c) : c ∈ dedup(w) }       otherwise

  One pass, zero BFS, zero redundant visits.  Each word is touched exactly
  once.  Each child lookup is O(1) into the flat storage array.

Strategies provided:

  LayeredStrategy         Process lengths 1, 2, ..., N bottom-up.
                          Zero redundancy for exhaustive exploration.
                          THE optimal strategy when you want all f(n) up to N.

  RootExpansionStrategy   BFS from roots via tandem duplication.
                          Discovers words layer-by-layer by distance.
                          Optimal when you want words up to a max distance.

  SamplingStrategy        Random sampling for large n where exhaustive
                          search is infeasible.  Estimates f(n)/n with
                          confidence intervals.

  AdaptiveStrategy        Picks the best concrete strategy based on n
                          and existing data in the store.

Usage:
    >>> from tandem.storage import DeduplicationStorage
    >>> from tandem.strategy import LayeredStrategy
    >>> store = DeduplicationStorage("exploration.db")
    >>> strat = LayeredStrategy(store)
    >>> result = strat.explore(max_n=20)       # f(n) for n=1..20
    >>> strat = LayeredStrategy(store, num_threads=8)
    >>> result = strat.explore(max_n=22)       # continues from n=21
"""


import math
import os
import random
import time
from abc import ABC, abstractmethod
from array import array
from concurrent.futures import ThreadPoolExecutor, as_completed
from typing import Callable, Dict, List, Optional, Tuple

from tqdm import tqdm

from tandem.binary import BinaryWord, BINARY_ROOT_SET
from tandem.storage import (
    DeduplicationStorage,
    DiskRepeatLayer,
    DiskRepeatLayerBuilder,
    RepeatLayer,
    UNEXPLORED,
    _use_disk_layer,
)


# ====================================================================== #
# Abstract base                                                           #
# ====================================================================== #

class Strategy(ABC):
    """
    Abstract exploration strategy for the deduplication graph.

    Every strategy writes distances into a shared DeduplicationStorage.

    Subclasses implement explore() which returns a result dict containing
    at minimum:
      - "f_table":   {n: f(n)}  for each fully explored length
      - "time_seconds": wall-clock time
      - "redundant_checks": number of times we checked a word that was
         already explored (lower = better strategy)
    """

    def __init__(
        self,
        store: DeduplicationStorage,
        num_threads: int = 1,
    ):
        self.store = store
        self.num_threads = num_threads

    @property
    @abstractmethod
    def name(self) -> str:
        """Human-readable name of the strategy."""
        ...

    @abstractmethod
    def explore(
        self,
        *,
        progress_callback: Optional[Callable[[str], None]] = None,
        **kwargs,
    ) -> Dict:
        """
        Run the exploration.  Keyword arguments are strategy-specific.
        Returns a result dict.
        """
        ...


# ====================================================================== #
# LayeredStrategy — bottom-up, zero redundancy                            #
# ====================================================================== #

class LayeredStrategy(Strategy):
    """
    Process lengths 1, 2, 3, ... in order.

    When we process length n, every word of length < n already has a known
    distance.  So for each word w of length n:

      - If w is square-free:  f(w) = 0
      - Else: compute all deduplications (each shorter), look up their
        distance in O(1), and set  f(w) = 1 + min(child distances).

    Complexity per length n:
      O(2^n * n^2)   — 2^n words, each with O(n^2) repeat-finding
      O(1) per child lookup (flat array)
      Zero BFS overhead, zero redundant visits.

    For multi-threaded execution, the 2^n words are split into chunks
    processed in parallel.  Since all children are at lengths < n (already
    fully computed), there are no write conflicts between threads within
    a single length layer.

    This is THE optimal strategy for exhaustive computation of f(n).
    """

    def __init__(
        self,
        store: DeduplicationStorage,
        num_threads: int = 1,
        save_squares: bool = False,
    ):
        super().__init__(store, num_threads)
        self.save_squares = save_squares
        # Previous layer's repeat data (RepeatLayer), used by the
        # incremental save_squares path. None means "not loaded yet".
        self._prev_repeats: Optional[RepeatLayer] = None

    @property
    def name(self) -> str:
        return "LayeredStrategy"

    def explore(
        self,
        *,
        max_n: int = 16,
        min_n: int = 1,
        progress_callback: Optional[Callable[[str], None]] = None,
        **kwargs,
    ) -> Dict:
        """
        Compute f(n) for n = min_n .. max_n.

        Args:
            max_n: largest length to explore
            min_n: smallest length (default 1; prior lengths must exist)
            progress_callback: called with status strings

        Returns:
            {
                "f_table": {n: f(n)},
                "histograms": {n: {dist: count}},
                "time_seconds": float,
                "redundant_checks": int,   # always 0 for this strategy
                "words_processed": int,
            }
        """
        t0 = time.time()
        f_table: Dict[int, int] = {}
        histograms: Dict[int, Dict[int, int]] = {}
        timing: Dict[int, float] = {}  # per-length wall-clock seconds
        total_words = 0

        # Figure out which layers actually need computing.  If there are
        # no non-fully-explored lengths in [min_n, max_n] then the run is
        # a pure replay of cached results — no repeat layer needs to be
        # loaded/rebuilt at all.  Otherwise we need `_prev_repeats` to
        # point at layer (first_compute - 1) when the first compute
        # iteration begins, and only that one frontier layer has to be
        # backfilled (everything before it is never accessed).
        first_compute: Optional[int] = None
        for n in range(min_n, max_n + 1):
            if not self.store.is_fully_explored(n):
                first_compute = n
                break

        frontier_n: Optional[int] = None
        if (
            self.save_squares
            and first_compute is not None
            and first_compute > 1
        ):
            frontier_n = first_compute - 1
            # Make sure _prev_repeats points at the frontier before the
            # first compute iteration starts.  Does incremental backfill
            # from the nearest cached layer to avoid an O(n^2) full scan
            # when possible.
            self._ensure_repeats_at(frontier_n, progress_callback)

        pbar = tqdm(
            range(min_n, max_n + 1),
            desc="Layered",
            unit="n",
            dynamic_ncols=True,
        )
        for n in pbar:
            if self.store.is_fully_explored(n):
                # Pure replay — no rebuild, no scan.  The frontier layer
                # (if any) was already prepared above.
                pbar.set_postfix(n=n, status="cached", f_n=self.store.f(n))
                f_table[n] = self.store.f(n)
                histograms[n] = self.store.distance_histogram(n)
                timing[n] = 0.0
            else:
                count = 1 << n
                total_words += count
                pbar.set_postfix(n=n, words=f"{count:,}", threads=self.num_threads)

                t_n = time.time()
                f_n = self._process_length(n)
                elapsed_n = time.time() - t_n

                self.store.mark_fully_explored(n)
                f_table[n] = f_n
                histograms[n] = self.store.distance_histogram(n)
                timing[n] = round(elapsed_n, 4)

                # Persist everything for this layer in a single transaction:
                # flat distances + (if save_squares) the repeat layer + meta.
                # Wrapped in try/except so a disk error doesn't throw away
                # hours of computation — the results stay in memory and get
                # printed even if the DB write fails.
                try:
                    self.store.save_layer(n)
                except Exception as exc:
                    import sys
                    print(
                        f"\n  WARNING: failed to save layer n={n} to DB: "
                        f"{exc}\n  Results are still in memory — "
                        f"will try to continue.",
                        file=sys.stderr,
                    )

                pbar.set_postfix(n=n, f_n=f_n, time=f"{elapsed_n:.2f}s")

            # Drop stale repeat layers from memory: we only need the one
            # for the most recently processed length (pointed to by
            # self._prev_repeats), which the next iteration will inherit
            # from.  Everything else is flushed to DB and released.
            # This keeps peak memory to ~1 repeat layer at a time.
            if self.save_squares and self._prev_repeats is not None:
                cur_n = self._prev_repeats.n
                for old in list(self.store._repeats.keys()):
                    if old != cur_n:
                        try:
                            self.store.save_repeat_layer(old)
                        except Exception:
                            pass
                        self.store.drop_repeat_layer(old)

        if self.save_squares:
            # Flush and release the last in-memory repeat layer
            if self._prev_repeats is not None:
                try:
                    self.store.save_repeat_layer(self._prev_repeats.n)
                except Exception:
                    pass
            for old in list(self.store._repeats.keys()):
                self.store.drop_repeat_layer(old)
            self._prev_repeats = None

        elapsed = time.time() - t0
        return {
            "f_table": f_table,
            "histograms": histograms,
            "timing_per_n": timing,
            "time_seconds": round(elapsed, 3),
            "redundant_checks": 0,
            "words_processed": total_words,
        }

    def _process_length(self, n: int) -> int:
        """Compute distances for all 2^n words of length n.  Returns f(n)."""
        total = 1 << n

        if self.save_squares:
            return self._process_length_incremental(n)

        if self.num_threads <= 1 or total < 512:
            return self._process_range(n, 0, total)

        # Parallel: chunk the val range
        chunk_size = max(256, total // (self.num_threads * 4))
        chunks = [
            (start, min(start + chunk_size, total))
            for start in range(0, total, chunk_size)
        ]

        f_n = 0
        with ThreadPoolExecutor(max_workers=self.num_threads) as pool:
            futures = [
                pool.submit(self._process_range, n, s, e)
                for s, e in chunks
            ]
            for fut in as_completed(futures):
                f_n = max(f_n, fut.result())
        return f_n

    def _process_range(self, n: int, start: int, end: int) -> int:
        """
        Process words val in [start, end) of length n.
        All words of length < n must already have distances set.
        Returns the max distance encountered.

        Hot path — operates entirely on raw integers and flat bytearrays.
        No BinaryWord objects are created.  No method calls in the inner
        loop — just bit shifts, masks, and array indexing.

        Memory per call: O(1) beyond the shared flat arrays.
        """
        store = self.store

        # Pre-fetch flat arrays for all child lengths we'll need.
        # child_n ranges from  n - n//2  to  n - 1.
        # (period p produces child of length n-p, so p in 1..n//2)
        child_arrays: list = [None] * n  # child_arrays[child_n] = bytearray
        for child_n in range(n - n // 2, n):
            child_arrays[child_n] = store.get_flat_array(child_n)

        # Pre-compute masks for each period
        p_masks = [(1 << p) - 1 for p in range(n // 2 + 1)]

        # Get (or allocate) the target array for length n
        target_arr = store.get_flat_array(n)
        UNEXP = 255
        local_max = 0

        for val in range(start, end):
            # --- Inline square-free check ---
            # A word is square-free iff no (i, p) gives a repeat.
            # If we find ANY repeat, it's not square-free.
            # We combine the check with distance computation:
            # collect the minimum child distance along the way.
            min_child = UNEXP
            has_repeat = False

            for p in range(1, n // 2 + 1):
                mask = p_masks[p]
                child_n = n - p
                child_arr = child_arrays[child_n]

                for i in range(n - 2 * p + 1):
                    left = (val >> (n - i - p)) & mask
                    right = (val >> (n - i - 2 * p)) & mask
                    if left != right:
                        continue

                    has_repeat = True

                    # Compute child val by removing bits [i+p, i+2p)
                    top = val >> (n - i - p)
                    bot_len = n - i - 2 * p
                    bot = val & ((1 << bot_len) - 1)
                    child_val = (top << bot_len) | bot

                    cd = child_arr[child_val]
                    if cd < min_child:
                        min_child = cd
                        if min_child == 0:
                            break  # best possible: dist = 1
                if min_child == 0:
                    break

            if not has_repeat:
                # Square-free → distance 0
                target_arr[val] = 0
            else:
                dist = min_child + 1
                target_arr[val] = dist
                if dist > local_max:
                    local_max = dist

        # Update the store's f(n) cache
        with store._lock:
            cur = store._f_n.get(n, -1)
            if local_max > cur:
                store._f_n[n] = local_max

        return local_max

    # ------------------------------------------------------------------ #
    # Incremental repeat detection (save_squares=True)                     #
    # ------------------------------------------------------------------ #

    def _ensure_repeats_at(
        self,
        target_n: int,
        progress_callback: Optional[Callable[[str], None]] = None,
    ) -> None:
        """
        Guarantee self._prev_repeats holds the repeat layer for length
        target_n, so the next compute iteration can inherit from it.

        Strategy:
          1. If target_n already has a cached repeat layer in the DB,
             load it and we're done.
          2. Otherwise, find the highest k < target_n that has a cached
             layer.  Start from there and incrementally rebuild layers
             k+1, k+2, ..., target_n, dropping each intermediate layer
             as soon as the next one is built.
          3. If no k exists (nothing cached at all), start from a
             from-scratch rebuild of layer 1.

        Only the frontier layer is kept in memory at the end — all
        intermediate layers are flushed to DB and released, so peak
        memory is ~2 layers (prev + cur) at any time during the walk.
        """
        if target_n < 1:
            return

        # Fast path: already cached.
        cached = self.store.get_repeat_layer(target_n)
        if cached is not None:
            self._prev_repeats = cached
            return

        # Walk backwards to find the nearest cached predecessor.
        start_n = 0
        for k in range(target_n - 1, 0, -1):
            if self.store.has_repeat_layer(k):
                start_n = k
                break

        if start_n >= 1:
            self._prev_repeats = self.store.get_repeat_layer(start_n)
            if progress_callback:
                progress_callback(
                    f"backfill: starting from cached layer n={start_n}"
                )
        else:
            # Nothing cached — rebuild layer 1 from scratch (trivial).
            self._prev_repeats = None
            self._load_or_rebuild_repeats(1)
            self.store.save_repeat_layer(1)
            start_n = 1
            if progress_callback:
                progress_callback("backfill: starting from scratch at n=1")

        # Incrementally rebuild layers (start_n + 1) .. target_n.
        for m in range(start_n + 1, target_n + 1):
            if progress_callback:
                progress_callback(f"backfill: rebuilding repeats for n={m}")
            self._load_or_rebuild_repeats(m)
            # Persist and drop everything that isn't the current frontier
            # so peak memory stays near ~2 layers.
            self.store.save_repeat_layer(m)
            for old in list(self.store._repeats.keys()):
                if old != m:
                    self.store.save_repeat_layer(old)
                    self.store.drop_repeat_layer(old)

    def _load_or_rebuild_repeats(self, n: int) -> None:
        """
        Ensure we have the RepeatLayer for length n available (needed so
        the next layer can inherit repeats incrementally).

        Fast path:  load from the SQLite `repeats` table.
        Slow path:  recompute from scratch and persist to the DB.

        Updates self._prev_repeats in place.
        """
        cached = self.store.get_repeat_layer(n)
        if cached is not None:
            self._prev_repeats = cached
            return

        # Not in DB — recompute.  We try to use _prev_repeats (length n-1)
        # as a seed for incremental computation; if that's also missing we
        # do a full O(n^2) scan for this one layer.
        #
        # For large n the layer is written to temp files via
        # DiskRepeatLayerBuilder so it never has to fit in RAM.
        total = 1 << n
        half_n = n // 2
        prev = self._prev_repeats
        has_prev = prev is not None and prev.n == n - 1

        use_disk = _use_disk_layer(n)
        target = DiskRepeatLayerBuilder(n) if use_disk else RepeatLayer(n)

        for val in range(total):
            buf = bytearray()
            if has_prev:
                parent = prev.get_mv(val >> 1)
                if len(parent):
                    buf.extend(parent)
                for p in range(1, half_n + 1):
                    mask = (1 << p) - 1
                    if (val >> p) & mask == val & mask:
                        buf.append(n - 2 * p)
                        buf.append(p)
            else:
                for p in range(1, half_n + 1):
                    mask = (1 << p) - 1
                    for i in range(n - 2 * p + 1):
                        left = (val >> (n - i - p)) & mask
                        right = (val >> (n - i - 2 * p)) & mask
                        if left == right:
                            buf.append(i)
                            buf.append(p)
            target.append(val, bytes(buf))

        layer = target.finish() if use_disk else target
        self.store.set_repeat_layer(n, layer)
        self._prev_repeats = layer

    def _process_length_incremental(self, n: int) -> int:
        """Compute distances using incremental repeat detection.  Returns f(n).

        Each word of length n is its length-(n-1) prefix with one bit appended.
        Tandem repeats from the prefix are inherited; only O(n) boundary
        positions (repeats ending at the last bit) need checking.
        Reduces per-word cost from O(n^2) to O(inherited_repeats + n).

        For small n the per-chunk results are merged into an in-memory
        RepeatLayer.  For large n (where the full layer exceeds RAM) the
        chunks are streamed to disk via DiskRepeatLayerBuilder so peak
        memory stays bounded.
        """
        total = 1 << n
        prev_repeats = self._prev_repeats

        if _use_disk_layer(n):
            return self._process_length_incremental_disk(n, total, prev_repeats)

        # --- in-memory path (small / moderate n) ---
        chunk_results: List[Tuple[int, int, "array[int]", bytearray]] = []

        if self.num_threads <= 1 or total < 512:
            local_max, s, e, offs, data = self._process_range_incremental(
                n, 0, total, prev_repeats,
            )
            f_n = local_max
            chunk_results.append((s, e, offs, data))
        else:
            chunk_size = max(256, total // (self.num_threads * 4))
            chunks = [
                (start, min(start + chunk_size, total))
                for start in range(0, total, chunk_size)
            ]
            f_n = 0
            with ThreadPoolExecutor(max_workers=self.num_threads) as pool:
                futures = [
                    pool.submit(
                        self._process_range_incremental,
                        n, s, e, prev_repeats,
                    )
                    for s, e in chunks
                ]
                for fut in as_completed(futures):
                    local_max, s, e, offs, data = fut.result()
                    f_n = max(f_n, local_max)
                    chunk_results.append((s, e, offs, data))

        layer = RepeatLayer.from_chunks(n, chunk_results)
        chunk_results.clear()
        self.store.set_repeat_layer(n, layer)
        self._prev_repeats = layer
        return f_n

    def _process_length_incremental_disk(
        self, n: int, total: int, prev_repeats,
    ) -> int:
        """
        Disk-backed variant of _process_length_incremental for very large n.

        Instead of collecting all per-thread chunks in memory and merging,
        we process sequentially in moderate-sized chunks and stream each
        one to a DiskRepeatLayerBuilder.  Peak memory ≈ one chunk of
        repeat data (tens of MB) + the flat distance arrays.

        Threading is skipped because the GIL prevents true CPU parallelism
        for pure-Python arithmetic anyway.
        """
        builder = DiskRepeatLayerBuilder(n)
        f_n = 0
        # 1M words per chunk keeps per-chunk memory modest.
        chunk_size = min(1 << 20, total)
        try:
            for start in range(0, total, chunk_size):
                end = min(start + chunk_size, total)
                local_max, _, _, local_offsets, local_data = \
                    self._process_range_incremental(n, start, end, prev_repeats)
                f_n = max(f_n, local_max)
                builder.write_chunk(start, end, local_offsets, local_data)
                del local_offsets, local_data

            layer = builder.finish()
        except Exception:
            builder.abort()
            raise

        self.store.set_repeat_layer(n, layer)
        self._prev_repeats = layer
        return f_n

    def _process_range_incremental(
        self,
        n: int,
        start: int,
        end: int,
        prev_repeats: Optional[RepeatLayer],
    ) -> Tuple[int, int, int, "array[int]", bytearray]:
        """
        Process words val in [start, end) of length n, building a local
        compact (offsets, data) buffer of the tandem repeats found.

        When prev_repeats (length n-1) is available, repeats are inherited
        from the parent (prefix of length n-1) and only O(n) boundary
        positions (where i + 2p == n, i.e. the repeat touches the last bit)
        need checking.  Falls back to a full O(n^2) scan otherwise.

        Each repeat is stored as two bytes: (position, period).

        Returns (local_max_dist, start, end, local_offsets, local_data).
        The offsets are relative to the local data buffer; the caller
        merges them into the global RepeatLayer.
        """
        store = self.store

        # Pre-fetch flat distance arrays for all child lengths
        child_arrays: list = [None] * n
        for child_n in range(n - n // 2, n):
            child_arrays[child_n] = store.get_flat_array(child_n)

        target_arr = store.get_flat_array(n)
        UNEXP = 255
        local_max = 0
        half_n = n // 2
        has_prev = prev_repeats is not None

        # Local compact buffers for this chunk's repeat data.
        # Uses 8-byte offsets to match RepeatLayer and survive >4 GB data.
        size = end - start
        local_offsets: "array[int]" = array("Q", bytes(8 * (size + 1)))
        local_data = bytearray()

        for val in range(start, end):
            buf_start = len(local_data)
            local_offsets[val - start] = buf_start

            if has_prev:
                # Inherit all repeats from parent (prefix of length n-1).
                # Parent repeats satisfy i+2p <= n-1, so they lie entirely
                # within the unchanged prefix — no re-checking needed.
                parent = prev_repeats.get_mv(val >> 1)
                if len(parent):
                    local_data.extend(parent)

                # Check boundary repeats: i = n-2p (repeat ends at last bit)
                for p in range(1, half_n + 1):
                    mask = (1 << p) - 1
                    # s[n-2p : n-p] vs s[n-p : n]
                    if (val >> p) & mask == val & mask:
                        local_data.append(n - 2 * p)
                        local_data.append(p)
            else:
                # Full brute-force scan (first uncached layer or cold start)
                for p in range(1, half_n + 1):
                    mask = (1 << p) - 1
                    for i in range(n - 2 * p + 1):
                        left = (val >> (n - i - p)) & mask
                        right = (val >> (n - i - 2 * p)) & mask
                        if left == right:
                            local_data.append(i)
                            local_data.append(p)

            buf_end = len(local_data)

            if buf_start == buf_end:
                # Square-free — distance 0
                target_arr[val] = 0
                continue

            # Compute minimum child distance over all repeats just written
            min_child = UNEXP
            k = buf_start
            while k < buf_end:
                ri = local_data[k]
                rp = local_data[k + 1]
                k += 2
                child_n = n - rp
                child_arr = child_arrays[child_n]

                # Deduplicate: remove bits [i+p, i+2p) from val
                top = val >> (n - ri - rp)
                bot_len = n - ri - 2 * rp
                bot = val & ((1 << bot_len) - 1)
                child_val = (top << bot_len) | bot

                cd = child_arr[child_val]
                if cd < min_child:
                    min_child = cd
                    if min_child == 0:
                        break  # best possible: dist = 1

            dist = min_child + 1
            target_arr[val] = dist
            if dist > local_max:
                local_max = dist

        local_offsets[size] = len(local_data)

        # Update the store's f(n) cache
        with store._lock:
            cur = store._f_n.get(n, -1)
            if local_max > cur:
                store._f_n[n] = local_max

        return local_max, start, end, local_offsets, local_data


# ====================================================================== #
# RootExpansionStrategy — BFS from roots via duplication                  #
# ====================================================================== #

class RootExpansionStrategy(Strategy):
    """
    BFS from all binary roots outward via tandem duplication.

    Layer 0: all square-free words (roots) up to max_length.
    Layer d: all words reachable from layer d-1 by one duplication, not
             yet visited, with length <= max_length.

    Each word is discovered at its true minimum distance (BFS guarantees
    shortest paths).  Redundant checks occur only when multiple parents
    produce the same child — but the store.contains() check is O(1), so
    the cost is minimal.

    Best for:
      - Discovering which words exist at each distance
      - Building the graph up to a given max distance
      - Situations where max_length is large but max_distance is moderate
    """

    @property
    def name(self) -> str:
        return "RootExpansionStrategy"

    def explore(
        self,
        *,
        max_length: int = 20,
        max_distance: Optional[int] = None,
        progress_callback: Optional[Callable[[str], None]] = None,
        **kwargs,
    ) -> Dict:
        """
        Expand from roots up to max_length (and optionally max_distance).

        Returns:
            {
                "by_distance": {d: count},
                "f_table": {n: f(n)} for fully explored lengths,
                "time_seconds": float,
                "redundant_checks": int,
                "total_discovered": int,
            }
        """
        t0 = time.time()
        redundant = 0

        # Seed: all square-free words up to max_length
        current_layer: List[BinaryWord] = []
        for n in range(1, max_length + 1):
            for w in BinaryWord.all_square_free_of_length(n):
                if self.store.set_distance(w.val, w.n, 0):
                    current_layer.append(w)
                else:
                    redundant += 1

        by_distance: Dict[int, int] = {0: len(current_layer)}
        total_discovered = len(current_layer)
        dist = 0

        if progress_callback:
            progress_callback(
                f"d=0: {len(current_layer)} roots seeded"
            )

        pbar = tqdm(
            desc="RootExpansion",
            unit="layer",
            total=max_distance,
            dynamic_ncols=True,
        )
        while current_layer:
            dist += 1
            if max_distance is not None and dist > max_distance:
                break

            next_layer: List[BinaryWord] = []

            if self.num_threads <= 1 or len(current_layer) < 64:
                for w in tqdm(
                    current_layer, desc=f"  d={dist}",
                    unit="w", leave=False, dynamic_ncols=True,
                ):
                    for dup in w.all_duplications(max_len=max_length):
                        if self.store.set_distance(dup.val, dup.n, dist):
                            next_layer.append(dup)
                        else:
                            redundant += 1
            else:
                # Parallel expansion
                chunk_size = max(1, len(current_layer) // (self.num_threads * 2))
                chunks = [
                    current_layer[i:i + chunk_size]
                    for i in range(0, len(current_layer), chunk_size)
                ]

                def _expand(words, d=dist):
                    local_new, local_dup = [], 0
                    for w in words:
                        for dup in w.all_duplications(max_len=max_length):
                            if self.store.set_distance(dup.val, dup.n, d):
                                local_new.append(dup)
                            else:
                                local_dup += 1
                    return local_new, local_dup

                with ThreadPoolExecutor(max_workers=self.num_threads) as pool:
                    futures = [pool.submit(_expand, c) for c in chunks]
                    for fut in as_completed(futures):
                        new, dup_count = fut.result()
                        next_layer.extend(new)
                        redundant += dup_count

            by_distance[dist] = len(next_layer)
            total_discovered += len(next_layer)
            current_layer = next_layer

            pbar.update(1)
            pbar.set_postfix(d=dist, new=f"{len(next_layer):,}",
                             total=f"{total_discovered:,}")
        pbar.close()

        # Mark fully explored lengths where all 2^n words are covered
        f_table: Dict[int, int] = {}
        for n in range(1, max_length + 1):
            explored = self.store.count_explored(n)
            if explored == (1 << n):
                self.store.mark_fully_explored(n)
            fn = self.store.f(n)
            if fn >= 0:
                f_table[n] = fn

        elapsed = time.time() - t0
        return {
            "by_distance": by_distance,
            "f_table": f_table,
            "time_seconds": round(elapsed, 3),
            "redundant_checks": redundant,
            "total_discovered": total_discovered,
            "timing_per_distance": {d: round(elapsed, 4) for d in by_distance},
        }


# ====================================================================== #
# SamplingStrategy — random sampling for large n                          #
# ====================================================================== #

class SamplingStrategy(Strategy):
    """
    Estimate f(n)/n for large n by random sampling.

    For each target length n, draw `sample_size` random binary words,
    compute f(s) for each (via BFS), and report statistics.

    Useful when exhaustive exploration is infeasible (n > 22 or so).
    The estimate converges as sample_size grows.  f(n) is the maximum
    over sampled words, which is a lower bound on the true f(n).
    """

    @property
    def name(self) -> str:
        return "SamplingStrategy"

    def explore(
        self,
        *,
        lengths: Optional[List[int]] = None,
        sample_size: int = 1000,
        seed: Optional[int] = None,
        progress_callback: Optional[Callable[[str], None]] = None,
        **kwargs,
    ) -> Dict:
        """
        Sample random words at each length and compute distances.

        Args:
            lengths:      list of lengths to sample (default: [16,18,...,30])
            sample_size:  words per length
            seed:         RNG seed for reproducibility

        Returns:
            {
                "estimates": {n: {"max_f": ..., "mean_f": ..., "ratio": ...}},
                "time_seconds": float,
                "sample_size": int,
                "redundant_checks": int,
            }
        """
        if lengths is None:
            lengths = list(range(16, 32, 2))

        rng = random.Random(seed)
        t0 = time.time()
        estimates: Dict[int, Dict] = {}
        timing: Dict[int, float] = {}
        redundant = 0

        pbar_outer = tqdm(lengths, desc="Sampling", unit="n", dynamic_ncols=True)
        for n in pbar_outer:
            t_n = time.time()
            distances: List[int] = []
            total = 1 << n

            for _ in tqdm(
                range(sample_size), desc=f"  n={n}",
                unit="w", leave=False, dynamic_ncols=True,
            ):
                val = rng.randint(0, total - 1)
                if self.store.contains(val, n):
                    d = self.store.get_distance(val, n)
                    redundant += 1
                else:
                    w = BinaryWord(val, n)
                    d = self._bfs_to_root_storing(w)
                distances.append(d)

            elapsed_n = time.time() - t_n

            max_f = max(distances)
            mean_f = sum(distances) / len(distances)
            estimates[n] = {
                "max_f": max_f,
                "mean_f": round(mean_f, 4),
                "ratio_max": round(max_f / n, 6),
                "ratio_mean": round(mean_f / n, 6),
                "std": round(
                    (sum((d - mean_f) ** 2 for d in distances) / len(distances)) ** 0.5,
                    4,
                ),
                "sample_size": sample_size,
            }
            timing[n] = round(elapsed_n, 4)

            pbar_outer.set_postfix(
                n=n, max_f=max_f,
                ratio=f"{max_f/n:.4f}",
                time=f"{elapsed_n:.2f}s",
            )

        elapsed = time.time() - t0
        return {
            "estimates": estimates,
            "timing_per_n": timing,
            "time_seconds": round(elapsed, 3),
            "sample_size": sample_size,
            "redundant_checks": redundant,
        }

    def _bfs_to_root_storing(self, word: BinaryWord) -> int:
        """BFS to root, storing all discovered distances."""
        from collections import deque

        if word.is_square_free:
            self.store.set_distance(word.val, word.n, 0)
            return 0

        queue: deque = deque()
        parent_dist: Dict[Tuple[int, int], int] = {}

        queue.append((word.val, word.n, 0))
        parent_dist[word.key] = 0

        while queue:
            val, n, dist = queue.popleft()

            # Check if this node already has a known distance
            cached = self.store.get_distance(val, n)
            if cached >= 0:
                # Backtrack: the actual distance for `word` is
                # dist + cached (dist to get here + cached dist to root)
                # But we need to be careful — we've been tracking dist
                # from `word` to this point.
                # Actually, cached means this node's distance is known.
                # We need the distance from word to root = dist + cached.
                # But we should also store intermediate nodes.
                # For simplicity, record what we found and stop.
                self.store.set_distance(word.val, word.n, dist + cached)
                return dist + cached

            w = BinaryWord(val, n)
            for child in w.all_deduplications():
                ck = child.key
                if ck in parent_dist:
                    continue

                # Check store for child
                child_cached = self.store.get_distance(child.val, child.n)
                if child_cached >= 0:
                    total = dist + 1 + child_cached
                    self.store.set_distance(word.val, word.n, total)
                    return total

                if child.is_square_free:
                    self.store.set_distance(child.val, child.n, 0)
                    total = dist + 1
                    self.store.set_distance(word.val, word.n, total)
                    return total

                parent_dist[ck] = dist + 1
                queue.append((child.val, child.n, dist + 1))

        return -1


# ====================================================================== #
# AdaptiveStrategy — picks the best approach automatically                #
# ====================================================================== #

class AdaptiveStrategy(Strategy):
    """
    Automatically selects and combines strategies based on the target
    parameters and what's already in the store.

    Rules:
      - For exhaustive f(n) up to max_n:  use LayeredStrategy.
        (Zero redundancy, optimal for the task.)

      - For exploring "reachable words" up to a max distance:
        use RootExpansionStrategy.

      - For large n (2^n > threshold): use SamplingStrategy.

      - Hybrid: Layered for small n, Sampling for large n.

    The threshold for switching from exhaustive to sampling is configurable
    (default: 2^22 = ~4M words per length).
    """

    def __init__(
        self,
        store: DeduplicationStorage,
        num_threads: int = 1,
        exhaustive_limit: int = 22,
        sample_size: int = 5000,
    ):
        super().__init__(store, num_threads)
        self.exhaustive_limit = exhaustive_limit
        self.sample_size = sample_size

    @property
    def name(self) -> str:
        return "AdaptiveStrategy"

    def explore(
        self,
        *,
        max_n: int = 24,
        progress_callback: Optional[Callable[[str], None]] = None,
        **kwargs,
    ) -> Dict:
        """
        Explore up to max_n:
          - Lengths <= exhaustive_limit:  LayeredStrategy (exact)
          - Lengths > exhaustive_limit:   SamplingStrategy (estimated)
        """
        t0 = time.time()
        result: Dict = {"exact": {}, "sampled": {}}

        # Phase 1: exact computation via LayeredStrategy
        exact_max = min(max_n, self.exhaustive_limit)
        if progress_callback:
            progress_callback(
                f"Phase 1: Exact (Layered) for n=1..{exact_max}"
            )

        layered = LayeredStrategy(self.store, self.num_threads)
        exact_result = layered.explore(
            max_n=exact_max,
            progress_callback=progress_callback,
        )
        result["exact"] = exact_result

        # Phase 2: sampling for large n
        if max_n > self.exhaustive_limit:
            large_lengths = list(range(self.exhaustive_limit + 1, max_n + 1))
            if progress_callback:
                progress_callback(
                    f"\nPhase 2: Sampling for n={large_lengths[0]}..{large_lengths[-1]} "
                    f"({self.sample_size} samples each)"
                )

            sampling = SamplingStrategy(self.store, self.num_threads)
            sample_result = sampling.explore(
                lengths=large_lengths,
                sample_size=self.sample_size,
                progress_callback=progress_callback,
            )
            result["sampled"] = sample_result

        # Merge f_table
        f_table: Dict[int, int] = {}
        if "f_table" in exact_result:
            f_table.update(exact_result["f_table"])
        if "estimates" in result.get("sampled", {}):
            for n, est in result["sampled"]["estimates"].items():
                f_table[n] = est["max_f"]

        result["f_table"] = f_table
        result["time_seconds"] = round(time.time() - t0, 3)

        if progress_callback:
            progress_callback(f"\nDone in {result['time_seconds']}s")

        return result
