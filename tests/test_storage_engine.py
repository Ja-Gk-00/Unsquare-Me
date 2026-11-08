from __future__ import annotations

import os
from pathlib import Path

import numpy as np
import pytest

from dedupgraph import codec, native
from dedupgraph.engine import Engine, EngineConfig, MemoryBudgetError
from dedupgraph.kernels import NativeBinaryKernel, PythonKernel
from dedupgraph.stats import LayerStats
from dedupgraph.storage import Store, StoreError
from dedupgraph.storage import format as fmt

from .conftest import build_in_memory

N = 18  # with shard_log2 = 6 the top layers have thousands of shards


@pytest.fixture(scope="module")
def reference(native_kernel):
    return build_in_memory(native_kernel, N)


def assert_store_matches(store: Store, reference, n_max: int = N, m: int = 0) -> None:
    for n in range(1, n_max + 1):
        assert store.is_complete(n, m), n
        layer = store.load_layer(n, m)
        assert np.array_equal(layer.raw, reference[n][0].raw), n
        assert store.stats(n, m).to_json() == reference[n][1].to_json(), n


# ---------------------------------------------------------------- format


def test_shard_roundtrip_and_corruption(tmp_path: Path) -> None:
    payload = np.arange(1000, dtype=np.uint8)
    st = LayerStats(words=2000, max_value=3, min_value=1, witnesses=[5])
    p = tmp_path / "x" / "s.ddl"
    h = fmt.write_shard(
        p,
        alphabet=2,
        n=12,
        m=0,
        bits=4,
        base=2,
        shard=1,
        num_shards=3,
        index_lo=2000,
        index_hi=4000,
        payload=payload,
        stats=st,
    )
    assert fmt.read_header(p) == h
    assert fmt.verify_shard(p).payload_len == 1000
    assert fmt.read_stats(p).to_json() == st.to_json()
    assert np.array_equal(fmt.map_payload(p), payload)
    assert not list(p.parent.glob(".*tmp*"))  # atomic write leaves no temp files

    raw = bytearray(p.read_bytes())
    raw[fmt.HEADER_SIZE + 10] ^= 0xFF  # flip payload bits
    p.write_bytes(raw)
    with pytest.raises(fmt.ShardFormatError, match="payload checksum"):
        fmt.verify_shard(p)
    raw[20] ^= 0xFF  # corrupt the header
    p.write_bytes(raw)
    with pytest.raises(fmt.ShardFormatError, match="header checksum"):
        fmt.read_header(p)
    p.write_bytes(bytes(raw[:-3]))
    with pytest.raises(fmt.ShardFormatError):
        fmt.read_header(p)


def test_store_create_open(tmp_path: Path) -> None:
    s = Store.create(tmp_path / "s", alphabet=3, shard_log2=10)
    s.close()
    with pytest.raises(StoreError):
        Store.create(tmp_path / "s")
    with Store.open(tmp_path / "s") as s2:
        assert (s2.alphabet, s2.shard_log2) == (3, 10)
    with pytest.raises(StoreError):
        Store.open_or_create(tmp_path / "s", alphabet=2)
    with pytest.raises(StoreError):
        Store.open(tmp_path / "missing")


def test_plan_is_persistent(store: Store) -> None:
    p = store.plan(12)
    assert (p.total, p.shard_words, p.num_shards, p.bits, p.base) == (2048, 64, 32, 4, 2)
    assert p.shard_range(31) == (1984, 2048)
    assert store.plan(12) == p
    with pytest.raises(ValueError):
        store.plan(5, m=5)


# ---------------------------------------------------------------- engine


def test_engine_builds_identical_layers(store: Store, reference) -> None:
    with Engine(store) as eng:
        results = eng.build(N)
    assert [r.stats.max_value for r in results] == [
        reference[n][1].max_value for n in range(1, N + 1)
    ]
    assert_store_matches(store, reference)
    assert store.verify(deep=True) == []
    # a second build is a no-op
    with Engine(store) as eng:
        assert all(r.computed_shards == 0 for r in eng.build(N))


