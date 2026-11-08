# dedupgraph — exact tandem-deduplication distances at scale

`dedupgraph` computes, stores and analyses the **tandem-deduplication graph** of binary words
(and, more slowly, words over any alphabet). It is built around the quantities of
Alon, Bruck, Farnoud & Jain, *Duplication distance to the root for binary sequences* (IEEE
Trans. Inf. Theory 2017):

* `f(w)`: the minimum number of deduplications `x·u·u·y → x·u·y` that turn `w` into a
  square-free word (its *root*); `f(n) = max_{|w|=n} f(w)`.
* `f_m(w)` / `f(n, m)`: the minimum number of deduplications that bring `w` to length `≤ m`.
  This drives the paper's upper bound `c₂ ≤ f(a, b)/(a − b)` on the binary duplication
  constant `c₂ = lim f(n)/n` (paper: `f(32, 12) = 8 ⇒ c₂ ≤ 2/5`).

The legacy package (pure Python + SQLite) lives in [legacy/](legacy/). It was cross-checked
word for word against this implementation for n ≤ 30 (identical; see “Validation”).

---

## Results so far (store `/media/jan/Expansion/dedup.db`)

| n | 30 | 31 | 32 | **33** | **34** | **35** | **36** | **37** | **38** | **39** |
|---|---|---|---|---|---|---|---|---|---|---|
| f(n) | 14 | 15 | 15 | **15** | **15** | **16** | **16** | **16** | **17** | **17** |

n ≤ 32 reproduces Table I of the paper; n ≥ 33 is new (the run continues to n = 43, the
largest length this machine can store; see [docs/SCALING.md](docs/SCALING.md)). `f(n, m)` is
stored for all 3 ≤ m < n ≤ 34, and **f(34, 16) = 7 gives c₂ ≤ 7/18 ≈ 0.389** (paper: 2/5),
independently re-verified with `dedupgraph audit`. See [RESULTS.md](RESULTS.md) for the
findings and [docs/TECHNICAL.md](docs/TECHNICAL.md) for how everything is computed.

**Figures and findings report.** `uv run dedupgraph figures <store> --out findings` renders
eleven publication figures (SVG + PNG, light and dark) and a self-contained `report.html`
with stat tiles, every figure, its finding as a caption, and a table view of the numbers
behind each chart:

| | |
|---|---|
| ![f(n)](docs/figures/growth-light.png) | ![bound grid](docs/figures/fnm-light.png) |
| ![bound evolution](docs/figures/bounds-light.png) | ![distribution](docs/figures/distribution-light.png) |

---

## Quick start

```bash
uv sync                                         # Python 3.14 venv + numpy (+ dev tools)
uv run dedupgraph init  /path/store             # binary, zstd shards of 2^28 words
uv run dedupgraph compute /path/store --n 34    # exact f(n), n = 1..34 (resumable)
uv run dedupgraph fnm   /path/store --n 34 --m 10..16   # f(n, m), all n <= 34
uv run dedupgraph report /path/store --markdown report.md
uv run dedupgraph word  /path/store 0010110100110010   # value, moves, optimal path
uv run dedupgraph run configs/n34.toml          # the whole pipeline from a config file
uv run dedupgraph compute /media/jan/Expansion/dedup.db --n 40 \
    --memory-gb 6 --stage-dir ~/dedup_stage       # beyond RAM: gather mode + NVMe staging
uv run dedupgraph gpu-info                      # OpenCL devices for --backend opencl
```

The C kernel is compiled automatically on first use (`cc -O3 -march=native -fopenmp`) and
cached in `~/.cache/dedupgraph` (key = source + compiler + flags + CPU model).
Every command is **resumable**: Ctrl-C (or a crash) loses at most the shard in flight.

