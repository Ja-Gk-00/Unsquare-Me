"""Visual system for all figures: palette tokens, typography and mark specs.

Colors follow a validated reference palette (categorical slots 1-3 pass every
colour-vision check pairwise in light *and* dark mode; we never use more than
three categorical series in one chart).  Magnitude uses one blue hue, light to
dark; polarity uses blue <-> red around a neutral gray.  Each figure is rendered
once per theme so the HTML report can follow the reader's light/dark setting.
"""

from __future__ import annotations

from collections.abc import Iterator
from contextlib import contextmanager
from dataclasses import dataclass
from typing import Any, cast

import matplotlib as mpl
from matplotlib.colors import LinearSegmentedColormap, ListedColormap

FONT_STACK = ["Noto Sans", "DejaVu Sans"]  # per-glyph fallback: DejaVu covers ⁿ → ₂ etc.

BLUE_RAMP = ["#cde2fb", "#b7d3f6", "#9ec5f4", "#86b6ef", "#6da7ec", "#5598e7", "#3987e5",
             "#2a78d6", "#256abf", "#1c5cab", "#184f95", "#104281", "#0d366b"]  # fmt: skip


@dataclass(frozen=True)
class Theme:
    name: str
    surface: str
    page: str
    ink: str
    ink2: str
    muted: str
    grid: str
    axis: str
    series: tuple[str, str, str]
    red: str
    neutral: str

    @property
    def sequential(self) -> ListedColormap:
        ramp = BLUE_RAMP if self.name == "light" else BLUE_RAMP[::-1]
        return ListedColormap(
            LinearSegmentedColormap.from_list("seq", ramp)(  # smooth 256-step version
                [i / 255 for i in range(256)]
            ),
            name=f"seq-{self.name}",
        )

    @property
    def diverging(self) -> LinearSegmentedColormap:
        blue = self.series[0]
        return LinearSegmentedColormap.from_list(
            f"div-{self.name}", [BLUE_RAMP[-2] if self.name == "light" else BLUE_RAMP[3],
                                 blue, self.neutral, self.red,
                                 "#8f1f1f" if self.name == "light" else "#f3a3a3"])  # fmt: skip


LIGHT = Theme(
    name="light", surface="#fcfcfb", page="#f9f9f7", ink="#0b0b0b", ink2="#52514e",
    muted="#898781", grid="#e1e0d9", axis="#c3c2b7",
    series=("#2a78d6", "#eb6834", "#1baf7a"), red="#e34948", neutral="#e4e3dd",
)  # fmt: skip
DARK = Theme(
    name="dark", surface="#1a1a19", page="#0d0d0d", ink="#f0efec", ink2="#c3c2b7",
    muted="#898781", grid="#2c2c2a", axis="#383835",
    series=("#3987e5", "#d95926", "#199e70"), red="#e66767", neutral="#45443f",
)  # fmt: skip
THEMES = (LIGHT, DARK)

LINE = 1.5  # 2 px at 96 dpi
HAIRLINE = 0.6
MARKER = 5.5  # >= 8 px


@contextmanager
def themed(t: Theme) -> Iterator[None]:
    rc: dict[str, Any] = {
        "font.family": FONT_STACK,
        "font.size": 10,
        "axes.titlesize": 12,
        "axes.titleweight": "bold",
        "axes.titlelocation": "left",
        "axes.titlepad": 12,
        "axes.labelsize": 9.5,
        "axes.labelcolor": t.ink2,
        "axes.edgecolor": t.axis,
        "axes.linewidth": HAIRLINE,
        "axes.facecolor": t.surface,
        "axes.grid": True,
        "axes.grid.axis": "y",
        "axes.axisbelow": True,
        "axes.spines.top": False,
        "axes.spines.right": False,
        "grid.color": t.grid,
        "grid.linewidth": HAIRLINE,
        "grid.linestyle": "-",
        "xtick.color": t.muted,
        "ytick.color": t.muted,
        "xtick.labelcolor": t.ink2,
        "ytick.labelcolor": t.ink2,
        "xtick.major.size": 0,
        "ytick.major.size": 0,
        "xtick.labelsize": 8.5,
        "ytick.labelsize": 8.5,
        "legend.frameon": False,
        "legend.fontsize": 8.5,
        "legend.labelcolor": t.ink2,
        "figure.facecolor": t.surface,
        "savefig.facecolor": t.surface,
        "text.color": t.ink,
        "lines.linewidth": LINE,
        "lines.markersize": MARKER,
        "lines.solid_capstyle": "round",
        "svg.fonttype": "none",
        "figure.dpi": 110,
    }
    with mpl.rc_context(cast(Any, rc)):
        yield
