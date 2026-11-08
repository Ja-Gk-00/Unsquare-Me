"""Insight extraction: tables, bounds on the duplication constant, distributions.

Everything here reads either the per-layer statistics (instant, gathered during
the computation) or streams a layer through memory maps (``profile``).

Bounds implemented (Alon, Bruck, Farnoud, Jain 2017, binary alphabet):

* Fekete / subadditivity (Thm 9):   c2 <= (f(n) + 2) / n            for every n
* Partial deduplication (eq. 3):    c2 <= f(a, b) / (a - b)          for every a > b
                                    f(n) <= f(a,b)/(a-b) * n + max_{i<a} f(i)
* Counting (Thm 6):                 c2 >= 0.045
"""

from __future__ import annotations

import math
from collections import Counter
from dataclasses import dataclass
from fractions import Fraction
from typing import Any

import numpy as np

from dedupgraph import words
from dedupgraph.stats import LayerStats
from dedupgraph.storage import Store

# Table I of Alon et al. (2017): f(n) for 1 <= n <= 32.
PAPER_F = {
    1: 0,
    2: 1,
    3: 2,
    4: 2,
    5: 3,
    6: 4,
    7: 4,
    8: 5,
    9: 6,
    10: 6,
    11: 7,
    12: 7,
    13: 8,
    14: 8,
    15: 9,
    16: 9,
    17: 10,
    18: 10,
    19: 11,
    20: 11,
    21: 11,
    22: 12,
    23: 12,
    24: 12,
    25: 13,
    26: 13,
    27: 13,
    28: 14,
    29: 14,
    30: 14,
    31: 15,
    32: 15,
}
PAPER_UPPER = Fraction(2, 5)  # from f(32, 12) = 8
PAPER_LOWER = 0.045

CLASS_NAMES = {0: "0^n (root 0)", 1: "ends in 0 (root 010)", 2: "ends in 1 (root 01)"}


@dataclass(frozen=True)
class Distribution:
    n: int
    words: int  # canonical words
    mean: float
    std: float
    mode: int
    minimum: int
    maximum: int
    quantiles: dict[str, int]
    histogram: dict[int, int]

    @property
    def mean_over_n(self) -> float:
        return self.mean / self.n


def distribution(n: int, stats: LayerStats) -> Distribution:
    hist = stats.histogram
    total = sum(hist.values())
    keys = sorted(hist)
    mean = sum(k * c for k, c in hist.items()) / total
    var = sum(c * (k - mean) ** 2 for k, c in hist.items()) / total
    quant: dict[str, int] = {}
    acc = 0
    targets = [("p01", 0.01), ("p10", 0.10), ("median", 0.5), ("p90", 0.90), ("p99", 0.99)]
    ti = 0
    for k in keys:
        acc += hist[k]
        while ti < len(targets) and acc >= targets[ti][1] * total:
            quant[targets[ti][0]] = k
            ti += 1
    return Distribution(
        n=n,
        words=total,
        mean=mean,
        std=math.sqrt(var),
        mode=max(keys, key=lambda k: hist[k]),
        minimum=keys[0],
        maximum=keys[-1],
        quantiles=quant,
        histogram=dict(sorted(hist.items())),
    )


def f_table(store: Store, m: int = 0) -> dict[int, int]:
    return store.value_table(m)


def root_class_table(store: Store) -> dict[int, dict[str, int]]:
    """f_sigma(n): max distance per root class (binary)."""
    out = {}
    for n in f_table(store):
        st = store.stats(n)
        out[n] = {CLASS_NAMES[c]: st.max_of_class(c) for c in range(3)}
    return out


def fnm_table(store: Store) -> dict[int, dict[int, int]]:
    """{m: {n: f(n, m)}} for every stored quantity m >= 1."""
    return {m: store.value_table(m) for m in store.quantities() if m > 0}


@dataclass(frozen=True)
class Bound:
    value: float
    exact: Fraction
    how: str


def upper_bounds(store: Store) -> list[Bound]:
    """All upper bounds on c2 derivable from the store, best first."""
    out: list[Bound] = []
    f = f_table(store)
    for n, v in f.items():
        if n >= 4:
            fr = Fraction(v + 2, n)
            out.append(Bound(float(fr), fr, f"(f({n}) + 2)/{n} = ({v} + 2)/{n}  [subadditivity]"))
    for m, table in fnm_table(store).items():
        for n, v in table.items():
            fr = Fraction(v, n - m)
            pre = max((f[i] for i in range(1, n) if i in f), default=None)
            extra = (
                f";  f(n) <= {fr} n + {pre}"
                if pre is not None and all(i in f for i in range(1, n))
                else ""
            )
            out.append(
                Bound(
                    float(fr),
                    fr,
                    f"f({n},{m})/({n}-{m}) = {v}/{n - m}  [partial dedup, eq. 3]{extra}",
                )
            )
    out.sort(key=lambda b: (b.exact, b.how))
    return out


