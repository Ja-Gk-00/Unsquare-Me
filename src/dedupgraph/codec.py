"""Value encoding for layer payloads.

A layer stores ``F(w) - base`` per canonical word in 4-bit nibbles (two words
per byte, even index in the low nibble) or in bytes.  ``base`` is a *provable*
lower bound on F over the whole layer, so the 16 nibble values cover
``[base, base + 15]``.

Lower bound.  A deduplication removes at most half of a word, so after t
steps a word of length n still has length >= ceil(n / 2^t).  To reach length
<= R (R = 3 for binary roots, R = m for f_m) we need n <= R * 2^t.  For the
binary alphabet the bound is attained in every layer (alternating words), so
the nibble range is wasted on nothing: f(n) - base(n) <= 15 holds up to n ~ 48.
"""

from __future__ import annotations

import numpy as np
import numpy.typing as npt

NIBBLE_MAX = 15  # largest raw value representable in a nibble


def lower_bound(n: int, m: int = 0, alphabet: int = 2) -> int:
    """Smallest t with n <= R * 2^t, where R is the length that must be reached."""
    if m > 0:
        reach = m
    elif alphabet == 2:
        reach = 3
    else:
        return 0  # square-free words of every length exist for k >= 3
    if n <= reach:
        return 0
    t = 0
    while reach << t < n:
        t += 1
    return t


def payload_bytes(words: int, bits: int) -> int:
    if bits == 4:
        return (words + 1) // 2
    if bits == 8:
        return words
    raise ValueError(f"unsupported bit width {bits}")


def unpack(raw: npt.NDArray[np.uint8], words: int, bits: int) -> npt.NDArray[np.uint8]:
    """Raw stored values (without base) for ``words`` consecutive words."""
    if bits == 8:
        return raw[:words].copy()
    if bits != 4:
        raise ValueError(f"unsupported bit width {bits}")
    need = (words + 1) // 2
    out = np.empty(2 * need, dtype=np.uint8)
    src = raw[:need]
    out[0::2] = src & 0x0F
    out[1::2] = src >> 4
    return out[:words]


def pack(values: npt.NDArray[np.integer], bits: int) -> npt.NDArray[np.uint8]:
    """Inverse of :func:`unpack` (values must already have base subtracted)."""
    vals = np.asarray(values)
    if vals.size and (vals.min() < 0 or vals.max() > (NIBBLE_MAX if bits == 4 else 254)):
        raise OverflowError("value outside the representable range")
    v8 = vals.astype(np.uint8)
    if bits == 8:
        return v8.copy()
    if bits != 4:
        raise ValueError(f"unsupported bit width {bits}")
    if v8.size % 2:
        v8 = np.concatenate([v8, np.zeros(1, dtype=np.uint8)])
    return (v8[0::2] | (v8[1::2] << 4)).astype(np.uint8)


def get_raw(raw: npt.NDArray[np.uint8], index: int, bits: int) -> int:
    if bits == 8:
        return int(raw[index])
    return int((raw[index >> 1] >> ((index & 1) << 2)) & 0x0F)