| command | purpose |
|---|---|
| `init` | create a store (`--alphabet`, `--shard-log2`, `--codec zstd\|none`) |
| `compute --n N [--m M] [--shards a:b]` | build layers up to N (only some shards of layer N for distributed runs) |
| `fnm --n N --m 10..16` | `f(n, m)` passes |
| `run config.toml` | configured pipeline + report |
| `status`, `report`, `profile` | inspect: layers, tables/bounds/distributions, F by #runs or weight |
| `figures --out DIR` | publication figures + self-contained HTML findings report |
| `word W [--m M]` | one word: F, all move classes with child values, an optimal path |
| `verify [--shallow]` | header/payload/stats CRCs, catalog consistency, self-check counters |
| `audit --n N [--m M]` | independent re-derivation of a layer chain (scalar kernel + naive Python + certificates) |
| `rebuild-catalog`, `merge DEST SRC`, `compact [--codec]` | maintenance, distribution, re-encoding |
| `legacy-check STORE dedup_legacy.db` | compare with the legacy SQLite database |
| `bench --n N`, `build-native` | benchmarking, kernel build |

---

## Architecture

```
            ┌──────────── engine.py ────────────┐
CLI/TOML ──►│ plan shards · resident child layers│──► kernels.py ──► native/kernel.c (C/OpenMP)
            │ memory budget · progress/ETA ·     │       │  v2 grouped SWAR path (default)
            │ background writer · checkpoints    │       │  v1 scalar path (oracle)
            └───────────────┬───────────────────┘       └► PythonKernel (any alphabet, oracle)
                            ▼
                 storage/ (shard files + SQLite catalog) ◄── graph.py / analysis.py (queries)
```

### 1. Model: an implicit-edge graph with stored vertex values

Vertices are words, edges are deduplications. Every deduplication shortens a word, so
`F(w) = 1 + min F(child)` is a bottom-up dynamic programme over lengths (`F = 0` on roots,
or on lengths `≤ m` for `f_m`). The store keeps **one value per vertex**, never the edges:
recomputing the ~n/2 edges of a word from its bits costs nanoseconds, storing them costs
orders of magnitude more space (the legacy database spent 125 GB of its 131 GB on
precomputed repeat lists). All graph queries (`children`, `parents`, `shortest_path`, `root`)
are answered on the fly by [graph.py](src/dedupgraph/graph.py).

### 2. Canonical words — half the work, no canonicalisation cost

A deduplication never changes the first or the last letter. Restricting to words that start
with `0` (complement symmetry; letter permutations in general) therefore gives a set closed
under deduplication: the index of a canonical word of length n is simply its value in
`[0, 2^(n−1))`, and so is the index of each of its children. Half the words, zero overhead.

### 3. Values in 4 bits

A deduplication removes at most half of a word, so `F(w) ≥ ⌈log₂(n/3)⌉` (`⌈log₂(n/m)⌉` for
`f_m`) — and this bound is *attained* in every binary layer. Storing `F − bound` in a nibble
covers 16 values, enough up to n ≈ 48; if a layer ever overflows, the engine recomputes it
with 8 bits automatically. Layer n occupies `2^(n−2)` bytes raw: **4 GiB for n = 34**
instead of 16 GiB at one byte per word.

### 4. The kernel ([native/kernel.c](src/dedupgraph/native/kernel.c))

* **Bit-parallel squares.** For period p, `z = ¬(v ⊕ (v ≫ p))` marks equal letter pairs; runs
  of p ones in z (log₂ p shift-ANDs) are exactly the squares — O(n log n) bit operations per
  word instead of O(n²) comparisons.
* **Move classes.** Inside a run of consecutive squares of the same period every deletion
  yields the same child, so only the first square of each run is looked up. (By linearity of
  expectation the mean number of classes is exactly `(n−2)/2 + 2^(−⌈n/2⌉)` — verified for all
  n ≤ 34.)
