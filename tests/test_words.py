from __future__ import annotations

import itertools

import pytest
from hypothesis import given
from hypothesis import strategies as st

from dedupgraph import words

binary_words = st.lists(st.integers(0, 1), min_size=1, max_size=18).map(tuple)
ternary_words = st.lists(st.integers(0, 2), min_size=1, max_size=12).map(tuple)


def test_parse_and_format_roundtrip() -> None:
    assert words.fmt(words.parse("0010110")) == "0010110"
    with pytest.raises(ValueError):
        words.parse("012", alphabet=2)


def test_squares_example() -> None:
    w = words.parse("010010")
    assert (0, 3) in words.squares(w)
    assert words.deduplicate(w, 0, 3) == words.parse("010")
    with pytest.raises(ValueError):
        words.deduplicate(w, 1, 1)


def test_binary_square_free_words_have_length_at_most_3() -> None:
    for n in range(1, 8):
        sf = [w for w in itertools.product((0, 1), repeat=n) if words.is_square_free(w)]
        assert (len(sf) > 0) == (n <= 3)


@given(binary_words | ternary_words)
def test_dedup_preserves_first_and_last_letter(w: tuple[int, ...]) -> None:
    for c in words.children(w):
        assert c[0] == w[0] and c[-1] == w[-1]
        assert len(c) < len(w)


@given(binary_words | ternary_words)
def test_move_classes_cover_all_children(w: tuple[int, ...]) -> None:
    """Grouping consecutive squares of one period loses no child."""
    assert {c for _, _, c in words.move_classes(w)} == words.children(w)


@given(binary_words)
def test_run_of_squares_gives_one_child(w: tuple[int, ...]) -> None:
    sq = set(words.squares(w))
    for i, p in sq:
        if (i + 1, p) in sq:
            assert words.deduplicate(w, i, p) == words.deduplicate(w, i + 1, p)


@given(binary_words)
def test_duplication_inverts_deduplication(w: tuple[int, ...]) -> None:
    for parent in words.duplications(w, len(w) + 3):
        assert w in words.children(parent)


@pytest.mark.parametrize("k", [2, 3, 4])
def test_canonical_index_roundtrip(k: int) -> None:
    for n in range(1, 6):
        for idx in range(words.layer_size(n, k)):
            w = words.word_of(n, idx, k)
            assert w[0] == 0
            assert words.index_of(w, k) == (n, idx)


@given(binary_words)
def test_canonical_index_is_complement_invariant(w: tuple[int, ...]) -> None:
    comp = tuple(1 - a for a in w)
    assert words.index_of(w) == words.index_of(comp)


def test_binary_index_is_the_binary_value() -> None:
    w = words.parse("0101101")
    assert words.index_of(w) == (7, 0b0101101)


def test_word_class_and_root() -> None:
    assert words.word_class((0, 0, 0)) == 0
    assert words.word_class((0, 1, 0)) == 1
    assert words.word_class((0, 1, 1)) == 2
    assert words.binary_root(words.parse("1001011")) == words.parse("101")
    assert words.binary_root(words.parse("0000")) == (0,)
    assert words.binary_root(words.parse("0011")) == (0, 1)


def test_word_of_validates() -> None:
    with pytest.raises(ValueError):
        words.word_of(3, 4)
    with pytest.raises(ValueError):
        words.word_of(0, 0)
