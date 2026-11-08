"""Cross-validation against the legacy ``tandem`` SQLite database (read-only).

The legacy store kept one byte per word for *all* 2^n words (index = word read
MSB-first, 255 = unexplored) in ``flat_arrays`` (small n) or in 128 MiB pieces
in ``flat_chunks`` (large n).  Canonical words are the first half of that array.
"""

from __future__ import annotations

import sqlite3
from collections.abc import Iterator
from pathlib import Path

import numpy as np
import numpy.typing as npt

from dedupgraph.storage import Store


def _legacy_canonical(conn: sqlite3.Connection, n: int) -> npt.NDArray[np.uint8] | None:
    want = 1 << (n - 1)
    row = conn.execute("SELECT data FROM flat_arrays WHERE length=?", (n,)).fetchone()
    if row is not None:
        return np.frombuffer(row[0], dtype=np.uint8)[:want].copy()
    out = np.empty(want, dtype=np.uint8)
    got = 0
    for (blob,) in conn.execute(
        "SELECT blob FROM flat_chunks WHERE length=? ORDER BY chunk_idx", (n,)
    ):
        take = min(len(blob), want - got)
        out[got : got + take] = np.frombuffer(blob, dtype=np.uint8, count=take)
        got += take
        if got == want:
            return out
    return None if got == 0 else out[:got]


def compare_with_legacy(
    store: Store, legacy_db: str | Path, n_max: int
) -> Iterator[tuple[int, str]]:
    uri = f"file:{Path(legacy_db).resolve()}?mode=ro"
    conn = sqlite3.connect(uri, uri=True)
    try:
        for n in range(1, n_max + 1):
            if not store.is_complete(n):
                yield n, "missing in new store"
                continue
            old = _legacy_canonical(conn, n)
            if old is None:
                yield n, "missing in legacy database"
                continue
            if old.size != 1 << (n - 1):
                yield n, f"legacy layer truncated ({old.size} of {1 << (n - 1)} words)"
                continue
            mism = 0
            unexplored = int(np.count_nonzero(old == 255))
            first: list[int] = []
            for start, vals in store.view(n).chunks(1 << 24):
                seg = old[start : start + vals.size]
                bad = np.nonzero(seg != vals)[0]
                mism += int(bad.size)
                first.extend(int(start + b) for b in bad[: 5 - len(first)])
            if mism == 0:
                yield n, "identical"
            else:
                yield (
                    n,
                    (
                        f"{mism:,} mismatches ({unexplored:,} unexplored in legacy), "
                        f"first at canonical indices {first}"
                    ),
                )
    finally:
        conn.close()