def test_engine_streaming_mode_equals_kept_mode(tmp_path: Path, reference) -> None:
    s = Store.create(tmp_path / "s", shard_log2=8)
    tiny = 3 * sum(codec.payload_bytes(1 << (n - 1), 4) for n in range(N // 2, N)) // 2
    with Engine(s, EngineConfig(memory_budget=tiny)) as eng:
        eng.build(N)
    assert_store_matches(s, reference)
    resident_only = EngineConfig(memory_budget=1 << 10, mode="resident")
    with Engine(s, resident_only) as eng, pytest.raises(MemoryBudgetError):
        eng.build(N + 1)
    with Engine(s, EngineConfig(memory_budget=1 << 16)) as eng:  # auto: falls back to gather
        eng.build(N + 1)
    assert s.is_complete(N + 1)


def test_engine_resume_after_interrupt(store: Store, reference, monkeypatch) -> None:
    calls = {"n": 0}
    real = NativeBinaryKernel.compute

    def flaky(self, **kw):
        if kw["n"] == N:
            calls["n"] += 1
            if calls["n"] == 5:
                raise KeyboardInterrupt
        return real(self, **kw)

    monkeypatch.setattr(NativeBinaryKernel, "compute", flaky)
    with Engine(store) as eng, pytest.raises(KeyboardInterrupt):
        eng.build(N)
    assert not store.is_complete(N)
    assert len(store.done_shards(N)) == 4
    monkeypatch.setattr(NativeBinaryKernel, "compute", real)
    with Engine(store) as eng:
        res = eng.build(N)
    assert res[-1].computed_shards == store.plan(N).num_shards - 4
    assert_store_matches(store, reference)


def test_orphan_shards_are_adopted(store: Store, reference) -> None:
    with Engine(store) as eng:
        eng.build(N)
    # simulate a crash between rename and catalog insert
    with store._tx() as c:
        c.execute("DELETE FROM shards WHERE n=? AND shard IN (0, 3)", (N,))
        c.execute("UPDATE layers SET complete=0 WHERE n=?", (N,))
    with Engine(store) as eng:
        res = eng.compute_layer(N)
    assert res.computed_shards == 0
    assert_store_matches(store, reference)


def test_distributed_shards_merge(tmp_path: Path, reference) -> None:
    a = Store.create(tmp_path / "a", shard_log2=10)
    b = Store.create(tmp_path / "b", shard_log2=10)
    for s in (a, b):
        with Engine(s) as eng:
            eng.build(N - 1)
    num = a.plan(N).num_shards
    with Engine(a) as eng:
        eng.compute_layer(N, shards=range(0, num // 2))
    with Engine(b) as eng:
        eng.compute_layer(N, shards=range(num // 2, num))
    assert not a.is_complete(N) and not b.is_complete(N)
    copied = a.merge_from(b)
    assert copied == num - num // 2
    assert_store_matches(a, reference)
    c = Store.create(tmp_path / "c", shard_log2=7)
    with pytest.raises(StoreError, match="incompatible"):
        c.plan(N)
        c.merge_from(a)


def test_rebuild_catalog_from_files(store: Store, reference) -> None:
    with Engine(store) as eng:
        eng.build(N)
    root = store.root
    store.close()
    os.remove(root / "catalog.sqlite")
    s = Store.create(root, shard_log2=6)
    found = s.rebuild_catalog()
    assert found == sum(s.plan(n).num_shards for n in range(1, N + 1))
    assert_store_matches(s, reference)
    s.close()


@pytest.mark.parametrize("codec", ["none", "zstd"])
@pytest.mark.parametrize("where", [0, 12, -1])
def test_verify_detects_corruption(tmp_path: Path, codec: str, where: int) -> None:
    store = Store.create(tmp_path / "s", shard_log2=12, codec=codec)
    with Engine(store) as eng:
        eng.build(16)
    rec = store.done_shards(16)[0]
    path = store.root / rec.path
    h = fmt.read_header(path)
    raw = bytearray(path.read_bytes())
    pos = fmt.HEADER_SIZE + (where if where >= 0 else h.payload_len - 1)
    raw[pos] ^= 0x01
    path.write_bytes(raw)
    problems = store.verify(deep=True)
    assert any(rec.path in p for p in problems), problems
    with pytest.raises(fmt.ShardFormatError):
        store.load_layer(16)


@pytest.mark.parametrize("codec", ["none", "zstd"])
def test_codecs_roundtrip_through_engine(tmp_path: Path, codec: str, reference) -> None:
    s = Store.create(tmp_path / "s", shard_log2=10, codec=codec)
    with Engine(s) as eng:
        eng.build(N)
    assert_store_matches(s, reference)
    assert s.verify(deep=True) == []
    v = s.view(N)
    assert v.value(12345) == reference[N][0].value(12345)


def test_compact_switches_codec(tmp_path: Path, reference) -> None:
    s = Store.create(tmp_path / "s", shard_log2=10, codec="none")
    with Engine(s) as eng:
        eng.build(N)
    before = s.disk_usage()
    s.set_codec("zstd")
    k, b, a = s.compact()
    assert k == sum(s.plan(n).num_shards for n in range(1, N + 1)) and a < b
    assert s.disk_usage() < before
    assert_store_matches(s, reference)
    assert s.compact() == (0, 0, 0)
    with pytest.raises(ValueError):
        s.set_codec("lz4")


def test_reads_format_v1_files(tmp_path: Path) -> None:
    """Shards written by format v1 (no codec field) remain readable."""
    payload = np.arange(64, dtype=np.uint8)
    st = LayerStats(words=128, max_value=2, min_value=0)
    lib = native.load()
    stats_raw = st.dumps().encode()
    body = fmt._HEADER_V1.pack(
        fmt.MAGIC, 1, fmt.HEADER_SIZE, 2, 8, 0, 4, 2, 0, 1, 0, 128, payload.nbytes,
        lib.crc32c(payload), len(stats_raw), lib.crc32c(stats_raw), 0.0,
    )  # fmt: skip
    head = body + fmt._HEADER_CRC.pack(lib.crc32c(body))
    p = tmp_path / "old.ddl"
    p.write_bytes(head + b"\0" * (fmt.HEADER_SIZE - len(head)) + payload.tobytes() + stats_raw)
    h = fmt.verify_shard(p)
    assert (h.version, h.codec, h.raw_len) == (1, fmt.CODEC_NONE, 64)
    assert np.array_equal(fmt.map_payload(p), payload)


def test_overflow_escalates_to_8_bits(store: Store, reference, monkeypatch) -> None:
    real = NativeBinaryKernel.compute

    def narrow(self, **kw):  # pretend 4 bits are not enough for layer 15
        if kw["n"] == 15 and kw["out_bits"] == 4:
            raise native.OverflowInLayer(1, "forced")
        return real(self, **kw)

    monkeypatch.setattr(NativeBinaryKernel, "compute", narrow)
    with Engine(store) as eng:
        eng.build(N)
    assert store.plan(15).bits == 8
    for n in range(1, N + 1):
        layer = store.load_layer(n)
        vals = codec.unpack(layer.raw, 1 << (n - 1), layer.bits).astype(int) + layer.base
        ref = reference[n][0]
        expect = codec.unpack(ref.raw, 1 << (n - 1), ref.bits).astype(int) + ref.base
        assert np.array_equal(vals, expect), n


def test_fm_layers_in_store(store: Store, native_kernel) -> None:
    ref = build_in_memory(native_kernel, 16, m=8)
    with Engine(store) as eng:
        eng.build(16, m=8)
        with pytest.raises(ValueError):
            eng.build(10, m=2)
    for n in range(9, 17):
        assert np.array_equal(store.load_layer(n, 8).raw, ref[n][0].raw)
    assert store.value_table(8) == {n: ref[n][1].max_value for n in range(9, 17)}


def test_ternary_store_with_python_kernel(tmp_path: Path) -> None:
    s = Store.create(tmp_path / "t", alphabet=3, shard_log2=4)
    ref = build_in_memory(PythonKernel(3), 7)
    with Engine(s) as eng:
        assert eng.kernel.name == "python"
        eng.build(7)
    for n in range(1, 8):
        assert np.array_equal(s.load_layer(n).raw, ref[n][0].raw)


def test_layer_view_cache_is_bounded(tmp_path: Path, reference) -> None:
    s = Store.create(tmp_path / "s", shard_log2=10, codec="zstd")
    with Engine(s) as eng:
        eng.build(N)
    v = s.view(N)
    v.cache_bytes = 3 * 512  # three decoded shards of 2^10 nibbles
    total = 0
    for _, vals in v.chunks(1 << 9):
        total += int(vals.astype(np.int64).sum())
        assert len(v._maps) <= 3
    ref = reference[N][0]
    expect = codec.unpack(ref.raw, 1 << (N - 1), 4).astype(np.int64) + ref.base
    assert total == int(expect.sum())
    assert v.histogram() == dict(s.stats(N).histogram)


@pytest.mark.parametrize("m", [0, 7])
def test_engine_gather_mode_equals_resident(tmp_path: Path, native_kernel, m: int) -> None:
    ref = build_in_memory(native_kernel, N, m=m)
    s = Store.create(tmp_path / "g", shard_log2=10)
    with Engine(s, EngineConfig(mode="gather", gather_whole_bytes=1 << 10)) as eng:
        eng.build(N, m)
    start = m + 1 if m else 1
    for n in range(start, N + 1):
        assert np.array_equal(s.load_layer(n, m).raw, ref[n][0].raw), n
        assert s.stats(n, m).to_json() == ref[n][1].to_json(), n


def test_engine_auto_switches_to_gather_under_small_budget(tmp_path: Path, reference) -> None:
    s = Store.create(tmp_path / "a", shard_log2=10)
    with Engine(s) as eng:
        eng.build(N - 2)
    budget = codec.payload_bytes(1 << (N - 3), 4)  # below the child layers of N-1 and N
    with Engine(s, EngineConfig(memory_budget=budget, gather_whole_bytes=1 << 12)) as eng:
        assert eng._gatherer_if_needed(N - 1, 0, s.plan(N - 1)) is not None
        eng.build(N)
    assert_store_matches(s, reference)


def test_staging_fast_tier(tmp_path: Path, reference) -> None:
    root, fast = tmp_path / "hdd", tmp_path / "nvme"
    Store.create(root, shard_log2=10).close()
    s = Store.open(root, cache_root=fast)
    with Engine(s, EngineConfig(mode="gather", gather_whole_bytes=1 << 11)) as eng:
        eng.build(N)
    assert_store_matches(s, reference)
    staged = s.staged_layers()
    assert staged and (N - 1, 0) in staged  # written through for the next layer
    assert (N, 0) not in staged  # the top layer is not needed as a child
    rec = s.done_shards(N - 1)[0]
    assert s.read_path(rec.path).is_relative_to(fast)
    # a damaged / partial fast-tier copy is ignored in favour of the archive
    (fast / rec.path).write_bytes(b"x")
    assert s.read_path(rec.path).is_relative_to(root)
    s.unstage_layer(N - 1)
    assert (N - 1, 0) not in s.staged_layers()
    with Engine(s, EngineConfig(mode="gather", gather_whole_bytes=1 << 11)) as eng:
        eng._stage_children(N, 0)
    assert (N - 1, 0) in s.staged_layers()
    assert s.verify() == []


def test_staging_respects_budget(tmp_path: Path, reference) -> None:
    root, fast = tmp_path / "hdd", tmp_path / "nvme"
    Store.create(root, shard_log2=10).close()
    s = Store.open(root, cache_root=fast)
    cfg = EngineConfig(mode="gather", gather_whole_bytes=1 << 11, stage_bytes=4096)
    with Engine(s, cfg) as eng:
        eng.build(N)
    assert_store_matches(s, reference)
    assert sum(s.staged_layers().values()) <= 4096  # nothing large was staged/written through
