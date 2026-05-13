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
import mmap
import os
import sqlite3
import struct
import tempfile
import threading
import time
from array import array
from pathlib import Path
from typing import Dict, Iterator, List, Optional, Set, Tuple, Union


# Maximum word length for flat-array storage.
# n=25 → 2^25 = 33 554 432 bytes ≈ 32 MB per length — very feasible.
MAX_FLAT = 25

# Sentinel: unexplored
UNEXPLORED: int = 255


# Maximum size of a single SQLite BLOB we'll write.  Python's bundled
# sqlite3 is compiled with SQLITE_MAX_LENGTH = 1,000,000,000 bytes — a
# hard cap that setlimit() silently clamps to.  For very large repeat
# layers (n >= ~22) the packed data easily exceeds this, so we split
# blobs into chunks of this size and store them across multiple rows.
# 128 MB leaves plenty of headroom under the 1 GB ceiling.
REPEAT_CHUNK_SIZE: int = 128 * 1024 * 1024

# Row kinds inside the repeats_chunks table
_KIND_OFFSETS: int = 0
_KIND_DATA: int = 1

# Width of each entry in the RepeatLayer offsets array.  We use
# `array('Q')` (unsigned long long, 8 bytes) so the total packed
# repeat-data length can exceed 4 GB — which it does for n >= ~23.
# Also serialized into the `repeats` metadata row so we can detect
# databases written with a different offset width and drop them.
_OFFSET_TYPECODE: str = "Q"
_OFFSET_ITEMSIZE: int = 8

# Maximum in-memory layer size before switching to disk-backed storage.
# Layers larger than this are written to temporary files and accessed via
# mmap, so physical RAM stays bounded regardless of layer size.
# Empirically the layer for length n occupies roughly (2n+2)*2^n bytes;
# 4 GB puts the crossover at n≈27.
MAX_INMEMORY_LAYER_BYTES: int = 4 * 1024 * 1024 * 1024

# Struct for reading 8-byte little-endian offsets from an mmap.
_Q_STRUCT = struct.Struct("<Q")


def _estimated_layer_bytes(n: int) -> int:
    """Estimate the total size of a RepeatLayer for word length n."""
    if n < 4:
        return 0
    per_word = 2 * n - 6  # empirical: exactly 2n-6 bytes/word for binary
    return (per_word + _OFFSET_ITEMSIZE) * (1 << n)


def _use_disk_layer(n: int) -> bool:
    """Return True if a repeat layer for length n should be disk-backed."""
    return _estimated_layer_bytes(n) > MAX_INMEMORY_LAYER_BYTES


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
            self.offsets = array(
                _OFFSET_TYPECODE,
                bytes(_OFFSET_ITEMSIZE * ((1 << n) + 1)),
            )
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
        return _OFFSET_ITEMSIZE * len(self.offsets) + len(self.data)

    def to_blobs(self) -> Tuple[bytes, bytes]:
        """Serialize to (offsets_blob, data_blob) for SQLite storage."""
        return self.offsets.tobytes(), bytes(self.data)

    @classmethod
    def from_blobs(
        cls, n: int, offsets_blob: bytes, data_blob: bytes,
    ) -> "RepeatLayer":
        offs: "array[int]" = array(_OFFSET_TYPECODE)
        offs.frombytes(offsets_blob)
        return cls(n, offsets=offs, data=bytearray(data_blob))

    @classmethod
    def from_chunks(
        cls,
        n: int,
        chunks: List[Optional[Tuple[int, int, "array[int]", bytearray]]],
    ) -> "RepeatLayer":
        """
        Merge per-thread local chunks into a single global layer.

        Each chunk is (start, end, local_offsets, local_data) where
        local_offsets has size (end - start + 1) with values relative
        to the chunk's own data buffer.

        This method *mutates* the input list, setting each entry to
        None as soon as the corresponding chunk has been copied into the
        final layer.  That releases the per-chunk data buffers one at a
        time, so peak memory stays at roughly (final_layer + one chunk)
        instead of (final_layer + all_chunks).  For multi-GB layers this
        is the difference between fitting in RAM and being OOM-killed.
        """
        total = 1 << n
        layer = cls(n)
        # Sort by start in-place (so we still mutate the caller's list).
        chunks.sort(key=lambda c: c[0] if c is not None else 0)
        for idx in range(len(chunks)):
            entry = chunks[idx]
            if entry is None:
                continue
            start, end, local_offsets, local_data = entry
            base = len(layer.data)
            layer.data.extend(local_data)
            size = end - start
            for i in range(size):
                layer.offsets[start + i] = local_offsets[i] + base
            # offsets[end] is written here; gets overwritten by the next
            # chunk's offsets[start] = base (same value) if any — the last
            # chunk's write provides offsets[total] = total data length.
            layer.offsets[end] = local_offsets[size] + base
            # Release this chunk's buffers NOW so memory can be reclaimed
            # before we grow the layer with the next chunk.
            chunks[idx] = None
            del entry, local_offsets, local_data
        if total > 0:
            layer.offsets[total] = len(layer.data)
        return layer


