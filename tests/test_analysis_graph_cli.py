from __future__ import annotations

import itertools
import json
import sqlite3
from fractions import Fraction
from pathlib import Path

import numpy as np
import pytest

from dedupgraph import analysis, cli, words
from dedupgraph.engine import Engine
from dedupgraph.graph import Graph
from dedupgraph.legacy import compare_with_legacy
from dedupgraph.storage import Store
from dedupgraph.storage import format as fmt

from .conftest import bfs_distance


@pytest.fixture(scope="module")
def built(tmp_path_factory) -> Store:
    s = Store.create(tmp_path_factory.mktemp("built") / "s", shard_log2=8)
    with Engine(s) as eng:
        eng.build(20)
        for m in (6, 8, 10):
            eng.build(16, m)
    return s


def test_graph_values_and_paths(built: Store) -> None:
    g = Graph(built)
    rng = np.random.default_rng(1)
    for _ in range(40):
        n = int(rng.integers(2, 17))
        w = tuple(int(x) for x in rng.integers(0, 2, n))
        assert g.value(w) == bfs_distance(w)
        path = g.shortest_path(w)
        assert len(path) - 1 == g.value(w)
        for (cur, mv), (nxt, _) in itertools.pairwise(path):
            assert mv is not None and nxt in words.children(cur)
        assert path[-1][0] == g.root(w)
        assert words.is_square_free(path[-1][0])


def test_graph_fm_and_parents(built: Store) -> None:
    g = Graph(built, m=8)
    w = words.parse("0110100110010110")
    assert g.value(w) == bfs_distance(w, 8)
    assert len(g.shortest_path(w)[-1][0]) <= 8
    assert g.value("0110") == 0
    gp = Graph(built)
    parents = gp.parents("01101", max_len=8)
    assert parents and all(len(p) <= 8 for p, _ in parents)
    assert all(abs(v - gp.value("01101")) <= len(p) for p, v in parents)
    mv = gp.children("00110")[0]
    assert "|" in mv.describe(words.parse("00110"))


def test_report_and_bounds(built: Store) -> None:
    rep = analysis.report(built)
    assert rep["paper_mismatches"] == []
    assert rep["f"][20] == 11
    assert rep["fnm"][8][16] == analysis.f_table(built, 8)[16]
    ub = analysis.upper_bounds(built)
    assert ub[0].exact == min(b.exact for b in ub)
    assert any("partial dedup" in b.how for b in ub)
    md = analysis.render_markdown(rep)
    assert "f(n, m)" in md and "c₂" in md
    json.dumps(rep, default=str)
    d = analysis.distribution(20, built.stats(20))
    assert d.minimum == 3 and d.maximum == 11 and d.words == 1 << 19
    assert abs(sum(analysis.transitions(built.stats(20)).values()) - 1) < 1e-12
    assert max(analysis.transitions(built.stats(20))) <= 1  # f(ua) <= f(u) + 1
    assert analysis.moves_summary(built.stats(20))["mean_moves"] == pytest.approx(9.0, abs=0.01)
    ex = analysis.extremal_words(built, 20)
    assert all(bfs_distance(words.parse(w)) == 11 for w in ex[:3])


def test_counting_lower_bound_reproduces_paper() -> None:
    assert 0.045 <= analysis.counting_lower_bound(0.99) < 0.047


def test_upper_bound_fraction() -> None:
    assert Fraction(2, 5) == analysis.PAPER_UPPER


def test_profile(built: Store) -> None:
    prof = analysis.profile(built, 14, "runs")
    assert sum(r["words"] for r in prof.values()) == 1 << 13
    assert prof[1]["max"] == 4  # 0^14 has f = ceil(log2 14) = 4
    w = analysis.profile(built, 14, "weight")
    assert sum(r["words"] for r in w.values()) == 1 << 13


def test_layer_view_queries(built: Store) -> None:
    v = built.view(16)
    hist = v.histogram()
    assert hist == dict(built.stats(16).histogram)
    hits = v.find(9, limit=5)
    assert hits and all(v.value(i) == 9 for i in hits)
    assert sum(vals.size for _, vals in v.chunks(1 << 10)) == 1 << 15


def _make_legacy(path: Path, store: Store, n_max: int, corrupt: int | None = None) -> None:
    conn = sqlite3.connect(path)
    conn.execute("CREATE TABLE flat_arrays (length INTEGER PRIMARY KEY, data BLOB NOT NULL)")
    conn.execute(
        "CREATE TABLE flat_chunks (length INTEGER, chunk_idx INTEGER, blob BLOB, "
        "PRIMARY KEY (length, chunk_idx))"
    )
    for n in range(1, n_max + 1):
        canon = np.concatenate([vals for _, vals in store.view(n).chunks()])
        full = np.concatenate([canon, canon[::-1]])  # complement of v is (2^n - 1 - v)
        if corrupt == n:
            full[3] += 1
        if n < n_max:
            conn.execute("INSERT INTO flat_arrays VALUES (?, ?)", (n, full.tobytes()))
        else:
            half = full.size // 2
            for i, part in enumerate((full[:half], full[half:])):
                conn.execute("INSERT INTO flat_chunks VALUES (?, ?, ?)", (n, i, part.tobytes()))
    conn.commit()
    conn.close()


