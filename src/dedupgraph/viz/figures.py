"""Figure catalogue.  Every figure is a :class:`FigureSpec`: a builder that draws it
for a theme, a caption stating the finding, and a table view with the exact
numbers behind it (the accessible twin of the chart, used by the HTML report)."""

from __future__ import annotations

import math
import random
from collections.abc import Callable
from dataclasses import dataclass, field
from fractions import Fraction
from typing import Any

import matplotlib

matplotlib.use("Agg")

import itertools

import matplotlib.pyplot as plt
import numpy as np
from matplotlib.colors import LinearSegmentedColormap, Normalize, PowerNorm
from matplotlib.figure import Figure
from matplotlib.patches import Rectangle
from matplotlib.ticker import MaxNLocator

from dedupgraph import analysis, words
from dedupgraph.gather import plan_shard
from dedupgraph.stats import LayerStats
from dedupgraph.storage import Store
from dedupgraph.viz.theme import BLUE_RAMP, HAIRLINE, Theme, themed

Table = tuple[list[str], list[list[Any]]]


# ---------------------------------------------------------------------- data


@dataclass
class ReportData:
    f: dict[int, int]
    stats: dict[int, LayerStats]
    dists: dict[int, analysis.Distribution]
    fnm: dict[int, dict[int, int]]
    profile_n: int | None
    profile: dict[int, dict[str, float]]
    witnesses: list[str]
    sizes: dict[int, int]  # n -> bytes on disk (f layers)
    store_bytes: int
    gather_n: int
    gather_plan: dict[int, list[list[int]]] = field(default_factory=dict)
    gather_E: dict[int, float] = field(default_factory=dict)

    @property
    def n_max(self) -> int:
        return max(self.f)

    @classmethod
    def collect(cls, store: Store, profile_n: int | None = 30,
                gather_n: int | None = None) -> ReportData:  # fmt: skip
        f = analysis.f_table(store)
        stats = {n: store.stats(n) for n in f}
        dists = {n: analysis.distribution(n, st) for n, st in stats.items()}
        prof: dict[int, dict[str, float]] = {}
        if profile_n is not None and profile_n in f:
            prof = analysis.profile(store, profile_n, "runs")
        n_max = max(f)
        wit = analysis.extremal_words(store, n_max, limit=16)
        sizes = {}
        for n in f:
            sizes[n] = sum((store.root / r.path).stat().st_size
                           for r in store.done_shards(n, check_files=False).values())  # fmt: skip
        gn = gather_n or max(n_max, 36)
        d = cls(f, stats, dists, analysis.fnm_table(store), profile_n if prof else None, prof,
                wit, sizes, store.disk_usage(), gn)  # fmt: skip
        d.gather_plan = _representative_plan(gn)
        d.gather_E = {n: _mean_E(n) for n in range(30, 49, 2)}
        return d


def _representative_plan(n: int, s: int = 28) -> dict[int, list[list[int]]]:
    shards = 1 << max(0, n - 1 - s)
    sh = (shards * 37) // 100  # a typical shard (deterministic)
    lo = sh << s if shards > 1 else 0
    hi = min(lo + (1 << s), 1 << (n - 1))
    return plan_shard(n, 0, lo, hi, whole=set()).ranges


def _mean_E(n: int, s: int = 28, k: int = 48) -> float:
    shards = 1 << max(0, n - 1 - s)
    rng = random.Random(n)
    tot = 0.0
    for _ in range(k):
        sh = rng.randrange(shards)
        tot += plan_shard(n, 0, sh << s, (sh + 1) << s, whole=set()).words() / (1 << s)
    return tot / k


# ---------------------------------------------------------------------- helpers


def _fig(t: Theme, w: float = 7.6, h: float = 4.2, **kw: Any) -> tuple[Figure, Any]:
    fig, ax = plt.subplots(figsize=(w, h), **kw)
    fig.patch.set_facecolor(t.surface)
    return fig, ax


def _int_y(ax: Any) -> None:
    ax.yaxis.set_major_locator(MaxNLocator(integer=True))


def _end_label(ax: Any, x: float, y: float, text: str, color: str, dy: float = 0) -> None:
    ax.annotate(text, (x, y), xytext=(6, dy), textcoords="offset points", va="center",
                fontsize=8.5, color=color)  # fmt: skip


