"""Shard-local gathering of child data — computing layers far larger than RAM.

Every deduplication child of a canonical word v (n letters, LSB-indexed bits)
deletes a block of p letters starting at bit j:

    c = ((v >> (j + p)) << j) | (v mod 2^j)        (length n - p)

so for the words of one shard ``[lo, hi)`` the children read through a fixed
move (p, j) form one contiguous interval of the child layer:

* moves with j + p below the varying bits stay near ``[lo >> p, hi >> p)``
  (the *local window*, ~2^-p of the shard size);
* moves inside the shard's fixed prefix map the shard onto a range of exactly
  ``hi - lo`` children (a *far range*), and only if that square is actually
  present in the prefix (probability 2^-p) — otherwise nothing is read.

Hence a shard needs on average ``1 + sum_p (n-2p-s)·2^-p`` shard-sized child
ranges (s = log2 shard size), independently of n, instead of all child layers
(2^(n-2) bytes).  Memory becomes O(n · shard); the I/O per layer is a small
multiple of the layer itself and is sequential within each range.
"""

from __future__ import annotations

import time
from collections.abc import Iterable
from dataclasses import dataclass

import numpy as np
import numpy.typing as npt

from dedupgraph import codec
from dedupgraph.kernels import ChildLayer, required_children
from dedupgraph.storage import Store

WHOLE_LAYER_BYTES = 256 << 20  # child layers up to this size are kept whole
MERGE_GAP_WORDS = 1 << 22  # merge intervals closer than this (fewer reads)


@dataclass(frozen=True)
class Segment:
    """A resident slice of a child layer: ``raw`` holds indices [start, start+length)."""

    raw: npt.NDArray[np.uint8]
    start: int
    length: int


def varying_bits(lo: int, hi: int) -> int:
    """Number of low bits that vary over [lo, hi); higher bits are fixed."""
    return (lo ^ (hi - 1)).bit_length() if hi - lo > 1 else 0


def move_interval(n: int, p: int, j: int, lo: int, hi: int) -> tuple[int, int] | None:
    """Superset ``[a, b)`` of child indices read through move (p, j) by words in
    ``[lo, hi)``, or None if no word of the range has that square."""
    if not (1 <= p <= n // 2 and 0 <= j <= n - 2 * p) or hi <= lo:
        return None
    k = varying_bits(lo, hi)
    if j >= k:  # both blocks of the square lie in the fixed prefix: decide now
        mask = (1 << p) - 1
        if (lo >> j) & mask != (lo >> (j + p)) & mask:
            return None
    mj = (1 << j) - 1
    a_lo, a_hi = lo >> (j + p), (hi - 1) >> (j + p)
    if a_lo != a_hi:
        a, b = a_lo << j, (a_hi + 1) << j
    elif lo >> j == (hi - 1) >> j:
        a, b = (a_lo << j) | (lo & mj), ((a_lo << j) | ((hi - 1) & mj)) + 1
    else:
        a, b = a_lo << j, (a_lo + 1) << j
    a -= a & 1  # segments start at even indices (nibble alignment)
    return a, min(b + (b & 1), 1 << (n - p - 1))


def merge(intervals: Iterable[tuple[int, int]], gap: int = MERGE_GAP_WORDS) -> list[list[int]]:
    out: list[list[int]] = []
    for a, b in sorted(intervals):
        if out and a <= out[-1][1] + gap:
            out[-1][1] = max(out[-1][1], b)
        else:
            out.append([a, b])
    return out


@dataclass
class GatherPlan:
    n: int
    m: int
    lo: int
    hi: int
    ranges: dict[int, list[list[int]]]  # child length -> merged [a, b)
    moves: dict[tuple[int, int], tuple[int, int]]  # (p, j) -> (child length, range idx)

    def words(self) -> int:
        return sum(b - a for rs in self.ranges.values() for a, b in rs)


def plan_shard(n: int, m: int, lo: int, hi: int, whole: set[int]) -> GatherPlan:
    """Which child ranges the words [lo, hi) of layer n can touch."""
    per_layer: dict[int, list[tuple[tuple[int, int], tuple[int, int]]]] = {}
    for p in range(1, n // 2 + 1):
        cl = n - p
        if cl <= m or cl in whole:
            continue
        for j in range(0, n - 2 * p + 1):
            iv = move_interval(n, p, j, lo, hi)
            if iv is not None:
                per_layer.setdefault(cl, []).append(((p, j), iv))
    ranges: dict[int, list[list[int]]] = {}
    moves: dict[tuple[int, int], tuple[int, int]] = {}
    for cl, items in per_layer.items():
        merged = merge(iv for _, iv in items)
        ranges[cl] = merged
        for pj, (a, b) in items:
            idx = next(i for i, (x, y) in enumerate(merged) if x <= a and b <= y)
            moves[pj] = (cl, idx)
    return GatherPlan(n, m, lo, hi, ranges, moves)


@dataclass
class Gathered:
    """Everything a kernel call needs for one shard in gather mode."""

    plan: GatherPlan
    children: dict[int, ChildLayer]  # layer metadata (+ whole small layers)
    segments: dict[tuple[int, int], Segment]
    nbytes: int
    seconds: float


class Gatherer:
    """Loads the child data of shards of layer (n, m) from a store."""

    def __init__(
        self,
        store: Store,
        n: int,
        m: int,
        whole_bytes: int = WHOLE_LAYER_BYTES,
        whole_cache: dict[int, ChildLayer] | None = None,
    ) -> None:
        self.store, self.n, self.m = store, n, m
        self.meta: dict[int, ChildLayer] = {}
        self.whole: dict[int, ChildLayer] = whole_cache if whole_cache is not None else {}
        for cl in required_children(n, m):
            plan = store.plan(cl, m)
            rec = store.layer(cl, m)
            if rec is None or not rec.complete:
                raise RuntimeError(f"child layer n={cl} m={m} is not complete")
            if plan.payload_bytes() <= whole_bytes:
                if cl not in self.whole:
                    self.whole[cl] = store.load_layer(cl, m)
                self.meta[cl] = self.whole[cl]
            else:
                self.meta[cl] = ChildLayer(np.zeros(0, np.uint8), plan.base, plan.bits,
                                           int(rec.min_value or 0))  # fmt: skip

    def gather(self, lo: int, hi: int) -> Gathered:
        t0 = time.perf_counter()
        gp = plan_shard(self.n, self.m, lo, hi, set(self.whole))
        buffers: dict[tuple[int, int], npt.NDArray[np.uint8]] = {}
        nbytes = 0
        for cl, rs in gp.ranges.items():
            bits = self.meta[cl].bits
            for idx, (a, b) in enumerate(rs):
                buf = self.store.read_index_range(cl, self.m, a, b)
                buffers[(cl, idx)] = buf
                nbytes += buf.nbytes
                assert buf.nbytes == codec.payload_bytes(b - a, bits)
        segments: dict[tuple[int, int], Segment] = {}
        for (p, j), (cl, idx) in gp.moves.items():
            a, b = gp.ranges[cl][idx]
            segments[(p, j)] = Segment(buffers[(cl, idx)], a, b - a)
        for cl, layer in self.whole.items():
            if cl in self.meta:
                for j in range(0, self.n - 2 * (self.n - cl) + 1):
                    segments[(self.n - cl, j)] = Segment(layer.raw, 0, 1 << (cl - 1))
        return Gathered(gp, dict(self.meta), segments, nbytes, time.perf_counter() - t0)
