"""Native (C/OpenMP) kernels, compiled on first use and cached per machine.

The kernel is built with ``-O3 -march=native -fopenmp`` the first time it is
needed and cached under ``$DEDUPGRAPH_CACHE`` (default ``~/.cache/dedupgraph``).
The cache key covers the source, the compiler, the flags and the CPU model, so
a store shared between machines never runs a binary built for another CPU.
"""

from __future__ import annotations

import ctypes
import fcntl
import hashlib
import os
import platform
import shutil
import subprocess
import tempfile
from dataclasses import dataclass, field
from functools import cache
from pathlib import Path
from typing import Any

import numpy as np
import numpy.typing as npt

ABI_VERSION = 4
SEGJ = 64  # stride of the segment table: segs[p * SEGJ + j]
MAXV = 64
NWIT = 64

OK = 0
E_OVERFLOW = 1
E_CANCELLED = 2
E_PARAMS = 3
E_INFINITE = 4
E_NOMEM = 5
E_RANGE = 6

FLAG_FULLSCAN = 1
FLAG_SCALAR = 2

_SOURCE = Path(__file__).with_name("kernel.c")
_BASE_FLAGS = ["-O3", "-std=c11", "-fPIC", "-shared", "-fopenmp", "-Wall", "-Wextra", "-Werror"]


class KernelError(RuntimeError):
    """Raised for non-recoverable kernel failures."""

    def __init__(self, code: int, message: str) -> None:
        super().__init__(f"{message} (kernel code {code})")
        self.code = code


class OverflowInLayer(KernelError):
    """A value did not fit the requested bit width; retry with 8 bits."""


class Cancelled(KernelError):
    """The computation was cancelled via the cancel flag."""


# ------------------------------------------------------------------ ctypes ABI


class Layer(ctypes.Structure):
    _fields_ = (
        ("data", ctypes.c_void_p),
        ("base", ctypes.c_int32),
        ("bits", ctypes.c_int32),
        ("min_value", ctypes.c_int32),
        ("_pad", ctypes.c_int32),
    )


class Seg(ctypes.Structure):
    _fields_ = (
        ("data", ctypes.c_void_p),
        ("start", ctypes.c_uint64),
        ("len", ctypes.c_uint64),
    )


class Params(ctypes.Structure):
    _fields_ = (
        ("n", ctypes.c_int32),
        ("m", ctypes.c_int32),
        ("lo", ctypes.c_uint64),
        ("hi", ctypes.c_uint64),
        ("layers", ctypes.POINTER(Layer)),
        ("out", ctypes.c_void_p),
        ("out_bits", ctypes.c_int32),
        ("out_base", ctypes.c_int32),
        ("threads", ctypes.c_int32),
        ("flags", ctypes.c_int32),
        ("cancel", ctypes.POINTER(ctypes.c_int32)),
        ("progress", ctypes.POINTER(ctypes.c_uint64)),
        ("block", ctypes.c_uint64),
        ("segs", ctypes.POINTER(Seg)),
    )


class Stats(ctypes.Structure):
    _fields_ = (
        ("words", ctypes.c_uint64),
        ("hist", (ctypes.c_uint64 * MAXV) * 3),
        ("trans", (ctypes.c_uint64 * MAXV) * MAXV),
        ("moves", ctypes.c_uint64 * MAXV),
        ("optimal", ctypes.c_uint64 * MAXV),
        ("witnesses", ctypes.c_uint64 * NWIT),
        ("n_witnesses", ctypes.c_int32),
        ("max_value", ctypes.c_int32),
        ("min_value", ctypes.c_int32),
        ("has_trans", ctypes.c_int32),
        ("has_moves", ctypes.c_int32),
        ("_pad", ctypes.c_int32),
        ("bound_violations", ctypes.c_uint64),
    )


# ------------------------------------------------------------------ build


def _compiler() -> str:
    cc = os.environ.get("CC") or shutil.which("cc") or shutil.which("gcc") or shutil.which("clang")
    if not cc:
        raise RuntimeError("no C compiler found (set $CC); the native kernel cannot be built")
    return cc


def _cpu_model() -> str:
    try:
        for line in Path("/proc/cpuinfo").read_text().splitlines():
            if line.startswith("model name"):
                return line.split(":", 1)[1].strip()
    except OSError:
        pass
    return platform.processor() or platform.machine()


def _flags() -> list[str]:
    arch = os.environ.get("DEDUPGRAPH_MARCH", "native")
    extra = os.environ.get("DEDUPGRAPH_CFLAGS", "").split()
    return [*_BASE_FLAGS, f"-march={arch}", *extra]


def cache_dir() -> Path:
    root = os.environ.get("DEDUPGRAPH_CACHE")
    path = Path(root) if root else Path.home() / ".cache" / "dedupgraph"
    path.mkdir(parents=True, exist_ok=True)
    return path