def _ref_line(ax: Any, y: float, text: str, t: Theme, color: str | None = None,
              where: str = "left") -> None:  # fmt: skip
    ax.axhline(y, color=color or t.muted, lw=HAIRLINE * 1.4, zorder=1)
    x0, x1 = ax.get_xlim()
    ax.text(x0 + 0.01 * (x1 - x0) if where == "left" else x1, y, f" {text}",
            ha="left" if where == "left" else "right", va="bottom", fontsize=8,
            color=color or t.ink2)  # fmt: skip


# ---------------------------------------------------------------------- specs


@dataclass(frozen=True)
class FigureSpec:
    name: str
    title: str
    caption: Callable[[ReportData], str]
    build: Callable[[ReportData, Theme], Figure]
    table: Callable[[ReportData], Table]
    available: Callable[[ReportData], bool] = lambda d: True


# 1 ---------------------------------------------------------------- growth of f(n)


def _growth(d: ReportData, t: Theme) -> Figure:
    fig, ax = _fig(t)
    ns = sorted(d.f)
    paper = [n for n in ns if n in analysis.PAPER_F]
    ax.axvspan(32.5, max(ns) + 0.5, color=t.grid, alpha=0.55, lw=0, zorder=0)
    ax.text(32.8, 1, "beyond Table I of\nAlon et al. (2017)", fontsize=8, color=t.ink2,
            va="bottom")  # fmt: skip
    ax.plot(
        ns,
        [d.f[n] for n in ns],
        color=t.series[0],
        marker="o",
        ms=3.4,
        label="f(n), this work",
        zorder=3,
    )
    ax.plot(paper, [analysis.PAPER_F[n] for n in paper], ls="none", marker="o", ms=9,
            markerfacecolor="none", markeredgecolor=t.series[1], markeredgewidth=1.3,
            label="Table I (paper)", zorder=2)  # fmt: skip
    n1 = ns[-1]
    _end_label(ax, n1, d.f[n1], f"f({n1}) = {d.f[n1]}", t.ink)
    ax.set_xlabel("word length n")
    ax.set_ylabel("f(n) = max deduplications to the root")
    ax.set_xlim(0.5, n1 + 4)
    ax.set_ylim(-0.5, max(d.f.values()) + 2)
    _int_y(ax)
    ax.legend(loc="upper left")
    ax.set_title("Maximal duplication distance f(n)")
    fig.tight_layout()
    return fig


def _growth_table(d: ReportData) -> Table:
    rows = [[n, d.f[n], analysis.PAPER_F.get(n, "—"), f"{d.f[n] / n:.4f}"] for n in sorted(d.f)]
    return ["n", "f(n)", "Table I", "f(n)/n"], rows


# 2 ---------------------------------------------------------------- normalised view


def _ratios(d: ReportData, t: Theme) -> Figure:
    fig, ax = _fig(t)
    ns = [n for n in sorted(d.f) if n >= 8]
    q = {k: [d.dists[n].quantiles[k] / n for n in ns] for k in ("p01", "p10", "p90", "p99")}
    ax.fill_between(ns, q["p01"], q["p99"], color=t.series[1], alpha=0.10, lw=0,
                    label="1–99 % of words")  # fmt: skip
    ax.fill_between(ns, q["p10"], q["p90"], color=t.series[1], alpha=0.22, lw=0,
                    label="10–90 % of words")  # fmt: skip
    mean = [d.dists[n].mean_over_n for n in ns]
    worst = [d.f[n] / n for n in ns]
    ax.plot(ns, worst, color=t.series[0], marker="o", ms=3.6, label="worst case f(n)/n")
    ax.plot(ns, mean, color=t.series[1], label="average f(w)/n")
    ax.set_xlim(ns[0] - 0.5, ns[-1] + 6)
    ax.set_ylim(0, 0.75)
    _ref_line(ax, 0.4, "published upper bound c₂ ≤ 2/5", t, where="right")
    _ref_line(ax, 7 / 18, "", t, color=t.ink)
    ax.text(ns[-1] + 5.8, 7 / 18, "new bound 7/18 ", ha="right", va="top", fontsize=8,
            color=t.ink)  # fmt: skip
    _ref_line(ax, 0.045, "lower bound c₂ ≥ 0.045", t, where="right")
    _end_label(ax, ns[-1], worst[-1], f"{worst[-1]:.3f}", t.ink2, dy=6)
    _end_label(ax, ns[-1], mean[-1], f"{mean[-1]:.3f}", t.ink2)
    ax.set_xlabel("word length n")
    ax.set_ylabel("deduplications per letter")
    ax.legend(loc="upper right", ncols=2, bbox_to_anchor=(1, 1.0))
    ax.set_title("Distance per letter versus the bounds on c₂ = lim f(n)/n")
    fig.tight_layout()
    return fig


