"""
DeduplicationStorage — O(1) lookup, distance tracking, SQLite persistence.

Design for binary alphabet:
  For word length  n <= MAX_FLAT  (default 25), distances are stored in a flat
  bytearray of size 2^n, indexed directly by the word's integer value.
  This gives *truly* O(1) lookup and update — no hashing, no collision.

  The sentinel value 255 means "unexplored".  Distances 0..254 are stored
  directly.  (f(n)/n ≤ 2/5, so for n=25 the max distance is ~10; 254 is
  more than enough.)

  For n > MAX_FLAT a dict-based fallback is used.

Persistence:
  On save(), the flat arrays and sparse dict are serialized to SQLite.
  On load(), they are deserialized back.  The DB also stores metadata
  (explored lengths, timestamps) and supports queries by distance.

Thread safety:
  A threading.Lock protects every mutation.  Multiple reader threads can
  query concurrently with the GIL; writers acquire the lock.

Usage:
    >>> from tandem.storage import DeduplicationStorage
    >>> store = DeduplicationStorage("exploration.db")
    >>> store.set_distance(9, 5, dist=3)   # word val=9, length=5, distance=3
    >>> store.get_distance(9, 5)            # → 3
    >>> store.contains(9, 5)                # → True
    >>> store.words_at_distance(3, n=5)     # → [9, ...]
    >>> store.save()                        # persist to SQLite
"""


import json
import sqlite3
import threading
import time
from array import array
from pathlib import Path
from typing import Dict, Iterator, List, Optional, Set, Tuple


# Maximum word length for flat-array storage.
# n=25 → 2^25 = 33 554 432 bytes ≈ 32 MB per length — very feasible.
MAX_FLAT = 25

# Sentinel: unexplored
UNEXPLORED: int = 255


# ====================================================================== #
# RepeatLayer — compact flat storage of tandem repeats per length         #
# ====================================================================== #

class RepeatLayer:
    """
    Compact flat-buffer index of tandem-repeat positions for a length-n
    layer of the deduplication graph.

    For each word val in [0, 2^n), stores a byte string of alternating
    (position, period) pairs — 2 bytes per repeat. These are consumed by
    LayeredStrategy's incremental path to skip the O(n^2) scan on the
    next layer (since most repeats are inherited unchanged from the
    length-(n-1) prefix).

    Memory layout:
        offsets = array('I')  of size 2^n + 1
        data    = bytearray   (concatenation of per-val repeat bytes)

    For word val, its repeat block is

        data[offsets[val] : offsets[val + 1]]

    Compared to a Python `list` of 2^n `bytes` objects, this saves
    ~30 bytes of per-object overhead per entry (~120 MB at n=22).

    Entries must be appended in strictly increasing val order; `append()`
    relies on the previous call having written `offsets[val]`.
    """
    __slots__ = ("n", "offsets", "data")

    def __init__(
        self,
        n: int,
        *,
        offsets: Optional["array[int]"] = None,
        data: Optional[bytearray] = None,
    ):
        self.n = n
        if offsets is None:
            # Pre-sized zero-initialized offsets — faster than list + array()
            self.offsets = array("I", bytes(4 * ((1 << n) + 1)))
        else:
            self.offsets = offsets
        self.data = data if data is not None else bytearray()

    def append(self, val: int, buf: bytes) -> None:
        """
        Store repeats for val (must be called with val strictly increasing).
        """
        self.offsets[val] = len(self.data)
        if buf:
            self.data.extend(buf)
        self.offsets[val + 1] = len(self.data)

    def get(self, val: int) -> bytes:
        """Copy the repeat block for val as a bytes object."""
        start = self.offsets[val]
        end = self.offsets[val + 1]
        return bytes(self.data[start:end])

    def get_mv(self, val: int) -> memoryview:
        """Zero-copy memoryview of the repeat block for val."""
        start = self.offsets[val]
        end = self.offsets[val + 1]
        return memoryview(self.data)[start:end]

    def nbytes(self) -> int:
        """Approximate in-memory footprint in bytes."""
        return 4 * len(self.offsets) + len(self.data)

    def to_blobs(self) -> Tuple[bytes, bytes]:
        """Serialize to (offsets_blob, data_blob) for SQLite storage."""
        return self.offsets.tobytes(), bytes(self.data)

    @classmethod
    def from_blobs(
        cls, n: int, offsets_blob: bytes, data_blob: bytes,
    ) -> "RepeatLayer":
        offs: "array[int]" = array("I")
        offs.frombytes(offsets_blob)
        return cls(n, offsets=offs, data=bytearray(data_blob))

    @classmethod
    def from_chunks(
        cls,
        n: int,
        chunks: List[Tuple[int, int, "array[int]", bytearray]],
    ) -> "RepeatLayer":
        """
        Merge per-thread local chunks into a single global layer.

        Each chunk is (start, end, local_offsets, local_data) where
        local_offsets has size (end - start + 1) with values relative
        to the chunk's own data buffer.
        """
        total = 1 << n
        layer = cls(n)
        chunks_sorted = sorted(chunks, key=lambda c: c[0])
        for start, end, local_offsets, local_data in chunks_sorted:
            base = len(layer.data)
            layer.data.extend(local_data)
            size = end - start
            for i in range(size):
                layer.offsets[start + i] = local_offsets[i] + base
            # offsets[end] is written here; gets overwritten by the next
            # chunk's offsets[start] = base (same value) if any — the last
            # chunk's write provides offsets[total] = total data length.
            layer.offsets[end] = local_offsets[size] + base
        if chunks_sorted:
            layer.offsets[total] = len(layer.data)
        return layer


