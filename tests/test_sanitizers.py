"""Run the native kernel built with UndefinedBehaviorSanitizer (in a subprocess)."""

from __future__ import annotations

import os
import subprocess
import sys
from pathlib import Path

import pytest

SCRIPT = """
import numpy as np
from dedupgraph import native
from dedupgraph.kernels import NativeBinaryKernel, PythonKernel
from tests.conftest import build_in_memory
nat = build_in_memory(NativeBinaryKernel(), 14)
ref = build_in_memory(PythonKernel(2), 14)
assert all(np.array_equal(nat[n][0].raw, ref[n][0].raw) for n in nat)
nat = build_in_memory(NativeBinaryKernel(), 14, m=5, bits=8)
print("ok", native.load().path)
"""


@pytest.mark.slow
def test_kernel_under_ubsan(tmp_path: Path) -> None:
    env = dict(os.environ)
    env["DEDUPGRAPH_CACHE"] = str(tmp_path)
    env["DEDUPGRAPH_CFLAGS"] = "-fsanitize=undefined -fno-sanitize-recover=all -g"
    env["UBSAN_OPTIONS"] = "halt_on_error=1:print_stacktrace=1"
    proc = subprocess.run(
        [sys.executable, "-c", SCRIPT],
        cwd=Path(__file__).resolve().parents[1],
        env=env,
        capture_output=True,
        text=True,
        timeout=600,
        check=False,
    )
    assert proc.returncode == 0, proc.stdout + proc.stderr
    assert "runtime error" not in proc.stderr
    assert proc.stdout.startswith("ok")


@pytest.mark.slow
def test_kernel_under_asan(tmp_path: Path) -> None:
    lib = subprocess.run(
        ["gcc", "-print-file-name=libasan.so"], capture_output=True, text=True, check=False
    ).stdout.strip()
    if not lib or not Path(lib).exists():
        pytest.skip("libasan not available")
    env = dict(os.environ)
    env["DEDUPGRAPH_CACHE"] = str(tmp_path)
    env["DEDUPGRAPH_CFLAGS"] = "-fsanitize=address -g"
    env["ASAN_OPTIONS"] = "detect_leaks=0:abort_on_error=1"
    env["LD_PRELOAD"] = lib
    proc = subprocess.run(
        [sys.executable, "-c", SCRIPT],
        cwd=Path(__file__).resolve().parents[1],
        env=env,
        capture_output=True,
        text=True,
        timeout=600,
        check=False,
    )
    assert proc.returncode == 0, proc.stdout + proc.stderr
    assert proc.stdout.startswith("ok")