def test_legacy_comparison(built: Store, tmp_path: Path) -> None:
    db = tmp_path / "legacy.db"
    _make_legacy(db, built, 12)
    assert all(r == "identical" for _, r in compare_with_legacy(built, db, 12))
    db2 = tmp_path / "legacy2.db"
    _make_legacy(db2, built, 12, corrupt=7)
    res = dict(compare_with_legacy(built, db2, 12))
    assert res[7].startswith("1 mismatches")


def test_cli_end_to_end(tmp_path: Path, capsys) -> None:
    root = str(tmp_path / "cli")
    assert cli.main(["init", root, "--shard-log2", "8"]) == 0
    assert cli.main(["compute", root, "--n", "16"]) == 0
    assert "16:9" in capsys.readouterr().out
    assert cli.main(["fnm", root, "--n", "14", "--m", "6..7"]) == 0
    assert "f(14,6) =" in capsys.readouterr().out
    assert cli.main(["status", root]) == 0
    assert "complete" in capsys.readouterr().out
    assert cli.main(["word", root, "0010110100"]) == 0
    out = capsys.readouterr().out
    assert "optimal path" in out
    assert cli.main(["verify", root]) == 0
    md = tmp_path / "r.md"
    assert (
        cli.main(["report", root, "--markdown", str(md), "--json", str(tmp_path / "r.json")]) == 0
    )
    assert md.read_text().startswith("# Tandem")
    assert cli.main(["profile", root, "--n", "12"]) == 0
    assert cli.main(["rebuild-catalog", root]) == 0
    other = str(tmp_path / "other")
    assert cli.main(["init", other, "--shard-log2", "8"]) == 0
    assert cli.main(["merge", other, root]) == 0
    assert "copied" in capsys.readouterr().out
    assert cli.main(["compute", root, "--n", "17", "--shards", "0:2"]) == 0


def test_audit_passes_and_detects_tampering(tmp_path: Path, capsys) -> None:
    root = tmp_path / "a"
    s = Store.create(root, shard_log2=8, codec="none")
    with Engine(s) as eng:
        eng.build(16)
        eng.build(16, m=8)
    assert cli.main(["audit", str(root), "--n", "16", "--samples", "50"]) == 0
    assert cli.main(["audit", str(root), "--n", "16", "--m", "8", "--samples", "50"]) == 0
    assert "OK" in capsys.readouterr().out
    # tamper with one value but keep the file self-consistent (valid CRCs): the audit,
    # unlike `verify`, must still catch it because it re-derives the values
    rec = s.done_shards(14, 8)[0]
    path = s.root / rec.path
    h = fmt.read_header(path)
    buf = np.empty(h.raw_len, dtype=np.uint8)
    fmt.read_payload_into(path, buf, h)
    buf[5] ^= 0x10
    h2 = fmt.write_shard(
        path,
        alphabet=2,
        n=14,
        m=8,
        bits=h.bits,
        base=h.base,
        shard=0,
        num_shards=h.num_shards,
        index_lo=h.index_lo,
        index_hi=h.index_hi,
        payload=buf,
        stats=fmt.read_stats(path, h),
    )
    assert s.verify() != []  # catalog still remembers the original checksum
    s.record_shard(h2, path, fmt.read_stats(path, h2), seconds=None)  # fully consistent
    assert s.verify() == []
    assert cli.main(["audit", str(root), "--n", "16", "--m", "8", "--samples", "50"]) == 1
    assert "differ" in capsys.readouterr().out


def test_cli_run_config(tmp_path: Path, capsys) -> None:
    cfg = tmp_path / "c.toml"
    cfg.write_text(
        '[store]\npath = "st"\nshard_log2 = 8\n[pipeline]\nn_max = 14\nfnm_m = [6]\n'
        '[report]\nmarkdown = "' + str(tmp_path / "out.md") + '"\n'
    )
    assert cli.main(["run", str(cfg)]) == 0
    assert (tmp_path / "st" / "catalog.sqlite").exists()
    assert (tmp_path / "out.md").exists()
    bad = tmp_path / "bad.toml"
    bad.write_text("[store]\nfoo = 1\n")
    with pytest.raises(ValueError, match="unknown keys"):
        cli.main(["run", str(bad)])


def test_mean_move_classes_identity(built: Store) -> None:
    """E[#move classes] = sum_p 2^-(p+1) (n-2p+2) = (n-2)/2 + 2^-ceil(n/2), exactly."""
    for n in range(2, 21):
        st = built.stats(n)
        mean = Fraction(sum(k * c for k, c in st.moves.items()), st.words)
        assert mean == sum(Fraction(n - 2 * p + 2, 2 ** (p + 1)) for p in range(1, n // 2 + 1))
        assert mean == Fraction(n - 2, 2) + Fraction(1, 2 ** ((n + 1) // 2)), n
