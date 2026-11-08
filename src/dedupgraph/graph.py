"""Implicit-edge graph view over a store.

Vertices are words; edges are deduplications (w -> child) and, reversed,
duplications (w -> parent).  Edges are never stored: they are recomputed from
the word itself.  Vertex values F come from the store (memory-mapped, so a
query touches only the pages it needs).

    >>> g = Graph(Store.open("store"))
    >>> g.value("0010110100")                 # f(w)
    >>> g.shortest_path("0010110100")         # an optimal deduplication sequence
    >>> g.children("0010110100")              # (child, i, p, F(child)) for every move
"""

from __future__ import annotations

from dataclasses import dataclass

from dedupgraph import words
from dedupgraph.storage import LayerView, Store, StoreError
from dedupgraph.words import Word


@dataclass(frozen=True)
class Move:
    i: int
    p: int
    child: Word
    value: int

    def describe(self, word: Word) -> str:
        s = words.fmt(word)
        i, p = self.i, self.p
        return f"{s[:i]}[{s[i : i + p]}|{s[i + p : i + 2 * p]}]{s[i + 2 * p :]}"


class Graph:
    def __init__(self, store: Store, m: int = 0) -> None:
        self.store = store
        self.m = m
        self._views: dict[int, LayerView] = {}

    def _view(self, n: int) -> LayerView:
        v = self._views.get(n)
        if v is None:
            v = self.store.view(n, self.m)
            self._views[n] = v
        return v

    def _coerce(self, word: str | Word) -> Word:
        return words.parse(word, self.store.alphabet) if isinstance(word, str) else tuple(word)

    def has_layer(self, n: int) -> bool:
        return (self.m > 0 and n <= self.m) or self.store.is_complete(n, self.m)

    def value(self, word: str | Word) -> int:
        w = self._coerce(word)
        if not w:
            raise ValueError("empty word")
        if self.m > 0 and len(w) <= self.m:
            return 0
        n, idx = words.index_of(w, self.store.alphabet)
        if not self.store.is_complete(n, self.m):
            raise StoreError(f"layer n={n} (m={self.m}) is not in the store")
        return self._view(n).value(idx)

    def children(self, word: str | Word) -> list[Move]:
        """One representative move per move class, with the child's value."""
        w = self._coerce(word)
        return [Move(i, p, c, self.value(c)) for i, p, c in words.move_classes(w)]

    def optimal_moves(self, word: str | Word) -> list[Move]:
        moves = self.children(word)
        if not moves:
            return []
        best = min(mv.value for mv in moves)
        return [mv for mv in moves if mv.value == best]

    def shortest_path(self, word: str | Word) -> list[tuple[Word, Move | None]]:
        """An optimal deduplication sequence down to a root (or to length <= m)."""
        w = self._coerce(word)
        path: list[tuple[Word, Move | None]] = []
        cur = w
        while True:
            if self.m > 0 and len(cur) <= self.m:
                path.append((cur, None))
                return path
            opt = self.optimal_moves(cur)
            if not opt:
                path.append((cur, None))
                return path
            mv = opt[0]
            path.append((cur, mv))
            cur = mv.child

    def parents(self, word: str | Word, max_len: int | None = None) -> list[tuple[Word, int]]:
        """Words one duplication away (longer), with their values where stored."""
        w = self._coerce(word)
        out = []
        for parent in sorted(words.duplications(w, max_len)):
            if self.has_layer(len(parent)):
                out.append((parent, self.value(parent)))
        return out

    def root(self, word: str | Word) -> Word:
        w = self._coerce(word)
        if self.store.alphabet == 2:
            return words.binary_root(w)
        return self.shortest_path(w)[-1][0]
