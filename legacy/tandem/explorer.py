"""
ParallelExplorer — Multi-threaded discovery of deduplication distances.

Splits the set of words of length n into chunks and farms them out to a
thread pool.  Each thread runs BFS independently; all threads share the
same DeduplicationStorage (which is thread-safe).

Because BFS for one word often discovers distances for many intermediate
words, later BFS calls benefit from cached results.  To maximize this
effect, we process words in a single shared pass rather than isolated
batches.

Usage:
    >>> from tandem.storage import DeduplicationStorage
    >>> from tandem.graph import DeduplicationGraph
    >>> from tandem.explorer import ParallelExplorer
    >>> store = DeduplicationStorage("exploration.db")
    >>> graph = DeduplicationGraph(store)
    >>> explorer = ParallelExplorer(graph, num_threads=8)
    >>> result = explorer.explore_length(16)
    >>> explorer.explore_range(1, 20)
    >>> store.save()

Implementation notes:
  - Uses concurrent.futures.ThreadPoolExecutor.
  - The GIL limits true parallelism for CPU-bound Python, but since most
    time is spent in BFS with dict/list operations, the GIL interleaving
    still gives a moderate speedup (threads yield at allocation points).
  - For maximum performance, compile BinaryWord operations with Cython
    or wrap in C later — the architecture is designed for that.
  - The chunk_size parameter controls granularity: smaller chunks = more
    overhead but better load balancing.
"""


import os
import time
from concurrent.futures import ThreadPoolExecutor, as_completed
from typing import Callable, Dict, List, Optional, Tuple

from tandem.binary import BinaryWord
from tandem.graph import DeduplicationGraph
from tandem.storage import DeduplicationStorage


