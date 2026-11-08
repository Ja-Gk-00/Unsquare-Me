from __future__ import annotations

import ctypes

import numpy as np
import pytest

from dedupgraph import codec, native, words
from dedupgraph.analysis import PAPER_F
from dedupgraph.kernels import (
    ChildLayer,
    InfiniteValue,
    NativeBinaryKernel,
    PythonKernel,
    required_children,
)

from .conftest import bfs_distance, build_in_memory, layer_values


def test_required_children() -> None:
    assert required_children(10, 0) == [9, 8, 7, 6, 5]
    assert required_children(10, 6) == [9, 8, 7]
    assert required_children(1, 0) == []


@pytest.mark.parametrize("n_max", [12])
def test_python_kernel_matches_bfs(python_kernel: PythonKernel, n_max: int) -> None:
    layers = build_in_memory(python_kernel, n_max)
    for n, (layer, _) in layers.items():
        vals = layer_values(layer, 1 << (n - 1))
        for idx in range(0, 1 << (n - 1), max(1, (1 << (n - 1)) // 64)):
            assert vals[idx] == bfs_distance(words.word_of(n, idx)), (n, idx)


@pytest.mark.parametrize("m", [3, 5, 8])
def test_python_kernel_fm_matches_bfs(python_kernel: PythonKernel, m: int) -> None:
    layers = build_in_memory(python_kernel, 12, m=m)
    for n, (layer, _) in layers.items():
        vals = layer_values(layer, 1 << (n - 1))
        for idx in range(0, 1 << (n - 1), max(1, (1 << (n - 1)) // 64)):
            assert vals[idx] == bfs_distance(words.word_of(n, idx), m), (n, m, idx)


@pytest.mark.parametrize("m", [0, 3, 6, 9])
@pytest.mark.parametrize("bits", [4, 8])
def test_native_equals_python_values_and_stats(native_kernel, python_kernel, m, bits) -> None:
    nat = build_in_memory(native_kernel, 15, m=m, bits=bits)
    ref = build_in_memory(python_kernel, 15, m=m, bits=bits)
    for n in nat:
        assert np.array_equal(nat[n][0].raw, ref[n][0].raw), n
        assert nat[n][1].to_json() == ref[n][1].to_json(), n


def test_native_without_fullscan_same_values(native_kernel) -> None:
    a = build_in_memory(native_kernel, 18, fullscan=True)
    b = build_in_memory(native_kernel, 18, fullscan=False)
    for n in a:
        assert np.array_equal(a[n][0].raw, b[n][0].raw)
        assert a[n][1].histogram == b[n][1].histogram
        assert not b[n][1].has_moves


def test_native_reproduces_paper_table(native_kernel) -> None:
    layers = build_in_memory(native_kernel, 24)
    assert {n: st.max_value for n, (_, st) in layers.items()} == {
        n: PAPER_F[n] for n in range(1, 25)
    }
    for n, (_, st) in layers.items():
        assert st.bound_violations == 0
        assert st.min_value == codec.lower_bound(n)  # the lower bound is attained


def test_native_shards_compose(native_kernel) -> None:
    layers = build_in_memory(native_kernel, 17)
    children = {n: layer for n, (layer, _) in layers.items() if n < 17}
    whole = layers[17][0].raw
    total = 1 << 16
    base = codec.lower_bound(17)
    merged = None
    for lo in range(0, total, 1 << 12):
        hi = lo + (1 << 12)
        out = np.zeros(codec.payload_bytes(hi - lo, 4), np.uint8)
        st = native_kernel.compute(
            n=17, m=0, lo=lo, hi=hi, children=children, out=out, out_bits=4, out_base=base
        )
        assert np.array_equal(out, whole[lo // 2 : hi // 2])
        merged = st if merged is None else merged.merge(st)
    assert merged.to_json() == layers[17][1].to_json()


def test_native_overflow_is_reported(native_kernel) -> None:
    layers = build_in_memory(native_kernel, 12)
    children = {n: layer for n, (layer, _) in layers.items()}
    out = np.zeros(codec.payload_bytes(1 << 12, 4), np.uint8)
    with pytest.raises(native.OverflowInLayer):  # base far above the true minimum
        native_kernel.compute(
            n=13, m=0, lo=0, hi=1 << 12, children=children, out=out, out_bits=4, out_base=7
        )
    with pytest.raises(native.OverflowInLayer):  # values exceed base + 14
        native_kernel.compute(
            n=13, m=0, lo=0, hi=1 << 12, children=children, out=out, out_bits=4, out_base=-10
        )


def test_native_cancel_and_progress(native_kernel) -> None:
    layers = build_in_memory(native_kernel, 20)
    children = {n: layer for n, (layer, _) in layers.items()}
    out = np.zeros(codec.payload_bytes(1 << 20, 4), np.uint8)
    cancel = ctypes.c_int32(1)
    with pytest.raises(native.Cancelled):
        native_kernel.compute(
            n=21,
            m=0,
            lo=0,
            hi=1 << 20,
            children=children,
            out=out,
            out_bits=4,
            out_base=codec.lower_bound(21),
            cancel=cancel,
        )
    progress = ctypes.c_uint64(0)
    native_kernel.compute(
        n=21,
        m=0,
        lo=0,
        hi=1 << 20,
        children=children,
        out=out,
        out_bits=4,
        out_base=codec.lower_bound(21),
        progress=progress,
    )
    assert progress.value == 1 << 20


def test_native_validates_parameters(native_kernel) -> None:
    out = np.zeros(8, np.uint8)
    with pytest.raises(KeyError):
        native_kernel.compute(n=5, m=0, lo=0, hi=16, children={}, out=out, out_bits=4, out_base=0)
    with pytest.raises(native.KernelError):
        native_kernel.compute(n=1, m=0, lo=1, hi=1, children={}, out=out, out_bits=4, out_base=0)


def test_python_kernel_fm_rejects_m_below_3() -> None:
    k = PythonKernel(2)
    out = np.zeros(4, np.uint8)
    with pytest.raises(InfiniteValue):
        k.compute(n=3, m=2, lo=0, hi=4, children={}, out=out, out_bits=4, out_base=0)


def test_ternary_python_kernel_matches_bfs() -> None:
    k = PythonKernel(3)
    layers = build_in_memory(k, 7)
    for n, (layer, st) in layers.items():
        total = 3 ** (n - 1)
        vals = layer_values(layer, total)
        for idx in range(total):
            assert vals[idx] == bfs_distance(words.word_of(n, idx, 3)), (n, idx)
        assert st.bound_violations == 0


def test_child_layer_value() -> None:
    raw = codec.pack(np.array([0, 3, 2, 1]), 4)
    layer = ChildLayer(raw, 5, 4, 5)
    assert [layer.value(i) for i in range(4)] == [5, 8, 7, 6]


@pytest.mark.parametrize("m", [0, 3, 7, 11])
@pytest.mark.parametrize("fullscan", [True, False])
def test_grouped_kernel_equals_scalar_kernel(m: int, fullscan: bool) -> None:
    """The SWAR group path (v2) must reproduce the scalar path (v1) bit for bit."""
    v2 = NativeBinaryKernel()
    v1 = NativeBinaryKernel(scalar=True)
    a = build_in_memory(v2, 21, m=m, fullscan=fullscan)
    b = build_in_memory(v1, 21, m=m, fullscan=fullscan)
    for n in a:
        assert np.array_equal(a[n][0].raw, b[n][0].raw), n
        assert a[n][1].to_json() == b[n][1].to_json(), n


def test_grouped_kernel_unaligned_ranges() -> None:
    """Ranges whose ends are not multiples of 16 mix scalar and grouped words."""
    v2 = NativeBinaryKernel(block=38)
    v1 = NativeBinaryKernel(scalar=True)
    layers = build_in_memory(v1, 17)
    children = {n: layer for n, (layer, _) in layers.items()}
    base = codec.lower_bound(18)
    for lo, hi in [(2, 1000), (10, 4098), (60000, 131072), (130000, 130002)]:
        outs = []
        for k in (v1, v2):
            out = np.zeros(codec.payload_bytes(hi - lo, 4), np.uint8)
            st = k.compute(
                n=18, m=0, lo=lo, hi=hi, children=children, out=out, out_bits=4, out_base=base
            )
            outs.append((out, st.to_json()))
        assert np.array_equal(outs[0][0], outs[1][0]) and outs[0][1] == outs[1][1], (lo, hi)
