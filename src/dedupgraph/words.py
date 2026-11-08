"""Words over the alphabet {0..k-1}: squares, (de)duplications, canonical indexing.

Conventions (Alon, Bruck, Farnoud, Jain 2017):

* a *square* (tandem repeat) at ``(i, p)`` means ``w[i:i+p] == w[i+p:i+2p]``;
* a *deduplication* removes one copy: ``w[:i+p] + w[i+2p:]`` (length ``n - p``);
* a *duplication* inserts a copy: ``w[:i+p] + w[i:i+p] + w[i+p:]``;
* a *root* is a square-free word.

Canonical form.  Letter permutations preserve every quantity we compute, so we
store only words whose first letter is ``0`` (for k = 2 this is complement
symmetry).  Deduplication never changes the first or last letter, hence the
children of a canonical word are canonical.  A canonical word of length ``n``
is identified by the base-k value of its last ``n - 1`` letters, an integer in
``[0, k^(n-1))``.  For k = 2 this is simply the word read as a binary number.
"""

from __future__ import annotations

from collections.abc import Iterator, Sequence

Word = tuple[int, ...]


def parse(text: str, alphabet: int = 2) -> Word:
    """Parse ``"0110"`` (digits) into a word; validates letters."""
    word = tuple(int(c) for c in text.strip())
    if any(not 0 <= a < alphabet for a in word):
        raise ValueError(f"{text!r} is not a word over an alphabet of size {alphabet}")
    return word


def fmt(word: Sequence[int]) -> str:
    return "".join(str(a) for a in word)


def squares(word: Sequence[int]) -> list[tuple[int, int]]:
    """All squares ``(i, p)`` of the word, ordered by period then position."""
    n = len(word)
    out = []
    for p in range(1, n // 2 + 1):
        for i in range(n - 2 * p + 1):
            if word[i : i + p] == word[i + p : i + 2 * p]:
                out.append((i, p))
    return out


def is_square_free(word: Sequence[int]) -> bool:
    n = len(word)
    for p in range(1, n // 2 + 1):
        for i in range(n - 2 * p + 1):
            if word[i : i + p] == word[i + p : i + 2 * p]:
                return False
    return True


def deduplicate(word: Word, i: int, p: int) -> Word:
    if word[i : i + p] != word[i + p : i + 2 * p]:
        raise ValueError(f"no square at (i={i}, p={p}) in {fmt(word)}")
    return word[: i + p] + word[i + 2 * p :]


def children(word: Word) -> set[Word]:
    """All distinct words reachable by one deduplication."""
    return {word[: i + p] + word[i + 2 * p :] for i, p in squares(word)}


def move_classes(word: Word) -> list[tuple[int, int, Word]]:
    """Deduplication moves grouped into classes: for a fixed period, a maximal
    run of consecutive square positions yields a single child.  Returns
    ``(i, p, child)`` for the first position of every run (this is exactly the
    set of moves the native kernel examines)."""
    n = len(word)
    out = []
    for p in range(1, n // 2 + 1):
        prev = -2
        for i in range(n - 2 * p + 1):
            if word[i : i + p] == word[i + p : i + 2 * p]:
                if i != prev + 1:
                    out.append((i, p, word[: i + p] + word[i + 2 * p :]))
                prev = i
    return out


def duplications(word: Word, max_len: int | None = None) -> set[Word]:
    """All distinct words obtained by one tandem duplication (parents in the DAG)."""
    n = len(word)
    cap = 2 * n if max_len is None else max_len
    out = set()
    for p in range(1, n + 1):
        if n + p > cap:
            break
        for i in range(n - p + 1):
            out.add(word[: i + p] + word[i : i + p] + word[i + p :])
    return out


# ------------------------------------------------------------------ canonical form


def canonicalize(word: Word, alphabet: int = 2) -> tuple[Word, tuple[int, ...]]:
    """Map the word to its canonical representative (first letter 0) by the
    transposition swapping 0 and ``word[0]``.  Returns (canonical, permutation)
    where ``permutation[a]`` is the image of letter ``a``."""
    if not word or word[0] == 0:
        return word, tuple(range(alphabet))
    a = word[0]
    perm = list(range(alphabet))
    perm[0], perm[a] = a, 0
    return tuple(perm[x] for x in word), tuple(perm)


def index_of(word: Word, alphabet: int = 2) -> tuple[int, int]:
    """(n, canonical index) of a word (canonicalised first)."""
    canon, _ = canonicalize(word, alphabet)
    idx = 0
    for a in canon[1:]:
        idx = idx * alphabet + a
    return len(canon), idx


def word_of(n: int, index: int, alphabet: int = 2) -> Word:
    """Inverse of :func:`index_of` for canonical words."""
    if n < 1:
        raise ValueError("n must be >= 1")
    total = alphabet ** (n - 1)
    if not 0 <= index < total:
        raise ValueError(f"index {index} out of range for n={n}")
    tail = []
    for _ in range(n - 1):
        index, r = divmod(index, alphabet)
        tail.append(r)
    return (0, *reversed(tail))


def layer_size(n: int, alphabet: int = 2) -> int:
    """Number of canonical words of length n."""
    return alphabet ** (n - 1) if n >= 1 else 0


def all_canonical(n: int, alphabet: int = 2) -> Iterator[Word]:
    for idx in range(layer_size(n, alphabet)):
        yield word_of(n, idx, alphabet)


def word_class(word: Sequence[int]) -> int:
    """Statistics class: 0 for 0^n, otherwise 1 + last letter (canonical words).
    For k = 2: 1 = root 010 (ends in 0), 2 = root 01 (ends in 1)."""
    if all(a == 0 for a in word):
        return 0
    return 1 + word[-1]


def binary_root(word: Sequence[int]) -> Word:
    """The unique binary root (Observation in Alon et al.)."""
    if not word:
        return ()
    first, last = word[0], word[-1]
    if all(a == first for a in word):
        return (first,)
    if first != last:
        return (first, last)
    return (first, 1 - first, first)
