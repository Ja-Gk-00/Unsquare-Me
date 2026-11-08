"""The layer store: a directory of self-describing shard files + an SQLite catalog.

Directory layout::

    <root>/catalog.sqlite
    <root>/k2/f/n034/shard-00000-of-00032.ddl       (F = distance to the root)
    <root>/k2/fm012/n034/shard-00000-of-00032.ddl   (F = distance to length <= 12)

Design notes
------------
* Edges of the deduplication graph are *implicit*: the children of a word are
  recomputed from its bits in nanoseconds, which is far cheaper than storing
  ~n/2 edges per vertex (the legacy store spent >120 GB on precomputed repeats).
  The store holds one small value per vertex — the vertex property F.
* A layer (fixed n, m) is split into shards = contiguous ranges of canonical
  indices (i.e. fixed-prefix blocks).  Shards are written atomically and are
  the unit of checkpointing, verification, distribution and merging.
* The catalog is an index, not the source of truth: ``rebuild_catalog`` scans
  the shard headers and recreates it.  It lives next to the data and uses
  rollback-journal mode (safe on exFAT / network filesystems).
"""

from __future__ import annotations

import json
import os
import shutil
import socket
import sqlite3
import threading
import time
from collections import OrderedDict
from collections.abc import Iterator
from contextlib import contextmanager
from dataclasses import dataclass
from pathlib import Path
from typing import Any

import numpy as np
import numpy.typing as npt

from dedupgraph import __version__, native, words
from dedupgraph import codec as vc
from dedupgraph.kernels import ChildLayer
from dedupgraph.stats import LayerStats
from dedupgraph.storage import format as fmt

SCHEMA_VERSION = 1
CATALOG = "catalog.sqlite"
DEFAULT_SHARD_LOG2 = 28  # 2^28 canonical words = 128 MiB of nibbles per shard

_SCHEMA = """
CREATE TABLE IF NOT EXISTS meta (key TEXT PRIMARY KEY, value TEXT NOT NULL);
CREATE TABLE IF NOT EXISTS layers (
    m INTEGER NOT NULL, n INTEGER NOT NULL,
    num_shards INTEGER NOT NULL, shard_words INTEGER NOT NULL,
    bits INTEGER NOT NULL, base INTEGER NOT NULL,
    complete INTEGER NOT NULL DEFAULT 0,
    words INTEGER, max_value INTEGER, min_value INTEGER,
    stats TEXT, seconds REAL, completed_at REAL,
    PRIMARY KEY (m, n));
CREATE TABLE IF NOT EXISTS shards (
    m INTEGER NOT NULL, n INTEGER NOT NULL, shard INTEGER NOT NULL,
    index_lo INTEGER NOT NULL, index_hi INTEGER NOT NULL,
    path TEXT NOT NULL, payload_len INTEGER NOT NULL, payload_crc INTEGER NOT NULL,
    bits INTEGER NOT NULL, base INTEGER NOT NULL,
    stats TEXT NOT NULL, seconds REAL, host TEXT, created_at REAL,
    PRIMARY KEY (m, n, shard));
CREATE TABLE IF NOT EXISTS runs (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    started_at REAL, finished_at REAL, command TEXT, host TEXT,
    threads INTEGER, version TEXT, status TEXT, info TEXT);
"""


class StoreError(RuntimeError):
    pass


@dataclass(frozen=True)
class LayerPlan:
    n: int
    m: int
    total: int
    num_shards: int
    shard_words: int
    bits: int
    base: int

    def shard_range(self, shard: int) -> tuple[int, int]:
        lo = shard * self.shard_words
        return lo, min(lo + self.shard_words, self.total)

    def payload_bytes(self, shard: int | None = None) -> int:
        if shard is None:
            return vc.payload_bytes(self.total, self.bits)
        lo, hi = self.shard_range(shard)
        return vc.payload_bytes(hi - lo, self.bits)

    def byte_offset(self, shard: int) -> int:
        return vc.payload_bytes(self.shard_range(shard)[0], self.bits)


@dataclass(frozen=True)
class LayerRecord:
    n: int
    m: int
    num_shards: int
    shard_words: int
    bits: int
    base: int
    complete: bool
    words: int | None
    max_value: int | None
    min_value: int | None
    seconds: float | None
    completed_at: float | None


