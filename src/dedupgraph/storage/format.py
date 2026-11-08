"""Self-describing shard files.

Layout (little endian)::

    [0, 4096)          header (fixed struct, zero padded, CRC32C protected)
    [4096, 4096+P)     payload (P = stored bytes), encoded with ``codec``:
                         codec 0 "none": the packed values themselves (mmap-able)
                         codec 1 "zstd": u32 nchunks, u32 chunk_bytes, u64[nchunks]
                                         frame sizes, then independent zstd frames
                                         (parallel (de)compression, ~3.5-4x smaller)
    [4096+P, ...)      statistics trailer: UTF-8 JSON (CRC32C protected)

``payload_crc`` is the CRC32C of the *decoded* values, so integrity is checked
end to end whatever the codec.  Every shard carries everything needed to
re-create its catalog entry: a store can be rebuilt from its files alone and
shards computed on different machines are merged by copying files.

Format history: v1 (no codec field, always raw) is still read.
"""

from __future__ import annotations

import os
import struct
import threading
import time
from collections import OrderedDict
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass, replace
from functools import cache
from pathlib import Path

import numpy as np
import numpy.typing as npt

from dedupgraph import native
from dedupgraph.stats import LayerStats

try:  # Python >= 3.14
    from compression import zstd as _zstd

    HAVE_ZSTD = True
except ImportError:  # pragma: no cover - depends on the interpreter
    _zstd = None  # type: ignore[assignment]
    HAVE_ZSTD = False

MAGIC = b"DDGRAPH\x01"
FORMAT_VERSION = 2
HEADER_SIZE = 4096
_HEADER_V1 = struct.Struct("<8sIIIIiIiIIQQQIQId")
_HEADER_V2 = struct.Struct("<8sIIIIiIiIIQQQIQIdIQ")
_HEADER_CRC = struct.Struct("<I")
_VERSION_AT = struct.Struct("<8sI")

CODEC_NONE = 0
CODEC_ZSTD = 1
CODECS = {"none": CODEC_NONE, "zstd": CODEC_ZSTD}
CODEC_NAMES = {v: k for k, v in CODECS.items()}
CHUNK_BYTES = 8 << 20
ZSTD_LEVEL = 3
IO_STEP = 64 << 20


def durable() -> bool:
    """fsync shard files (disable only for tests: DEDUPGRAPH_NO_FSYNC=1)."""
    return os.environ.get("DEDUPGRAPH_NO_FSYNC") != "1"


class ShardFormatError(ValueError):
    """A shard file is malformed or corrupted."""


@cache
def _pool() -> ThreadPoolExecutor:
    return ThreadPoolExecutor(
        max_workers=min(8, os.cpu_count() or 1), thread_name_prefix="dd-codec"
    )


def default_codec() -> str:
    return "zstd" if HAVE_ZSTD else "none"


@dataclass(frozen=True)
class ShardHeader:
    alphabet: int
    n: int
    m: int
    bits: int
    base: int
    shard: int
    num_shards: int
    index_lo: int
    index_hi: int
    payload_len: int  # stored bytes
    payload_crc: int  # CRC32C of the decoded values
    stats_len: int
    stats_crc: int
    created: float
    codec: int = CODEC_NONE
    raw_len: int = -1  # decoded bytes (== payload_len for codec none)
    version: int = FORMAT_VERSION

    def __post_init__(self) -> None:
        if self.raw_len < 0:
            object.__setattr__(self, "raw_len", self.payload_len)

    @property
    def words(self) -> int:
        return self.index_hi - self.index_lo

    @property
    def file_size(self) -> int:
        return HEADER_SIZE + self.payload_len + self.stats_len

    def pack(self) -> bytes:
        body = _HEADER_V2.pack(
            MAGIC, FORMAT_VERSION, HEADER_SIZE, self.alphabet, self.n, self.m, self.bits,
            self.base, self.shard, self.num_shards, self.index_lo, self.index_hi,
            self.payload_len, self.payload_crc, self.stats_len, self.stats_crc, self.created,
            self.codec, self.raw_len,
        )  # fmt: skip
        crc = native.load().crc32c(body)
        raw = body + _HEADER_CRC.pack(crc)
        return raw + b"\0" * (HEADER_SIZE - len(raw))

    @classmethod
    def unpack(cls, raw: bytes) -> ShardHeader:
        if len(raw) < _HEADER_V1.size + _HEADER_CRC.size:
            raise ShardFormatError("truncated header")
        magic, version = _VERSION_AT.unpack_from(raw)
        if magic != MAGIC:
            raise ShardFormatError("not a dedupgraph shard (bad magic)")
        if version not in (1, 2):
            raise ShardFormatError(f"unsupported shard format version {version}")
        st = _HEADER_V1 if version == 1 else _HEADER_V2
        body = raw[: st.size]
        (crc,) = _HEADER_CRC.unpack_from(raw, st.size)
        if native.load().crc32c(body) != crc:
            raise ShardFormatError("header checksum mismatch")
        fields = st.unpack(body)
        if fields[2] != HEADER_SIZE:
            raise ShardFormatError("unexpected header size")
        (alphabet, n, m, bits, base, shard, num_shards, lo, hi, plen, pcrc, slen, scrc,
         created) = fields[3:17]  # fmt: skip
        codec, raw_len = (CODEC_NONE, plen) if version == 1 else fields[17:19]
        if codec not in CODEC_NAMES:
            raise ShardFormatError(f"unknown payload codec {codec}")
        return cls(alphabet, n, m, bits, base, shard, num_shards, lo, hi, plen, pcrc, slen,
                   scrc, created, codec, raw_len, version)  # fmt: skip