* **v2 grouped SWAR path.** The 16 words `H|0 … H|15` share every square starting at bit
  ≥ 4; their 16 children are consecutive indices, i.e. one aligned 64-bit load of nibbles,
  folded into 16 per-word minima with SIMD-within-a-register byte arithmetic. Only squares
  starting in the low 4 bits are handled per word; for periods ≥ 4 those form a single
  interval found with a 16-entry table. Statistics stay bit-identical to v1.
* **Statistics in the same pass**, per shard: histograms per root class (`0ⁿ`, root `010`,
  root `01`), the transition matrix `(F(w without last letter), F(w))` — how values evolve
  from layer n−1 to n —, move-class and optimal-move histograms, the smallest extremal
  witnesses, and a proof-backed self-check (`F(ua) ≤ F(u) + 1` must hold for every word;
  any violation aborts the run).
* OpenMP dynamic scheduling over 16 Ki-word blocks; deterministic output and statistics
  regardless of thread count; cancellation flag and progress counter shared with Python.

Throughput on the i7-14650HX (16 cores / 24 threads), words per second, n = 29–33:

| kernel | 1 thread | 24 threads |
|---|---|---|
| v1 scalar | 13.6 M | 145–162 M |
| **v2 grouped, exact statistics** | 33 M | **350–372 M** |
| v2 grouped, `--no-fullscan` | 40 M | 454 M |

For scale: the legacy README quotes ~30 min for all words up to n = 22 (8·10⁶ words); the
whole store for n ≤ 34 (1.7·10¹⁰ canonical words, written to an external USB HDD) now takes
about 3½ minutes with v1 and is I/O-bound with v2.

### 5. Storage ([storage/](src/dedupgraph/storage/))

* A **layer** `(n, m)` is split into **shards** = contiguous ranges of canonical indices
  (= fixed-prefix blocks), 2²⁸ words each by default.
* A shard is a **self-describing file**: 4 KiB header (alphabet, n, m, bit width, base,
  shard range, codec, lengths, CRC32C of the decoded payload and of the stats, header CRC),
  the payload, and the shard's statistics as JSON. Files are written atomically
  (temp file → fsync → rename).
* **Codec.** `zstd` (default, Python ≥ 3.14 stdlib): 8 MiB independent frames compressed and
  decompressed in parallel (GIL released) — 3.4–4× smaller, which also makes writes ~4×
  faster on the external HDD. `none` keeps payloads memory-mappable.
* The **catalog** (`catalog.sqlite`) is an index, not the source of truth: `rebuild-catalog`
  regenerates it from the shard headers; orphan files (crash between rename and catalog
  insert) are adopted automatically.
* **No size limits that matter**: payloads are plain files (no SQLite BLOB 1 GB cap, no WAL
  growth), and n ≤ 62 is supported by the 64-bit word representation.

Sizes (raw = nibbles; zstd ≈ raw/3.7):

| n | words (canonical) | raw layer | zstd layer | RAM to compute layer n |
|---|---|---|---|---|
| 30 | 5.4·10⁸ | 256 MiB | ~70 MiB | 0.25 GiB children + target |
| 34 | 8.6·10⁹ | 4 GiB | ~1.1 GiB | 4 GiB children (+4 GiB target if kept) |
| 35 | 1.7·10¹⁰ | 8 GiB | 2.2 GiB | gather mode: ≈ 1.2 GiB |
| 36 | 3.4·10¹⁰ | 16 GiB | 4.3 GiB | gather mode: ≈ 1.3 GiB |
| 40 | 5.5·10¹¹ | 256 GiB | ≈ 69 GiB | gather mode: ≈ 2 GiB |

Time and resource predictions for larger runs are in [docs/SCALING.md](docs/SCALING.md).

### 6. Engine ([engine.py](src/dedupgraph/engine.py))