def _ratios_table(d: ReportData) -> Table:
    rows = []
    for n in sorted(d.f):
        if n < 8:
            continue
        ds = d.dists[n]
        rows.append([n, f"{d.f[n] / n:.4f}", f"{ds.mean_over_n:.4f}", f"{ds.std:.3f}",
                     f"{ds.quantiles['p10'] / n:.3f}", f"{ds.quantiles['p90'] / n:.3f}"])  # fmt: skip
    return ["n", "f(n)/n", "mean f/n", "std f", "p10 f/n", "p90 f/n"], rows


# 3 ---------------------------------------------------------------- full distribution


def _distribution(d: ReportData, t: Theme) -> Figure:
    fig, ax = _fig(t, h=4.4)
    ns = sorted(d.f)
    fmax = max(d.f.values())
    mat = np.zeros((fmax + 1, len(ns)))
    for j, n in enumerate(ns):
        h = d.dists[n].histogram
        tot = sum(h.values())
        for v, c in h.items():
            mat[v, j] = c / tot
    mat[mat == 0] = np.nan
    cmap = t.sequential.with_extremes(bad=t.surface)
    im = ax.imshow(mat, origin="lower", aspect="auto", cmap=cmap,
                   norm=PowerNorm(gamma=0.5, vmin=0, vmax=0.6),
                   extent=(ns[0] - 0.5, ns[-1] + 0.5, -0.5, fmax + 0.5),
                   interpolation="nearest")  # fmt: skip
    ax.plot(ns, [d.dists[n].mean for n in ns], color=t.ink, lw=1.1, label="mean f(w)")
    ax.plot(ns, [d.f[n] for n in ns], color=t.series[1], lw=1.1, label="max f(w) = f(n)")
    ax.grid(False)
    ax.set_xlabel("word length n")
    ax.set_ylabel("deduplication distance f(w)")
    _int_y(ax)
    ax.legend(loc="upper left")
    cb = fig.colorbar(im, ax=ax, pad=0.015, fraction=0.04)
    cb.outline.set_visible(False)
    cb.ax.tick_params(colors=t.ink2, labelsize=8)
    cb.set_label("share of all words of length n (square-root scale)", color=t.ink2,
                 fontsize=8.5)  # fmt: skip
    ax.set_title("Distribution of f(w) over all 2ⁿ words")
    fig.tight_layout()
    return fig


def _distribution_table(d: ReportData) -> Table:
    fmax = max(d.f.values())
    rows = []
    for n in sorted(d.f):
        h = d.dists[n].histogram
        tot = sum(h.values())
        rows.append([n, *[f"{100 * h.get(v, 0) / tot:.2f}" if h.get(v) else ""
                          for v in range(fmax + 1)]])  # fmt: skip
    return ["n \\ f (% of words)", *[str(v) for v in range(fmax + 1)]], rows


# 4 ---------------------------------------------------------------- f(n, m) grid


def _fnm_cells(d: ReportData) -> list[tuple[int, int, int]]:
    return sorted((n, m, v) for m, tab in d.fnm.items() for n, v in tab.items())


