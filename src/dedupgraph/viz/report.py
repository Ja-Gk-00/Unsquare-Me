"""Render all figures (SVG + PNG, light and dark) and a self-contained HTML report."""

from __future__ import annotations

import base64
import html
import io
import logging
import time
from dataclasses import dataclass
from pathlib import Path

import matplotlib.pyplot as plt

from dedupgraph import analysis
from dedupgraph.engine import fmt_bytes
from dedupgraph.storage import Store
from dedupgraph.viz.figures import FIGURES, FigureSpec, ReportData, Table, render
from dedupgraph.viz.theme import THEMES

log = logging.getLogger("dedupgraph")


@dataclass
class Rendered:
    spec: FigureSpec
    svg: dict[str, bytes]  # theme -> svg
    files: list[Path]


def render_figures(data: ReportData, out: Path, formats: tuple[str, ...] = ("svg", "png"),
                   only: set[str] | None = None) -> list[Rendered]:  # fmt: skip
    out.mkdir(parents=True, exist_ok=True)
    done: list[Rendered] = []
    for spec in FIGURES:
        if (only and spec.name not in only) or not spec.available(data):
            continue
        t0 = time.perf_counter()
        svgs: dict[str, bytes] = {}
        files: list[Path] = []
        for theme in THEMES:
            fig = render(spec, data, theme)
            buf = io.BytesIO()
            fig.savefig(buf, format="svg", bbox_inches="tight")
            svgs[theme.name] = buf.getvalue()
            for ext in formats:
                p = out / f"{spec.name}-{theme.name}.{ext}"
                fig.savefig(p, format=ext, dpi=200, bbox_inches="tight")
                files.append(p)
            plt.close(fig)
        log.info("figure %-12s rendered in %.1fs", spec.name, time.perf_counter() - t0)
        done.append(Rendered(spec, svgs, files))
    return done


# ---------------------------------------------------------------------- HTML

_CSS = """
:root{color-scheme:light;--page:#f9f9f7;--surface:#fcfcfb;--ink:#0b0b0b;--ink2:#52514e;
--muted:#898781;--hair:#e1e0d9;--ring:rgba(11,11,11,.10);--accent:#2a78d6}
@media (prefers-color-scheme:dark){:root:not([data-theme=light]){color-scheme:dark;
--page:#0d0d0d;--surface:#1a1a19;--ink:#f0efec;--ink2:#c3c2b7;--muted:#898781;--hair:#2c2c2a;
--ring:rgba(255,255,255,.10);--accent:#3987e5}}
:root[data-theme=dark]{color-scheme:dark;--page:#0d0d0d;--surface:#1a1a19;--ink:#f0efec;
--ink2:#c3c2b7;--muted:#898781;--hair:#2c2c2a;--ring:rgba(255,255,255,.10);--accent:#3987e5}
*{box-sizing:border-box}
body{margin:0;background:var(--page);color:var(--ink);
font:15px/1.55 system-ui,-apple-system,"Segoe UI",Ubuntu,sans-serif}
main{max-width:1040px;margin:0 auto;padding:40px 16px 64px}
header h1{font-size:28px;line-height:1.2;margin:0 0 6px;font-weight:650;letter-spacing:-.01em}
header p{margin:0;color:var(--ink2)}
.tiles{display:grid;grid-template-columns:repeat(auto-fit,minmax(170px,1fr));gap:12px;margin:28px 0 8px}
.tile{background:var(--surface);border:1px solid var(--ring);border-radius:12px;padding:14px 16px}
.tile .k{font-size:12px;color:var(--ink2);text-transform:uppercase;letter-spacing:.04em}
.tile .v{font-size:26px;font-weight:650;margin-top:4px}
.tile .s{font-size:12.5px;color:var(--muted);margin-top:2px}
nav{margin:22px 0 4px;display:flex;flex-wrap:wrap;gap:6px 14px;font-size:13.5px}
nav a{color:var(--ink2);text-decoration:none;border-bottom:1px solid var(--hair)}
section{background:var(--surface);border:1px solid var(--ring);border-radius:14px;padding:22px;
margin:22px 0}
section h2{margin:0 0 4px;font-size:19px;font-weight:620}
section p.cap{margin:6px 0 14px;color:var(--ink2);max-width:76ch}
figure{margin:0}
figure img{width:100%;height:auto;display:block}
.dark-img{display:none}
@media (prefers-color-scheme:dark){:root:not([data-theme=light]) .dark-img{display:block}
:root:not([data-theme=light]) .light-img{display:none}}
:root[data-theme=dark] .dark-img{display:block}:root[data-theme=dark] .light-img{display:none}
details{margin-top:12px}
summary{cursor:pointer;color:var(--ink2);font-size:13.5px}
.tw{overflow-x:auto;margin-top:8px;max-height:420px;border:1px solid var(--hair);border-radius:8px}
table{border-collapse:collapse;font-size:12.5px;font-variant-numeric:tabular-nums;width:100%}
th,td{padding:4px 10px;text-align:right;border-bottom:1px solid var(--hair);white-space:nowrap}
th{position:sticky;top:0;background:var(--surface);color:var(--ink2);font-weight:600}
td:first-child,th:first-child{text-align:left}
footer{color:var(--muted);font-size:13px;margin-top:32px}
code{font-size:12.5px;background:var(--hair);padding:1px 5px;border-radius:5px}
.toggle{float:right;font-size:12.5px;color:var(--ink2);background:none;border:1px solid var(--hair);
border-radius:8px;padding:4px 10px;cursor:pointer}
"""

