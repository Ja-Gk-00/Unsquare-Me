"""TOML configuration for reproducible pipelines (``dedupgraph run config.toml``)."""

from __future__ import annotations

import tomllib
from dataclasses import dataclass, field
from pathlib import Path
from typing import Any

from dedupgraph.storage.store import DEFAULT_SHARD_LOG2


@dataclass
class StoreConfig:
    path: str = "store"
    alphabet: int = 2
    shard_log2: int = DEFAULT_SHARD_LOG2
    stage_dir: str = ""  # fast tier for gather mode (empty: none)
    stage_gb: float = 150.0


@dataclass
class ComputeConfig:
    threads: int = 0
    memory_gb: float = 0.0  # 0 = automatic (85% of available RAM)
    fullscan: bool = True
    mode: str = "auto"  # auto | resident | gather
    backend: str = "native"  # native | opencl


@dataclass
class PipelineConfig:
    n_max: int = 30
    fnm_n_max: int = 0  # 0 = same as n_max
    fnm_m: list[int] = field(default_factory=list)


@dataclass
class ReportConfig:
    markdown: str = ""
    json: str = ""


@dataclass
class Config:
    store: StoreConfig = field(default_factory=StoreConfig)
    compute: ComputeConfig = field(default_factory=ComputeConfig)
    pipeline: PipelineConfig = field(default_factory=PipelineConfig)
    report: ReportConfig = field(default_factory=ReportConfig)


def _section(cls: type[Any], data: dict[str, Any], name: str) -> Any:
    known = set(cls.__dataclass_fields__)
    unknown = set(data) - known
    if unknown:
        raise ValueError(f"unknown keys in [{name}]: {sorted(unknown)}")
    return cls(**data)


def load(path: str | Path) -> Config:
    raw = tomllib.loads(Path(path).read_text())
    unknown = set(raw) - {"store", "compute", "pipeline", "report"}
    if unknown:
        raise ValueError(f"unknown sections: {sorted(unknown)}")
    cfg = Config(
        store=_section(StoreConfig, raw.get("store", {}), "store"),
        compute=_section(ComputeConfig, raw.get("compute", {}), "compute"),
        pipeline=_section(PipelineConfig, raw.get("pipeline", {}), "pipeline"),
        report=_section(ReportConfig, raw.get("report", {}), "report"),
    )
    base = Path(path).resolve().parent
    if not Path(cfg.store.path).is_absolute():
        cfg.store.path = str(base / cfg.store.path)
    return cfg
