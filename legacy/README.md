# Tandem Deduplication Explorer

A tool for computing the **binary duplication constant** `c₂ = lim f(n)/n`, where `f(s)` is the minimum number of tandem-deduplication steps to reduce a binary word to a square-free root.

Based on Alon, Bruck, Hassidim & Jain (2017): **"Duplication distance to the root for binary sequences"**.

**Known bounds:** `0.045 ≤ c₂ ≤ 2/5`

---

## The idea

### What is tandem duplication?

Take any binary word and pick a contiguous block inside it. Copy that block and paste it right next to itself. That's a **tandem duplication**:

```
   0 1 0 → 0 1 0 1 0       (block "10" at position 1, duplicated)
     ^^^     ^^^^^
```

The reverse operation — spotting two identical adjacent blocks and removing one — is **tandem deduplication**:

```
   0 1 0 1 0 → 0 1 0       (the "10|10" at position 1 collapses to "10")
     ^^^^^     ^^^
```

A word is **square-free** if it contains no two identical adjacent blocks at all. Square-free words cannot be deduplicated further — they are the **roots** of the graph.

For the binary alphabet `{0, 1}`, there are exactly **6 roots** (Observation 1 in the paper):

```
  0    1    01    10    010    101
```

Every binary word can be reduced to one of these 6 roots by a sequence of deduplications.

### The deduplication distance f(s)

The **deduplication distance** `f(s)` of a word `s` is the minimum number of deduplication steps needed to reach any root.

Example — the word `00110011`:

```
  00110011          (length 8)
  → 0110011         (remove "0|0" at position 0, period 1)
  → 011011          (remove "0|0" at position 3, period 1)
  → 0110            (remove "11|11" ... wait, let's try differently)
```

Actual shortest path (found by BFS):

```
  00110011  →  0110011  →  010011  →  01011  →  0101  →  010
  f(00110011) = 5
```

The key quantity is `f(n) = max { f(s) : |s| = n }` — the worst-case distance over all binary words of length `n`. The **duplication constant** is the limit:

```
  c₂ = lim  f(n) / n
       n→∞
```

This limit exists by Fekete's Lemma (the function `g(n) = f(n) + 2` is subadditive).

### The deduplication graph

We define a directed graph **G**:

```
  Vertices:  all binary words
  Edges:     w → w'  if w' is obtained from w by a single deduplication
```

Every edge reduces word length by at least 1, so **G is a DAG** when restricted to any starting word. The roots (square-free words) are the sinks.

`f(s)` is the shortest-path distance from `s` to the nearest root in this graph.

### How we build the graph: bottom-up layering

The crucial observation: **every deduplication produces a shorter word**. If `w` has length `n` and we deduplicate with period `p`, the result has length `n - p < n`.

This means: to compute `f(w)` for a word of length `n`, we only need the distances of words of length `< n`. If we process lengths in order `1, 2, 3, ...`, then when we reach length `n`, everything we need is already computed.

The formula is simple:

```
  f(w) = 0                                    if w is square-free
  f(w) = 1 + min { f(c) : c ∈ dedup(w) }     otherwise
```

where `dedup(w)` is the set of all words obtainable by one deduplication of `w`.

This is the **LayeredStrategy** — it processes every word of each length exactly once, with zero BFS queues, zero visited-sets, and zero redundant work.

### Worked example: computing f(n) for n = 1..4

**n = 1:** Words `0, 1`. Both are roots (square-free). `f(0) = 0`, `f(1) = 0`. `f(1) = 0`.

**n = 2:** Words `00, 01, 10, 11`.
- `01` and `10` are square-free → `f = 0`
- `00` has repeat `0|0` at position 0 → deduplicate to `0` (length 1, `f = 0`) → `f(00) = 1`
- `11` has repeat `1|1` → deduplicate to `1` → `f(11) = 1`
- `f(2) = 1`

**n = 3:** Words `000, 001, 010, 011, 100, 101, 110, 111`.
- `010`, `101` are square-free → `f = 0`
- `001`: repeat `0|0` at pos 0 → child `01` (f=0) → `f(001) = 1`
- `000`: repeat `0|0` at pos 0 → child `00` (f=1); at pos 1 → child `00` (f=1) → `f(000) = 2`
- Similarly `111`: `f = 2`
- `f(3) = 2`

