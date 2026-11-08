"""
setup.py — mypyc-accelerated build for tandem deduplication explorer.

Compiles pure-Python modules to C extensions via mypyc for ~2-5x speedup
on the hot-path integer arithmetic (repeat scanning, square-free checks,
child enumeration).

Usage:
    # Compile in-place (extensions land next to .py files)
    uv run python setup.py build_ext --inplace

    # Or install as a package with compiled extensions
    uv pip install -e .

    # Verify compiled modules are loaded
    uv run python -c "from tandem import binary; print(getattr(binary, '__file__', '?'))"
    # → .../tandem/binary.cpython-314-x86_64-linux-gnu.so  (compiled)

Modules compiled:
    tandem/binary.py      — BinaryWord: bit-packed representation, O(n^2) repeat scans
    tandem/words.py       — Word: general-alphabet representation
    tandem/graph.py       — DeduplicationGraph: BFS, f(n,m), normal dedup
    tandem/analysis.py    — Constant estimation, theorem verification

NOT compiled (incompatible with mypyc):
    tandem/storage.py     — uses threading.Lock, sqlite3 (C extension interop)
    tandem/strategy.py    — uses ABC, ThreadPoolExecutor, accesses storage._lock
    tandem/explorer.py    — uses ThreadPoolExecutor, threading primitives

The uncompiled modules still benefit indirectly: they call into the compiled
BinaryWord and graph routines, which are the actual bottleneck.

Fallback:
    If mypyc is not installed or compilation fails, the package works as
    pure Python — no functionality is lost, only speed.
"""

from __future__ import annotations

from pathlib import Path

from setuptools import setup, find_packages

# ------------------------------------------------------------------ #
# mypyc compilation targets                                            #
# ------------------------------------------------------------------ #

# Modules that are safe to compile: pure computation, no threading,
# no sqlite3, no ABC, no dynamic attribute tricks.
MYPYC_TARGETS = [
    "tandem/binary.py",       # hot path: bit ops, repeat scanning
    "tandem/words.py",        # general alphabet Word class
    "tandem/graph.py",        # BFS, f(n,m), normal dedup
    "tandem/analysis.py",     # constant estimation, theorem checks
]

# ------------------------------------------------------------------ #
# Try to build with mypyc; fall back to pure Python if unavailable     #
# ------------------------------------------------------------------ #

ext_modules = []

try:
    from mypyc.build import mypycify

    ext_modules = mypycify(
        MYPYC_TARGETS,
        debug_level="0",       # no debug overhead in compiled code
        opt_level="3",         # maximum optimisation
    )
    print(f"[setup.py] mypyc will compile: {MYPYC_TARGETS}")

except ImportError:
    print(
        "[setup.py] mypyc not found — building pure-Python package.\n"
        "           Install mypy to enable compilation:\n"
        "               uv pip install mypy\n"
    )

except Exception as e:
    # Compilation errors should not prevent a pure-Python install
    print(
        f"[setup.py] mypyc compilation failed ({e}).\n"
        f"           Falling back to pure-Python package.\n"
    )

# ------------------------------------------------------------------ #
# Standard setup                                                       #
# ------------------------------------------------------------------ #

setup(
    name="tandem-dedup",
    version="0.3.0",
    description="Tandem duplication/deduplication distance explorer for binary sequences",
    python_requires=">=3.14",
    packages=find_packages(where="."),
    ext_modules=ext_modules,
    zip_safe=False,
)