@dataclass(frozen=True)
class ShardRecord:
    n: int
    m: int
    shard: int
    index_lo: int
    index_hi: int
    path: str
    payload_len: int
    payload_crc: int
    bits: int
    base: int
    seconds: float | None
    host: str | None


def quantity_dir(m: int) -> str:
    return "f" if m == 0 else f"fm{m:03d}"


class Store:
    """A sharded layer store rooted at a directory."""

    def __init__(
        self, root: Path, conn: sqlite3.Connection, cache_root: Path | None = None
    ) -> None:
        self.root = root
        # optional fast tier (e.g. NVMe): identical copies of shard files that readers
        # prefer; the primary root stays the archive of record
        self.cache_root = cache_root
        self._conn = conn
        self._lock = threading.RLock()
        meta = dict(self._conn.execute("SELECT key, value FROM meta").fetchall())
        self.alphabet = int(meta["alphabet"])
        self.shard_log2 = int(meta["shard_log2"])
        self.codec = str(meta.get("codec", "none"))  # codec for newly written shards
        self._rec_cache: dict[tuple[int, int], dict[int, ShardRecord]] = {}
        self._hdr_cache: dict[tuple[str, int], fmt.ShardHeader] = {}
        if int(meta.get("schema_version", SCHEMA_VERSION)) > SCHEMA_VERSION:
            raise StoreError("store was written by a newer dedupgraph version")

    # ------------------------------------------------------------ lifecycle

    @staticmethod
    def _connect(root: Path) -> sqlite3.Connection:
        conn = sqlite3.connect(
            root / CATALOG, timeout=60.0, check_same_thread=False, isolation_level=None
        )
        conn.execute("PRAGMA journal_mode=DELETE")
        conn.execute("PRAGMA synchronous=" + ("FULL" if fmt.durable() else "OFF"))
        conn.executescript(_SCHEMA)
        return conn

    @classmethod
    def create(
        cls,
        root: str | os.PathLike[str],
        alphabet: int = 2,
        shard_log2: int = DEFAULT_SHARD_LOG2,
        codec: str | None = None,
    ) -> Store:
        path = Path(root)
        codec = codec or fmt.default_codec()
        if codec not in fmt.CODECS:
            raise ValueError(f"unknown codec {codec!r} (choose from {sorted(fmt.CODECS)})")
        if (path / CATALOG).exists():
            raise StoreError(f"a store already exists at {path}")
        if alphabet < 2:
            raise ValueError("alphabet must be >= 2")
        if not 1 <= shard_log2 <= 40:
            raise ValueError("shard_log2 must be in [1, 40]")
        path.mkdir(parents=True, exist_ok=True)
        conn = cls._connect(path)
        with conn:
            conn.executemany(
                "INSERT INTO meta(key, value) VALUES (?, ?)",
                [
                    ("alphabet", str(alphabet)),
                    ("shard_log2", str(shard_log2)),
                    ("codec", codec),
                    ("schema_version", str(SCHEMA_VERSION)),
                    ("created_at", str(time.time())),
                ],
            )
        return cls(path, conn)

    @classmethod
    def open(
        cls, root: str | os.PathLike[str], cache_root: str | os.PathLike[str] | None = None
    ) -> Store:
        path = Path(root)
        if not (path / CATALOG).exists():
            raise StoreError(f"no store at {path} (run `dedupgraph init`)")
        cache = Path(cache_root) if cache_root else None
        if cache is not None:
            cache.mkdir(parents=True, exist_ok=True)
        return cls(path, cls._connect(path), cache)

    @classmethod
    def open_or_create(
        cls,
        root: str | os.PathLike[str],
        alphabet: int = 2,
        shard_log2: int = DEFAULT_SHARD_LOG2,
        codec: str | None = None,
        cache_root: str | os.PathLike[str] | None = None,
    ) -> Store:
        path = Path(root)
        if (path / CATALOG).exists():
            store = cls.open(path, cache_root)
            if store.alphabet != alphabet:
                raise StoreError(f"store at {path} has alphabet {store.alphabet}, not {alphabet}")
            return store
        store = cls.create(path, alphabet, shard_log2, codec)
        if cache_root:
            store.cache_root = Path(cache_root)
            store.cache_root.mkdir(parents=True, exist_ok=True)
        return store

    def close(self) -> None:
        with self._lock:
            self._conn.close()

    def __enter__(self) -> Store:
        return self

    def __exit__(self, *exc: object) -> None:
        self.close()

    @contextmanager
    def _tx(self) -> Iterator[sqlite3.Connection]:
        with self._lock:
            self._conn.execute("BEGIN IMMEDIATE")
            try:
                yield self._conn
            except BaseException:
                self._conn.execute("ROLLBACK")
                raise
            self._conn.execute("COMMIT")

    def _query(self, sql: str, args: tuple[Any, ...] = ()) -> list[Any]:
        with self._lock:
            return self._conn.execute(sql, args).fetchall()

    # ------------------------------------------------------------ paths & plans

    def layer_dir(self, n: int, m: int) -> Path:
        return self.root / f"k{self.alphabet}" / quantity_dir(m) / f"n{n:03d}"

    def shard_path(self, n: int, m: int, shard: int, num_shards: int) -> Path:
        return self.layer_dir(n, m) / f"shard-{shard:05d}-of-{num_shards:05d}.ddl"

    def total_words(self, n: int) -> int:
        return words.layer_size(n, self.alphabet)

    def plan(self, n: int, m: int = 0, bits: int = 4) -> LayerPlan:
        """The (persistent) shard plan of a layer; created on first use."""
        if n < 1 or (m > 0 and n <= m):
            raise ValueError(f"invalid layer n={n}, m={m}")
        row = self._query(
            "SELECT num_shards, shard_words, bits, base FROM layers WHERE m=? AND n=?", (m, n)
        )
        total = self.total_words(n)
        if row:
            num, sw, b, base = row[0]
            return LayerPlan(n, m, total, num, sw, b, base)
        sw = min(1 << self.shard_log2, total)
        sw += sw % 2 if total > 1 else 0
        num = max(1, -(-total // sw))
        base = vc.lower_bound(n, m, self.alphabet)
        with self._tx() as c:
            c.execute(
                "INSERT OR IGNORE INTO layers(m, n, num_shards, shard_words, bits, base) "
                "VALUES (?, ?, ?, ?, ?, ?)",
                (m, n, num, sw, bits, base),
            )
        return self.plan(n, m)

    def reset_layer(self, n: int, m: int, bits: int | None = None) -> None:
        """Delete all shards of a layer (e.g. to recompute with a wider bit width)."""
        plan = self.plan(n, m)
        with self._tx() as c:
            c.execute("DELETE FROM shards WHERE m=? AND n=?", (m, n))
            c.execute(
                "UPDATE layers SET complete=0, stats=NULL, words=NULL, max_value=NULL, "
                "min_value=NULL, bits=? WHERE m=? AND n=?",
                (bits if bits is not None else plan.bits, m, n),
            )
        shutil.rmtree(self.layer_dir(n, m), ignore_errors=True)

    # ------------------------------------------------------------ shards

    def done_shards(self, n: int, m: int = 0, check_files: bool = True) -> dict[int, ShardRecord]:
        rows = self._query(
            "SELECT n, m, shard, index_lo, index_hi, path, payload_len, payload_crc, bits, base, "
            "seconds, host FROM shards WHERE m=? AND n=? ORDER BY shard",
            (m, n),
        )
        out = {}
        for r in rows:
            rec = ShardRecord(*r)
            if check_files:
                p = self.root / rec.path
                if not p.exists() or p.stat().st_size < fmt.HEADER_SIZE:
                    continue
            out[rec.shard] = rec
        return out

    def adopt_orphans(self, n: int, m: int = 0) -> int:
        """Register shard files that exist on disk but not in the catalog (e.g. after a
        crash between rename and catalog insert, or files copied in from elsewhere)."""
        d = self.layer_dir(n, m)
        if not d.exists():
            return 0
        known = self.done_shards(n, m, check_files=False)
        plan = self.plan(n, m)
        adopted = 0
        for p in sorted(d.glob("shard-*.ddl")):
            try:
                h = fmt.read_header(p)
            except fmt.ShardFormatError:
                continue
            if (h.n, h.m, h.alphabet) != (n, m, self.alphabet) or h.shard in known:
                continue
            if (h.num_shards, h.bits, h.base) != (plan.num_shards, plan.bits, plan.base):
                continue
            if (h.index_lo, h.index_hi) != plan.shard_range(h.shard):
                continue
            self.record_shard(h, p, fmt.read_stats(p, h), seconds=None)
            adopted += 1
        return adopted

    def record_shard(
        self,
        header: fmt.ShardHeader,
        path: Path,
        stats: LayerStats,
        seconds: float | None,
        host: str | None = None,
    ) -> None:
        rel = str(path.relative_to(self.root))
        with self._tx() as c:
            c.execute(
                "INSERT OR REPLACE INTO shards(m, n, shard, index_lo, index_hi, path, payload_len,"
                " payload_crc, bits, base, stats, seconds, host, created_at)"
                " VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
                (
                    header.m,
                    header.n,
                    header.shard,
                    header.index_lo,
                    header.index_hi,
                    rel,
                    header.raw_len,
                    header.payload_crc,
                    header.bits,
                    header.base,
                    stats.dumps(),
                    seconds,
                    host or socket.gethostname(),
                    header.created,
                ),
            )

    def write_shard(
        self,
        plan: LayerPlan,
        shard: int,
        payload: npt.NDArray[np.uint8],
        stats: LayerStats,
        seconds: float | None,
        cache: bool = False,
    ) -> ShardRecord:
        """Write a shard to the primary root; with ``cache`` also to the fast tier
        (encoded once, written to the fast tier first, then copied)."""
        lo, hi = plan.shard_range(shard)
        path = self.shard_path(plan.n, plan.m, shard, plan.num_shards)
        first = path
        if cache and self.cache_root is not None:
            first = self.cache_root / path.relative_to(self.root)
        header = fmt.write_shard(
            first,
            alphabet=self.alphabet,
            n=plan.n,
            m=plan.m,
            bits=plan.bits,
            base=plan.base,
            shard=shard,
            num_shards=plan.num_shards,
            index_lo=lo,
            index_hi=hi,
            payload=payload,
            stats=stats,
            codec=self.codec,
        )
        if first != path:
            _copy_atomic(first, path)
        self.record_shard(header, path, stats, seconds)
        return ShardRecord(
            plan.n, plan.m, shard, lo, hi, str(path.relative_to(self.root)), header.raw_len,
            header.payload_crc, plan.bits, plan.base, seconds, socket.gethostname(),
        )  # fmt: skip

    def shard_stats(self, n: int, m: int = 0) -> dict[int, LayerStats]:
        rows = self._query("SELECT shard, stats FROM shards WHERE m=? AND n=?", (m, n))
        return {s: LayerStats.loads(t) for s, t in rows}

    # ------------------------------------------------------------ layers

    def finalize_layer(self, n: int, m: int = 0, seconds: float | None = None) -> LayerStats:
        plan = self.plan(n, m)
        done = self.done_shards(n, m)
        missing = sorted(set(range(plan.num_shards)) - set(done))
        if missing:
            raise StoreError(f"layer n={n} m={m} is missing shards {missing[:10]}...")
        total = LayerStats()
        for _, st in sorted(self.shard_stats(n, m).items()):
            total = total.merge(st)
        if total.words != plan.total:
            raise StoreError(f"layer n={n} m={m}: {total.words} words != {plan.total}")
        if seconds is None:
            seconds = sum(r.seconds or 0.0 for r in done.values())
        with self._tx() as c:
            c.execute(
                "UPDATE layers SET complete=1, words=?, max_value=?, min_value=?, stats=?, "
                "seconds=?, completed_at=? WHERE m=? AND n=?",
                (
                    total.words,
                    total.max_value,
                    total.min_value,
                    total.dumps(),
                    seconds,
                    time.time(),
                    m,
                    n,
                ),
            )
        return total

    def layer(self, n: int, m: int = 0) -> LayerRecord | None:
        rows = self._query(
            "SELECT n, m, num_shards, shard_words, bits, base, complete, words, max_value, "
            "min_value, seconds, completed_at FROM layers WHERE m=? AND n=?",
            (m, n),
        )
        if not rows:
            return None
        r = rows[0]
        return LayerRecord(r[0], r[1], r[2], r[3], r[4], r[5], bool(r[6]), *r[7:])

    def layers(self, m: int | None = None) -> list[LayerRecord]:
        sql = (
            "SELECT n, m, num_shards, shard_words, bits, base, complete, words, max_value, "
            "min_value, seconds, completed_at FROM layers"
        )
        args: tuple[Any, ...] = ()
        if m is not None:
            sql += " WHERE m=?"
            args = (m,)
        rows = self._query(sql + " ORDER BY m, n", args)
        return [LayerRecord(r[0], r[1], r[2], r[3], r[4], r[5], bool(r[6]), *r[7:]) for r in rows]

    def quantities(self) -> list[int]:
        return [r[0] for r in self._query("SELECT DISTINCT m FROM layers ORDER BY m")]

    def is_complete(self, n: int, m: int = 0) -> bool:
        rec = self.layer(n, m)
        return bool(rec and rec.complete)

    def stats(self, n: int, m: int = 0) -> LayerStats:
        rows = self._query("SELECT stats FROM layers WHERE m=? AND n=? AND complete=1", (m, n))
        if not rows:
            raise StoreError(f"layer n={n} m={m} is not complete")
        return LayerStats.loads(rows[0][0])

    def value_table(self, m: int = 0) -> dict[int, int]:
        """{n: max F} over complete layers — f(n) for m = 0, f(n, m) otherwise."""
        rows = self._query(
            "SELECT n, max_value FROM layers WHERE m=? AND complete=1 ORDER BY n", (m,)
        )
        return {int(n): int(v) for n, v in rows}

    def layer_bytes(self, n: int, m: int = 0) -> int:
        return self.plan(n, m).payload_bytes() if self.layer(n, m) else 0

    # ------------------------------------------------------------ loading

    def load_layer(
        self, n: int, m: int = 0, out: npt.NDArray[np.uint8] | None = None, verify: bool = True
    ) -> ChildLayer:
        """Load a complete layer into one contiguous RAM buffer."""
        rec = self.layer(n, m)
        if rec is None or not rec.complete:
            raise StoreError(f"layer n={n} m={m} is not complete")
        plan = self.plan(n, m)
        buf = out if out is not None else np.empty(plan.payload_bytes(), dtype=np.uint8)
        for shard, srec in self.done_shards(n, m).items():
            off = plan.byte_offset(shard)
            fmt.read_payload_into(
                self.read_path(srec.path), buf[off : off + srec.payload_len], verify=verify
            )
        return ChildLayer(buf, plan.base, plan.bits, int(rec.min_value or 0))

    def read_index_range(self, n: int, m: int, lo: int, hi: int) -> npt.NDArray[np.uint8]:
        """Payload bytes holding canonical indices [lo, hi) of a complete layer
        (lo even); spans shard boundaries; decodes only what is needed."""
        plan = self.plan(n, m)
        if lo % 2 or not 0 <= lo <= hi <= plan.total:
            raise ValueError(f"bad index range [{lo}, {hi}) for layer n={n}")
        out = np.empty(vc.payload_bytes(hi - lo, plan.bits), dtype=np.uint8)
        records = self._records_cached(n, m)
        pos = lo
        while pos < hi:
            shard = pos // plan.shard_words
            s_lo, s_hi = plan.shard_range(shard)
            take_hi = min(hi, s_hi)
            rec = records[shard]
            path = self.read_path(rec.path)
            b0 = vc.payload_bytes(pos - s_lo, plan.bits)
            b1 = vc.payload_bytes(take_hi - s_lo, plan.bits)
            o0 = vc.payload_bytes(pos - lo, plan.bits)
            fmt.read_payload_range(path, self._header_cached(path), b0, out[o0 : o0 + b1 - b0])
            pos = take_hi
        return out

    def _records_cached(self, n: int, m: int) -> dict[int, ShardRecord]:
        key = (n, m)
        if key not in self._rec_cache:
            self._rec_cache[key] = self.done_shards(n, m)
        return self._rec_cache[key]

    def _header_cached(self, path: Path) -> fmt.ShardHeader:
        key = (str(path), path.stat().st_mtime_ns)
        if key not in self._hdr_cache:
            self._hdr_cache[key] = fmt.read_header(path)
        return self._hdr_cache[key]

    def read_shard_into(self, plan: LayerPlan, shard: int, out: npt.NDArray[np.uint8]) -> None:
        srec = self.done_shards(plan.n, plan.m)[shard]
        fmt.read_payload_into(self.read_path(srec.path), out)

    def view(self, n: int, m: int = 0) -> LayerView:
        rec = self.layer(n, m)
        if rec is None or not rec.complete:
            raise StoreError(f"layer n={n} m={m} is not complete")
        return LayerView(self, self.plan(n, m), int(rec.min_value or 0))

    # ------------------------------------------------------------ maintenance

    def verify(self, deep: bool = True) -> list[str]:
        """Check catalog <-> files consistency; with deep=True also every checksum.
        Returns a list of problems (empty = healthy)."""
        problems: list[str] = []
        for rec in self.layers():
            plan = self.plan(rec.n, rec.m)
            done = self.done_shards(rec.n, rec.m, check_files=False)
            if rec.complete and len(done) != plan.num_shards:
                problems.append(f"n={rec.n} m={rec.m}: complete but {len(done)} shards")
            for srec in done.values():
                p = self.root / srec.path
                try:
                    h = fmt.verify_shard(p) if deep else fmt.read_header(p)
                except (OSError, fmt.ShardFormatError) as exc:
                    problems.append(f"{srec.path}: {exc}")
                    continue
                if h.payload_crc != srec.payload_crc or (h.index_lo, h.index_hi) != (
                    srec.index_lo,
                    srec.index_hi,
                ):
                    problems.append(f"{srec.path}: header disagrees with catalog")
            if rec.complete:
                st = self.stats(rec.n, rec.m)
                if st.bound_violations:
                    problems.append(
                        f"n={rec.n} m={rec.m}: {st.bound_violations} violations of "
                        "F(w) <= F(prefix)+1 (impossible — data corrupted)"
                    )
                if sum(st.histogram.values()) != plan.total:
                    problems.append(f"n={rec.n} m={rec.m}: histogram does not sum to layer size")
        return problems

    def rebuild_catalog(self) -> int:
        """Re-create the shard catalog from the files on disk.  Returns #shards found."""
        found = 0
        layers_seen: set[tuple[int, int]] = set()
        base = self.root / f"k{self.alphabet}"
        for p in sorted(base.glob("*/n*/shard-*.ddl")):
            try:
                h = fmt.read_header(p)
            except fmt.ShardFormatError:
                continue
            if h.alphabet != self.alphabet:
                continue
            key = (h.m, h.n)
            if key not in layers_seen:
                layers_seen.add(key)
                with self._tx() as c:
                    c.execute("DELETE FROM shards WHERE m=? AND n=?", key)
                    c.execute(
                        "INSERT OR REPLACE INTO layers(m, n, num_shards, shard_words, bits, base) "
                        "VALUES (?, ?, ?, ?, ?, ?)",
                        (
                            h.m,
                            h.n,
                            h.num_shards,
                            h.index_hi - h.index_lo if h.shard == 0 else self._shard_words_guess(h),
                            h.bits,
                            h.base,
                        ),
                    )
            self.record_shard(h, p, fmt.read_stats(p, h), seconds=None)
            found += 1
        for m, n in sorted(layers_seen):
            if len(self.done_shards(n, m)) == self.plan(n, m).num_shards:
                self.finalize_layer(n, m)
        return found

    @staticmethod
    def _shard_words_guess(h: fmt.ShardHeader) -> int:
        return h.index_lo // h.shard if h.shard else h.index_hi - h.index_lo

    def merge_from(self, other: Store, verify: bool = True) -> int:
        """Copy shards present in ``other`` but missing here (distributed runs)."""
        if other.alphabet != self.alphabet:
            raise StoreError("cannot merge stores over different alphabets")
        copied = 0
        for rec in other.layers():
            plan_o = other.plan(rec.n, rec.m)
            mine = self.layer(rec.n, rec.m)
            if mine is not None:
                plan_s = self.plan(rec.n, rec.m)
                if (plan_s.num_shards, plan_s.shard_words, plan_s.bits, plan_s.base) != (
                    plan_o.num_shards,
                    plan_o.shard_words,
                    plan_o.bits,
                    plan_o.base,
                ):
                    raise StoreError(f"layer n={rec.n} m={rec.m} has incompatible shard plans")
            else:
                with self._tx() as c:
                    c.execute(
                        "INSERT INTO layers(m, n, num_shards, shard_words, bits, base) "
                        "VALUES (?, ?, ?, ?, ?, ?)",
                        (
                            rec.m,
                            rec.n,
                            plan_o.num_shards,
                            plan_o.shard_words,
                            plan_o.bits,
                            plan_o.base,
                        ),
                    )
            have = self.done_shards(rec.n, rec.m)
            for shard, srec in other.done_shards(rec.n, rec.m).items():
                if shard in have:
                    continue
                src = other.root / srec.path
                h = fmt.verify_shard(src) if verify else fmt.read_header(src)
                dst = self.shard_path(rec.n, rec.m, shard, plan_o.num_shards)
                dst.parent.mkdir(parents=True, exist_ok=True)
                tmp = dst.with_name(f".{dst.name}.tmp-{os.getpid()}")
                shutil.copyfile(src, tmp)
                os.replace(tmp, dst)
                self.record_shard(h, dst, fmt.read_stats(dst, h), srec.seconds, srec.host)
                copied += 1
            if not self.is_complete(rec.n, rec.m) and len(self.done_shards(rec.n, rec.m)) == (
                plan_o.num_shards
            ):
                self.finalize_layer(rec.n, rec.m)
        return copied

    # ------------------------------------------------------------ fast tier (staging)

    def read_path(self, rel: str) -> Path:
        """Where to read a shard from: the fast-tier copy when present and complete."""
        if self.cache_root is not None:
            c = self.cache_root / rel
            try:
                if c.stat().st_size == (self.root / rel).stat().st_size:
                    return c
            except OSError:
                pass
        return self.root / rel

    def stage_layer(self, n: int, m: int = 0, max_bytes: int | None = None) -> int:
        """Copy a layer's shard files to the fast tier (skips files already there),
        at most ``max_bytes`` (partial staging serves that fraction of the reads).
        Returns the number of bytes copied."""
        if self.cache_root is None:
            return 0
        copied = 0
        for rec in self.done_shards(n, m).values():
            src = self.root / rec.path
            dst = self.cache_root / rec.path
            size = src.stat().st_size
            if dst.exists() and dst.stat().st_size == size:
                continue
            if max_bytes is not None and copied + size > max_bytes:
                break
            _copy_atomic(src, dst)
            copied += size
        return copied

    def unstage_layer(self, n: int, m: int = 0) -> None:
        if self.cache_root is not None:
            shutil.rmtree(self.cache_root / self.layer_dir(n, m).relative_to(self.root),
                          ignore_errors=True)  # fmt: skip

    def staged_layers(self) -> dict[tuple[int, int], int]:
        """{(n, m): bytes} of layers present on the fast tier."""
        out: dict[tuple[int, int], int] = {}
        if self.cache_root is None:
            return out
        for rec in self.layers():
            d = self.cache_root / self.layer_dir(rec.n, rec.m).relative_to(self.root)
            if d.exists():
                out[(rec.n, rec.m)] = sum(f.stat().st_size for f in d.glob("*.ddl"))
        return out

    def set_codec(self, codec: str) -> None:
        """Codec used for shards written from now on (see ``compact``)."""
        if codec not in fmt.CODECS:
            raise ValueError(f"unknown codec {codec!r}")
        if codec == "zstd" and not fmt.HAVE_ZSTD:
            raise StoreError("zstd requires Python >= 3.14")
        with self._tx() as c:
            c.execute("INSERT OR REPLACE INTO meta(key, value) VALUES ('codec', ?)", (codec,))
        self.codec = codec

    def compact(self, codec: str | None = None) -> tuple[int, int, int]:
        """Re-encode every shard with ``codec`` (default: the store codec).
        Returns (shards rewritten, bytes before, bytes after)."""
        codec = codec or self.codec
        rewritten = before = after = 0
        for rec in self.layers():
            for srec in self.done_shards(rec.n, rec.m).values():
                p = self.root / srec.path
                size0 = p.stat().st_size
                h0 = fmt.read_header(p)
                if fmt.CODEC_NAMES[h0.codec] == codec:
                    continue
                h = fmt.recode_shard(p, codec)
                self.record_shard(h, p, fmt.read_stats(p, h), srec.seconds, srec.host)
                rewritten += 1
                before += size0
                after += p.stat().st_size
        return rewritten, before, after

    def disk_usage(self) -> int:
        return sum(p.stat().st_size for p in self.root.rglob("*.ddl"))

    # ------------------------------------------------------------ run log

    def begin_run(self, command: str, threads: int, info: dict[str, Any] | None = None) -> int:
        with self._tx() as c:
            cur = c.execute(
                "INSERT INTO runs(started_at, command, host, threads, version, status, info) "
                "VALUES (?, ?, ?, ?, ?, 'running', ?)",
                (
                    time.time(),
                    command,
                    socket.gethostname(),
                    threads,
                    __version__,
                    json.dumps(info or {}),
                ),
            )
            return int(cur.lastrowid or 0)

    def end_run(self, run_id: int, status: str, info: dict[str, Any] | None = None) -> None:
        with self._tx() as c:
            c.execute(
                "UPDATE runs SET finished_at=?, status=?, info=COALESCE(?, info) WHERE id=?",
                (time.time(), status, json.dumps(info) if info else None, run_id),
            )

    def runs(self, limit: int = 20) -> list[tuple[Any, ...]]:
        return self._query(
            "SELECT id, started_at, finished_at, command, host, threads, status, info FROM runs "
            "ORDER BY id DESC LIMIT ?",
            (limit,),
        )


def _copy_atomic(src: Path, dst: Path) -> None:
    dst.parent.mkdir(parents=True, exist_ok=True)
    tmp = dst.with_name(f".{dst.name}.tmp-{os.getpid()}")
    shutil.copyfile(src, tmp)
    if fmt.durable():
        with open(tmp, "rb+") as fh:
            os.fsync(fh.fileno())
    os.replace(tmp, dst)


class LayerView:
    """Random access to a stored layer without loading it: raw shards are memory
    mapped, compressed shards are decoded on first touch and kept in a small LRU
    cache (``cache_bytes``), so full scans of huge layers run in bounded memory."""

    def __init__(
        self, store: Store, plan: LayerPlan, min_value: int, cache_bytes: int = 1 << 30
    ) -> None:
        self.store = store
        self.plan = plan
        self.min_value = min_value
        self.cache_bytes = cache_bytes
        self._maps: OrderedDict[int, npt.NDArray[np.uint8]] = OrderedDict()
        self._records = store.done_shards(plan.n, plan.m)

    @property
    def n(self) -> int:
        return self.plan.n

    def _map(self, shard: int) -> npt.NDArray[np.uint8]:
        mp = self._maps.get(shard)
        if mp is not None:
            self._maps.move_to_end(shard)
            return mp
        mp = fmt.map_payload(self.store.read_path(self._records[shard].path))
        self._maps[shard] = mp
        while (
            len(self._maps) > 1
            and sum(a.nbytes for a in self._maps.values() if not isinstance(a, np.memmap))
            > self.cache_bytes
        ):
            self._maps.popitem(last=False)
        return mp

    def value(self, index: int) -> int:
        if not 0 <= index < self.plan.total:
            raise IndexError(index)
        shard = index // self.plan.shard_words
        lo = shard * self.plan.shard_words
        return self.plan.base + vc.get_raw(self._map(shard), index - lo, self.plan.bits)

    def chunks(self, chunk_words: int = 1 << 24) -> Iterator[tuple[int, npt.NDArray[np.uint8]]]:
        """Yield ``(first_index, F values)`` over the whole layer in index order."""
        chunk_words = max(2, chunk_words - chunk_words % 2)
        for shard in range(self.plan.num_shards):
            lo, hi = self.plan.shard_range(shard)
            mp = self._map(shard)
            for a in range(lo, hi, chunk_words):
                b = min(a + chunk_words, hi)
                ra = vc.payload_bytes(a - lo, self.plan.bits)
                rb = vc.payload_bytes(b - lo, self.plan.bits)
                vals = vc.unpack(np.asarray(mp[ra:rb]), b - a, self.plan.bits)
                yield a, vals + np.uint8(self.plan.base)

    def histogram(self) -> dict[int, int]:
        lib = native.load()
        total = np.zeros(256, dtype=np.uint64)
        for shard in range(self.plan.num_shards):
            lo, hi = self.plan.shard_range(shard)
            total += lib.histogram(np.ascontiguousarray(self._map(shard)), hi - lo, self.plan.bits)
        return {self.plan.base + i: int(c) for i, c in enumerate(total) if c}

    def find(self, value: int, limit: int = 100) -> list[int]:
        """Canonical indices with F == value (in index order, at most ``limit``)."""
        lib = native.load()
        raw = value - self.plan.base
        out: list[int] = []
        if not 0 <= raw <= (vc.NIBBLE_MAX if self.plan.bits == 4 else 254):
            return out
        for shard in range(self.plan.num_shards):
            lo, hi = self.plan.shard_range(shard)
            mp = np.ascontiguousarray(self._map(shard))
            got = lib.find_value(mp, 0, hi - lo, self.plan.bits, raw, limit - len(out))
            out.extend(int(x) + lo for x in got)
            if len(out) >= limit:
                break
        return out