# ---------------------------------------------------------------------- codecs


def _encode(payload: npt.NDArray[np.uint8], codec: int, level: int) -> list[bytes | memoryview]:
    view = memoryview(payload).cast("B")
    if codec == CODEC_NONE:
        return [view]
    if not HAVE_ZSTD:
        raise ShardFormatError("zstd codec requires Python >= 3.14 (compression.zstd)")
    chunks = [view[i : i + CHUNK_BYTES] for i in range(0, len(view), CHUNK_BYTES)]
    opts: dict[int, int] = {  # per-frame xxhash so range reads are integrity-checked
        int(_zstd.CompressionParameter.compression_level): level,
        int(_zstd.CompressionParameter.checksum_flag): 1,
    }
    frames = list(_pool().map(lambda c: _zstd.compress(c, options=opts), chunks))
    table = struct.pack(f"<II{len(frames)}Q", len(frames), CHUNK_BYTES, *map(len, frames))
    return [table, *frames]


def _decode_into(stored: bytes | memoryview, codec: int, out: npt.NDArray[np.uint8]) -> None:
    if codec == CODEC_NONE:
        out[:] = np.frombuffer(stored, dtype=np.uint8)
        return
    if not HAVE_ZSTD:
        raise ShardFormatError("zstd codec requires Python >= 3.14 (compression.zstd)")
    try:
        nchunks, chunk = struct.unpack_from("<II", stored)
        if nchunks > len(stored) // 8 or chunk == 0:
            raise ShardFormatError("corrupted chunk table")
        sizes = struct.unpack_from(f"<{nchunks}Q", stored, 8)
    except struct.error as exc:
        raise ShardFormatError(f"corrupted chunk table: {exc}") from exc
    pos = 8 + 8 * nchunks
    jobs = []
    for i, size in enumerate(sizes):
        jobs.append((i * chunk, stored[pos : pos + size]))
        pos += size
    if pos != len(stored):
        raise ShardFormatError("compressed payload has trailing or missing bytes")

    def work(job: tuple[int, bytes | memoryview]) -> None:
        off, frame = job
        try:
            data = _zstd.decompress(frame)
        except _zstd.ZstdError as exc:
            raise ShardFormatError(f"corrupted zstd frame: {exc}") from exc
        if off + len(data) > out.nbytes:
            raise ShardFormatError("decompressed payload larger than expected")
        out[off : off + len(data)] = np.frombuffer(data, dtype=np.uint8)

    list(_pool().map(work, jobs))


# ---------------------------------------------------------------------- files


def _fsync_dir(path: Path) -> None:
    try:
        fd = os.open(path, os.O_RDONLY)
    except OSError:
        return
    try:
        os.fsync(fd)
    except OSError:
        pass  # not supported on some filesystems (e.g. exFAT)
    finally:
        os.close(fd)