def _fnm(d: ReportData, t: Theme) -> Figure:
    cells = _fnm_cells(d)
    nmax = max(n for n, _, _ in cells)
    mmax = max(m for _, m, _ in cells)
    mat = np.full((nmax + 1, mmax + 1), np.nan)
    for n, m, v in cells:
        mat[n, m] = v / (n - m)
    lo, hi = 0.38, 0.75
    c = (0.4 - lo) / (hi - lo)  # where the published 2/5 sits on a linear scale
    blue_end = BLUE_RAMP[9] if t.name == "light" else BLUE_RAMP[2]
    red_end = "#8f1f1f" if t.name == "light" else "#f3a3a3"
    cmap = LinearSegmentedColormap.from_list(
        f"fnm-{t.name}", [(0.0, blue_end), (c - 0.012, t.series[0]), (c - 0.006, t.neutral),
                          (c + (1 - c) * 0.45, t.red), (1.0, red_end)]
    ).with_extremes(bad=t.surface)  # fmt: skip
    fig, ax = _fig(t, w=7.6, h=6.4)
    im = ax.imshow(np.clip(mat, lo, hi), origin="lower", cmap=cmap, norm=Normalize(lo, hi),
                   interpolation="nearest", aspect="equal")  # fmt: skip
    ties = [(m, n) for n, m, v in cells if Fraction(v, n - m) == Fraction(2, 5)]
    if ties:
        ax.plot([x for x, _ in ties], [y for _, y in ties], ls="none", marker="o", ms=2.6,
                color=t.ink2, label="ratio exactly 2/5 (published bound)")  # fmt: skip
    best = min(cells, key=lambda q: Fraction(q[2], q[0] - q[1]))
    bn, bm, bv = best
    ax.add_patch(Rectangle((bm - 0.5, bn - 0.5), 1, 1, fill=False, ec=t.ink, lw=1.6))
    ax.annotate(f"f({bn}, {bm}) = {bv}\n⇒ c₂ ≤ {Fraction(bv, bn - bm)} ≈ {bv / (bn - bm):.4f}",
                (bm + 0.5, bn - 0.5), xytext=(mmax - 9, nmax - 21), fontsize=9, color=t.ink,
                arrowprops={"arrowstyle": "-", "color": t.ink, "lw": 0.8,
                            "shrinkA": 2, "shrinkB": 1})  # fmt: skip
    ax.set_xlim(2.5, mmax + 0.5)
    ax.set_ylim(3.5, nmax + 0.5)
    ax.grid(False)
    ax.set_xlabel("target length m")
    ax.set_ylabel("word length n")
    cb = fig.colorbar(im, ax=ax, pad=0.015, fraction=0.04, extend="max")
    cb.outline.set_visible(False)
    cb.ax.tick_params(colors=t.ink2, labelsize=8)
    cb.ax.axhline(0.4, color=t.ink, lw=0.8)
    cb.set_ticks([0.38, 0.4, 0.45, 0.5, 0.6, 0.7])
    cb.set_label("bound f(n, m) / (n − m) on c₂", color=t.ink2, fontsize=8.5)
    if ties:
        ax.legend(loc="lower right")
    ax.set_title("Partial deduplication: every cell is an upper bound on c₂")
    fig.tight_layout()
    return fig


def _n_below(d: ReportData) -> int:
    return sum(Fraction(v, n - m) < Fraction(2, 5) for n, m, v in _fnm_cells(d))


def _fnm_table(d: ReportData) -> Table:
    ms = sorted(d.fnm)
    ns = sorted({n for tab in d.fnm.values() for n in tab})
    rows = [[n, *[d.fnm[m].get(n, "") for m in ms]] for n in ns]
    return ["n \\ m", *[str(m) for m in ms]], rows


# 5 ---------------------------------------------------------------- bound evolution


def _bound_series(d: ReportData) -> tuple[list[int], list[float], list[float]]:
    cells = _fnm_cells(d)
    xs, part, fek = [], [], []
    best_p, best_f = math.inf, math.inf
    for n_cap in range(8, d.n_max + 1):
        for n, m, v in cells:
            if n == n_cap:
                best_p = min(best_p, v / (n - m))
        if n_cap in d.f:
            best_f = min(best_f, (d.f[n_cap] + 2) / n_cap)
        xs.append(n_cap)
        part.append(best_p)
        fek.append(best_f)
    return xs, part, fek


def _bounds(d: ReportData, t: Theme) -> Figure:
    fig, ax = _fig(t)
    xs, part, fek = _bound_series(d)
    ax.step(xs, fek, where="post", color=t.series[1], label="subadditivity: min (f(n)+2)/n")
    ax.step(xs, part, where="post", color=t.series[0], label="partial dedup: min f(n,m)/(n−m)")
    ax.set_xlim(xs[0], xs[-1] + 5)
    ax.set_ylim(0.3, 0.75)
    _ref_line(ax, 0.4, "published: 2/5", t, where="right")
    nfirst = (
        next(x for x, v in zip(xs, part, strict=True) if v < 0.4 - 1e-12)
        if min(part) < 0.4
        else None
    )
    if nfirst is not None:
        _end_label(ax, xs[-1], part[-1], f"{Fraction(part[-1]).limit_denominator(100)} "
                   f"≈ {part[-1]:.4f}\n(from n = {nfirst})", t.ink, dy=-10)  # fmt: skip
    _end_label(ax, xs[-1], fek[-1], f"{fek[-1]:.4f}", t.ink2)
    ax.set_xlabel("largest word length available, N")
    ax.set_ylabel("best upper bound on c₂")
    ax.legend(loc="upper right")
    ax.set_title("How the computed data tightens the upper bound on c₂")
    fig.tight_layout()
    return fig