def counting_lower_bound(alpha: float = 0.99) -> float:
    """Theorem 6 asymptotics: the largest x with 3(2+x)H(x/(2+x)) + x < alpha."""

    def h(p: float) -> float:
        return 0.0 if p <= 0 or p >= 1 else -p * math.log2(p) - (1 - p) * math.log2(1 - p)

    def lhs(x: float) -> float:
        return 3 * (2 + x) * h(x / (2 + x)) + x

    lo, hi = 0.0, 1.0
    for _ in range(100):
        mid = (lo + hi) / 2
        if lhs(mid) < alpha:
            lo = mid
        else:
            hi = mid
    return lo


def transitions(stats: LayerStats) -> dict[int, float]:
    """Distribution of Δ = F(w) - F(w without last letter) (fractions of words)."""
    if not stats.has_trans:
        return {}
    delta: Counter[int] = Counter()
    for (a, b), c in stats.trans.items():
        delta[b - a] += c
    total = sum(delta.values())
    return {d: c / total for d, c in sorted(delta.items())}


def moves_summary(stats: LayerStats) -> dict[str, float]:
    if not stats.has_moves or not stats.words:
        return {}
    mv = sum(k * c for k, c in stats.moves.items()) / stats.words
    op = sum(k * c for k, c in stats.optimal.items()) / stats.words
    unique = stats.optimal.get(1, 0) / stats.words
    return {"mean_moves": mv, "mean_optimal": op, "unique_optimal_fraction": unique}


def extremal_words(store: Store, n: int, m: int = 0, limit: int = 16) -> list[str]:
    st = store.stats(n, m)
    return [words.fmt(words.word_of(n, i, store.alphabet)) for i in st.witnesses[:limit]]


def profile(store: Store, n: int, feature: str = "runs", m: int = 0) -> dict[int, dict[str, float]]:
    """Mean/max F grouped by a word feature, streaming the whole layer (binary).

    feature: "runs" (number of maximal runs of equal letters) or "weight" (#ones).
    """
    if store.alphabet != 2:
        raise NotImplementedError("profiles are implemented for the binary alphabet")
    view = store.view(n, m)
    sums: Counter[int] = Counter()
    counts: Counter[int] = Counter()
    maxima: dict[int, int] = {}
    mask = (1 << (n - 1)) - 1
    for start, vals in view.chunks(1 << 22):
        idx = np.arange(start, start + vals.size, dtype=np.uint64)
        if feature == "weight":
            key = np.bitwise_count(idx).astype(np.int64)
        elif feature == "runs":
            key = 1 + np.bitwise_count((idx ^ (idx >> np.uint64(1))) & np.uint64(mask)).astype(
                np.int64
            )
        else:
            raise ValueError(f"unknown feature {feature!r}")
        size = int(key.max()) + 1
        cnt = np.bincount(key, minlength=size)
        tot = np.bincount(key, weights=vals.astype(np.float64), minlength=size)
        mx = np.full(size, -1, dtype=np.int64)
        np.maximum.at(mx, key, vals.astype(np.int64))
        for k in np.nonzero(cnt)[0]:
            kk = int(k)
            counts[kk] += int(cnt[kk])
            sums[kk] += int(tot[kk])
            maxima[kk] = max(maxima.get(kk, -1), int(mx[kk]))
    return {
        k: {"words": counts[k], "mean": sums[k] / counts[k], "max": maxima[k]}
        for k in sorted(counts)
    }


# ---------------------------------------------------------------------- report