class DeduplicationStorage:
    """
    Hybrid flat-array + dict storage for the deduplication graph.

    For binary words of length n <= MAX_FLAT:
      self._flat[n] is a bytearray of size 2^n.
      _flat[n][val] = distance to nearest root (0..254) or UNEXPLORED (255).

    For length n > MAX_FLAT:
      self._sparse[(val, n)] = distance.

    All mutations are protected by self._lock.
    """

    def __init__(self, db_path: Optional[str] = None):
        """
        Args:
            db_path: path to SQLite database for persistence.
                     None = in-memory only, no persistence.
        """
        self.db_path = db_path
        self._lock = threading.Lock()

        # Flat arrays: length → bytearray
        self._flat: Dict[int, bytearray] = {}

        # Sparse dict for large lengths
        self._sparse: Dict[Tuple[int, int], int] = {}

        # Track which lengths are fully explored (all 2^n words visited)
        self._fully_explored: Set[int] = set()

        # f(n) cache:  length → max distance among explored words
        self._f_n: Dict[int, int] = {}

        # Tandem-repeat layers (lazy-loaded per length).
        # _repeats[n] holds an in-memory RepeatLayer; _repeats_dirty
        # tracks lengths that have been modified and need flushing.
        self._repeats: Dict[int, RepeatLayer] = {}
        self._repeats_dirty: Set[int] = set()

        # Load from DB if it exists
        if db_path and Path(db_path).exists():
            self._load_from_db()

    # ------------------------------------------------------------------ #
    # Core operations — O(1)                                               #
    # ------------------------------------------------------------------ #

    def _ensure_flat(self, n: int):
        """Allocate flat array for length n if not present."""
        if n not in self._flat:
            self._flat[n] = bytearray(b'\xff') * (1 << n)

    def get_flat_array(self, n: int) -> bytearray:
        """
        Return the raw flat bytearray for length n.

        For use in tight loops that need direct array access without
        per-call overhead.  The caller can read arr[val] directly;
        UNEXPLORED (0xff / 255) means not yet set.

        The returned object is the live array — mutations are visible
        immediately.  Caller must hold the lock for writes.
        """
        self._ensure_flat(n)
        return self._flat[n]

    def contains(self, val: int, n: int) -> bool:
        """Check if word (val, n) has been explored.  O(1)."""
        if n <= MAX_FLAT:
            arr = self._flat.get(n)
            if arr is None:
                return False
            return arr[val] != UNEXPLORED
        return (val, n) in self._sparse

    def get_distance(self, val: int, n: int) -> int:
        """
        Get stored distance for word (val, n).
        Returns the distance (>= 0) or -1 if unexplored.  O(1).
        """
        if n <= MAX_FLAT:
            arr = self._flat.get(n)
            if arr is None:
                return -1
            d = arr[val]
            return -1 if d == UNEXPLORED else d
        return self._sparse.get((val, n), -1)

    def set_distance(self, val: int, n: int, dist: int) -> bool:
        """
        Store distance for word (val, n).
        Only writes if the word is unexplored or the new distance is shorter.
        Returns True if the value was actually updated.

        Thread-safe (acquires lock).
        """
        with self._lock:
            if n <= MAX_FLAT:
                self._ensure_flat(n)
                arr = self._flat[n]
                old = arr[val]
                if old == UNEXPLORED or dist < old:
                    arr[val] = dist
                    # Update f(n) cache
                    if n not in self._f_n or dist > self._f_n[n]:
                        self._f_n[n] = dist
                    return True
                return False
            else:
                key = (val, n)
                old = self._sparse.get(key, -1)
                if old == -1 or dist < old:
                    self._sparse[key] = dist
                    if n not in self._f_n or dist > self._f_n[n]:
                        self._f_n[n] = dist
                    return True
                return False

    def set_distance_batch(self, entries: List[Tuple[int, int, int]]):
        """
        Batch-update distances.  entries = [(val, n, dist), ...].
        Acquires lock once for the entire batch.
        """
        with self._lock:
            for val, n, dist in entries:
                if n <= MAX_FLAT:
                    self._ensure_flat(n)
                    arr = self._flat[n]
                    old = arr[val]
                    if old == UNEXPLORED or dist < old:
                        arr[val] = dist
                        if n not in self._f_n or dist > self._f_n[n]:
                            self._f_n[n] = dist
                else:
                    key = (val, n)
                    old = self._sparse.get(key, -1)
                    if old == -1 or dist < old:
                        self._sparse[key] = dist
                        if n not in self._f_n or dist > self._f_n[n]:
                            self._f_n[n] = dist

    def mark_fully_explored(self, n: int):
        """Mark length n as fully explored (all 2^n words have distances)."""
        with self._lock:
            self._fully_explored.add(n)

    def is_fully_explored(self, n: int) -> bool:
        return n in self._fully_explored

    # ------------------------------------------------------------------ #
    # Queries                                                              #
    # ------------------------------------------------------------------ #

    def words_at_distance(self, dist: int, n: int) -> List[int]:
        """
        Return all word values of length n with the given distance.
        For n <= MAX_FLAT this scans the flat array; still fast for small n.
        """
        results = []
        if n <= MAX_FLAT:
            arr = self._flat.get(n)
            if arr is None:
                return results
            for v in range(1 << n):
                if arr[v] == dist:
                    results.append(v)
        else:
            for (v, ln), d in self._sparse.items():
                if ln == n and d == dist:
                    results.append(v)
        return results

    def f(self, n: int) -> int:
        """
        f(n) = max { distance(s) : |s| = n, s explored }.
        Returns -1 if no words of length n have been explored.
        """
        return self._f_n.get(n, -1)

    def f_table(self) -> Dict[int, int]:
        """Return {n: f(n)} for all explored lengths."""
        return dict(self._f_n)

    def count_explored(self, n: int) -> int:
        """Number of explored words of length n."""
        if n <= MAX_FLAT:
            arr = self._flat.get(n)
            if arr is None:
                return 0
            count = 0
            for v in range(1 << n):
                if arr[v] != UNEXPLORED:
                    count += 1
            return count
        return sum(1 for (_, ln) in self._sparse if ln == n)

    def explored_entries(self, n: int) -> Iterator[Tuple[int, int]]:
        """Yield (val, distance) for all explored words of length n."""
        if n <= MAX_FLAT:
            arr = self._flat.get(n)
            if arr is None:
                return
            for v in range(1 << n):
                d = arr[v]
                if d != UNEXPLORED:
                    yield v, d
        else:
            for (v, ln), d in self._sparse.items():
                if ln == n:
                    yield v, d

    def distance_histogram(self, n: int) -> Dict[int, int]:
        """
        {distance: count} for all explored words of length n.
        Useful for understanding the distribution.
        """
        hist: Dict[int, int] = {}
        for _, d in self.explored_entries(n):
            hist[d] = hist.get(d, 0) + 1
        return hist

    def statistics(self) -> Dict:
        """Summary statistics of the storage."""
        flat_lengths = sorted(self._flat.keys())
        total = 0
        for n in flat_lengths:
            total += self.count_explored(n)
        total += sum(1 for _ in self._sparse)

        return {
            "flat_lengths": flat_lengths,
            "sparse_count": len(self._sparse),
            "total_explored": total,
            "fully_explored": sorted(self._fully_explored),
            "f_table": dict(self._f_n),
        }

    # ------------------------------------------------------------------ #
    # Tandem-repeat layers (cached per length)                             #
    # ------------------------------------------------------------------ #

    def has_repeat_layer(self, n: int) -> bool:
        """Return True if a repeat layer for length n exists in memory or DB."""
        if n in self._repeats:
            return True
        if self.db_path is None or not Path(self.db_path).exists():
            return False
        conn = sqlite3.connect(self.db_path)
        try:
            conn.execute(
                "CREATE TABLE IF NOT EXISTS repeats ("
                "length INTEGER PRIMARY KEY, "
                "offsets_blob BLOB NOT NULL, "
                "data_blob BLOB NOT NULL)"
            )
            row = conn.execute(
                "SELECT 1 FROM repeats WHERE length = ?", (n,),
            ).fetchone()
        finally:
            conn.close()
        return row is not None

    def get_repeat_layer(self, n: int) -> Optional[RepeatLayer]:
        """
        Return the repeat layer for length n, lazily loading from SQLite
        if it's not yet in memory. Returns None if no such layer exists.
        """
        if n in self._repeats:
            return self._repeats[n]
        if self.db_path is None or not Path(self.db_path).exists():
            return None
        conn = sqlite3.connect(self.db_path)
        try:
            conn.execute(
                "CREATE TABLE IF NOT EXISTS repeats ("
                "length INTEGER PRIMARY KEY, "
                "offsets_blob BLOB NOT NULL, "
                "data_blob BLOB NOT NULL)"
            )
            row = conn.execute(
                "SELECT offsets_blob, data_blob FROM repeats WHERE length = ?",
                (n,),
            ).fetchone()
        finally:
            conn.close()
        if row is None:
            return None
        layer = RepeatLayer.from_blobs(n, row[0], row[1])
        with self._lock:
            self._repeats[n] = layer
        return layer

    def set_repeat_layer(self, n: int, layer: RepeatLayer) -> None:
        """Store a repeat layer in memory and mark it as needing persistence."""
        with self._lock:
            self._repeats[n] = layer
            self._repeats_dirty.add(n)

    def drop_repeat_layer(self, n: int) -> None:
        """
        Release the in-memory copy of the repeat layer for length n.
        Any pending unsaved changes are lost — callers should flush first.
        """
        with self._lock:
            self._repeats.pop(n, None)
            self._repeats_dirty.discard(n)

    def save_repeat_layer(self, n: int) -> None:
        """
        Flush the repeat layer for length n to the database.
        No-op if there is no in-memory layer, it isn't dirty, or db_path is None.
        """
        if self.db_path is None:
            return
        with self._lock:
            layer = self._repeats.get(n)
            if layer is None or n not in self._repeats_dirty:
                return
            offsets_blob, data_blob = layer.to_blobs()

        conn = sqlite3.connect(self.db_path)
        conn.execute("PRAGMA journal_mode=WAL")
        conn.execute("PRAGMA synchronous=NORMAL")
        try:
            conn.execute(
                "CREATE TABLE IF NOT EXISTS repeats ("
                "length INTEGER PRIMARY KEY, "
                "offsets_blob BLOB NOT NULL, "
                "data_blob BLOB NOT NULL)"
            )
            conn.execute(
                "INSERT OR REPLACE INTO repeats "
                "(length, offsets_blob, data_blob) VALUES (?, ?, ?)",
                (n, offsets_blob, data_blob),
            )
            conn.commit()
        finally:
            conn.close()

        with self._lock:
            self._repeats_dirty.discard(n)

    def save_layer(self, n: int) -> None:
        """
        Persist everything needed for length n to the database in one
        transaction: the flat distance array, the repeat layer (if any,
        and if dirty), and the fully-explored / f(n) metadata.

        Called per-n by LayeredStrategy so that a crash mid-run never
        loses a full layer's worth of work, and so that memory for a
        completed layer's repeats can be released immediately after.
        """
        if self.db_path is None:
            return

        conn = sqlite3.connect(self.db_path)
        conn.execute("PRAGMA journal_mode=WAL")
        conn.execute("PRAGMA synchronous=NORMAL")
        conn.executescript("""
            CREATE TABLE IF NOT EXISTS flat_arrays (
                length      INTEGER PRIMARY KEY,
                data        BLOB NOT NULL
            );
            CREATE TABLE IF NOT EXISTS repeats (
                length         INTEGER PRIMARY KEY,
                offsets_blob   BLOB NOT NULL,
                data_blob      BLOB NOT NULL
            );
            CREATE TABLE IF NOT EXISTS metadata (
                key   TEXT PRIMARY KEY,
                value TEXT NOT NULL
            );
        """)

        with self._lock:
            arr = self._flat.get(n)
            if arr is not None:
                conn.execute(
                    "INSERT OR REPLACE INTO flat_arrays (length, data) VALUES (?, ?)",
                    (n, bytes(arr)),
                )

            if n in self._repeats and n in self._repeats_dirty:
                offsets_blob, data_blob = self._repeats[n].to_blobs()
                conn.execute(
                    "INSERT OR REPLACE INTO repeats "
                    "(length, offsets_blob, data_blob) VALUES (?, ?, ?)",
                    (n, offsets_blob, data_blob),
                )
                self._repeats_dirty.discard(n)

            meta = {
                "fully_explored": list(self._fully_explored),
                "f_table": self._f_n,
                "saved_at": time.time(),
            }
            conn.execute(
                "INSERT OR REPLACE INTO metadata (key, value) VALUES (?, ?)",
                ("state", json.dumps(meta)),
            )

        conn.commit()
        conn.close()

    # ------------------------------------------------------------------ #
    # SQLite persistence                                                   #
    # ------------------------------------------------------------------ #

    def save(self):
        """Persist the full state to SQLite."""
        if self.db_path is None:
            return

        conn = sqlite3.connect(self.db_path)
        conn.execute("PRAGMA journal_mode=WAL")
        conn.execute("PRAGMA synchronous=NORMAL")

        conn.executescript("""
            CREATE TABLE IF NOT EXISTS flat_arrays (
                length      INTEGER PRIMARY KEY,
                data        BLOB NOT NULL
            );
            CREATE TABLE IF NOT EXISTS sparse (
                val         INTEGER NOT NULL,
                length      INTEGER NOT NULL,
                distance    INTEGER NOT NULL,
                PRIMARY KEY (val, length)
            );
            CREATE TABLE IF NOT EXISTS repeats (
                length         INTEGER PRIMARY KEY,
                offsets_blob   BLOB NOT NULL,
                data_blob      BLOB NOT NULL
            );
            CREATE TABLE IF NOT EXISTS metadata (
                key   TEXT PRIMARY KEY,
                value TEXT NOT NULL
            );
            CREATE INDEX IF NOT EXISTS idx_sparse_dist
                ON sparse(distance, length);
        """)

        with self._lock:
            # Save flat arrays
            for n, arr in self._flat.items():
                conn.execute(
                    "INSERT OR REPLACE INTO flat_arrays (length, data) VALUES (?, ?)",
                    (n, bytes(arr)),
                )

            # Save sparse entries
            conn.execute("DELETE FROM sparse")
            conn.executemany(
                "INSERT INTO sparse (val, length, distance) VALUES (?, ?, ?)",
                [(v, ln, d) for (v, ln), d in self._sparse.items()],
            )

            # Flush any dirty repeat layers
            if self._repeats_dirty:
                for n in list(self._repeats_dirty):
                    layer = self._repeats.get(n)
                    if layer is None:
                        continue
                    offsets_blob, data_blob = layer.to_blobs()
                    conn.execute(
                        "INSERT OR REPLACE INTO repeats "
                        "(length, offsets_blob, data_blob) VALUES (?, ?, ?)",
                        (n, offsets_blob, data_blob),
                    )
                self._repeats_dirty.clear()

            # Save metadata
            meta = {
                "fully_explored": list(self._fully_explored),
                "f_table": self._f_n,
                "saved_at": time.time(),
            }
            conn.execute(
                "INSERT OR REPLACE INTO metadata (key, value) VALUES (?, ?)",
                ("state", json.dumps(meta)),
            )

        conn.commit()
        conn.close()

    def _load_from_db(self):
        """Load state from SQLite."""
        assert self.db_path is not None
        conn = sqlite3.connect(self.db_path)
        conn.row_factory = sqlite3.Row

        # Load flat arrays
        for row in conn.execute("SELECT length, data FROM flat_arrays"):
            n = row["length"]
            self._flat[n] = bytearray(row["data"])

        # Load sparse entries
        for row in conn.execute("SELECT val, length, distance FROM sparse"):
            self._sparse[(row["val"], row["length"])] = row["distance"]

        # Load metadata
        row = conn.execute(
            "SELECT value FROM metadata WHERE key = 'state'"
        ).fetchone()
        if row:
            meta = json.loads(row["value"])
            self._fully_explored = set(meta.get("fully_explored", []))
            self._f_n = {int(k): v for k, v in meta.get("f_table", {}).items()}

        conn.close()

        # Rebuild f_n from flat arrays if not in metadata
        if not self._f_n:
            for n, arr in self._flat.items():
                max_d = -1
                for v in range(len(arr)):
                    if arr[v] != UNEXPLORED and arr[v] > max_d:
                        max_d = arr[v]
                if max_d >= 0:
                    self._f_n[n] = max_d

    def close(self):
        """Save and release resources."""
        self.save()

    def __enter__(self):
        return self

    def __exit__(self, *args):
        self.close()
