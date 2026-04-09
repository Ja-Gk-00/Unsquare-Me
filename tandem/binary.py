"""
BinaryWord — Integer-packed binary word representation.

A binary word  s = s_0 s_1 ... s_{n-1}  is stored as a pair (val, n) where
val is an integer with s_0 as the MSB:

    "01001" → val=0b01001=9, n=5

This gives:
  - O(1) hashing (hash the tuple (val, n))
  - O(1) equality
  - Compact memory: one Python int + one Python int per word
  - Fast substring extraction / comparison via bit shifts and masks

For the deduplication graph on binary alphabets, this representation lets us
pack the entire explored set into flat arrays indexed by val for small n,
achieving truly O(1) lookup.

Conventions (following Alon et al. 2017):
  - Tandem repeat at (i, p): s[i:i+p] == s[i+p:i+2p]
  - Tandem deduplication: remove one copy  →  length decreases by p
  - Tandem duplication: insert one copy     →  length increases by p
  - Root: square-free word (no tandem repeat of any period)
  - Binary roots: {0, 1, 01, 10, 010, 101}  (Observation 1)
  - f(s): minimum deduplication steps from s to any root
  - f(n) = max { f(s) : |s| = n }

Usage:
    >>> from tandem.binary import BinaryWord
    >>> w = BinaryWord.from_str("01001010")
    >>> w.is_square_free
    False
    >>> w.tandem_repeats()
    [(1, 1), (2, 2), (4, 1), (5, 1), ...]
    >>> children = w.all_deduplications()
"""


from typing import Iterator, List, Optional, Tuple


# The 6 binary roots (Observation 1, Alon et al.)
BINARY_ROOTS: List[Tuple[int, int]] = [
    (0, 1),   # "0"
    (1, 1),   # "1"
    (0b01, 2),  # "01"
    (0b10, 2),  # "10"
    (0b010, 3),  # "010"
    (0b101, 3),  # "101"
]
BINARY_ROOT_SET = set(BINARY_ROOTS)