For each missing shard: make the child layers `n−1 … n−⌊n/2⌋` (those `> m`) resident, run
the kernel on all cores with the GIL released, hand the buffer to a background writer
(compress, CRC, write, fsync, catalog insert) and immediately start the next shard. The
target layer is kept in RAM when the memory budget (default 85 % of `MemAvailable`) allows,
so it can serve as a child for n + 1; otherwise it is streamed through two rotating shard
buffers. Ctrl-C cancels the in-flight shard; completed shards are durable.

**Gather mode ([gather.py](src/dedupgraph/gather.py)) — layers far larger than RAM.** Every
child of a word v deletes p letters at bit position j: c = ((v ≫ (j+p)) ≪ j) | (v mod 2ʲ).
For the words of one shard, the children reached through a fixed move (p, j) therefore form
one contiguous child interval: a *local window* near [lo/2ᵖ, hi/2ᵖ), or, for squares lying in
the shard's fixed prefix, one shard-sized *far range*, needed only if that square is actually
present (probability 2⁻ᵖ). The engine computes these intervals exactly, reads just those
ranges (decoding only the overlapping zstd frames, with per-frame checksums), and hands the
kernel a segment table indexed by (p, j). Every lookup is bounds-checked against its segment,
so an under-sized range is a hard error, never a silent wrong value. A shard then needs
E(n) ≈ 4.3 (n = 35) … 7.8 (n = 40) shard-sized ranges, so **memory is O(n · shard size),
independent of n**, and the I/O per layer is a small multiple of the layer itself. The next
shard's ranges are prefetched while the current one computes. `--mode auto` (default)
switches to gather mode when the child layers don't fit the memory budget.

**Tiered storage (`--stage-dir`).** The archive of record can live on a slow disk (here an
external USB HDD at ≈ 130 MB/s) while child layers are staged on a fast tier (NVMe):
readers prefer an identical fast-tier copy, new layers that will be needed as children are
written through, and staged layers are evicted when over budget. On this machine that turned
n = 37 from HDD-bound into CPU-bound (gather throughput 470 → 840 MB/s).
### 7. Distribution

A shard needs only its gathered child ranges, but those ranges are spread over the whole child
layers (squares in the fixed prefix shift words across prefix blocks). The simple robust
scheme is therefore: **replicate the child layers** (≈ 2 × layer n−1 compressed) and
**partition the target layer by shards**:

```bash
# machine A                                   # machine B
dedupgraph compute S --n 35 --shards 0:32     dedupgraph compute S --n 35 --shards 32:64
# then, on A (B's store mounted or copied):
dedupgraph merge S /mnt/B/S                   # verifies every CRC, finalizes the layer
```

Storage can likewise be spread over several disks by layer or shard (files are
self-describing; `rebuild-catalog` re-indexes them wherever they are).

### 8. GPU — OpenCL backend ([opencl.py](src/dedupgraph/opencl.py), [kernel.cl](src/dedupgraph/native/kernel.cl))

`--backend opencl` runs the grouped algorithm on any OpenCL device. One work-item handles 16
words; children are read through the same (p, j) segment table, so resident *and* gather mode
work on the GPU, and per-shard working sets (≈ 1 GiB) fit any card. Segments are packed into
≤ 4 device buffers that respect the device's maximum allocation; resident child layers are
uploaded once and reused across shards. Move histograms are reduced on the device. All other
statistics come from the CPU code applied to the GPU's values, so results are identical by
construction. The test suite checks the OpenCL kernel bit for bit against the native kernel
on PoCL (a CPU OpenCL device installed by `uv sync`).

Why OpenCL and not Triton/CUDA: on this machine CUDA *in any form* (Triton, CuPy, Numba,
PyTorch) is blocked by the same thing, a missing NVIDIA kernel module (none built for kernel
6.17, Secure Boot on). OpenCL is vendor-neutral: the same kernel runs on the NVIDIA card (the
`nvidia.icd` of driver 580 is already installed), on Intel/AMD GPUs, and on CPUs. To enable the
NVIDIA GPU (RTX 50-series needs the *open* kernel modules; Canonical-signed, so Secure Boot
accepts them):

