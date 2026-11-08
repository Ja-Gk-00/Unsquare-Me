"""The findings report builds end to end on a small store (every figure, both themes)."""

from __future__ import annotations

from pathlib import Path

import pytest

pytest.importorskip("matplotlib")

from dedupgraph import cli
from dedupgraph.engine import Engine
from dedupgraph.storage import Store
from dedupgraph.viz.figures import FIGURES, ReportData


def test_report_builds(tmp_path: Path) -> None:
    s = Store.create(tmp_path / "s", shard_log2=12)
    with Engine(s) as eng:
        eng.build(18)
        for m in (5, 7):
            eng.build(14, m)
    out = tmp_path / "out"
    assert cli.main(["figures", str(s.root), "--out", str(out), "--profile-n", "14"]) == 0
    html = (out / "report.html").read_text()
    data = ReportData.collect(s, profile_n=14)
    for spec in FIGURES:
        if spec.available(data):
            assert (out / "figures" / f"{spec.name}-light.svg").exists()
            assert (out / "figures" / f"{spec.name}-dark.png").exists()
            assert f'id="{spec.name}"' in html
            head, rows = spec.table(data)
            assert head and rows
            assert spec.caption(data)
    assert "Table view" in html and "prefers-color-scheme" in html