# ====================================================================== #
# DiskRepeatLayer — mmap-backed layer for very large n                    #
# ====================================================================== #

class DiskRepeatLayer:
    """
    Disk-backed variant of RepeatLayer for word lengths where the packed
    repeat data exceeds available RAM (n ≳ 27).

    Offsets and data live in temporary files that are memory-mapped via
    ``mmap``.  The OS kernel transparently pages in the portions that are
    actively accessed and evicts stale pages, so physical RAM usage stays
    bounded to the active working-set size (~hundreds of MB) regardless
    of how large the layer is on disk.

    During computation the access pattern is nearly sequential (parent
    val >> 1 increases monotonically), which the kernel prefetcher
    handles very well.

    The layer is **read-only** after construction.  To build one, use
    :class:`DiskRepeatLayerBuilder`.  Temp files are deleted when
    :meth:`close` is called (or the object is garbage-collected).
    """

    __slots__ = (
        "n", "_offsets_path", "_data_path",
        "_offsets_mm", "_data_mm", "_data_len",
    )

    def __init__(
        self,
        n: int,
        offsets_path: str,
        data_path: str,
        data_len: int,
    ):
        self.n = n
        self._offsets_path = offsets_path
        self._data_path = data_path
        self._data_len = data_len

        off_size = ((1 << n) + 1) * _OFFSET_ITEMSIZE
        off_fd = os.open(offsets_path, os.O_RDONLY)
        try:
            self._offsets_mm = mmap.mmap(
                off_fd, off_size, access=mmap.ACCESS_READ,
            )
        finally:
            os.close(off_fd)

        if data_len > 0:
            dat_fd = os.open(data_path, os.O_RDONLY)
            try:
                self._data_mm = mmap.mmap(
                    dat_fd, data_len, access=mmap.ACCESS_READ,
                )
            finally:
                os.close(dat_fd)
        else:
            self._data_mm = None

    # -- public interface (matches RepeatLayer) --

    def get(self, val: int) -> bytes:
        pos = val * _OFFSET_ITEMSIZE
        start = _Q_STRUCT.unpack_from(self._offsets_mm, pos)[0]
        end = _Q_STRUCT.unpack_from(self._offsets_mm, pos + _OFFSET_ITEMSIZE)[0]
        if start == end or self._data_mm is None:
            return b""
        return self._data_mm[start:end]

    def get_mv(self, val: int) -> bytes:
        # mmap slicing returns bytes (not memoryview), but the callers
        # only need a buffer-like object for extend() / len() checks.
        return self.get(val)

    def nbytes(self) -> int:
        """Approximate *disk* footprint in bytes."""
        return ((1 << self.n) + 1) * _OFFSET_ITEMSIZE + self._data_len

    # -- lifecycle --

    def close(self) -> None:
        if self._offsets_mm is not None:
            self._offsets_mm.close()
            self._offsets_mm = None
        if self._data_mm is not None:
            self._data_mm.close()
            self._data_mm = None
        for p in (self._offsets_path, self._data_path):
            try:
                os.unlink(p)
            except OSError:
                pass

    def __del__(self) -> None:
        self.close()


