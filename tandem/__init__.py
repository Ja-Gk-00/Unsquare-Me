"""
tandem — Tandem duplication and deduplication on words.

Implements the combinatorial framework from:
  Alon, Bruck, Hassidim, Jain (2017) — "Duplication distance to the root
  for binary sequences" and related works.

Modules:
  binary    — BinaryWord: integer-packed representation, all ops via bit math
  words     — Word: general alphabet representation
  storage   — DeduplicationStorage: O(1) lookup, SQLite persistence, distance tracking
  graph     — DeduplicationGraph: BFS exploration, shortest paths
  strategy  — Strategy: abstract + LayeredStrategy, RootExpansionStrategy,
              SamplingStrategy, AdaptiveStrategy
  explorer  — ParallelExplorer: multi-threaded discovery (legacy, prefer Strategy)
  analysis  — Duplication constant estimation, theorem verification
"""

from tandem.binary import BinaryWord
from tandem.words import Word
from tandem.storage import DeduplicationStorage
from tandem.graph import DeduplicationGraph
from tandem.strategy import (
    Strategy,
    LayeredStrategy,
    RootExpansionStrategy,
    SamplingStrategy,
    AdaptiveStrategy,
)
from tandem.explorer import ParallelExplorer
from tandem.analysis import Analysis

__all__ = [
    "BinaryWord", "Word",
    "DeduplicationStorage", "DeduplicationGraph",
    "Strategy", "LayeredStrategy", "RootExpansionStrategy",
    "SamplingStrategy", "AdaptiveStrategy",
    "ParallelExplorer", "Analysis",
]
__version__ = "0.3.0"