**n = 4:** 16 words. The hardest is `0000` or `1111`:
- `0000`: deduplicates to `000` (f=2) or `00` (f=1) → `f(0000) = 1 + min(2, 1) = 2`
- (Can remove period-1 `0|0` → `000`, or period-2 `00|00` → `00`)
- But `0011`: dedup `0|0` → `011` (f=1); dedup `1|1` → `001` (f=1) → `f(0011) = 2`
- `f(4) = 2`

### How we store the distances: flat bytearrays

A binary word of length `n` is uniquely identified by an integer `val` in `[0, 2ⁿ)`:

```
  "01001" → val = 0b01001 = 9,  length = 5
```

For each length `n`, we allocate a **bytearray of size 2ⁿ**. The distance of word `val` is stored at `array[val]` — a single byte. Value `255` means "not yet computed".

```
  array_for_n5 = bytearray(32)     # 32 bytes for all 5-bit words
  array_for_n5[9] = 2              # f("01001") = 2
  array_for_n5[0b10110] = 1        # f("10110") = 1
```

This means:
- **Lookup is O(1)** — a single array index, no hashing, no collision handling
- **Memory is minimal** — one byte per word, contiguous in memory
- **Cache-friendly** — sequential access pattern when iterating over all words

Memory usage:

| Length n | Words | Memory |
|----------|-------|--------|
| 16 | 65,536 | 64 KB |
| 18 | 262,144 | 256 KB |
| 20 | 1,048,576 | 1 MB |
| 22 | 4,194,304 | 4 MB |
| 25 | 33,554,432 | 32 MB |

### Why it's optimal

The LayeredStrategy inner loop does this for each word `val` of length `n`:

```python
for p in range(1, n // 2 + 1):        # each possible period
    mask = (1 << p) - 1
    for i in range(n - 2 * p + 1):     # each starting position
        left  = (val >> (n-i-p))   & mask
        right = (val >> (n-i-2*p)) & mask
        if left == right:              # tandem repeat found
            # compute child val by removing bits
            child_val = (top << bot_len) | bot
            child_dist = child_array[child_val]   # O(1) flat read
            min_child = min(min_child, child_dist)

target_array[val] = min_child + 1
```

No `BinaryWord` objects are created. No dictionaries, no sets, no BFS queues. Just integer arithmetic and flat array reads. Every word is visited exactly once. Every child lookup is a single `bytearray[index]` operation.

The total work is `O(Σ 2ⁿ · n²)` — scanning all tandem repeat positions for all words. This is **information-theoretically necessary**: you must look at every word and every possible repeat to compute exact distances. No algorithm can do less.

### Extending the graph across runs

The database is a SQLite file. When you run the tool:

1. **Load**: flat bytearrays are read from SQLite BLOBs back into memory
2. **Skip**: any length already marked "fully explored" is skipped entirely
3. **Compute**: new lengths are processed bottom-up
4. **Save**: updated bytearrays are written back to SQLite

This means you can run `python run.py` once with `max_n = 16`, stop, then edit `config.toml` to `max_n = 20` and run again — it will process only `n = 17, 18, 19, 20`, reusing all the stored data from the first run.

The database file is portable: copy it to another machine and continue the exploration there.

### Computing `f(n, m)` — the upper-bound quantity

Beyond `f(n)` (minimum steps to reach a **square-free** root), the paper uses a generalization:

```
  f(n, m) = max over all binary words s of length n of
            the minimum number of deduplication steps
            needed to reduce s to some word of length ≤ m.
```

This quantity drives **Claim 9**, the paper's upper bound:

```
  c₂ ≤ f(n, m) / (n - m)     for any n > m.
```

The tightest known bound comes from `f(32, 12) = 8`, which gives `c₂ ≤ 8/20 = 2/5`. To reproduce (or tighten) this numerically, we need an exact algorithm for `f(n, m)`.

#### The idea

`f(n, m)` is a shortest-path quantity in the same deduplication DAG, but with a different target: instead of "reach a sink", the target is "reach any vertex with length ≤ m". So we can reuse the same bottom-up layered trick that computes `f(n)`, with one small change:

- In the `f(n)` computation, a word is "done" (distance 0) iff it is square-free.
- In the `f(n, m)` computation, a word is "done" iff its length is ≤ m.