def write_shard(
    path: Path,
    *,
    alphabet: int,
    n: int,
    m: int,
    bits: int,
    base: int,
    shard: int,
    num_shards: int,
    index_lo: int,
    index_hi: int,
    payload: npt.NDArray[np.uint8],
    stats: LayerStats,
    codec: str = "none",
    level: int = ZSTD_LEVEL,
    drop_cache: bool = True,
) -> ShardHeader:
    """Atomically write a shard (tmp file + fsync + rename).  Returns its header."""
    lib = native.load()
    payload = np.ascontiguousarray(payload, dtype=np.uint8)
    code = CODECS[codec]
    parts = _encode(payload, code, level)
    stats_raw = stats.dumps().encode()
    header = ShardHeader(
        alphabet=alphabet, n=n, m=m, bits=bits, base=base, shard=shard, num_shards=num_shards,
        index_lo=index_lo, index_hi=index_hi, payload_len=sum(len(p) for p in parts),
        payload_crc=lib.crc32c(payload), stats_len=len(stats_raw),
        stats_crc=lib.crc32c(stats_raw), created=time.time(), codec=code,
        raw_len=payload.nbytes,
    )  # fmt: skip
    path.parent.mkdir(parents=True, exist_ok=True)
    tmp = path.with_name(f".{path.name}.tmp-{os.getpid()}")
    fd = os.open(tmp, os.O_WRONLY | os.O_CREAT | os.O_TRUNC, 0o644)
    try:
        with os.fdopen(fd, "wb", buffering=0, closefd=False) as fh:
            fh.write(header.pack())
            for part in parts:
                mv = memoryview(part)
                for off in range(0, len(mv), IO_STEP):
                    fh.write(mv[off : off + IO_STEP])
            fh.write(stats_raw)
        if durable():
            os.fsync(fd)
        if drop_cache and hasattr(os, "posix_fadvise"):
            os.posix_fadvise(fd, 0, 0, os.POSIX_FADV_DONTNEED)
    except BaseException:
        os.close(fd)
        tmp.unlink(missing_ok=True)
        raise
    os.close(fd)
    os.replace(tmp, path)
    if durable():
        _fsync_dir(path.parent)
    return header


def read_header(path: Path) -> ShardHeader:
    with open(path, "rb") as fh:
        header = ShardHeader.unpack(fh.read(HEADER_SIZE))
    size = path.stat().st_size
    if size != header.file_size:
        raise ShardFormatError(f"{path}: size {size} != expected {header.file_size}")
    return header


def read_stats(path: Path, header: ShardHeader | None = None) -> LayerStats:
    header = header or read_header(path)
    with open(path, "rb") as fh:
        fh.seek(HEADER_SIZE + header.payload_len)
        raw = fh.read(header.stats_len)
    if native.load().crc32c(raw) != header.stats_crc:
        raise ShardFormatError(f"{path}: statistics checksum mismatch")
    return LayerStats.loads(raw.decode())


def _read_stored(path: Path, header: ShardHeader, into: memoryview | None = None) -> memoryview:
    buf = into if into is not None else memoryview(bytearray(header.payload_len))
    with open(path, "rb", buffering=0) as fh:
        fh.seek(HEADER_SIZE)
        got = 0
        while got < header.payload_len:
            k = fh.readinto(buf[got : min(got + IO_STEP, header.payload_len)])
            if not k:
                raise ShardFormatError(f"{path}: truncated payload")
            got += k
    return buf


def read_payload_into(
    path: Path, out: npt.NDArray[np.uint8], header: ShardHeader | None = None, verify: bool = True
) -> ShardHeader:
    """Decode the payload into ``out`` (exactly raw_len bytes); optionally verify the CRC."""
    header = header or read_header(path)
    if out.nbytes != header.raw_len:
        raise ValueError(f"buffer has {out.nbytes} bytes, payload has {header.raw_len}")
    if header.codec == CODEC_NONE:
        _read_stored(path, header, memoryview(out).cast("B"))
    else:
        _decode_into(_read_stored(path, header), header.codec, out)
    if verify and native.load().crc32c(out) != header.payload_crc:
        raise ShardFormatError(f"{path}: payload checksum mismatch")
    return header


def map_payload(path: Path, header: ShardHeader | None = None) -> npt.NDArray[np.uint8]:
    """Random-access view of the decoded payload: a read-only memory map for raw
    shards, a decoded in-memory copy for compressed ones."""
    header = header or read_header(path)
    if header.raw_len == 0:
        return np.zeros(0, dtype=np.uint8)
    if header.codec == CODEC_NONE:
        return np.memmap(path, dtype=np.uint8, mode="r", offset=HEADER_SIZE,
                         shape=(header.payload_len,))  # fmt: skip
    out = np.empty(header.raw_len, dtype=np.uint8)
    read_payload_into(path, out, header, verify=False)
    return out


# ---------------------------------------------------------------------- range reads