class DiskRepeatLayerBuilder:
    """
    Sequential writer that produces a :class:`DiskRepeatLayer`.

    Words **must** be appended in strictly increasing ``val`` order
    (val = 0, 1, 2, …).  Two convenience APIs:

    * :meth:`append` — one word at a time (used by rebuild path).
    * :meth:`write_chunk` — bulk-write a pre-computed chunk returned by
      ``_process_range_incremental`` (used by compute path).
    """

    __slots__ = (
        "n", "_offsets_f", "_data_f",
        "_offsets_path", "_data_path",
        "_data_pos", "_count",
    )

    def __init__(self, n: int, tmpdir: Optional[str] = None):
        self.n = n
        self._offsets_f = tempfile.NamedTemporaryFile(
            prefix=f"rpt_off_{n}_", dir=tmpdir, delete=False, mode="wb",
        )
        self._data_f = tempfile.NamedTemporaryFile(
            prefix=f"rpt_dat_{n}_", dir=tmpdir, delete=False, mode="wb",
        )
        self._offsets_path: str = self._offsets_f.name
        self._data_path: str = self._data_f.name
        self._data_pos: int = 0
        self._count: int = 0

    # -- per-word append (rebuild path) --

    def append(self, val: int, buf: bytes) -> None:
        self._offsets_f.write(_Q_STRUCT.pack(self._data_pos))
        if buf:
            self._data_f.write(buf)
            self._data_pos += len(buf)
        self._count += 1

    # -- bulk chunk write (compute path) --

    def write_chunk(
        self,
        start: int,
        end: int,
        local_offsets: "array[int]",
        local_data: bytearray,
    ) -> None:
        """Write a chunk [start, end) produced by _process_range_incremental."""
        base = self._data_pos
        size = end - start
        # Build adjusted offsets buffer and write in one go.
        adjusted = array(_OFFSET_TYPECODE, (
            local_offsets[i] + base for i in range(size)
        ))
        self._offsets_f.write(adjusted.tobytes())
        # Write the chunk's data.
        data_len = local_offsets[size]  # == len(local_data)
        if data_len > 0:
            self._data_f.write(local_data)
        self._data_pos += data_len
        self._count += size

    # -- finalise --

    def finish(self) -> DiskRepeatLayer:
        """Write the sentinel offset and return a readable DiskRepeatLayer."""
        # Final offset marks end of last word's data.
        self._offsets_f.write(_Q_STRUCT.pack(self._data_pos))
        self._offsets_f.close()
        self._data_f.close()
        return DiskRepeatLayer(
            self.n, self._offsets_path, self._data_path, self._data_pos,
        )

    def abort(self) -> None:
        """Clean up temp files on error."""
        for f in (self._offsets_f, self._data_f):
            try:
                f.close()
            except Exception:
                pass
        for p in (self._offsets_path, self._data_path):
            try:
                os.unlink(p)
            except OSError:
                pass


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
    # Connection helper                                                    #
    # ------------------------------------------------------------------ #

    def _connect(self) -> sqlite3.Connection:
        """
        Open a SQLite connection with the limits we need for large
        repeat-layer blobs.  Python's sqlite3 defaults SQLITE_LIMIT_LENGTH
        to ~1 GB, which is easily exceeded by the packed repeat data for
        n >= ~22.  We raise it to SQLite's hard maximum (2^31 - 1 bytes).
        """
        assert self.db_path is not None
        conn = sqlite3.connect(self.db_path)
        try:
            conn.setlimit(sqlite3.SQLITE_LIMIT_LENGTH, 2**31 - 1)
        except AttributeError:
            # setlimit was added in Python 3.11; older versions fall back
            # to the default limit.
            pass
        return conn

    # ------------------------------------------------------------------ #
    # Flat-array persistence (chunked for n >= 30)                         #
    # ------------------------------------------------------------------ #

    def _ensure_flat_schema(self, conn: sqlite3.Connection) -> None:
        """
        Create the chunked flat-array tables.  The legacy single-blob
        ``flat_arrays(length, data)`` table is kept for reading old rows
        and for small arrays that fit in a single blob.  Large arrays
        are written to the new ``flat_chunks`` table.
        """
        conn.executescript("""
            CREATE TABLE IF NOT EXISTS flat_arrays (
                length      INTEGER PRIMARY KEY,
                data        BLOB NOT NULL
            );
            CREATE TABLE IF NOT EXISTS flat_chunks (
                length     INTEGER NOT NULL,
                chunk_idx  INTEGER NOT NULL,
                blob       BLOB NOT NULL,
                PRIMARY KEY (length, chunk_idx)
            );
        """)

    def _write_flat_array(
        self, conn: sqlite3.Connection, n: int, arr: bytearray,
    ) -> None:
        """
        Persist a flat distance array.  Arrays ≤ REPEAT_CHUNK_SIZE are
        written to the legacy ``flat_arrays`` table in a single row.
        Larger arrays are chunked into ``flat_chunks``.
        """
        total = len(arr)
        if total <= REPEAT_CHUNK_SIZE:
            conn.execute(
                "INSERT OR REPLACE INTO flat_arrays (length, data) "
                "VALUES (?, ?)",
                (n, bytes(arr)),
            )
            # Remove any stale chunks from a previous run.
            conn.execute(
                "DELETE FROM flat_chunks WHERE length = ?", (n,),
            )
        else:
            # Remove the single-blob row if present (migration).
            conn.execute(
                "DELETE FROM flat_arrays WHERE length = ?", (n,),
            )
            conn.execute(
                "DELETE FROM flat_chunks WHERE length = ?", (n,),
            )
            mv = memoryview(arr)
            chunk_idx = 0
            pos = 0
            while pos < total:
                end = min(pos + REPEAT_CHUNK_SIZE, total)
                conn.execute(
                    "INSERT INTO flat_chunks "
                    "(length, chunk_idx, blob) VALUES (?, ?, ?)",
                    (n, chunk_idx, bytes(mv[pos:end])),
                )
                pos = end
                chunk_idx += 1
            mv.release()

    def _read_flat_array(
        self, conn: sqlite3.Connection, n: int,
    ) -> Optional[bytearray]:
        """
        Load a flat distance array from the DB.  Checks the legacy
        single-blob table first; falls back to the chunked table.
        Returns None if the array doesn't exist in either table.
        """
        row = conn.execute(
            "SELECT data FROM flat_arrays WHERE length = ?", (n,),
        ).fetchone()
        if row is not None:
            return bytearray(row[0])

        # Try chunked table.
        chunks = conn.execute(
            "SELECT blob FROM flat_chunks "
            "WHERE length = ? ORDER BY chunk_idx",
            (n,),
        ).fetchall()
        if not chunks:
            return None
        buf = bytearray()
        for (blob,) in chunks:
            buf.extend(blob)
        return buf

    # ------------------------------------------------------------------ #
    # Tandem-repeat layers (cached per length)                             #
    # ------------------------------------------------------------------ #

    def _ensure_repeats_schema(self, conn: sqlite3.Connection) -> None:
        """
        Create the chunked repeat-layer tables, migrating away from any
        older schema that may exist.

        Two legacy schemas are recognised:

          1. `repeats(length, offsets_blob, data_blob)` — single-BLOB-per-
             length layout.  Fails for large layers because Python's
             bundled SQLite has SQLITE_MAX_LENGTH = 1 GB.

          2. `repeats(length, num_offset_chunks, num_data_chunks)` — the
             first chunked layout, but written with 4-byte offset entries
             (`array('I')`).  Fails for n ≳ 23 because the total packed
             data length exceeds 2^32 and overflows the offset integers.

        Both are dropped on migration; the affected layers will be
        recomputed on demand (they were the ones that crashed the last
        run anyway, so nothing correct is lost).

        The current schema adds `offsets_itemsize` so future changes to
        the offset width can be detected the same way.
        """
        cols = [r[1] for r in conn.execute("PRAGMA table_info(repeats)")]
        legacy_blob_schema = bool(cols) and "data_blob" in cols
        missing_itemsize = bool(cols) and "offsets_itemsize" not in cols
        if legacy_blob_schema or missing_itemsize:
            conn.execute("DROP TABLE IF EXISTS repeats")
            conn.execute("DROP TABLE IF EXISTS repeats_chunks")
        conn.executescript("""
            CREATE TABLE IF NOT EXISTS repeats (
                length             INTEGER PRIMARY KEY,
                num_offset_chunks  INTEGER NOT NULL,
                num_data_chunks    INTEGER NOT NULL,
                offsets_itemsize   INTEGER NOT NULL
            );
            CREATE TABLE IF NOT EXISTS repeats_chunks (
                length     INTEGER NOT NULL,
                kind       INTEGER NOT NULL,
                chunk_idx  INTEGER NOT NULL,
                blob       BLOB NOT NULL,
                PRIMARY KEY (length, kind, chunk_idx)
            );
        """)

    def _write_repeat_blob(
        self,
        conn: sqlite3.Connection,
        n: int,
        kind: int,
        mv: memoryview,
    ) -> int:
        """
        Write a (possibly huge) byte buffer to repeats_chunks, split into
        REPEAT_CHUNK_SIZE pieces.  Accepts a 1-D byte memoryview so the
        caller can pass a zero-copy view of an array/bytearray — avoids
        the 2x memory spike of materializing the whole buffer as `bytes`.
        Returns the number of chunks written.

        For very large layers (multi-GB) this is the difference between
        fitting in RAM and being OOM-killed: we only ever materialize a
        single REPEAT_CHUNK_SIZE-byte chunk as an independent object at
        a time.
        """
        conn.execute(
            "DELETE FROM repeats_chunks WHERE length = ? AND kind = ?",
            (n, kind),
        )
        total = len(mv)
        if total == 0:
            # Empty buffer still needs a placeholder row so num_*_chunks
            # matches what _read_repeat_blob will see.
            conn.execute(
                "INSERT INTO repeats_chunks (length, kind, chunk_idx, blob) "
                "VALUES (?, ?, ?, ?)",
                (n, kind, 0, b""),
            )
            return 1
        chunk_idx = 0
        pos = 0
        while pos < total:
            end = pos + REPEAT_CHUNK_SIZE
            if end > total:
                end = total
            # bytes(mv[pos:end]) allocates exactly one chunk-sized copy.
            # sqlite3 requires an owning bytes object for the parameter.
            conn.execute(
                "INSERT INTO repeats_chunks (length, kind, chunk_idx, blob) "
                "VALUES (?, ?, ?, ?)",
                (n, kind, chunk_idx, bytes(mv[pos:end])),
            )
            pos = end
            chunk_idx += 1
        return chunk_idx

    def _read_repeat_blob(
        self, conn: sqlite3.Connection, n: int, kind: int,
    ) -> bytearray:
        """Concatenate all chunks of (length, kind) back into a bytearray."""
        buf = bytearray()
        for (blob,) in conn.execute(
            "SELECT blob FROM repeats_chunks "
            "WHERE length = ? AND kind = ? ORDER BY chunk_idx",
            (n, kind),
        ):
            buf.extend(blob)
        return buf

    def _flush_repeat_layer(
        self, conn: sqlite3.Connection, n: int,
    ) -> bool:
        """
        Write the repeat layer for length n through the given open
        connection (caller owns the transaction).  Handles both
        in-memory :class:`RepeatLayer` and disk-backed
        :class:`DiskRepeatLayer` transparently.

        Peak extra memory is a single REPEAT_CHUNK_SIZE (128 MB) slice
        at a time, regardless of total layer size.
        """
        with self._lock:
            layer = self._repeats.get(n)
            if layer is None or n not in self._repeats_dirty:
                return False

        if isinstance(layer, DiskRepeatLayer):
            offsets_mv = memoryview(layer._offsets_mm)
            data_mv = (
                memoryview(layer._data_mm)
                if layer._data_mm is not None
                else memoryview(b"")
            )
        else:
            # In-memory RepeatLayer — zero-copy views over live buffers.
            # array('Q') needs cast to 'B' so slicing works in byte units.
            offsets_mv = memoryview(layer.offsets).cast("B")
            data_mv = memoryview(layer.data)

        num_off = self._write_repeat_blob(conn, n, _KIND_OFFSETS, offsets_mv)
        num_data = self._write_repeat_blob(conn, n, _KIND_DATA, data_mv)

        offsets_mv.release()
        data_mv.release()

        conn.execute(
            "INSERT OR REPLACE INTO repeats "
            "(length, num_offset_chunks, num_data_chunks, offsets_itemsize) "
            "VALUES (?, ?, ?, ?)",
            (n, num_off, num_data, _OFFSET_ITEMSIZE),
        )

        with self._lock:
            self._repeats_dirty.discard(n)
        return True

    def has_repeat_layer(self, n: int) -> bool:
        """Return True if a repeat layer for length n exists in memory or DB."""
        if n in self._repeats:
            return True
        if self.db_path is None or not Path(self.db_path).exists():
            return False
        conn = self._connect()
        try:
            self._ensure_repeats_schema(conn)
            row = conn.execute(
                "SELECT 1 FROM repeats WHERE length = ?", (n,),
            ).fetchone()
            conn.commit()
        finally:
            conn.close()
        return row is not None

    def get_repeat_layer(
        self, n: int,
    ) -> Optional[Union[RepeatLayer, DiskRepeatLayer]]:
        """
        Return the repeat layer for length n, lazily loading from SQLite
        if it's not yet in memory.

        For large layers (determined by :func:`_use_disk_layer`) the data
        is streamed to temp files and returned as a :class:`DiskRepeatLayer`
        to avoid blowing up RAM.

        Returns None if no such layer exists in memory or DB.
        """
        if n in self._repeats:
            return self._repeats[n]
        if self.db_path is None or not Path(self.db_path).exists():
            return None
        conn = self._connect()
        try:
            self._ensure_repeats_schema(conn)
            row = conn.execute(
                "SELECT offsets_itemsize FROM repeats WHERE length = ?",
                (n,),
            ).fetchone()
            if row is None:
                conn.commit()
                return None
            if row[0] != _OFFSET_ITEMSIZE:
                conn.execute("DELETE FROM repeats WHERE length = ?", (n,))
                conn.execute(
                    "DELETE FROM repeats_chunks WHERE length = ?", (n,),
                )
                conn.commit()
                return None

            if _use_disk_layer(n):
                layer = self._load_disk_repeat_layer(conn, n)
            else:
                offsets_buf = self._read_repeat_blob(conn, n, _KIND_OFFSETS)
                data_buf = self._read_repeat_blob(conn, n, _KIND_DATA)
                layer = RepeatLayer.from_blobs(
                    n, bytes(offsets_buf), bytes(data_buf),
                )
            conn.commit()
        finally:
            conn.close()
        with self._lock:
            self._repeats[n] = layer
        return layer

    def _load_disk_repeat_layer(
        self, conn: sqlite3.Connection, n: int,
    ) -> DiskRepeatLayer:
        """Stream a repeat layer from DB to temp files, return a DiskRepeatLayer."""
        offsets_f = tempfile.NamedTemporaryFile(
            prefix=f"rpt_off_{n}_", delete=False, mode="wb",
        )
        data_f = tempfile.NamedTemporaryFile(
            prefix=f"rpt_dat_{n}_", delete=False, mode="wb",
        )
        data_len = 0
        try:
            for (blob,) in conn.execute(
                "SELECT blob FROM repeats_chunks "
                "WHERE length = ? AND kind = ? ORDER BY chunk_idx",
                (n, _KIND_OFFSETS),
            ):
                offsets_f.write(blob)
            for (blob,) in conn.execute(
                "SELECT blob FROM repeats_chunks "
                "WHERE length = ? AND kind = ? ORDER BY chunk_idx",
                (n, _KIND_DATA),
            ):
                data_f.write(blob)
                data_len += len(blob)
            offsets_f.close()
            data_f.close()
            return DiskRepeatLayer(n, offsets_f.name, data_f.name, data_len)
        except Exception:
            offsets_f.close()
            data_f.close()
            for p in (offsets_f.name, data_f.name):
                try:
                    os.unlink(p)
                except OSError:
                    pass
            raise

    def set_repeat_layer(
        self, n: int, layer: Union[RepeatLayer, DiskRepeatLayer],
    ) -> None:
        """Store a repeat layer and mark it as needing persistence."""
        with self._lock:
            old = self._repeats.get(n)
            self._repeats[n] = layer
            self._repeats_dirty.add(n)
        # Close the old disk layer *outside* the lock (I/O).
        if old is not None and old is not layer and isinstance(old, DiskRepeatLayer):
            old.close()

    def drop_repeat_layer(self, n: int) -> None:
        """
        Release the repeat layer for length n.
        Any pending unsaved changes are lost — callers should flush first.
        """
        with self._lock:
            layer = self._repeats.pop(n, None)
            self._repeats_dirty.discard(n)
        if layer is not None and isinstance(layer, DiskRepeatLayer):
            layer.close()

    def save_repeat_layer(self, n: int) -> None:
        """
        Flush the repeat layer for length n to the database.
        No-op if there is no in-memory layer, it isn't dirty, or db_path is None.
        """
        if self.db_path is None:
            return
        if n not in self._repeats_dirty:
            return

        conn = self._connect()
        conn.execute("PRAGMA journal_mode=WAL")
        conn.execute("PRAGMA synchronous=NORMAL")
        try:
            self._ensure_repeats_schema(conn)
            self._flush_repeat_layer(conn, n)
            conn.commit()
        finally:
            conn.close()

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

        conn = self._connect()
        conn.execute("PRAGMA journal_mode=WAL")
        conn.execute("PRAGMA synchronous=NORMAL")
        conn.executescript("""
            CREATE TABLE IF NOT EXISTS metadata (
                key   TEXT PRIMARY KEY,
                value TEXT NOT NULL
            );
        """)
        self._ensure_flat_schema(conn)
        self._ensure_repeats_schema(conn)

        with self._lock:
            arr = self._flat.get(n)
            if arr is not None:
                self._write_flat_array(conn, n, arr)

            meta = {
                "fully_explored": list(self._fully_explored),
                "f_table": self._f_n,
                "saved_at": time.time(),
            }
            conn.execute(
                "INSERT OR REPLACE INTO metadata (key, value) VALUES (?, ?)",
                ("state", json.dumps(meta)),
            )

        # _flush_repeat_layer takes its own lock as needed
        self._flush_repeat_layer(conn, n)

        conn.commit()
        conn.close()

    # ------------------------------------------------------------------ #
    # SQLite persistence                                                   #
    # ------------------------------------------------------------------ #

    def save(self):
        """Persist the full state to SQLite."""
        if self.db_path is None:
            return

        conn = self._connect()
        conn.execute("PRAGMA journal_mode=WAL")
        conn.execute("PRAGMA synchronous=NORMAL")

        conn.executescript("""
            CREATE TABLE IF NOT EXISTS sparse (
                val         INTEGER NOT NULL,
                length      INTEGER NOT NULL,
                distance    INTEGER NOT NULL,
                PRIMARY KEY (val, length)
            );
            CREATE TABLE IF NOT EXISTS metadata (
                key   TEXT PRIMARY KEY,
                value TEXT NOT NULL
            );
            CREATE INDEX IF NOT EXISTS idx_sparse_dist
                ON sparse(distance, length);
        """)
        self._ensure_flat_schema(conn)
        self._ensure_repeats_schema(conn)

        with self._lock:
            # Save flat arrays (chunked for large n)
            for n, arr in self._flat.items():
                self._write_flat_array(conn, n, arr)

            # Save sparse entries
            conn.execute("DELETE FROM sparse")
            conn.executemany(
                "INSERT INTO sparse (val, length, distance) VALUES (?, ?, ?)",
                [(v, ln, d) for (v, ln), d in self._sparse.items()],
            )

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

        # Flush any dirty repeat layers through the chunked writer.
        # _flush_repeat_layer takes the lock internally as needed.
        dirty = list(self._repeats_dirty)
        for n in dirty:
            self._flush_repeat_layer(conn, n)

        conn.commit()
        conn.close()

    def _load_from_db(self):
        """Load state from SQLite."""
        assert self.db_path is not None
        conn = self._connect()
        conn.row_factory = sqlite3.Row

        # Load flat arrays — single-blob rows first, then chunked.
        tables = {
            r[0]
            for r in conn.execute(
                "SELECT name FROM sqlite_master WHERE type='table'"
            )
        }
        if "flat_arrays" in tables:
            for row in conn.execute("SELECT length, data FROM flat_arrays"):
                n = row["length"]
                self._flat[n] = bytearray(row["data"])
        if "flat_chunks" in tables:
            # Collect lengths that have chunks but weren't loaded above.
            chunked_lengths = [
                r[0]
                for r in conn.execute(
                    "SELECT DISTINCT length FROM flat_chunks"
                )
                if r[0] not in self._flat
            ]
            for n in chunked_lengths:
                buf = bytearray()
                for row in conn.execute(
                    "SELECT blob FROM flat_chunks "
                    "WHERE length = ? ORDER BY chunk_idx",
                    (n,),
                ):
                    buf.extend(row["blob"])
                self._flat[n] = buf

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