def _bounds_table(d: ReportData) -> Table:
    xs, part, fek = _bound_series(d)
    rows = [[x, f"{p:.5f}" if p < math.inf else "", f"{f:.5f}"]
            for x, p, f in zip(xs, part, fek, strict=True)]  # fmt: skip
    return ["N", "partial-dedup bound", "subadditivity bound"], rows


# 6 ---------------------------------------------------------------- transitions


_DELTAS = ("≤ −2", "= −1", "= 0", "= +1")


def _delta_shares(d: ReportData) -> dict[int, list[float]]:
    out = {}
    for n in sorted(d.f):
        if n < 6:
            continue
        tr = analysis.transitions(d.stats[n])
        le2 = sum(v for k, v in tr.items() if k <= -2)
        out[n] = [le2, tr.get(-1, 0.0), tr.get(0, 0.0), tr.get(1, 0.0)]
    return out


def _transitions(d: ReportData, t: Theme) -> Figure:
    fig, ax = _fig(t)
    sh = _delta_shares(d)
    ns = sorted(sh)
    neg2, neg1 = (
        (BLUE_RAMP[10], BLUE_RAMP[4]) if t.name == "light" else (BLUE_RAMP[2], BLUE_RAMP[7])
    )
    colors = [neg2, neg1, t.neutral, t.red]
    bottom = np.zeros(len(ns))
    for k, (lab, col) in enumerate(zip(_DELTAS, colors, strict=True)):
        vals = np.array([sh[n][k] for n in ns]) * 100
        ax.bar(ns, vals, bottom=bottom, color=col, width=0.82, edgecolor=t.surface, lw=1.0,
               label=f"Δ {lab}")  # fmt: skip
        bottom += vals
    ax.set_ylim(0, 100)
    ax.set_xlabel("word length n")
    ax.set_ylabel("% of words")
    ax.legend(loc="upper center", ncols=4, bbox_to_anchor=(0.5, 1.13))
    ax.set_title("Appending one letter: Δ = f(w) − f(w without its last letter)", pad=28)
    fig.tight_layout()
    return fig


def _transitions_table(d: ReportData) -> Table:
    sh = _delta_shares(d)
    return (["n", *[f"Δ {x} (%)" for x in _DELTAS]],
            [[n, *[f"{100 * v:.2f}" for v in sh[n]]] for n in sorted(sh)])  # fmt: skip


# 7 ---------------------------------------------------------------- move structure


