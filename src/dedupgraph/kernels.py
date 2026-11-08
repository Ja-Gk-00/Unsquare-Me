"""Compute kernels behind one interface.

``NativeBinaryKernel``  C/OpenMP, binary alphabet — the production path.
``PythonKernel``        pure Python, any alphabet — reference oracle for tests
                        and the (slow) backend for alphabets k >= 3.

A kernel fills the payload of one shard ``[lo, hi)`` of layer ``n`` and
returns the statistics of that shard.  Child layers are passed as raw payloads
(``ChildLayer``); lengths ``<= m`` are *virtual* all-zero layers when computing
``f_m`` and need not be supplied.
"""

from __future__ import annotations

import ctypes
from collections import Counter
from collections.abc import Mapping
from dataclasses import dataclass
from typing import Any, Protocol

import numpy as np
import numpy.typing as npt

from dedupgraph import codec, native, words
from dedupgraph.stats import NWIT, LayerStats

CAP = 63  # histogram cap shared with the native kernel


class InfiniteValue(RuntimeError):
    """A square-free word longer than m cannot reach length <= m (only m < 3, k = 2)."""


@dataclass(frozen=True)
class ChildLayer:
    raw: npt.NDArray[np.uint8]
    base: int
    bits: int
    min_value: int

    def value(self, index: int) -> int:
        return self.base + codec.get_raw(self.raw, index, self.bits)


class Kernel(Protocol):
    name: str
    alphabet: int

    def compute(
        self,
        *,
        n: int,
        m: int,
        lo: int,
        hi: int,
        children: Mapping[int, ChildLayer],
        out: npt.NDArray[np.uint8],
        out_bits: int,
        out_base: int,
        fullscan: bool = True,
        threads: int = 0,
        cancel: ctypes.c_int32 | None = None,
        progress: ctypes.c_uint64 | None = None,
        segments: Mapping[tuple[int, int], Any] | None = None,
    ) -> LayerStats: ...


