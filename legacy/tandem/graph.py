"""
DeduplicationGraph — BFS exploration of the tandem deduplication relation.

The deduplication graph G has:
  Vertices:  binary words (represented as (val, length) pairs)
  Edges:     w → w'  if w' is obtained from w by removing one copy of a
             tandem repeat (i.e., a single deduplication step)

The key quantity is  f(s) = min steps from s to any square-free root.
Since every edge reduces word length by at least 1, the graph is a DAG
per length layer, and BFS from s through shorter words always terminates.

This module provides:
  - bfs_to_root(word):        find f(s) and the shortest path
  - explore_length(n):        compute f(s) for every binary word of length n
  - explore_up_to(max_n):     compute f(n) table for n = 1..max_n
  - compute_f_n_m(n, m):      f(n,m) for upper-bound computation (Claim 9)
  - normal_deduplication(w):  the normal (greedy leftmost-shortest) process

All results are stored in a DeduplicationStorage instance for persistence
and O(1) re-lookup.

Usage:
    >>> from tandem.storage import DeduplicationStorage
    >>> from tandem.graph import DeduplicationGraph
    >>> store = DeduplicationStorage("exploration.db")
    >>> graph = DeduplicationGraph(store)
    >>> dist, path = graph.bfs_to_root(BinaryWord.from_str("00110011"))
    >>> result = graph.explore_length(12)
"""


from collections import deque
from typing import Callable, Dict, List, Optional, Set, Tuple

from tandem.binary import BinaryWord, BINARY_ROOT_SET
from tandem.storage import DeduplicationStorage