def build(force: bool = False) -> Path:
    """Compile the kernel (if needed) and return the path of the shared object."""
    cc = _compiler()
    flags = _flags()
    version = subprocess.run([cc, "--version"], capture_output=True, text=True, check=False).stdout
    key = hashlib.sha256()
    key.update(_SOURCE.read_bytes())
    key.update(version.encode())
    key.update(" ".join(flags).encode())
    key.update(_cpu_model().encode())
    target = cache_dir() / f"dedupgraph_kernel_{key.hexdigest()[:20]}.so"
    if target.exists() and not force:
        return target
    lock_path = cache_dir() / ".build.lock"
    with open(lock_path, "w") as lock:
        fcntl.flock(lock, fcntl.LOCK_EX)
        if target.exists() and not force:
            return target
        with tempfile.TemporaryDirectory(dir=cache_dir()) as tmp:
            out = Path(tmp) / target.name
            cmd = [cc, *flags, str(_SOURCE), "-o", str(out)]
            proc = subprocess.run(cmd, capture_output=True, text=True, check=False)
            if proc.returncode != 0:
                raise RuntimeError(
                    "native kernel build failed:\n" + " ".join(cmd) + "\n" + proc.stderr
                )
            os.replace(out, target)
    return target


@dataclass
class Native:
    lib: ctypes.CDLL
    path: Path
    _keep: list[Any] = field(default_factory=list)

    @property
    def max_threads(self) -> int:
        return int(self.lib.dd_max_threads())

    @property
    def max_n(self) -> int:
        return int(self.lib.dd_max_n())

    def crc32c(self, data: npt.NDArray[np.uint8] | bytes | memoryview, crc: int = 0) -> int:
        arr = np.frombuffer(data, dtype=np.uint8) if not isinstance(data, np.ndarray) else data
        arr = np.ascontiguousarray(arr)
        return int(self.lib.dd_crc32c(arr.ctypes.data, ctypes.c_uint64(arr.nbytes), crc))

    def crc32c_portable(self, data: bytes, crc: int = 0) -> int:
        arr = np.frombuffer(data, dtype=np.uint8)
        return int(self.lib.dd_crc32c_portable(arr.ctypes.data, ctypes.c_uint64(arr.nbytes), crc))

    def histogram(
        self, data: npt.NDArray[np.uint8], count: int, bits: int, threads: int = 0
    ) -> npt.NDArray[np.uint64]:
        hist = np.zeros(256, dtype=np.uint64)
        rc = self.lib.dd_histogram(
            data.ctypes.data, ctypes.c_uint64(count), bits, hist.ctypes.data, threads
        )
        if rc != OK:
            raise KernelError(rc, "histogram failed")
        return hist

    def find_value(
        self, data: npt.NDArray[np.uint8], lo: int, hi: int, bits: int, raw: int, cap: int
    ) -> npt.NDArray[np.uint64]:
        out = np.empty(max(cap, 1), dtype=np.uint64)
        k = self.lib.dd_find_value(
            data.ctypes.data,
            ctypes.c_uint64(lo),
            ctypes.c_uint64(hi),
            bits,
            raw,
            out.ctypes.data,
            ctypes.c_int64(cap),
        )
        return out[: int(k)].copy()


def _bind(lib: ctypes.CDLL) -> None:
    u64, i32, i64, vp = ctypes.c_uint64, ctypes.c_int32, ctypes.c_int64, ctypes.c_void_p
    lib.dd_abi_version.restype = i32
    lib.dd_sizeof_stats.restype = i64
    lib.dd_sizeof_params.restype = i64
    lib.dd_sizeof_layer.restype = i64
    lib.dd_sizeof_seg.restype = i64
    lib.dd_max_n.restype = i32
    lib.dd_max_threads.restype = i32
    lib.dd_crc32c.argtypes = (vp, u64, ctypes.c_uint32)
    lib.dd_crc32c.restype = ctypes.c_uint32
    lib.dd_crc32c_portable.argtypes = (vp, u64, ctypes.c_uint32)
    lib.dd_crc32c_portable.restype = ctypes.c_uint32
    lib.dd_compute_binary.argtypes = (ctypes.POINTER(Params), ctypes.POINTER(Stats))
    lib.dd_compute_binary.restype = i32
    lib.dd_stats_from_values.argtypes = (ctypes.POINTER(Params), ctypes.POINTER(Stats))
    lib.dd_stats_from_values.restype = i32
    lib.dd_histogram.argtypes = (vp, u64, i32, vp, i32)
    lib.dd_histogram.restype = i32
    lib.dd_find_value.argtypes = (vp, u64, u64, i32, i32, vp, i64)
    lib.dd_find_value.restype = i64


@cache
def load() -> Native:
    """Build (if necessary) and load the native library; verifies the ABI."""
    path = build()
    lib = ctypes.CDLL(str(path))
    _bind(lib)
    if lib.dd_abi_version() != ABI_VERSION:
        raise RuntimeError("native kernel ABI mismatch; delete the cache and rebuild")
    for name, struct in (("stats", Stats), ("params", Params), ("layer", Layer), ("seg", Seg)):
        size = getattr(lib, f"dd_sizeof_{name}")()
        if size != ctypes.sizeof(struct):
            raise RuntimeError(f"struct {name} size mismatch: C={size} py={ctypes.sizeof(struct)}")
    return Native(lib=lib, path=path)