def _moves(d: ReportData, t: Theme) -> Figure:
    fig, (a1, a2) = _fig(t, w=7.6, h=3.6, ncols=2)
    ns = [n for n in sorted(d.f) if n >= 4 and d.stats[n].has_moves]
    ms = [analysis.moves_summary(d.stats[n]) for n in ns]
    theory = [(n - 2) / 2 + 2.0 ** (-((n + 1) // 2)) for n in ns]
    a1.plot(ns, theory, color=t.ink2, lw=1.0, label="(n−2)/2 + 2^(−⌈n/2⌉)")
    a1.plot(ns, [x["mean_moves"] for x in ms], ls="none", marker="o", ms=3.8,
            color=t.series[0], label="measured")  # fmt: skip
    a1.set_xlabel("word length n")
    a1.set_ylabel("mean number of move classes")
    a1.legend(loc="upper left")
    a1.set_title("Available deduplications", fontsize=10.5)
    a2.plot(ns, [100 * x["unique_optimal_fraction"] for x in ms], color=t.series[0])
    a2.set_xlabel("word length n")
    a2.set_ylabel("% of words with a unique optimal move")
    a2.set_ylim(0, None)
    a2.set_title("Uniqueness of the optimal first step", fontsize=10.5)
    fig.tight_layout()
    return fig


def _moves_table(d: ReportData) -> Table:
    rows = []
    for n in sorted(d.f):
        if n >= 4 and d.stats[n].has_moves:
            s = analysis.moves_summary(d.stats[n])
            rows.append([n, f"{s['mean_moves']:.6f}", f"{(n - 2) / 2 + 2.0 ** (-((n + 1) // 2)):.6f}",
                         f"{s['mean_optimal']:.3f}",
                         f"{100 * s['unique_optimal_fraction']:.2f}"])  # fmt: skip
    return ["n", "mean move classes", "(n−2)/2 + 2^−⌈n/2⌉", "mean optimal",
            "% unique optimal"], rows  # fmt: skip


# 8 ---------------------------------------------------------------- root classes


_ROOTS = (("0ⁿ → root 0", 0), ("ends in 0 → root 010", 1), ("ends in 1 → root 01", 2))


def _roots(d: ReportData, t: Theme) -> Figure:
    fig, ax = _fig(t)
    ns = [n for n in sorted(d.f) if n >= 3]
    for k, (lab, cls) in enumerate(_ROOTS):
        ys = [d.stats[n].max_of_class(cls) for n in ns]
        ax.plot(ns, ys, color=t.series[k], label=lab)
        _end_label(ax, ns[-1], ys[-1], lab.split(" → ")[1], t.ink2, dy=(4, 0, -4)[k])
    ax.set_xlim(ns[0] - 0.5, ns[-1] + 7)
    ax.set_xlabel("word length n")
    ax.set_ylabel("max distance within the class")
    _int_y(ax)
    ax.legend(loc="upper left")
    ax.set_title("Maximal distance by root: f₀(n), f₀₁₀(n), f₀₁(n)")
    fig.tight_layout()
    return fig


def _roots_table(d: ReportData) -> Table:
    rows = [[n, *[d.stats[n].max_of_class(c) for _, c in _ROOTS]] for n in sorted(d.f)
            if n >= 3]  # fmt: skip
    return ["n", "0ⁿ (root 0)", "root 010", "root 01"], rows


# 9 ---------------------------------------------------------------- runs profile


def _profile(d: ReportData, t: Theme) -> Figure:
    fig, (a1, a2) = _fig(t, w=7.6, h=5.0, nrows=2, sharex=True,
                         gridspec_kw={"height_ratios": [2.2, 1]})  # fmt: skip
    ks = sorted(d.profile)
    a1.plot(ks, [d.profile[k]["max"] for k in ks], color=t.series[1], label="max f(w)")
    a1.plot(ks, [d.profile[k]["mean"] for k in ks], color=t.series[0], label="mean f(w)")
    a1.set_ylabel("deduplication distance")
    _int_y(a1)
    a1.legend(loc="upper left")
    tot = sum(d.profile[k]["words"] for k in ks)
    a2.bar(ks, [100 * d.profile[k]["words"] / tot for k in ks], color=t.series[0], width=0.8,
           edgecolor=t.surface, lw=0.8)  # fmt: skip
    a2.set_ylabel("% of words")
    a2.set_xlabel(f"number of runs (maximal blocks of equal letters), n = {d.profile_n}")
    a1.set_title(f"Distance versus run structure (all words of length {d.profile_n})")
    fig.tight_layout()
    return fig


def _profile_table(d: ReportData) -> Table:
    return (["runs", "words (canonical)", "mean f", "max f"],
            [[k, f"{int(r['words']):,}", f"{r['mean']:.3f}", int(r["max"])]
             for k, r in sorted(d.profile.items())])  # fmt: skip


# 10 --------------------------------------------------------------- extremal words


def _extremal(d: ReportData, t: Theme) -> Figure:
    ws = d.witnesses
    n = d.n_max
    mat = np.array([[int(c) for c in w] for w in ws], dtype=float)
    fig, ax = _fig(t, w=7.6, h=0.42 * len(ws) + 1.4)
    from matplotlib.colors import ListedColormap  # noqa: PLC0415

    ax.imshow(mat, cmap=ListedColormap([t.grid, t.series[0]]), aspect="auto",
              interpolation="nearest")  # fmt: skip
    for x in np.arange(-0.5, n, 1):
        ax.axvline(x, color=t.surface, lw=1.0)
    for y in np.arange(-0.5, len(ws), 1):
        ax.axhline(y, color=t.surface, lw=2.0)
    ax.grid(False)
    ax.set_yticks(range(len(ws)), [str(i + 1) for i in range(len(ws))])
    ax.set_xticks(range(0, n, 5), [str(i + 1) for i in range(0, n, 5)])
    ax.set_xlabel("letter position (blue = 1, light = 0)")
    ax.set_title(f"The {len(ws)} smallest hardest words of length {n} (f = {d.f[n]})")
    fig.tight_layout()
    return fig


def _extremal_table(d: ReportData) -> Table:
    return ["#", "word", "runs"], [[i + 1, w, 1 + sum(a != b for a, b in itertools.pairwise(w))]
                                   for i, w in enumerate(d.witnesses)]  # fmt: skip


# 11 --------------------------------------------------------------- gather anatomy


def _gather(d: ReportData, t: Theme) -> Figure:
    fig, (a1, a2) = _fig(t, w=7.6, h=4.2, ncols=2, gridspec_kw={"width_ratios": [1.6, 1]})
    n = d.gather_n
    layers = sorted(d.gather_plan, reverse=True)
    for c in layers:
        total = 1 << (c - 1)
        for a, b in d.gather_plan[c]:
            a1.barh(c, (b - a) / total, left=a / total, height=0.62, color=t.series[0],
                    edgecolor=t.series[0], lw=0.6)  # fmt: skip
        a1.barh(c, 1, height=0.62, color=t.grid, zorder=0, lw=0)
    a1.set_xlim(0, 1)
    a1.set_ylim(min(layers) - 0.7, max(layers) + 0.7)
    a1.set_yticks(layers[::2])
    a1.grid(False)
    a1.set_xlabel("position inside the child layer")
    a1.set_ylabel("child layer (word length)")
    a1.set_title(f"Child ranges read by one shard, n = {n}", fontsize=10.5)
    ns = sorted(d.gather_E)
    a2.plot(ns, [d.gather_E[x] for x in ns], color=t.series[0], marker="o", ms=3.4)
    a2.set_xlabel("word length n")
    a2.set_ylabel("child data read per shard\n(in shard sizes)")
    a2.set_ylim(0, None)
    a2.set_title("Gather volume E(n)", fontsize=10.5)
    fig.tight_layout()
    return fig


def _gather_table(d: ReportData) -> Table:
    rows = [[c, len(rs), sum(b - a for a, b in rs), f"{100 * sum(b - a for a, b in rs) /
                                                     (1 << (c - 1)):.3f}"]
            for c, rs in sorted(d.gather_plan.items(), reverse=True)]  # fmt: skip
    return ["child layer", "ranges", "words read", "% of layer"], rows


def _bounds_caption(d: ReportData) -> str:
    xs, part, fek = _bound_series(d)
    hit = next((x for x, v in zip(xs, part, strict=True) if v <= 0.4 + 1e-12), None)
    below = next((x for x, v in zip(xs, part, strict=True) if v < 0.4 - 1e-12), None)
    nm = max(n for tab in d.fnm.values() for n in tab)
    txt = "Best upper bound derivable from all layers up to length N. "
    if hit is not None:
        txt += f"The partial-deduplication bound first reaches the published 2/5 at N = {hit}"
        if below is not None:
            fr = Fraction(part[-1]).limit_denominator(1000)
            txt += f" and drops below it at N = {below}, to {fr} ≈ {part[-1]:.4f}"
        txt += ". "
    txt += (
        f"The subadditivity bound (f(n)+2)/n is much weaker ({fek[-1]:.4f}). f(n, m) is "
        f"computed for n ≤ {nm}; extending that grid is the way to push the bound further."
    )
    return txt


def _roots_caption(d: ReportData) -> str:
    ns = [n for n in sorted(d.f) if n >= 3]
    ok = [n for n in ns if d.stats[n].max_of_class(1) == d.f[n]]
    first = next((n for n in ns if all(m in ok for m in ns if m >= n)), None)
    tail = (
        f"from n = {first} on, the hardest words always end with their first letter (root 010)"
        if first is not None
        else "the hardest class varies with n"
    )
    return (
        "Every binary word has a unique root among 0, 01, 010 (up to complement). Words "
        f"with root 0 are 0ⁿ (distance ⌈log₂ n⌉); {tail}. By Theorem 5 of the paper the "
        "limits of f₀₁(n)/n and f₀₁₀(n)/n both equal c₂."
    )


def _profile_caption(d: ReportData) -> str:
    ks = sorted(d.profile)
    mean = {k: d.profile[k]["mean"] for k in ks}
    mx = {k: d.profile[k]["max"] for k in ks}
    top = max(mx.values())
    hard = [k for k in ks if mx[k] == top]
    plateau = [k for k in ks if mean[k] >= max(mean.values()) - 0.5]
    return (
        f"For all words of length {d.profile_n}: the average distance is nearly flat "
        f"(within 0.5 of its peak) for {min(plateau)}–{max(plateau)} runs and falls for "
        f"very few or very many runs — highly alternating words are easy (00110011… "
        f"collapses quickly). The hardest words (f = {int(top)}) have "
        f"{min(hard)}–{max(hard)} runs, i.e. an intermediate amount of alternation."
    )


# ---------------------------------------------------------------------- catalogue


def _cap(fmt: Callable[[ReportData], str]) -> Callable[[ReportData], str]:
    return fmt


FIGURES: tuple[FigureSpec, ...] = (
    FigureSpec(
        "growth",
        "Maximal duplication distance f(n)",
        _cap(
            lambda d: (
                f"f(n) is computed exactly for every n ≤ {d.n_max} (all 2ⁿ words). It reproduces "
                f"Table I of Alon et al. for n ≤ 32 and extends it: f({d.n_max}) = {d.f[d.n_max]}. "
                "f(n) grows in steps of one roughly every 2–3 letters."
            )
        ),
        _growth,
        _growth_table,
    ),
    FigureSpec(
        "ratios",
        "Distance per letter versus the bounds on c₂",
        _cap(
            lambda d: (
                "The worst case f(n)/n is still far above the limit c₂, which is the infimum "
                "of (f(n)+2)/n — the bounds on c₂ come from subadditivity and partial deduplication, "
                "not from f(n)/n directly. The typical word needs ≈ "
                f"{d.dists[d.n_max].mean_over_n:.2f}·n steps, and the spread narrows as n grows "
                "(concentration)."
            )
        ),
        _ratios,
        _ratios_table,
    ),
    FigureSpec(
        "distribution",
        "Distribution of f(w)",
        _cap(
            lambda d: (
                "Share of all words of each length at each distance. The mass moves up one step "
                "about every 4–5 letters while staying concentrated on 4–5 adjacent values; the "
                f"maximum (orange) is attained by a vanishing fraction: at n = {d.n_max} only "
                f"{2 * d.dists[d.n_max].histogram.get(d.f[d.n_max], 0):,} of the "
                f"{2**d.n_max:,} words need f({d.n_max}) = {d.f[d.n_max]} steps."
            )
        ),
        _distribution,
        _distribution_table,
    ),
    FigureSpec(
        "fnm",
        "Partial deduplication grid f(n, m)",
        _cap(
            lambda d: (
                "f(n, m) = the minimum number of steps that brings every word of length n down to "
                "length ≤ m. Each cell gives the valid bound c₂ ≤ f(n,m)/(n−m) (inequality (3) of the "
                "paper). Dots mark cells that reproduce the published 2/5; the boxed cell is the "
                + ("only one" if _n_below(d) == 1 else f"best of {_n_below(d)} cells")
                + " below it."
            )
        ),
        _fnm,
        _fnm_table,
        lambda d: bool(d.fnm),
    ),
    FigureSpec(
        "bounds",
        "Upper bound on c₂ versus available data",
        _bounds_caption,
        _bounds,
        _bounds_table,
        lambda d: bool(d.fnm),
    ),
    FigureSpec(
        "transitions",
        "Appending a letter",
        _cap(
            lambda d: (
                "Δ = f(w) − f(w without its last letter). Δ ≤ +1 always holds (a theorem, checked "
                "on every word as a built-in self-test); a sizeable minority of words gets easier "
                "when a letter is appended."
            )
        ),
        _transitions,
        _transitions_table,
    ),
    FigureSpec(
        "moves",
        "Move structure",
        _cap(
            lambda d: (
                "Left: the mean number of distinct deduplication moves is exactly "
                "(n−2)/2 + 2^(−⌈n/2⌉) — an identity found in the data and proven by linearity of "
                "expectation over run starts. Right: optimal first steps are rarely unique, so "
                "shortest deduplication paths branch heavily."
            )
        ),
        _moves,
        _moves_table,
    ),
    FigureSpec("roots", "Maximal distance by root class", _roots_caption, _roots, _roots_table),
    FigureSpec(
        "profile",
        "Distance versus run structure",
        _profile_caption,
        _profile,
        _profile_table,
        lambda d: bool(d.profile),
    ),
    FigureSpec(
        "extremal",
        "Hardest words",
        _cap(
            lambda d: (
                f"The lexicographically smallest words of length {d.n_max} that need "
                f"f({d.n_max}) = {d.f[d.n_max]} deduplications (first letter fixed to 0; "
                "complements and reversals are equally hard)."
            )
        ),
        _extremal,
        _extremal_table,
        lambda d: bool(d.witnesses),
    ),
    FigureSpec(
        "gather",
        "How layers larger than RAM are computed",
        _cap(
            lambda d: (
                "Left: the child data one shard of 2²⁸ words actually needs — a narrow local "
                "window per child layer plus a few far ranges for squares inside the shard's "
                "fixed prefix. Right: that volume grows only linearly with n, so memory is "
                "independent of the layer size."
            )
        ),
        _gather,
        _gather_table,
    ),
)


def render(spec: FigureSpec, data: ReportData, theme: Theme) -> Figure:
    with themed(theme):
        return spec.build(data, theme)


def words_in_store(d: ReportData) -> int:
    return sum(2**n for n in d.f)


__all__ = ["FIGURES", "FigureSpec", "ReportData", "render", "words", "words_in_store"]
