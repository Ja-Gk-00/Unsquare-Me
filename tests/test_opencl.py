"""The OpenCL kernel must reproduce the native kernel bit for bit (values and statistics).

Runs on any OpenCL device; in CI / on machines without a GPU the PoCL CPU device
(pip package ``pocl-binary-distribution``) is used.
"""

from __future__ import annotations

from pathlib import Path

import numpy as np
import pytest

from dedupgraph import codec
from dedupgraph.engine import Engine, EngineConfig
from dedupgraph.gather import Gatherer
from dedupgraph.kernels import NativeBinaryKernel
from dedupgraph.storage import Store

from .conftest import build_in_memory

opencl = pytest.importorskip("dedupgraph.opencl")


@pytest.fixture(scope="module")
def clk():
    try:
        return opencl.OpenCLKernel(launch_groups=1 << 11)
    except opencl.OpenCLUnavailable as exc:  # pragma: no cover
        pytest.skip(str(exc))


@pytest.mark.parametrize("m", [0, 6])
@pytest.mark.parametrize("fullscan", [True, False])
def test_opencl_equals_native(clk, m: int, fullscan: bool) -> None:
    a = build_in_memory(clk, 18, m=m, fullscan=fullscan)
    b = build_in_memory(NativeBinaryKernel(), 18, m=m, fullscan=fullscan)
    for n in a:
        assert np.array_equal(a[n][0].raw, b[n][0].raw), n
        assert a[n][1].to_json() == b[n][1].to_json(), n


def test_opencl_gather_mode_and_multiple_arenas(tmp_path: Path) -> None:
    store = Store.create(tmp_path / "s", shard_log2=10)
    with Engine(store) as eng:
        eng.build(19)
    n = 20
    k = opencl.OpenCLKernel(launch_groups=1 << 8)
    ref = np.zeros(1 << 18, np.uint8)
    children = {c: store.load_layer(c) for c in range(10, 20)}
    NativeBinaryKernel().compute(
        n=n,
        m=0,
        lo=0,
        hi=1 << 19,
        children=children,
        out=ref,
        out_bits=4,
        out_base=codec.lower_bound(n),
    )
    g = Gatherer(store, n, 0, whole_bytes=1 << 10)
    multi = 0
    for lo in range(0, 1 << 19, 1 << 13):
        gat = g.gather(lo, lo + (1 << 13))
        sizes = sorted({id(sg.raw): sg.raw.nbytes for sg in gat.segments.values()}.values())
        # an allocation limit that forces the segments into several device arenas
        k.max_alloc = max(((sizes[-1] + 7) & ~7), -(-sum((x + 7) & ~7 for x in sizes) // 3))
        out = np.zeros(1 << 12, np.uint8)
        k.compute(
            n=n,
            m=0,
            lo=lo,
            hi=lo + (1 << 13),
            children=gat.children,
            out=out,
            out_bits=4,
            out_base=codec.lower_bound(n),
            segments=gat.segments,
        )
        assert np.array_equal(out, ref[lo // 2 : (lo + (1 << 13)) // 2]), lo
        multi += len({id(a) for a in k._arenas}) > 1
    assert multi > 0


def test_engine_with_opencl_backend(tmp_path: Path, native_kernel) -> None:
    ref = build_in_memory(native_kernel, 17)
    s = Store.create(tmp_path / "e", shard_log2=12)
    with Engine(s, EngineConfig(backend="opencl")) as eng:
        assert eng.kernel.name == "opencl"
        eng.build(17)
    for n in range(1, 18):
        assert np.array_equal(s.load_layer(n).raw, ref[n][0].raw), n
        assert s.stats(n).to_json() == ref[n][1].to_json(), n