class ParallelExplorer:
    """
    Multi-threaded exploration of the deduplication graph.

    Attributes:
        graph:        shared DeduplicationGraph (its store is thread-safe)
        num_threads:  number of worker threads
    """

    def __init__(
        self,
        graph: DeduplicationGraph,
        num_threads: Optional[int] = None,
    ):
        self.graph = graph
        self.store = graph.store
        self.num_threads = num_threads or max(1, os.cpu_count() or 4)

    # ------------------------------------------------------------------ #
    # Explore a single length                                              #
    # ------------------------------------------------------------------ #

    def explore_length(
        self,
        n: int,
        chunk_size: int = 256,
        progress_callback: Optional[Callable[[int, int], None]] = None,
    ) -> Dict:
        """
        Compute f(s) for every binary word of length n, using multiple threads.

        Returns same dict as DeduplicationGraph.explore_length().
        """
        if self.store.is_fully_explored(n):
            hist = self.store.distance_histogram(n)
            return {
                "n": n,
                "f_n": max(hist.keys()) if hist else 0,
                "count": 1 << n,
                "histogram": hist,
            }

        total = 1 << n
        # Build list of chunks: [(start_val, end_val), ...]
        chunks = []
        for start in range(0, total, chunk_size):
            end = min(start + chunk_size, total)
            chunks.append((start, end))

        t0 = time.time()
        explored = [0]  # mutable counter for callback

        def _process_chunk(start: int, end: int) -> int:
            """Process words val in [start, end). Returns max distance found."""
            local_max = 0
            for val in range(start, end):
                if self.store.contains(val, n):
                    d = self.store.get_distance(val, n)
                else:
                    w = BinaryWord(val, n)
                    d, _ = self.graph.bfs_to_root(w)
                if d > local_max:
                    local_max = d
            return local_max

        f_n = 0

        with ThreadPoolExecutor(max_workers=self.num_threads) as pool:
            futures = {
                pool.submit(_process_chunk, s, e): (s, e)
                for s, e in chunks
            }

            for future in as_completed(futures):
                chunk_max = future.result()
                f_n = max(f_n, chunk_max)
                s, e = futures[future]
                explored[0] += e - s
                if progress_callback:
                    progress_callback(explored[0], total)

        self.store.mark_fully_explored(n)
        elapsed = time.time() - t0

        hist = self.store.distance_histogram(n)
        return {
            "n": n,
            "f_n": f_n,
            "count": total,
            "histogram": hist,
            "time_seconds": round(elapsed, 3),
            "threads": self.num_threads,
        }

    # ------------------------------------------------------------------ #
    # Explore a range of lengths                                           #
    # ------------------------------------------------------------------ #

    def explore_range(
        self,
        min_n: int,
        max_n: int,
        progress_callback: Optional[Callable[[str], None]] = None,
    ) -> Dict[int, int]:
        """
        Compute f(n) for n = min_n, ..., max_n.
        Returns {n: f(n)}.
        """
        table: Dict[int, int] = {}
        for n in range(min_n, max_n + 1):
            if progress_callback:
                progress_callback(f"n={n} ({1 << n} words, {self.num_threads} threads)")

            result = self.explore_length(n)
            table[n] = result["f_n"]

            if progress_callback:
                progress_callback(
                    f"  f({n}) = {result['f_n']}  "
                    f"[{result.get('time_seconds', '?')}s]"
                )
        return table

    # ------------------------------------------------------------------ #
    # Targeted exploration                                                 #
    # ------------------------------------------------------------------ #

    def explore_words(
        self,
        words: List[BinaryWord],
        chunk_size: int = 64,
    ) -> Dict[Tuple[int, int], int]:
        """
        Compute f(s) for a specific list of words, in parallel.
        Returns {(val, n): distance}.
        """
        results: Dict[Tuple[int, int], int] = {}

        def _process_batch(batch: List[BinaryWord]) -> List[Tuple[Tuple[int, int], int]]:
            out = []
            for w in batch:
                if self.store.contains(w.val, w.n):
                    d = self.store.get_distance(w.val, w.n)
                else:
                    d, _ = self.graph.bfs_to_root(w)
                out.append((w.key, d))
            return out

        # Split into chunks
        chunks = [
            words[i:i + chunk_size]
            for i in range(0, len(words), chunk_size)
        ]

        with ThreadPoolExecutor(max_workers=self.num_threads) as pool:
            futures = [pool.submit(_process_batch, chunk) for chunk in chunks]
            for future in as_completed(futures):
                for key, dist in future.result():
                    results[key] = dist

        return results

    # ------------------------------------------------------------------ #
    # Explore from roots (duplication direction)                           #
    # ------------------------------------------------------------------ #

    def explore_from_roots_parallel(
        self,
        max_length: int,
        progress_callback: Optional[Callable[[str], None]] = None,
    ) -> Dict:
        """
        BFS from roots using duplication, parallelized by distance layer.

        At each distance d, all words at distance d are expanded in parallel,
        producing the set at distance d+1.
        """
        from tandem.binary import BINARY_ROOT_SET

        t0 = time.time()

        # Seed roots
        current_layer: List[BinaryWord] = []
        for val, n in BINARY_ROOT_SET:
            if n <= max_length:
                self.store.set_distance(val, n, 0)
                current_layer.append(BinaryWord(val, n))

        by_distance: Dict[int, int] = {0: len(current_layer)}
        dist = 0

        while current_layer:
            dist += 1
            if progress_callback:
                progress_callback(f"Distance {dist}: expanding {len(current_layer)} words...")

            next_layer: List[BinaryWord] = []

            def _expand(words: List[BinaryWord]) -> List[BinaryWord]:
                local_new = []
                for w in words:
                    for dup in w.all_duplications(max_len=max_length):
                        if not self.store.contains(dup.val, dup.n):
                            if self.store.set_distance(dup.val, dup.n, dist):
                                local_new.append(dup)
                return local_new

            chunk_size = max(1, len(current_layer) // self.num_threads)
            chunks = [
                current_layer[i:i + chunk_size]
                for i in range(0, len(current_layer), chunk_size)
            ]

            with ThreadPoolExecutor(max_workers=self.num_threads) as pool:
                futures = [pool.submit(_expand, chunk) for chunk in chunks]
                for future in as_completed(futures):
                    next_layer.extend(future.result())

            by_distance[dist] = len(next_layer)
            current_layer = next_layer

        elapsed = time.time() - t0
        return {
            "by_distance": by_distance,
            "max_length": max_length,
            "time_seconds": round(elapsed, 3),
        }