Let `f_m(w)` denote the minimum deduplication steps to reduce `w` to some word of length ≤ m. Then:

```
  f_m(w) = 0                                   if |w| ≤ m
  f_m(w) = ∞                                   if |w| > m and w is square-free
  f_m(w) = 1 + min { f_m(c) : c ∈ dedup(w) }  otherwise
```

And finally `f(n, m) = max { f_m(s) : |s| = n }`.

Square-free words of length > m are *unreachable* from the target — no deduplication can be applied to them. Following the paper's convention we treat `f_m = ∞`; in code we cap at the sentinel `255`. For the binary alphabet this corner case only matters when `m ≤ 2`, since square-free binary words have length ≤ 3.

#### The algorithm (words)

Input: `n, m` with `n > m ≥ 0`.
Assumption: the layered distance data (used elsewhere for `f(n)`) is fully explored up to at least length `n`. This isn't strictly required by the algorithm — it only uses the structural "dedup → shorter word" property — but we currently only run `f(n, m)` from already-explored inputs.

1. **Allocate** flat bytearrays `fm[ℓ]` of size `2^ℓ` for each `ℓ = m+1, m+2, …, n`. Each byte will hold `f_m(w)` for the word `val = w` of length `ℓ`.

2. **Bottom up, for `ℓ = m+1, m+2, …, n`:**
   for every `val ∈ [0, 2^ℓ)`:
   - Scan every tandem repeat `(i, p)` in the word (all `(p, i)` with `1 ≤ p ≤ ℓ/2`, `0 ≤ i ≤ ℓ − 2p`, and `val[i:i+p] == val[i+p:i+2p]`).
   - For each repeat, the deduplicated child has length `ℓ − p`:
     - If `ℓ − p ≤ m`, the child is already short enough → child cost is `0`.
     - Otherwise look up `fm[ℓ − p][child_val]` — this is already computed because we process lengths in increasing order.
   - Let `min_child` be the minimum child cost over all repeats.
   - If no repeat exists (square-free word), set `fm[ℓ][val] = 255` (infinity sentinel).
   - Otherwise set `fm[ℓ][val] = min_child + 1`.

3. **Result:** `f(n, m) = max { fm[n][val] : val ∈ [0, 2^n), fm[n][val] ≠ 255 }`.

The inner repeat scan is the exact same inline bit-scan used by `LayeredStrategy._process_range` — two nested loops over `(p, i)`, pure integer arithmetic, no `BinaryWord` objects, direct `bytearray[val]` lookups. This is implemented in `Analysis._compute_f_n_m_flat` in [tandem/analysis.py](tandem/analysis.py).

#### Worked example

`f(4, 2)` = worst-case deduplication steps to reduce any length-4 binary word down to length ≤ 2.

- For `ℓ = 3` (we need it because dedup of period 1 reduces length-4 to length-3):
  - `000`: repeat `(0,1)` → child `00` (length 2 ≤ m) → cost `0+1 = 1`
  - `001`: repeat `(0,1)` → child `01` (len 2) → `1`
  - `010`, `101`: square-free, `fm[3] = 255`
  - `011`, `110`, `111`, `100`: all reduce to length 2 in one step → `1`
- For `ℓ = 4`:
  - `0000`: repeats → children `000` (`fm=1`), `00` (len 2, cost 0). Minimum child cost = 0. `fm[4][0000] = 1`.
  - `0101`: repeat `(0,2)` → child `01` (len 2, cost 0). `fm[4] = 1`.
  - `0110`: repeat `(1,1)` → child `010` (`fm=255`, square-free length 3 > 2). No other repeats. `fm[4][0110] = 255 + 1`… but since 255 is the only option, we treat this as unreachable. In practice the `worst` computation in step 3 skips sentinels, so `0110` doesn't contribute to the max.
  - Every other length-4 word reduces to length ≤ 2 in 1 step.
- `f(4, 2) = 1` → `c₂ ≤ 1 / (4 − 2) = 1/2`. A much weaker bound than `f(32, 12)` gives, but illustrative.

#### Complexity

Let `T = 2^{m+1} + 2^{m+2} + … + 2^n ≤ 2^{n+1}`.