_FRAME_CACHE_BYTES = 768 << 20
_frame_cache: OrderedDict[tuple[str, int, int], bytes] = OrderedDict()
_frame_cache_size = [0]  # mutable holder (guarded by _frame_lock)
_frame_lock = threading.Lock()


@cache
def _chunk_table(path_key: str, mtime_ns: int, payload_len: int) -> tuple[int, list[int]]:
    """(chunk_bytes, absolute file offsets of every frame + end) of a zstd payload."""
    del mtime_ns, payload_len
    with open(path_key, "rb") as fh:
        fh.seek(HEADER_SIZE)
        nchunks, chunk = struct.unpack("<II", fh.read(8))
        sizes = struct.unpack(f"<{nchunks}Q", fh.read(8 * nchunks))
    offs = [HEADER_SIZE + 8 + 8 * nchunks]
    for s in sizes:
        offs.append(offs[-1] + s)
    return chunk, offs


def _frame(path: Path, mtime_ns: int, offs: list[int], idx: int) -> bytes:
    key = (str(path), mtime_ns, idx)
    with _frame_lock:
        hit = _frame_cache.get(key)
        if hit is not None:
            _frame_cache.move_to_end(key)
            return hit
    with open(path, "rb", buffering=0) as fh:
        comp = os.pread(fh.fileno(), offs[idx + 1] - offs[idx], offs[idx])
    try:
        data = _zstd.decompress(comp)
    except _zstd.ZstdError as exc:
        raise ShardFormatError(f"{path}: corrupted zstd frame {idx}: {exc}") from exc
    with _frame_lock:
        _frame_cache[key] = data
        _frame_cache_size[0] += len(data)
        while _frame_cache_size[0] > _FRAME_CACHE_BYTES and len(_frame_cache) > 1:
            _, old = _frame_cache.popitem(last=False)
            _frame_cache_size[0] -= len(old)
    return data


def read_payload_range(
    path: Path, header: ShardHeader, offset: int, out: npt.NDArray[np.uint8]
) -> None:
    """Decode payload bytes [offset, offset + out.nbytes) into ``out`` without decoding
    the rest of the shard (zstd: only the overlapping 8 MiB frames, cached)."""
    end = offset + out.nbytes
    if offset < 0 or end > header.raw_len:
        raise ValueError("range outside the payload")
    if out.nbytes == 0:
        return
    if header.codec == CODEC_NONE:
        view = memoryview(out).cast("B")
        with open(path, "rb", buffering=0) as fh:
            got = 0
            while got < out.nbytes:
                k = os.preadv(fh.fileno(), [view[got:]], HEADER_SIZE + offset + got)
                if not k:
                    raise ShardFormatError(f"{path}: truncated payload")
                got += k
        return
    mtime = path.stat().st_mtime_ns
    chunk, offs = _chunk_table(str(path), mtime, header.payload_len)
    first, last = offset // chunk, (end - 1) // chunk

    def work(idx: int) -> None:
        data = _frame(path, mtime, offs, idx)
        a = max(offset, idx * chunk)
        b = min(end, idx * chunk + len(data))
        if b - a != min(end, (idx + 1) * chunk) - a:
            raise ShardFormatError(f"{path}: short zstd frame {idx}")
        out[a - offset : b - offset] = np.frombuffer(data, dtype=np.uint8)[
            a - idx * chunk : b - idx * chunk
        ]

    list(_pool().map(work, range(first, last + 1)))


def verify_shard(path: Path) -> ShardHeader:
    """Full integrity check (header, payload and statistics checksums)."""
    header = read_header(path)
    buf = np.empty(header.raw_len, dtype=np.uint8)
    read_payload_into(path, buf, header, verify=True)
    read_stats(path, header)
    return header


def recode_shard(path: Path, codec: str, level: int = ZSTD_LEVEL) -> ShardHeader:
    """Rewrite a shard with another payload codec (verified before replacing)."""
    h = read_header(path)
    if CODEC_NAMES[h.codec] == codec:
        return h
    buf = np.empty(h.raw_len, dtype=np.uint8)
    read_payload_into(path, buf, h, verify=True)
    stats = read_stats(path, h)
    new = write_shard(
        path, alphabet=h.alphabet, n=h.n, m=h.m, bits=h.bits, base=h.base, shard=h.shard,
        num_shards=h.num_shards, index_lo=h.index_lo, index_hi=h.index_hi, payload=buf,
        stats=stats, codec=codec, level=level,
    )  # fmt: skip
    return replace(new, created=new.created)
