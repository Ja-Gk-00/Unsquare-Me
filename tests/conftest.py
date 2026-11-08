from __future__ import annotations

import os
from collections import deque
from functools import cache
from pathlib import Path

import numpy as np
import pytest

from dedupgraph import codec, words

os.environ.setdefault("DEDUPGRAPH_NO_FSYNC", "1")  # durability is not what unit tests test
from dedupgraph.kernels import ChildLayer, Kernel, NativeBinaryKernel, PythonKernel
from dedupgraph.storage import Store
from dedupgraph.words import Word


@cache
def bfs_distance(word: Word, m: int = 0) -> int:
    """Independent oracle: breadth-first search over deduplications (no DP)."""

    def done(w: Word) -> bool:
        return len(w) <= m if m > 0 else words.is_square_free(w)

    seen = {word}
    queue = deque([(word, 0)])
    while queue:
        w, d = queue.popleft()
        if done(w):
            return d
        for c in words.children(w):
            if c not in seen:
                seen.add(c)
                queue.append((c, d + 1))
    raise AssertionError("unreachable")


def build_in_memory(
    kernel: Kernel, n_max: int, m: int = 0, bits: int = 4, fullscan: bool = True
) -> dict[int, tuple[ChildLayer, object]]:
    """Compute layers start..n_max fully in memory; returns {n: (layer, stats)}."""
    out: dict[int, tuple[ChildLayer, object]] = {}
    children: dict[int, ChildLayer] = {}
    k = kernel.alphabet
    for n in range(m + 1 if m else 1, n_max + 1):
        total = words.layer_size(n, k)
        base = codec.lower_bound(n, m, k)
        buf = np.zeros(codec.payload_bytes(total, bits), dtype=np.uint8)
        st = kernel.compute(
            n=n,
            m=m,
            lo=0,
            hi=total,
            children=children,
            out=buf,
            out_bits=bits,
            out_base=base,
            fullscan=fullscan,
        )
        layer = ChildLayer(buf, base, bits, st.min_value)
        children[n] = layer
        out[n] = (layer, st)
    return out


def layer_values(layer: ChildLayer, total: int) -> np.ndarray:
    return codec.unpack(layer.raw, total, layer.bits).astype(np.int64) + layer.base


@pytest.fixture(scope="session")
def native_kernel() -> NativeBinaryKernel:
    return NativeBinaryKernel()


@pytest.fixture(scope="session")
def python_kernel() -> PythonKernel:
    return PythonKernel(2)


@pytest.fixture
def store(tmp_path: Path) -> Store:
    s = Store.create(tmp_path / "store", alphabet=2, shard_log2=6)
    yield s
    s.close()