def report(store: Store) -> dict[str, Any]:
    f = f_table(store)
    dists = {n: distribution(n, store.stats(n)) for n in f}
    ub = upper_bounds(store)
    rep: dict[str, Any] = {
        "alphabet": store.alphabet,
        "layers": sorted(f),
        "f": f,
        "paper_agreement": {n: (f[n], PAPER_F[n]) for n in f if n in PAPER_F},
        "paper_mismatches": [n for n in f if n in PAPER_F and f[n] != PAPER_F[n]],
        "f_over_n": {n: v / n for n, v in f.items()},
        "f_by_root": root_class_table(store) if store.alphabet == 2 else {},
        "fnm": fnm_table(store),
        "distribution": {n: d.__dict__ | {"mean_over_n": d.mean_over_n} for n, d in dists.items()},
        "transitions": {n: transitions(store.stats(n)) for n in f},
        "moves": {n: moves_summary(store.stats(n)) for n in f},
        "extremal": {n: extremal_words(store, n) for n in f if n >= 2},
        "upper_bounds": [b.__dict__ | {"exact": str(b.exact)} for b in ub[:15]],
        "best_upper_bound": (str(ub[0].exact), ub[0].value, ub[0].how) if ub else None,
        "paper_upper_bound": str(PAPER_UPPER),
        "lower_bound_counting": counting_lower_bound(),
    }
    return rep


def render_markdown(rep: dict[str, Any]) -> str:
    lines = ["# Tandem-deduplication store report", ""]
    f = rep["f"]
    if not f:
        return "\n".join([*lines, "_No complete layers._"])
    lines += [
        "## f(n) — maximum distance to the root",
        "",
        "| n | f(n) | f(n)/n | paper | mean f | std | mean f/n | median | f by root 0/010/01 |",
        "|---:|---:|---:|---:|---:|---:|---:|---:|---|",
    ]
    for n in rep["layers"]:
        d = rep["distribution"][n]
        roots = rep["f_by_root"].get(n, {})
        paper = rep["paper_agreement"].get(n, (None, None))[1]
        lines.append(
            f"| {n} | {f[n]} | {f[n] / n:.4f} | {'' if paper is None else paper} | "
            f"{d['mean']:.3f} | {d['std']:.3f} | {d['mean_over_n']:.4f} | "
            f"{d['quantiles'].get('median', '')} | {'/'.join(str(v) for v in roots.values())} |"
        )
    if rep["paper_mismatches"]:
        lines += ["", f"**Mismatch with Table I for n = {rep['paper_mismatches']}**"]
    else:
        lines += ["", "All values agree with Table I of Alon et al. (2017) where it applies."]
    if rep["fnm"]:
        ms = sorted(rep["fnm"])
        ns = sorted({n for t in rep["fnm"].values() for n in t})
        lines += [
            "",
            "## f(n, m) — steps to reach length ≤ m",
            "",
            "| n \\ m | " + " | ".join(str(m) for m in ms) + " |",
            "|---:|" + "---:|" * len(ms),
        ]
        for n in ns:
            cells = [str(rep["fnm"][m].get(n, "")) for m in ms]
            lines.append(f"| {n} | " + " | ".join(cells) + " |")
    lines += ["", "## Bounds on the binary duplication constant c₂", ""]
    lines.append(f"* Paper: {rep['lower_bound_counting']:.4f} ≤ c₂ ≤ {rep['paper_upper_bound']}")
    if rep["best_upper_bound"]:
        ex, val, how = rep["best_upper_bound"]
        lines.append(f"* Best upper bound from this store: **c₂ ≤ {ex} ≈ {val:.5f}** via {how}")
    lines += ["", "Top upper bounds:", ""]
    lines += [f"1. {b['exact']} ≈ {b['value']:.5f} — {b['how']}" for b in rep["upper_bounds"][:8]]
    last = rep["layers"][-1]
    lines += ["", f"## Layer n = {last}", ""]
    d = rep["distribution"][last]
    lines.append("Histogram of f (canonical words; ×2 for all words):")
    lines.append("")
    lines += [f"* f = {k}: {v:,}" for k, v in d["histogram"].items()]
    tr = rep["transitions"].get(last)
    if tr:
        lines += ["", "Δ = f(w) − f(w without last letter):", ""]
        lines += [f"* Δ = {k:+d}: {v:.4%}" for k, v in tr.items()]
    mv = rep["moves"].get(last)
    if mv:
        lines += [
            "",
            f"Mean move classes per word: {mv['mean_moves']:.3f}; mean optimal: "
            f"{mv['mean_optimal']:.3f}; unique optimal move: "
            f"{mv['unique_optimal_fraction']:.2%}",
        ]
    ex = rep["extremal"].get(last, [])
    if ex:
        lines += ["", f"Extremal words (f = {f[last]}), first {len(ex)} canonical:", ""]
        lines += [f"* `{w}`" for w in ex]
    return "\n".join(lines) + "\n"