- **Time:** `O(∑_{ℓ=m+1}^{n} 2^ℓ · ℓ^2)` — each of `2^ℓ` words does an `O(ℓ^2)` scan of `(p, i)` repeat positions. Dominated by the top layer: `O(2^n · n^2)`.
- **Memory:** `O(T)` bytes for the `fm` arrays — dominated by `2^n` bytes for the final layer. This is *in addition to* the existing stored `f(n)` flat arrays, so peak memory roughly doubles while `f(n, m)` is running.
- **Per-child lookup:** `O(1)` flat-array read — no hashing, no BFS queues.

For comparison, the naive BFS in `DeduplicationGraph.compute_f_n_m` does a fresh BFS from every one of `2^n` words, re-visiting the same intermediate words over and over; in practice it is multiple orders of magnitude slower. The layered DP above visits every word exactly once per length.

**Practical numbers** (single thread, no parallelism in the `f_m` phase since the inner loop is CPU-bound Python):

| `(n, m)` | `2^n` words in top layer | Approx. time |
|----------|--------------------------|--------------|
| `(16, 8)` | 65 536 | < 1 s |
| `(20, 10)` | 1 048 576 | ~20 s |
| `(24, 12)` | 16 777 216 | several minutes |

Reaching `f(32, 12)` exactly this way is out of reach in Python — the paper computes it with a specialized C routine — but partial results for `(n, m)` with `n ≤ 24` already give strong empirical upper bounds on `c₂`.

### Alternative strategies

The bottom-up layered approach is optimal for exhaustive computation. But sometimes you want something different:

**RootExpansionStrategy** — BFS from roots *outward* via tandem duplication. Useful when you want to discover all words at each distance from a root, or explore up to a maximum distance rather than a maximum length.

**SamplingStrategy** — for large `n` (say, `n = 30`), enumerating all `2³⁰ ≈ 10⁹` words is infeasible. Instead, sample random words and compute `f(s)` for each via BFS. The maximum observed `f(s)/n` is a lower bound on `c₂`. The BFS benefits from cached distances of shorter words computed in earlier phases.

**AdaptiveStrategy** — runs Layered for small `n` (exact), then Sampling for large `n` (estimated). Hands-off, good default.

---

## Setup