def required_children(n: int, m: int) -> list[int]:
    """Child lengths that must be resident to compute layer n (excluding virtual ones)."""
    return [n - p for p in range(1, n // 2 + 1) if n - p > m]


# ===================================================================== native


class NativeBinaryKernel:
    name = "native-binary"
    alphabet = 2
    supports_segments = True

    def __init__(self, block: int = 1 << 14, scalar: bool = False) -> None:
        self.lib = native.load()
        self.block = block
        self.scalar = scalar  # True: disable the grouped SWAR path (reference)

    def _params(
        self,
        *,
        n: int,
        m: int,
        lo: int,
        hi: int,
        children: Mapping[int, ChildLayer],
        out: npt.NDArray[np.uint8],
        out_bits: int,
        out_base: int,
        fullscan: bool,
        threads: int,
        cancel: ctypes.c_int32 | None,
        progress: ctypes.c_uint64 | None,
        segments: Mapping[tuple[int, int], Any] | None,
    ) -> tuple[native.Params, list[Any]]:
        """Validated ctypes parameters (+ objects that must stay alive during the call)."""
        if n > self.lib.max_n:
            raise ValueError(f"n={n} exceeds the native kernel limit {self.lib.max_n}")
        if out.nbytes < codec.payload_bytes(hi - lo, out_bits):
            raise ValueError("output buffer too small")
        if not out.flags.c_contiguous or out.dtype != np.uint8:
            raise ValueError("output buffer must be a contiguous uint8 array")
        layers = (native.Layer * max(n, 1))()
        for length in required_children(n, m):
            child = children.get(length)
            if child is None:
                raise KeyError(f"child layer {length} is not resident")
            if not child.raw.flags.c_contiguous:
                raise ValueError(f"child layer {length} is not contiguous")
            if segments is None and child.raw.nbytes < codec.payload_bytes(
                1 << (length - 1), child.bits
            ):
                raise ValueError(f"child layer {length} is incomplete (use gather mode)")
            layers[length].data = child.raw.ctypes.data if child.raw.nbytes else None
            layers[length].base = child.base
            layers[length].bits = child.bits
            layers[length].min_value = child.min_value
        seg_table = None
        if segments is not None:
            seg_table = (native.Seg * ((n // 2 + 1) * native.SEGJ))()
            for (p, j), sg in segments.items():
                if not (1 <= p <= n // 2 and 0 <= j < native.SEGJ) or sg.start % 2:
                    raise ValueError(f"bad segment for move (p={p}, j={j})")
                if not sg.raw.flags.c_contiguous:
                    raise ValueError("segment buffers must be contiguous")
                cell = seg_table[p * native.SEGJ + j]
                cell.data = sg.raw.ctypes.data if sg.raw.nbytes else None
                cell.start = sg.start
                cell.len = sg.length
        params = native.Params(
            n=n,
            m=m,
            lo=lo,
            hi=hi,
            layers=ctypes.cast(layers, ctypes.POINTER(native.Layer)),
            out=out.ctypes.data,
            out_bits=out_bits,
            out_base=out_base,
            threads=threads,
            flags=(native.FLAG_FULLSCAN if fullscan else 0)
            | (native.FLAG_SCALAR if self.scalar else 0),
            cancel=ctypes.pointer(cancel) if cancel is not None else None,
            progress=ctypes.pointer(progress) if progress is not None else None,
            block=self.block,
            segs=ctypes.cast(seg_table, ctypes.POINTER(native.Seg)) if seg_table else None,
        )
        return params, [layers, seg_table]

    @staticmethod
    def _check(rc: int, n: int, m: int, lo: int, hi: int, out_bits: int) -> None:
        if rc == native.OK:
            return
        if rc == native.E_OVERFLOW:
            raise native.OverflowInLayer(rc, f"value does not fit {out_bits} bits in layer {n}")
        if rc == native.E_CANCELLED:
            raise native.Cancelled(rc, "cancelled")
        if rc == native.E_INFINITE:
            raise InfiniteValue(f"square-free word of length {n} > m={m}")
        if rc == native.E_RANGE:
            raise native.KernelError(rc, f"child index outside the supplied segments (n={n})")
        raise native.KernelError(rc, f"kernel failed for n={n}, m={m}, range [{lo},{hi})")

    def compute(
        self,
        *,
        n: int,
        m: int,
        lo: int,
        hi: int,
        children: Mapping[int, ChildLayer],
        out: npt.NDArray[np.uint8],
        out_bits: int,
        out_base: int,
        fullscan: bool = True,
        threads: int = 0,
        cancel: ctypes.c_int32 | None = None,
        progress: ctypes.c_uint64 | None = None,
        segments: Mapping[tuple[int, int], Any] | None = None,
    ) -> LayerStats:
        """``segments`` (gather mode) maps a move (p, j) to a resident child slice with
        ``raw``, ``start`` and ``length``; children then only supply layer metadata."""
        params, keep = self._params(
            n=n, m=m, lo=lo, hi=hi, children=children, out=out, out_bits=out_bits,
            out_base=out_base, fullscan=fullscan, threads=threads, cancel=cancel,
            progress=progress, segments=segments,
        )  # fmt: skip
        stats = native.Stats()
        rc = self.lib.lib.dd_compute_binary(ctypes.byref(params), ctypes.byref(stats))
        del keep
        self._check(rc, n, m, lo, hi, out_bits)
        return LayerStats.from_native(stats)

    def stats_from_values(
        self,
        *,
        n: int,
        m: int,
        lo: int,
        hi: int,
        children: Mapping[int, ChildLayer],
        values: npt.NDArray[np.uint8],
        out_bits: int,
        out_base: int,
        threads: int = 0,
        segments: Mapping[tuple[int, int], Any] | None = None,
    ) -> LayerStats:
        """Statistics (except move counts) of packed values computed elsewhere (GPU)."""
        params, keep = self._params(
            n=n, m=m, lo=lo, hi=hi, children=children, out=values, out_bits=out_bits,
            out_base=out_base, fullscan=False, threads=threads, cancel=None, progress=None,
            segments=segments,
        )  # fmt: skip
        stats = native.Stats()
        rc = self.lib.lib.dd_stats_from_values(ctypes.byref(params), ctypes.byref(stats))
        del keep
        self._check(rc, n, m, lo, hi, out_bits)
        return LayerStats.from_native(stats)


# ===================================================================== python


class PythonKernel:
    """Straightforward implementation used as an oracle (and for k >= 3)."""

    name = "python"

    def __init__(self, alphabet: int = 2) -> None:
        if alphabet < 2:
            raise ValueError("alphabet must have at least 2 letters")
        self.alphabet = alphabet

    def compute(
        self,
        *,
        n: int,
        m: int,
        lo: int,
        hi: int,
        children: Mapping[int, ChildLayer],
        out: npt.NDArray[np.uint8],
        out_bits: int,
        out_base: int,
        fullscan: bool = True,
        threads: int = 0,
        cancel: ctypes.c_int32 | None = None,
        progress: ctypes.c_uint64 | None = None,
        segments: Mapping[tuple[int, int], Any] | None = None,
    ) -> LayerStats:
        del threads
        if segments is not None:
            raise NotImplementedError("gather mode is implemented by the native kernels")
        k = self.alphabet
        if m > 0 and n <= m:
            raise ValueError("layers with n <= m are virtual")
        if lo % 2:
            raise ValueError("lo must be even")
        values = np.empty(hi - lo, dtype=np.int64)
        st = LayerStats(has_trans=n >= 2, has_moves=fullscan)
        st.hist = [Counter() for _ in range(1 + k)]
        maxv, minv = -1, 1 << 30
        wit: list[int] = []
        prefix_layer = children.get(n - 1) if n >= 2 else None
        for idx in range(lo, hi):
            if cancel is not None and cancel.value:
                raise native.Cancelled(native.E_CANCELLED, "cancelled")
            w = words.word_of(n, idx, k)
            best, nmoves, nopt = None, 0, 0
            for _, p, child in words.move_classes(w):
                if m > 0 and n - p <= m:
                    d = 0
                else:
                    d = children[n - p].value(words.index_of(child, k)[1])
                nmoves += 1
                if best is None or d < best:
                    best, nopt = d, 1
                elif d == best:
                    nopt += 1
            if best is None:
                if m > 0:
                    raise InfiniteValue(f"square-free word {words.fmt(w)} longer than m={m}")
                f = 0
            else:
                f = best + 1
            values[idx - lo] = f
            st.hist[words.word_class(w)][min(f, CAP)] += 1
            if n >= 2:
                fp = (
                    0
                    if (m > 0 and n - 1 <= m)
                    else (prefix_layer.value(idx // k) if prefix_layer is not None else 0)
                )
                st.trans[(min(fp, CAP), min(f, CAP))] += 1
                if f > fp + 1:
                    st.bound_violations += 1
            if fullscan:
                st.moves[min(nmoves, CAP)] += 1
                st.optimal[min(nopt, CAP)] += 1
            minv = min(minv, f)
            if f > maxv:
                maxv, wit = f, []
            if f == maxv and len(wit) < NWIT:
                wit.append(idx)
            if progress is not None:
                progress.value += 1
        if hi > lo:
            raw = values - out_base
            limit = codec.NIBBLE_MAX if out_bits == 4 else 254
            if raw.min() < 0 or raw.max() > limit:
                raise native.OverflowInLayer(native.E_OVERFLOW, f"overflow in layer {n}")
            packed = codec.pack(raw, out_bits)
            out[: packed.size] = packed
        st.words = hi - lo
        st.max_value = maxv if hi > lo else 0
        st.min_value = minv if hi > lo else 0
        st.witnesses = wit
        if not st.has_trans:
            st.trans.clear()
        return st


def default_kernel(alphabet: int) -> Kernel:
    if alphabet == 2:
        return NativeBinaryKernel()
    return PythonKernel(alphabet)
