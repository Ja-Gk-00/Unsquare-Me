from __future__ import annotations

import zlib

import numpy as np
import pytest
from hypothesis import given
from hypothesis import strategies as st

from dedupgraph import codec, native


@given(st.lists(st.integers(0, codec.NIBBLE_MAX), max_size=301), st.sampled_from([4, 8]))
def test_pack_unpack_roundtrip(vals: list[int], bits: int) -> None:
    arr = np.array(vals, dtype=np.int64)
    packed = codec.pack(arr, bits)
    assert packed.nbytes == codec.payload_bytes(len(vals), bits)
    assert np.array_equal(codec.unpack(packed, len(vals), bits), arr.astype(np.uint8))
    for i, v in enumerate(vals):
        assert codec.get_raw(packed, i, bits) == v


def test_pack_rejects_overflow() -> None:
    with pytest.raises(OverflowError):
        codec.pack(np.array([16]), 4)
    with pytest.raises(OverflowError):
        codec.pack(np.array([-1]), 8)


def test_lower_bound_values() -> None:
    assert [codec.lower_bound(n) for n in (1, 3, 4, 6, 7, 12, 13, 24, 25, 34)] == [
        0,
        0,
        1,
        1,
        2,
        2,
        3,
        3,
        4,
        4,
    ]
    assert codec.lower_bound(12, m=12) == 0
    assert codec.lower_bound(13, m=12) == 1
    assert codec.lower_bound(25, m=12) == 2
    assert codec.lower_bound(10, alphabet=3) == 0


def test_crc32c_known_vector() -> None:
    lib = native.load()
    assert lib.crc32c(b"123456789") == 0xE3069283
    assert lib.crc32c_portable(b"123456789") == 0xE3069283


@given(st.binary(max_size=2000))
def test_crc32c_hardware_matches_portable(data: bytes) -> None:
    lib = native.load()
    assert lib.crc32c(data) == lib.crc32c_portable(data)


def test_crc32c_is_incremental() -> None:
    lib = native.load()
    data = bytes(range(256)) * 50
    assert lib.crc32c(data) == lib.crc32c(data[1000:], lib.crc32c(data[:1000]))
    assert lib.crc32c(data) != zlib.crc32(data)  # Castagnoli, not IEEE


def test_native_histogram_and_find() -> None:
    lib = native.load()
    vals = np.array([3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5], dtype=np.int64)
    for bits in (4, 8):
        packed = codec.pack(vals, bits)
        h = lib.histogram(packed, vals.size, bits)
        assert {i: int(c) for i, c in enumerate(h) if c} == {
            1: 2,
            2: 1,
            3: 2,
            4: 1,
            5: 3,
            6: 1,
            9: 1,
        }
        assert list(lib.find_value(packed, 0, vals.size, bits, 5, 10)) == [4, 8, 10]
        assert list(lib.find_value(packed, 0, vals.size, bits, 5, 2)) == [4, 8]


def test_abi() -> None:
    lib = native.load()
    assert lib.max_n >= 40
    assert lib.max_threads >= 1
