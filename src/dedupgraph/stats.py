"""Per-shard / per-layer statistics gathered *during* the computation.

All counts refer to canonical words (first letter 0).  For the binary alphabet
every count over all 2^n words is exactly twice the canonical count.

Fields
------
hist[c][v]      number of words of class c with F = v
                (c = 0: 0^n,  c = 1: ends in 0 (root 010),  c = 2: ends in 1 (root 01))
trans[(a, b)]   number of words w with F(prefix) = a and F(w) = b, where prefix is
                w without its last letter — how values evolve from layer n-1 to n
moves[k]        number of words with k deduplication move classes (exact only when
                the layer was computed with fullscan)
optimal[k]      number of words with k optimal move classes (fullscan only)
witnesses       smallest canonical indices attaining the maximum value
bound_violations  #words with F(w) > F(prefix) + 1; provably 0 — a built-in self-check
"""

from __future__ import annotations

import json
from collections import Counter
from dataclasses import dataclass, field
from typing import Any

import numpy as np

NWIT = 64


@dataclass
class LayerStats:
    words: int = 0
    hist: list[Counter[int]] = field(default_factory=lambda: [Counter(), Counter(), Counter()])
    trans: Counter[tuple[int, int]] = field(default_factory=Counter)
    moves: Counter[int] = field(default_factory=Counter)
    optimal: Counter[int] = field(default_factory=Counter)
    witnesses: list[int] = field(default_factory=list)
    max_value: int = -1
    min_value: int = -1
    bound_violations: int = 0
    has_trans: bool = False
    has_moves: bool = False

    # ---------------------------------------------------------------- derived

    @property
    def histogram(self) -> Counter[int]:
        total: Counter[int] = Counter()
        for h in self.hist:
            total.update(h)
        return total

    def max_of_class(self, cls: int) -> int:
        h = self.hist[cls] if cls < len(self.hist) else Counter()
        vals = [v for v, c in h.items() if c]
        return max(vals) if vals else -1

    # ---------------------------------------------------------------- merge

    def merge(self, other: LayerStats) -> LayerStats:
        if other.words == 0:
            return self
        out = LayerStats(
            words=self.words + other.words,
            hist=[
                self.hist[i] + other.hist[i] if i < len(self.hist) else Counter(other.hist[i])
                for i in range(max(len(self.hist), len(other.hist)))
            ],
            trans=self.trans + other.trans,
            moves=self.moves + other.moves,
            optimal=self.optimal + other.optimal,
            bound_violations=self.bound_violations + other.bound_violations,
            has_trans=other.has_trans if self.words == 0 else self.has_trans and other.has_trans,
            has_moves=other.has_moves if self.words == 0 else self.has_moves and other.has_moves,
        )
        if self.words == 0:
            out.max_value, out.min_value = other.max_value, other.min_value
            out.witnesses = list(other.witnesses)
            return out
        out.min_value = min(self.min_value, other.min_value)
        out.max_value = max(self.max_value, other.max_value)
        wit: list[int] = []
        if self.max_value == out.max_value:
            wit += self.witnesses
        if other.max_value == out.max_value:
            wit += other.witnesses
        out.witnesses = sorted(set(wit))[:NWIT]
        return out

    # ---------------------------------------------------------------- (de)serialise

    def to_json(self) -> dict[str, Any]:
        return {
            "words": self.words,
            "hist": [{str(k): v for k, v in sorted(h.items()) if v} for h in self.hist],
            "trans": [[a, b, c] for (a, b), c in sorted(self.trans.items()) if c],
            "moves": {str(k): v for k, v in sorted(self.moves.items()) if v},
            "optimal": {str(k): v for k, v in sorted(self.optimal.items()) if v},
            "witnesses": self.witnesses,
            "max_value": self.max_value,
            "min_value": self.min_value,
            "bound_violations": self.bound_violations,
            "has_trans": self.has_trans,
            "has_moves": self.has_moves,
        }

    def dumps(self) -> str:
        return json.dumps(self.to_json(), separators=(",", ":"))

    @classmethod
    def from_json(cls, data: dict[str, Any]) -> LayerStats:
        return cls(
            words=int(data["words"]),
            hist=[Counter({int(k): int(v) for k, v in h.items()}) for h in data["hist"]],
            trans=Counter({(int(a), int(b)): int(c) for a, b, c in data["trans"]}),
            moves=Counter({int(k): int(v) for k, v in data["moves"].items()}),
            optimal=Counter({int(k): int(v) for k, v in data["optimal"].items()}),
            witnesses=[int(x) for x in data["witnesses"]],
            max_value=int(data["max_value"]),
            min_value=int(data["min_value"]),
            bound_violations=int(data["bound_violations"]),
            has_trans=bool(data["has_trans"]),
            has_moves=bool(data["has_moves"]),
        )

    @classmethod
    def loads(cls, text: str) -> LayerStats:
        return cls.from_json(json.loads(text))

    @classmethod
    def from_native(cls, s: Any) -> LayerStats:
        """Convert a ``dedupgraph.native.Stats`` ctypes struct."""

        def nz(arr: Any) -> Counter[int]:
            a = np.ctypeslib.as_array(arr)
            return Counter({int(i): int(a[i]) for i in np.flatnonzero(a)})

        hist = [nz(s.hist[c]) for c in range(3)]
        trans: Counter[tuple[int, int]] = Counter()
        if s.has_trans:
            t = np.ctypeslib.as_array(s.trans)
            for a, b in zip(*np.nonzero(t), strict=True):
                trans[(int(a), int(b))] = int(t[a, b])
        moves = nz(s.moves)
        optimal = nz(s.optimal)
        return cls(
            words=int(s.words),
            hist=hist,
            trans=trans,
            moves=moves,
            optimal=optimal,
            witnesses=[int(s.witnesses[i]) for i in range(s.n_witnesses)],
            max_value=int(s.max_value),
            min_value=int(s.min_value),
            bound_violations=int(s.bound_violations),
            has_trans=bool(s.has_trans),
            has_moves=bool(s.has_moves),
        )