```bash
sudo apt install linux-modules-nvidia-580-open-generic-hwe-24.04 && sudo reboot
nvidia-smi && uv run dedupgraph gpu-info          # the GPU should now be listed
uv run dedupgraph compute /media/jan/Expansion/dedup.db --n 36 --backend opencl
```

GPU throughput is not measured yet (see the estimates in [docs/SCALING.md](docs/SCALING.md)).

### 9. Analysis ([analysis.py](src/dedupgraph/analysis.py), [graph.py](src/dedupgraph/graph.py))

```python
from dedupgraph.storage import Store
from dedupgraph.graph import Graph
from dedupgraph import analysis

s = Store.open("/media/jan/Expansion/dedup.db")
analysis.f_table(s)                     # {n: f(n)}
analysis.fnm_table(s)                   # {m: {n: f(n, m)}}
analysis.upper_bounds(s)[0]             # best bound on c2 derivable from the store
analysis.distribution(34, s.stats(34))  # mean/std/quantiles of f over all words of length 34
analysis.transitions(s.stats(34))       # P(f(w) - f(w minus last letter) = d)
analysis.profile(s, 30, "runs")         # mean/max f by number of runs (streams the layer)
g = Graph(s); g.shortest_path("0010110100110010")
v = s.view(34); v.find(15, limit=10)    # canonical indices of extremal words
for start, values in v.chunks(): ...    # stream any layer through numpy for custom statistics
```

---

## Validation and quality

* **Independent oracles.** BFS over deduplications (no DP) and a pure-Python DP kernel (any
  alphabet) are compared with the native kernels on all words of small lengths — values *and*
  every statistic. v2 is compared with v1 bit for bit (aligned and unaligned shard ranges,
  f and f_m, with and without full scans).
* **Paper.** f(n) for n ≤ 32 equals Table I of Alon et al.
* **Legacy database.** All 1.07·10⁹ canonical values for n ≤ 30 in the legacy `dedup_legacy.db` (formerly `dedup.db`) are identical
  to this store (`dedupgraph legacy-check`). Note: the legacy `metadata.f_table` cache is
  wrong for n = 2, 3, 20, 21, 22 (e.g. it says f(2) = 4); its per-word arrays are correct.
* **Storage.** Corruption anywhere (header, chunk table, frame, payload, stats) is detected;
  resume after interruption, orphan adoption, catalog rebuild, distributed merge, 4→8-bit
  overflow escalation, streaming mode and both codecs are tested end to end.
* **Sanitizers.** The kernel runs clean under UBSan and ASan (`make sanitize`).
* **Tooling.** `make check` = ruff (lint + format) + mypy `--strict` + pytest (Hypothesis
  property tests included). The C code compiles with `-Wall -Wextra -Werror`.

```bash
make check        # lint, types, all tests
make test-fast    # skip sanitizer builds
make sanitize     # UBSan + ASan kernel builds
```

## Layout

```
src/dedupgraph/
  native/kernel.c      C/OpenMP kernels (v1 scalar, v2 grouped SWAR), CRC32C, scans
  native/__init__.py   build cache + ctypes ABI (struct sizes checked at load)
  kernels.py           Kernel protocol: NativeBinaryKernel, PythonKernel
  engine.py            layer orchestration, memory budget, writer thread, checkpoints
  storage/format.py    shard file format (v2; v1 readable), codecs
  storage/store.py     catalog, plans, loading, views, verify/rebuild/merge/compact
  graph.py             implicit-edge graph queries
  analysis.py          tables, bounds, distributions, profiles, reports
  words.py codec.py stats.py config.py cli.py legacy.py
tests/                 unit, property, end-to-end and sanitizer tests
configs/               pipeline configurations (n34.toml reproduces the reported run)
legacy/                the previous implementation (unchanged)
```