class BinaryWord:
    """
    Immutable binary word packed into an integer.

    Attributes:
        val:  integer whose binary representation (MSB-first) gives the word.
              For a word of length n, only the lowest n bits are used.
        n:    length of the word (needed because leading zeros matter).

    The pair (val, n) uniquely identifies the word.
    """

    __slots__ = ("val", "n", "_hash")

    def __init__(self, val: int, n: int):
        self.val = val & ((1 << n) - 1) if n > 0 else 0
        self.n = n
        self._hash = hash((self.val, self.n))

    # ------------------------------------------------------------------ #
    # Constructors                                                         #
    # ------------------------------------------------------------------ #

    @staticmethod
    def from_str(s: str) -> BinaryWord:
        """Parse a string of '0' and '1' characters."""
        n = len(s)
        val = int(s, 2) if n > 0 else 0
        return BinaryWord(val, n)

    @staticmethod
    def from_seq(seq) -> BinaryWord:
        """From any iterable of 0/1 integers."""
        bits = list(seq)
        n = len(bits)
        val = 0
        for b in bits:
            val = (val << 1) | (b & 1)
        return BinaryWord(val, n)

    @staticmethod
    def from_key(key: Tuple[int, int]) -> BinaryWord:
        """From a (val, n) tuple — inverse of .key."""
        return BinaryWord(key[0], key[1])

    # ------------------------------------------------------------------ #
    # Key / identity                                                       #
    # ------------------------------------------------------------------ #

    @property
    def key(self) -> Tuple[int, int]:
        """Unique identifier suitable as dict key or DB primary key."""
        return (self.val, self.n)

    def __hash__(self) -> int:
        return self._hash

    def __eq__(self, other) -> bool:
        if not isinstance(other, BinaryWord):
            return NotImplemented
        return self.val == other.val and self.n == other.n

    def __lt__(self, other) -> bool:
        if not isinstance(other, BinaryWord):
            return NotImplemented
        return (self.n, self.val) < (other.n, other.val)

    def __len__(self) -> int:
        return self.n

    def __repr__(self) -> str:
        return f"BinaryWord('{self}', n={self.n})"

    def __str__(self) -> str:
        if self.n == 0:
            return ""
        return format(self.val, f"0{self.n}b")

    # ------------------------------------------------------------------ #
    # Bit-level access                                                     #
    # ------------------------------------------------------------------ #

    def __getitem__(self, i: int) -> int:
        """s[i]: the i-th symbol (0 or 1), 0-indexed from the left."""
        if i < 0:
            i += self.n
        return (self.val >> (self.n - 1 - i)) & 1

    def slice(self, i: int, j: int) -> int:
        """
        Extract substring s[i:j] as a raw integer.
        Length of the result is j - i.
        """
        length = j - i
        if length <= 0:
            return 0
        return (self.val >> (self.n - j)) & ((1 << length) - 1)

    def subword(self, i: int, j: int) -> BinaryWord:
        """Extract s[i:j] as a BinaryWord."""
        return BinaryWord(self.slice(i, j), j - i)

    def to_list(self) -> List[int]:
        """Convert to list of 0/1 integers."""
        return [self[i] for i in range(self.n)]

    # ------------------------------------------------------------------ #
    # Tandem repeats                                                       #
    # ------------------------------------------------------------------ #

    def _check_repeat(self, i: int, p: int) -> bool:
        """Check if s[i:i+p] == s[i+p:i+2p] using bit extraction."""
        left = self.slice(i, i + p)
        right = self.slice(i + p, i + 2 * p)
        return left == right

    @property
    def is_square_free(self) -> bool:
        """True if the word contains no tandem repeat."""
        n = self.n
        for p in range(1, n // 2 + 1):
            for i in range(n - 2 * p + 1):
                if self._check_repeat(i, p):
                    return False
        return True

    @property
    def is_root(self) -> bool:
        """A word is a root iff it is square-free."""
        return self.is_square_free

    def is_binary_root(self) -> bool:
        """Check if this is one of the 6 canonical binary roots."""
        return self.key in BINARY_ROOT_SET

    def tandem_repeats(self) -> List[Tuple[int, int]]:
        """
        Find all tandem repeats as (position, period) pairs.
        A repeat at (i, p) means s[i:i+p] == s[i+p:i+2p].
        """
        n = self.n
        repeats = []
        for p in range(1, n // 2 + 1):
            for i in range(n - 2 * p + 1):
                if self._check_repeat(i, p):
                    repeats.append((i, p))
        return repeats

    # ------------------------------------------------------------------ #
    # Deduplication (remove one copy of a tandem repeat)                   #
    # ------------------------------------------------------------------ #

    def deduplicate(self, i: int, p: int) -> BinaryWord:
        """
        Tandem deduplication at (i, p): s = a·b·b·c → a·b·c.
        Removes s[i+p : i+2p].  Result has length n - p.

        Precondition: s[i:i+p] == s[i+p:i+2p]  (not checked for speed).
        """
        # Bits above the removed section:  s[0 : i+p]
        top_bits = self.val >> (self.n - i - p)
        # Bits below the removed section:  s[i+2p : n]
        bot_len = self.n - i - 2 * p
        bot_bits = self.val & ((1 << bot_len) - 1)
        new_val = (top_bits << bot_len) | bot_bits
        return BinaryWord(new_val, self.n - p)

    def deduplicate_safe(self, i: int, p: int) -> Optional[BinaryWord]:
        """Deduplicate with repeat verification. Returns None if not a repeat."""
        if i < 0 or p < 1 or i + 2 * p > self.n:
            return None
        if not self._check_repeat(i, p):
            return None
        return self.deduplicate(i, p)

    def all_deduplications(self) -> List[BinaryWord]:
        """
        All distinct words obtainable by a single deduplication.
        Uses a set on (val, n) to deduplicate results.
        """
        seen = set()
        results = []
        n = self.n
        for p in range(1, n // 2 + 1):
            for i in range(n - 2 * p + 1):
                if self._check_repeat(i, p):
                    child = self.deduplicate(i, p)
                    k = child.key
                    if k not in seen:
                        seen.add(k)
                        results.append(child)
        return results

    def all_dedup_with_ops(self) -> List[Tuple[BinaryWord, int, int]]:
        """
        All deduplications with the operation that produced them.
        Returns list of (child, position, period).
        """
        seen = set()
        results = []
        n = self.n
        for p in range(1, n // 2 + 1):
            for i in range(n - 2 * p + 1):
                if self._check_repeat(i, p):
                    child = self.deduplicate(i, p)
                    k = child.key
                    if k not in seen:
                        seen.add(k)
                        results.append((child, i, p))
        return results

    # ------------------------------------------------------------------ #
    # Duplication (insert one copy of a substring)                         #
    # ------------------------------------------------------------------ #

    def duplicate(self, i: int, p: int) -> BinaryWord:
        """
        Tandem duplication at (i, p): s = a·b·c → a·b·b·c.
        Copies s[i:i+p] and inserts it at position i+p.
        Result has length n + p.
        """
        block = self.slice(i, i + p)
        top_bits = self.val >> (self.n - i - p)
        bot_len = self.n - i - p
        bot_bits = self.val & ((1 << bot_len) - 1)
        new_val = (top_bits << (p + bot_len)) | (block << bot_len) | bot_bits
        return BinaryWord(new_val, self.n + p)

    def all_duplications(self, max_len: Optional[int] = None) -> List[BinaryWord]:
        """All distinct words obtainable by a single duplication."""
        seen = set()
        results = []
        n = self.n
        cap = max_len if max_len else n * 2
        for p in range(1, n + 1):
            if n + p > cap:
                break
            for i in range(n - p + 1):
                child = self.duplicate(i, p)
                k = child.key
                if k not in seen:
                    seen.add(k)
                    results.append(child)
        return results

    # ------------------------------------------------------------------ #
    # k-mer analysis (Lemma 2, Alon et al.)                               #
    # ------------------------------------------------------------------ #

    def N_k(self, k: int) -> int:
        """
        Count of distinct k-mers (contiguous subwords of length k).
        N_k(s) from Lemma 2:  f(s) >= N_k(s) / (k - 1).
        """
        if k <= 0 or k > self.n:
            return 0
        seen = set()
        mask = (1 << k) - 1
        # Slide a window of k bits from left to right
        shifted = self.val >> (self.n - k)
        seen.add(shifted & mask)
        for j in range(1, self.n - k + 1):
            shifted = self.val >> (self.n - k - j)
            seen.add(shifted & mask)
        return len(seen)

    def kmer_lower_bound(self, k: int) -> float:
        """Lemma 2:  f(s) >= N_k(s) / (k - 1)."""
        if k < 2:
            raise ValueError("k must be >= 2")
        return self.N_k(k) / (k - 1)

    def best_kmer_lower_bound(self) -> Tuple[float, int]:
        """Maximize N_k(s)/(k-1) over all k >= 2.  Returns (bound, best_k)."""
        best, best_k = 0.0, 2
        for k in range(2, self.n + 1):
            nk = self.N_k(k)
            b = nk / (k - 1)
            if b > best:
                best, best_k = b, k
            if nk <= k:
                break
        return best, best_k

    # ------------------------------------------------------------------ #
    # Combinatorial properties                                             #
    # ------------------------------------------------------------------ #

    @property
    def weight(self) -> int:
        """Number of 1-bits (Hamming weight)."""
        return bin(self.val).count("1")

    @property
    def complement(self) -> BinaryWord:
        """Bitwise complement: 0↔1."""
        return BinaryWord(self.val ^ ((1 << self.n) - 1), self.n)

    @property
    def reversal(self) -> BinaryWord:
        """Reversed word."""
        v = 0
        x = self.val
        for _ in range(self.n):
            v = (v << 1) | (x & 1)
            x >>= 1
        return BinaryWord(v, self.n)

    def concatenate(self, other: BinaryWord) -> BinaryWord:
        """Concatenation: self · other."""
        return BinaryWord((self.val << other.n) | other.val, self.n + other.n)

    def __add__(self, other: BinaryWord) -> BinaryWord:
        return self.concatenate(other)

    @property
    def symbol_counts(self) -> Tuple[int, int]:
        """(count_of_0, count_of_1)."""
        ones = self.weight
        return (self.n - ones, ones)

    @property
    def is_even(self) -> bool:
        """Every symbol appears an even number of times."""
        zeros, ones = self.symbol_counts
        return zeros % 2 == 0 and ones % 2 == 0

    # ------------------------------------------------------------------ #
    # Generators                                                           #
    # ------------------------------------------------------------------ #

    @staticmethod
    def all_of_length(n: int) -> Iterator[BinaryWord]:
        """Yield all 2^n binary words of length n."""
        for v in range(1 << n):
            yield BinaryWord(v, n)

    @staticmethod
    def all_square_free_of_length(n: int) -> List[BinaryWord]:
        """All square-free binary words of length n."""
        return [w for w in BinaryWord.all_of_length(n) if w.is_square_free]

    @staticmethod
    def roots() -> List[BinaryWord]:
        """The 6 binary roots (Observation 1)."""
        return [BinaryWord(v, n) for v, n in BINARY_ROOTS]

    @staticmethod
    def de_bruijn(n: int) -> BinaryWord:
        """
        De Bruijn sequence B(2, n): contains every binary n-gram exactly once.
        Length = 2^n + n - 1.  Relevant for Corollary 3.
        """
        a = [0] * (2 * n)
        seq: List[int] = []

        def _gen(t: int, p: int):
            if t > n:
                if n % p == 0:
                    seq.extend(a[1: p + 1])
            else:
                a[t] = a[t - p]
                _gen(t + 1, p)
                for j in range(a[t - p] + 1, 2):
                    a[t] = j
                    _gen(t + 1, t)

        _gen(1, 1)
        full = seq + seq[: n - 1]
        return BinaryWord.from_seq(full)

    @staticmethod
    def thue_morse(n: int) -> BinaryWord:
        """Thue-Morse sequence of length n.  t_i = popcount(i) mod 2."""
        val = 0
        for i in range(n):
            bit = bin(i).count("1") % 2
            val = (val << 1) | bit
        return BinaryWord(val, n)

    @staticmethod
    def fibonacci_word(n: int) -> BinaryWord:
        """Fibonacci word of length n: f1=0, f2=01, f_k = f_{k-1}·f_{k-2}."""
        if n == 0:
            return BinaryWord(0, 0)
        a, b = [0], [0, 1]
        while len(b) < n:
            a, b = b, b + a
        return BinaryWord.from_seq(b[:n])

    # ------------------------------------------------------------------ #
    # Display                                                              #
    # ------------------------------------------------------------------ #

    def highlight_repeats(self) -> str:
        """Show word with first tandem repeat bracketed: 'a[b|b]c'."""
        repeats = self.tandem_repeats()
        if not repeats:
            return str(self)
        i, p = repeats[0]
        s = str(self)
        return f"{s[:i]}[{s[i:i+p]}|{s[i+p:i+2*p]}]{s[i+2*p:]}"
