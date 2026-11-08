from __future__ import annotations

import random
from pathlib import Path

import numpy as np
import pytest

from dedupgraph import codec, native, words
from dedupgraph.engine import Engine
from dedupgraph.gather import Gatherer, Segment, merge, move_interval, plan_shard
from dedupgraph.kernels import NativeBinaryKernel
from dedupgraph.storage import Store


def test_move_interval_is_a_superset_of_all_children() -> None:
    """Exhaustive: every child of every word in a range lies in its move's interval."""
    rng = random.Random(7)
    for _ in range(60):
        n = rng.randint(4, 13)
        total = 1 << (n - 1)
        lo = rng.randrange(0, total) & ~1
        hi = min(total, lo + rng.choice([2, 6, 16, 50, 256, total]))
        for v in range(lo, hi):
            w = words.word_of(n, v)
            for i, p in words.squares(w):
                j = n - 2 * p - i  # LSB position of the deleted (lower) block
                iv = move_interval(n, p, j, lo, hi)
                assert iv is not None, (n, lo, hi, v, i, p)
                c = words.index_of(w[: i + p] + w[i + 2 * p :])[1]
                assert iv[0] <= c < iv[1], (n, lo, hi, v, p, j, c, iv)
                assert iv[0] % 2 == 0


def test_far_moves_are_pruned_when_the_prefix_has_no_square() -> None:
    n = 30
    lo, hi = 0b0101010101 << 19, (0b0101010101 << 19) + (1 << 19)
    iv = move_interval(n, 1, 25, lo, hi)  # bits 25,26 = 0,1: no period-1 square there
    assert iv is None
    assert move_interval(n, 2, 20, lo, hi) is not None  # 0101 is a period-2 square


def test_merge() -> None:
    assert merge([(10, 20), (0, 4), (18, 30), (100, 110)], gap=0) == [[0, 4], [10, 30], [100, 110]]


def test_shard_working_set_is_small() -> None:
    n, s = 36, 28
    sizes = []
    for shard in range(0, 1 << (n - 1 - s), 9):
        gp = plan_shard(n, 0, shard << s, (shard + 1) << s, whole=set())
        sizes.append(gp.words() / (1 << s))
    assert max(sizes) < 40 and np.mean(sizes) < 10  # in units of one shard


@pytest.mark.parametrize("m", [0, 7])
def test_gather_mode_equals_resident_mode(tmp_path: Path, m: int) -> None:
    store = Store.create(tmp_path / "s", shard_log2=9, codec="zstd")
    with Engine(store) as eng:
        eng.build(19, m)
    n = 20
    kernel = NativeBinaryKernel()
    children = {c: store.load_layer(c, m) for c in range(n // 2, n) if c > m}
    total = 1 << (n - 1)
    base = codec.lower_bound(n, m)
    ref = np.zeros(codec.payload_bytes(total, 4), np.uint8)
    ref_st = kernel.compute(
        n=n, m=m, lo=0, hi=total, children=children, out=ref, out_bits=4, out_base=base
    )
    g = Gatherer(store, n, m, whole_bytes=0)  # force gathering of every child layer
    merged = None
    for lo in range(0, total, 1 << 13):
        hi = lo + (1 << 13)
        gat = g.gather(lo, hi)
        out = np.zeros(codec.payload_bytes(hi - lo, 4), np.uint8)
        st = kernel.compute(
            n=n,
            m=m,
            lo=lo,
            hi=hi,
            children=gat.children,
            out=out,
            out_bits=4,
            out_base=base,
            segments=gat.segments,
        )
        assert np.array_equal(out, ref[lo // 2 : hi // 2]), lo
        merged = st if merged is None else merged.merge(st)
        assert gat.nbytes < 40 * (hi - lo)
    assert merged is not None and merged.to_json() == ref_st.to_json()


def test_out_of_segment_access_is_an_error(tmp_path: Path) -> None:
    store = Store.create(tmp_path / "s", shard_log2=9)
    with Engine(store) as eng:
        eng.build(15)
    g = Gatherer(store, 16, 0, whole_bytes=0)
    gat = g.gather(0, 1 << 10)
    (p, j), sg = next(iter(gat.segments.items()))
    gat.segments[(p, j)] = Segment(sg.raw, sg.start, 0)  # truncate one segment
    out = np.zeros(1 << 9, np.uint8)
    with pytest.raises(native.KernelError, match="outside"):
        NativeBinaryKernel().compute(
            n=16,
            m=0,
            lo=0,
            hi=1 << 10,
            children=gat.children,
            out=out,
            out_bits=4,
            out_base=codec.lower_bound(16),
            segments=gat.segments,
        )


def test_read_index_range_matches_full_load(tmp_path: Path) -> None:
    for c in ("none", "zstd"):
        store = Store.create(tmp_path / c, shard_log2=10, codec=c)
        with Engine(store) as eng:
            eng.build(16)
        full = store.load_layer(16).raw
        for a, b in [(0, 2), (2, 1000), (1000, 5000), (30000, 1 << 15), (0, 1 << 15)]:
            assert np.array_equal(store.read_index_range(16, 0, a, b), full[a // 2 : b // 2])
