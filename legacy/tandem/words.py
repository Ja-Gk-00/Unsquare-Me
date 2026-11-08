"""
Word — General-alphabet word representation.

For alphabets of size k, a word  s = s_0 s_1 ... s_{n-1}  over {0,1,...,k-1}
is stored as a tuple of ints.  This class handles any k >= 2; for k = 2
prefer BinaryWord for better performance.

All tandem-duplication / deduplication concepts follow the conventions of
Alon et al. (2017) and related papers.

Usage:
    >>> from tandem.words import Word
    >>> w = Word((0, 1, 2, 0, 1, 2), alphabet_size=3)
    >>> w.is_square_free
    False
    >>> w.tandem_repeats()
    [(0, 3)]
    >>> w.all_deduplications()
    [Word((0, 1, 2), k=3)]
"""


import itertools
from typing import Dict, Iterator, List, Optional, Set, Tuple


class Word:
    """
    Immutable word over alphabet {0, 1, ..., k-1}.

    Attributes:
        data:           tuple of int symbols
        alphabet_size:  k (size of the alphabet)
    """

    __slots__ = ("data", "alphabet_size", "_hash")

    def __init__(self, data, alphabet_size: Optional[int] = None):
        if isinstance(data, str):
            if all(c.isdigit() for c in data):
                self.data = tuple(int(c) for c in data)
            else:
                mapping: Dict[str, int] = {}
                self.data = tuple(
                    mapping.setdefault(c, len(mapping)) for c in data
                )
        else:
            self.data = tuple(data)

        if alphabet_size is not None:
            self.alphabet_size = alphabet_size
        else:
            self.alphabet_size = (max(self.data) + 1) if self.data else 0

        self._hash = hash(self.data)

    # ------------------------------------------------------------------ #
    # Identity                                                             #
    # ------------------------------------------------------------------ #

    @property
    def key(self) -> Tuple:
        """Unique key: the data tuple itself (alphabet implicit)."""
        return self.data

    def __hash__(self) -> int:
        return self._hash

    def __eq__(self, other) -> bool:
        if not isinstance(other, Word):
            return NotImplemented
        return self.data == other.data and self.alphabet_size == other.alphabet_size

    def __lt__(self, other) -> bool:
        if not isinstance(other, Word):
            return NotImplemented
        return self.data < other.data

    def __len__(self) -> int:
        return len(self.data)

    def __getitem__(self, key):
        if isinstance(key, slice):
            return Word(self.data[key], self.alphabet_size)
        return self.data[key]

    def __repr__(self) -> str:
        return f"Word({self.data}, k={self.alphabet_size})"

    def __str__(self) -> str:
        if self.alphabet_size <= 10:
            return "".join(str(x) for x in self.data)
        return ",".join(str(x) for x in self.data)

    # ------------------------------------------------------------------ #
    # Tandem repeats                                                       #
    # ------------------------------------------------------------------ #

    @property
    def is_square_free(self) -> bool:
        d, n = self.data, len(self.data)
        for p in range(1, n // 2 + 1):
            for i in range(n - 2 * p + 1):
                if d[i:i + p] == d[i + p:i + 2 * p]:
                    return False
        return True

    @property
    def is_root(self) -> bool:
        return self.is_square_free

    def tandem_repeats(self) -> List[Tuple[int, int]]:
        """All (position, period) pairs of tandem repeats."""
        d, n = self.data, len(self.data)
        out = []
        for p in range(1, n // 2 + 1):
            for i in range(n - 2 * p + 1):
                if d[i:i + p] == d[i + p:i + 2 * p]:
                    out.append((i, p))
        return out

    # ------------------------------------------------------------------ #
    # Deduplication / Duplication                                           #
    # ------------------------------------------------------------------ #

    def deduplicate(self, i: int, p: int) -> Word:
        """Remove one copy of the repeat at (i, p)."""
        return Word(self.data[:i + p] + self.data[i + 2 * p:], self.alphabet_size)

    def all_deduplications(self) -> List[Word]:
        seen: Set[Tuple] = set()
        out: List[Word] = []
        for i, p in self.tandem_repeats():
            child = self.deduplicate(i, p)
            if child.data not in seen:
                seen.add(child.data)
                out.append(child)
        return out

    def duplicate(self, i: int, p: int) -> Word:
        """Insert a copy of data[i:i+p] right after position i+p."""
        block = self.data[i:i + p]
        return Word(self.data[:i + p] + block + self.data[i + p:], self.alphabet_size)

    def all_duplications(self, max_len: Optional[int] = None) -> List[Word]:
        seen: Set[Tuple] = set()
        out: List[Word] = []
        n = len(self.data)
        cap = max_len or n * 2
        for p in range(1, n + 1):
            if n + p > cap:
                break
            for i in range(n - p + 1):
                child = self.duplicate(i, p)
                if child.data not in seen:
                    seen.add(child.data)
                    out.append(child)
        return out

    # ------------------------------------------------------------------ #
    # k-mers                                                               #
    # ------------------------------------------------------------------ #

    def N_k(self, k: int) -> int:
        if k <= 0 or k > len(self.data):
            return 0
        return len({self.data[i:i + k] for i in range(len(self.data) - k + 1)})

    def best_kmer_lower_bound(self) -> Tuple[float, int]:
        best, best_k = 0.0, 2
        for k in range(2, len(self.data) + 1):
            nk = self.N_k(k)
            b = nk / (k - 1)
            if b > best:
                best, best_k = b, k
            if nk <= k:
                break
        return best, best_k

    # ------------------------------------------------------------------ #
    # Pattern (canonical form)                                             #
    # ------------------------------------------------------------------ #

    @property
    def pattern(self) -> Word:
        """Rename symbols to first-occurrence order: (3,1,3,2) → (0,1,0,2)."""
        mapping: Dict[int, int] = {}
        result = tuple(mapping.setdefault(s, len(mapping)) for s in self.data)
        return Word(result, len(mapping))

    # ------------------------------------------------------------------ #
    # Generators                                                           #
    # ------------------------------------------------------------------ #

    @staticmethod
    def all_words(n: int, k: int) -> Iterator[Word]:
        for w in itertools.product(range(k), repeat=n):
            yield Word(w, k)

    @staticmethod
    def all_square_free(n: int, k: int) -> List[Word]:
        return [w for w in Word.all_words(n, k) if w.is_square_free]