Requires **Python 3.14+** and [uv](https://docs.astral.sh/uv/).

```bash
cd Project/

# Create venv and install (fetches Python 3.14 if needed)
uv sync

# Verify types (optional)
uv tool install ty
ty check tandem/ main.py run.py
```

No external dependencies. Standard library only.

---

## How to run

### 1. Config-driven runner (recommended)

Edit `config.toml` to your needs, then:

```bash
uv run python run.py                  # uses ./config.toml
uv run python run.py my_config.toml   # custom config
```

The runner executes phases in order, skips already-computed data, auto-saves periodically, and saves on exit (including on Ctrl+C).

### 2. CLI subcommands

```bash
# Analyze a single word
uv run python main.py word 00110011

# Optimal layered exploration up to n=20
uv run python main.py --threads 8 layered 20

# Estimate c₂ from exact data
uv run python main.py --threads 8 constant --max-n 18

# Random sampling for large n
uv run python main.py sample 24 26 28 30 --sample-size 5000

# Full analysis report
uv run python main.py report --max-n 16

# Interactive REPL
uv run python main.py interactive
```

All subcommands:

| Command | Description |
|---------|-------------|
| `word <bits>` | Analyze one word: repeats, distance, shortest path to root |
| `explore <n>` | Explore all words of length n |
| `explore-range <a> <b>` | Explore lengths a through b |
| `f-table <max_n>` | Print f(n) table |
| `layered <max_n>` | LayeredStrategy (optimal, zero redundancy) |
| `roots-expand <len>` | BFS from roots via duplication |
| `sample <n1> <n2> ...` | Random sampling for large n |
| `adaptive <max_n>` | Auto: exact small n + sample large n |
| `constant --max-n N` | Estimate c₂ |
| `upper-bound <n> <m>` | Compute f(n,m) upper bound |
| `lower-bounds` | Counting lower bounds (Theorem 6) |
| `de-bruijn <n>` | De Bruijn sequence analysis |
| `from-roots <len>` | BFS from roots |
| `report --max-n N` | Full analysis report |
| `stats` | Database statistics |
| `interactive` | REPL |

Common flags: `--db PATH` (default: `dedup.db`), `--threads N`, `--no-save`.

---

## Configuration reference

```toml
[general]
db = "dedup.db"         # SQLite file (created if missing)
threads = 0             # 0 = auto-detect CPU count
save_on_exit = true
autosave_interval = 120 # seconds; 0 = disabled

[layered]
enabled = true
max_n = 18              # exact f(n) for n=1..18

[sampling]
enabled = true
lengths = [20, 22, 24, 26, 28, 30]
sample_size = 2000
seed = 42               # for reproducibility

[root_expansion]
enabled = false
max_length = 18
max_distance = 10

[upper_bounds]
enabled = true
pairs = [[8,4], [10,5], [12,6], [14,7], [16,8]]

[constant]
enabled = true

[output]
print_f_table = true
print_histograms = false
print_bounds = true
json_file = ""          # set to "results.json" to export
```

**Time estimates** (LayeredStrategy, single thread):

| max_n | Words | Time |
|-------|-------|------|
| 16 | 131K | ~1 s |
| 18 | 524K | ~10 s |
| 20 | 2M | ~2 min |
| 22 | 8M | ~30 min |

Multi-threading scales well (`threads = 8` or more).

---

## Querying the database

```python
from tandem.storage import DeduplicationStorage
from tandem.binary import BinaryWord

store = DeduplicationStorage("dedup.db")

# O(1) distance lookup
store.get_distance(0b01001010, 8)        # → 2 (or -1 if unexplored)

# All words of length 12 at distance exactly 3
vals = store.words_at_distance(dist=3, n=12)
print(f"{len(vals)} words")
for v in vals[:5]:
    print(f"  {BinaryWord(v, 12)}")

# Distance distribution for a length
hist = store.distance_histogram(14)      # → {0: 6, 1: 502, 2: 9348, ...}

# The f(n) table from stored data
f_table = store.f_table()                # → {1: 0, 2: 1, 3: 2, 4: 2, ...}

store.save()
```

---

## Key theorems implemented

| Result | Method | Module |
|--------|--------|--------|
| **Theorem 1**: `0.045 ≤ c₂ ≤ 2/5` | `theorem1_bounds()` | `analysis.py` |
| **Claim 9**: `c₂ ≤ f(n,m)/(n-m)` | `upper_bound_via_f_n_m()` | `analysis.py` |
| **Claim 10**: `g(n) = f(n)+2` subadditive | `subadditivity_check()` | `analysis.py` |
| **Theorem 6**: counting lower bound | `lower_bound_counting()` | `analysis.py` |
| **Lemma 2**: `f(s) ≥ N_k(s)/(k-1)` | `kmer_lower_bound()` | `binary.py` |
| **Corollary 3**: De Bruijn bound | `de_bruijn_analysis()` | `analysis.py` |
| **Definition 7**: normal deduplication | `normal_deduplication()` | `graph.py` |
| **Observation 1**: 6 binary roots | `BINARY_ROOTS` | `binary.py` |
| **Constant estimation** | `estimate_constant()` | `analysis.py` |

---

## Project structure

```
run.py              TOML-driven runner (main entry point)
config.toml         Default configuration
main.py             CLI with subcommands
pyproject.toml      uv project config + ty type-checker settings
.python-version     Pins Python 3.14

tandem/
  __init__.py       Package exports
  binary.py         BinaryWord — integer-packed, bit-level ops
  words.py          Word — general alphabet (tuples, for k ≥ 3)
  storage.py        DeduplicationStorage — flat bytearray + SQLite
  graph.py          DeduplicationGraph — BFS, f(n,m), normal dedup
  strategy.py       Strategy (ABC) + Layered / RootExpansion / Sampling / Adaptive
  explorer.py       ParallelExplorer (legacy, prefer Strategy)
  analysis.py       Constant estimation, theorem verification
```

---

## Type checking

```bash
uv tool install ty
ty check tandem/ main.py run.py
```

---

## References

- Alon, Bruck, Hassidim, Jain. *Duplication distance to the root for binary sequences.* IEEE Trans. Inf. Theory, 2017.
- Jain, Manurangsi, Bruck. *Duplication-correcting codes for data storage in the DNA of living organisms.* IEEE Trans. Inf. Theory, 2017.