class DeduplicationGraph:
    """
    BFS-based exploration of the binary deduplication graph.

    All discovered distances are written to self.store, so repeated
    queries for the same word are O(1).
    """

    def __init__(self, store: DeduplicationStorage):
        self.store = store

    # ------------------------------------------------------------------ #
    # Single-word BFS                                                      #
    # ------------------------------------------------------------------ #

    def bfs_to_root(self, word: BinaryWord) -> Tuple[int, List[BinaryWord]]:
        """
        BFS from `word` toward square-free roots.

        Returns (distance, path) where:
          path[0] = word
          path[-1] = a square-free root
          distance = len(path) - 1

        Stores all discovered words+distances in self.store.
        """
        # Check cache first
        cached = self.store.get_distance(word.val, word.n)
        if cached >= 0:
            # Reconstruct path via greedy descent
            path = self._reconstruct_path(word)
            return cached, path

        if word.is_square_free:
            self.store.set_distance(word.val, word.n, 0)
            return 0, [word]

        # BFS
        # parent_map: key → parent_key   (for path reconstruction)
        queue: deque[Tuple[int, int, int]] = deque()  # (val, n, dist)
        parent_map: Dict[Tuple[int, int], Tuple[int, int]] = {}

        start_key = word.key
        queue.append((word.val, word.n, 0))
        visited: Set[Tuple[int, int]] = {start_key}

        found_key: Optional[Tuple[int, int]] = None
        found_dist = -1

        while queue:
            val, n, dist = queue.popleft()
            current = BinaryWord(val, n)

            for child in current.all_deduplications():
                ck = child.key
                if ck in visited:
                    continue
                visited.add(ck)
                parent_map[ck] = (val, n)

                if child.is_square_free:
                    found_key = ck
                    found_dist = dist + 1
                    break

                queue.append((child.val, child.n, dist + 1))

            if found_key is not None:
                break

        if found_key is None:
            return -1, []

        # Reconstruct path via parent_map
        path_keys: List[Tuple[int, int]] = []
        k = found_key
        while k != start_key:
            path_keys.append(k)
            k = parent_map[k]
        path_keys.append(start_key)
        path_keys.reverse()

        # Store all distances
        for i, (v, ln) in enumerate(path_keys):
            d = found_dist - (len(path_keys) - 1 - i)
            self.store.set_distance(v, ln, d)

        path = [BinaryWord(v, ln) for v, ln in path_keys]
        return found_dist, path

    def _reconstruct_path(self, word: BinaryWord) -> List[BinaryWord]:
        """
        Reconstruct a shortest path from word to a root using stored
        distances: at each step pick a child whose stored distance is
        exactly one less.
        """
        path = [word]
        current = word
        while True:
            d = self.store.get_distance(current.val, current.n)
            if d <= 0:
                break
            # Find a child with distance d-1
            found = False
            for child in current.all_deduplications():
                cd = self.store.get_distance(child.val, child.n)
                if cd == d - 1:
                    path.append(child)
                    current = child
                    found = True
                    break
            if not found:
                break
        return path

    # ------------------------------------------------------------------ #
    # Explore all words of a given length                                  #
    # ------------------------------------------------------------------ #

    def explore_length(
        self,
        n: int,
        progress_callback: Optional[Callable[[int, int], None]] = None,
    ) -> Dict:
        """
        Compute f(s) for every binary word of length n.
        Stores all results.

        Returns:
            {
                "n": n,
                "f_n": <max distance>,
                "count": 2^n,
                "histogram": {distance: count},
            }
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
        f_n = 0
        explored = 0

        for val in range(total):
            if self.store.contains(val, n):
                d = self.store.get_distance(val, n)
            else:
                w = BinaryWord(val, n)
                d, _ = self.bfs_to_root(w)
            f_n = max(f_n, d)
            explored += 1
            if progress_callback and explored % 500 == 0:
                progress_callback(explored, total)

        self.store.mark_fully_explored(n)

        hist = self.store.distance_histogram(n)
        return {
            "n": n,
            "f_n": f_n,
            "count": total,
            "histogram": hist,
        }

    def explore_up_to(
        self,
        max_n: int,
        progress_callback: Optional[Callable[[str], None]] = None,
    ) -> Dict[int, int]:
        """
        Compute f(n) for n = 1, 2, ..., max_n.
        Returns {n: f(n)}.
        """
        table: Dict[int, int] = {}
        for n in range(1, max_n + 1):
            if progress_callback:
                progress_callback(f"Exploring n={n} ({1 << n} words)...")
            result = self.explore_length(n)
            table[n] = result["f_n"]
        return table

    # ------------------------------------------------------------------ #
    # f(n, m) — key quantity for upper bound (Claim 9)                     #
    # ------------------------------------------------------------------ #

    def compute_f_n_m(self, n: int, m: int) -> int:
        """
        f(n, m): the minimum t such that every binary word of length n can
        be reduced to length <= m in at most t deduplication steps.

        Upper bound:  c₂ ≤ f(n, m) / (n - m)   (Claim 9).

        This does BFS from each word until reaching length <= m.
        """
        worst = 0
        for val in range(1 << n):
            w = BinaryWord(val, n)
            d = self._bfs_to_length(w, m)
            worst = max(worst, d)
        return worst

    def _bfs_to_length(self, word: BinaryWord, target_len: int) -> int:
        """BFS from word until we reach length <= target_len."""
        if word.n <= target_len:
            return 0

        queue: deque[Tuple[int, int, int]] = deque()
        visited: Set[Tuple[int, int]] = set()

        queue.append((word.val, word.n, 0))
        visited.add(word.key)

        while queue:
            val, n, dist = queue.popleft()
            w = BinaryWord(val, n)

            for child in w.all_deduplications():
                ck = child.key
                if ck in visited:
                    continue
                visited.add(ck)

                if child.n <= target_len:
                    return dist + 1

                queue.append((child.val, child.n, dist + 1))

        return -1

    # ------------------------------------------------------------------ #
    # Normal deduplication (Definition 7, Alon et al.)                     #
    # ------------------------------------------------------------------ #

    def normal_deduplication(self, word: BinaryWord) -> Tuple[int, List[BinaryWord]]:
        """
        Normal deduplication process (Definition 7):
        At each step, remove the leftmost tandem repeat of minimum period.

        Returns (steps, path).

        This is NOT necessarily optimal (shortest), but Claim 8 shows
        it uniquely encodes the deduplication process, which is used in
        the counting lower bound (Theorem 6).
        """
        path = [word]
        current = word

        while not current.is_square_free:
            repeats = current.tandem_repeats()
            if not repeats:
                break

            # Leftmost repeat of minimum period
            min_period = min(p for _, p in repeats)
            best_pos = min(i for i, p in repeats if p == min_period)

            current = current.deduplicate(best_pos, min_period)
            path.append(current)

        return len(path) - 1, path

    # ------------------------------------------------------------------ #
    # Explore from roots upward (duplication direction)                    #
    # ------------------------------------------------------------------ #

    def explore_from_roots(
        self,
        max_length: int,
        max_steps: Optional[int] = None,
    ) -> Dict:
        """
        BFS from all binary roots, applying tandem duplications to generate
        longer words.  This builds the graph in the forward (duplication)
        direction and guarantees that every discovered distance is exact.

        Returns summary dict.
        """
        queue: deque[Tuple[int, int, int]] = deque()  # (val, n, dist)
        by_distance: Dict[int, int] = {}

        # Seed with all roots
        for val, n in BINARY_ROOT_SET:
            if n <= max_length:
                if not self.store.contains(val, n):
                    self.store.set_distance(val, n, 0)
                    queue.append((val, n, 0))
                    by_distance[0] = by_distance.get(0, 0) + 1

        total = len(queue)
        while queue:
            val, n, dist = queue.popleft()
            if max_steps is not None and dist >= max_steps:
                continue

            w = BinaryWord(val, n)
            for dup in w.all_duplications(max_len=max_length):
                if not self.store.contains(dup.val, dup.n):
                    new_dist = dist + 1
                    self.store.set_distance(dup.val, dup.n, new_dist)
                    queue.append((dup.val, dup.n, new_dist))
                    total += 1
                    by_distance[new_dist] = by_distance.get(new_dist, 0) + 1

        return {
            "total_explored": total,
            "by_distance": by_distance,
            "max_length": max_length,
        }