_JS = """
const b=document.querySelector('.toggle');b&&b.addEventListener('click',()=>{
const r=document.documentElement;const dark=r.dataset.theme?r.dataset.theme==='dark':
matchMedia('(prefers-color-scheme: dark)').matches;r.dataset.theme=dark?'light':'dark';});
"""


def _table_html(table: Table) -> str:
    head, rows = table
    th = "".join(f"<th>{html.escape(str(h))}</th>" for h in head)
    body = "".join("<tr>" + "".join(f"<td>{html.escape(str(c))}</td>" for c in r) + "</tr>"
                   for r in rows)  # fmt: skip
    return f'<div class="tw"><table><thead><tr>{th}</tr></thead><tbody>{body}</tbody></table></div>'


def _img(svg: bytes, cls: str, alt: str) -> str:
    b64 = base64.b64encode(svg).decode()
    return f'<img class="{cls}" alt="{html.escape(alt)}" src="data:image/svg+xml;base64,{b64}">'


def write_html(data: ReportData, rendered: list[Rendered], path: Path, store: Store) -> Path:
    ub = analysis.upper_bounds(store)
    best = ub[0] if ub else None
    nmax = data.n_max
    total_words = sum(2**n for n in data.f)
    tiles = [
        ("Largest length", f"n = {nmax}", f"all {2 ** nmax:,} words"),
        ("f(n) at that length", f"{data.f[nmax]}", "deduplications in the worst case"),
        ("Upper bound on c₂", f"{best.exact if best else '—'}",
         f"≈ {best.value:.4f} (published 2/5)" if best else ""),
        ("Words evaluated", f"{total_words / 1e12:.2f}·10¹²", f"lengths 1–{nmax}, exactly"),
        ("Store", fmt_bytes(data.store_bytes), "zstd shards, CRC32C-verified"),
    ]  # fmt: skip
    tile_html = "".join(
        f'<div class="tile"><div class="k">{html.escape(k)}</div><div class="v">'
        f'{html.escape(v)}</div><div class="s">{html.escape(s)}</div></div>'
        for k, v, s in tiles
    )
    nav = "".join(f'<a href="#{r.spec.name}">{html.escape(r.spec.title)}</a>' for r in rendered)
    secs = []
    for r in rendered:
        cap = r.spec.caption(data)
        secs.append(
            f'<section id="{r.spec.name}"><h2>{html.escape(r.spec.title)}</h2>'
            f'<p class="cap">{html.escape(cap)}</p><figure>'
            f"{_img(r.svg['light'], 'light-img', r.spec.title)}"
            f"{_img(r.svg['dark'], 'dark-img', r.spec.title)}</figure>"
            f"<details><summary>Table view</summary>{_table_html(r.spec.table(data))}"
            "</details></section>"
        )
    bound_txt = f"c₂ ≤ {best.exact} via {best.how}" if best else ""
    doc = f"""<!doctype html><html lang="en"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Tandem deduplication findings</title><style>{_CSS}</style></head><body><main>
<header><button class="toggle" type="button">Light / dark</button>
<h1>Tandem deduplication of binary words</h1>
<p>Exact deduplication distances for every binary word up to length {nmax}, the
partial-deduplication grid f(n, m), and what they imply for the binary duplication constant
c₂ = lim f(n)/n (Alon, Bruck, Farnoud, Jain 2017). Generated {time.strftime("%Y-%m-%d %H:%M")}
from <code>{html.escape(str(store.root))}</code>.</p></header>
<div class="tiles">{tile_html}</div><nav>{nav}</nav>{"".join(secs)}
<footer><p>{html.escape(bound_txt)}.</p>
<p>Every value is exact (no sampling). Layers are verified by CRC32C, by the built-in
F(ua) ≤ F(u)+1 self-check on every word, and the record cell f(34,16) was re-derived by an
independent kernel. Regenerate with <code>uv run dedupgraph figures {html.escape(str(store.root))}
--out figures</code>.</p></footer></main><script>{_JS}</script></body></html>"""
    path.write_text(doc)
    return path


def build_report(store: Store, out: Path, profile_n: int | None = 30,
                 formats: tuple[str, ...] = ("svg", "png")) -> Path:  # fmt: skip
    t0 = time.perf_counter()
    data = ReportData.collect(store, profile_n=profile_n)
    log.info("collected report data in %.1fs", time.perf_counter() - t0)
    rendered = render_figures(data, out / "figures", formats)
    return write_html(data, rendered, out / "report.html", store)


__all__ = ["build_report", "render_figures", "write_html"]
