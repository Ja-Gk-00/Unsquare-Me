# How dedupgraph computes exact deduplication distances — technical explanation

Written for: readers who want to understand, check or extend the method (combinatorics
on words and systems programming). Code references point into `src/dedupgraph/`.

---

## 1. The problem

A **square** (tandem repeat) in a word is a factor `uu`. A **deduplication** replaces one
occurrence `x·u·u·y` by `x·u·y`. A word without squares is **square-free**; over the binary
alphabet these are only `0, 1, 01, 10, 010, 101`, so every binary word reduces to one of them.

* `f(w)` — the least number of deduplications that turn `w` into a square-free word;
  `f(n) = max_{|w|=n} f(w)`.
* `f_m(w)` — the least number that bring `w` to length `≤ m`; `f(n, m) = max_{|w|=n} f_m(w)`.
* `c₂ = lim f(n)/n` — the binary duplication constant (Alon, Bruck, Farnoud, Jain 2017:
  `0.045 ≤ c₂ ≤ 2/5`).

Everything is computed **exactly**: every one of the `2ⁿ` words of every length, no sampling.

## 2. Mathematical facts the implementation relies on

Each fact below is used for speed or for checking. Each has a short proof here and is
also tested empirically.

**F1. Dynamic programming over lengths.** A deduplication shortens a word, so the
deduplication graph is a DAG layered by length, and
`F(w) = 1 + min { F(c) : w → c }` with `F = 0` on the targets (square-free words for `f`,
lengths `≤ m` for `f_m`). Layer `n` depends only on layers `n−1 … n−⌊n/2⌋` (a square of
period `p` has `2p ≤ n`).

**F2. First and last letters are invariant.** Deleting one copy of `uu` leaves the other,
so position 0 and the last position keep their letters. Hence the set of words starting
with `0` is closed under deduplication. Complementing letters changes nothing, so it is
enough to store words that start with `0`, i.e. half of all words. Children of such words
need no re-canonicalisation.

**F3. Lower bound `F(w) ≥ ⌈log₂(n/R)⌉`** with `R = 3` for `f` and `R = m` for `f_m`. One
deduplication removes at most half of the word (`p ≤ n/2`), so after `t` steps the length
is `≥ ⌈n/2ᵗ⌉`, and reaching length `≤ R` needs `n ≤ R·2ᵗ`. The bound is attained in every
binary layer (alternating words), so storing `F − bound` in 4 bits covers `[bound,
bound + 15]`, which is enough up to `n ≈ 48` (otherwise layers fall back to 8 bits).

**F4. `F(ua) ≤ F(u) + 1`.** Deduplicate `u` to its root `r` (`|r| ≤ 3`) inside `ua`; then
`ra` has length `≤ 4` and needs at most one more step (`00→0`, `011→01`, `0100→010`,
`0101→01`, …). The kernel checks this for **every word of every layer** as a built-in
consistency test. Any violation aborts the run. It never happened.

**F5. Move classes.** If squares of period `p` start at consecutive positions `i` and
`i+1`, deleting either gives the same word: the two children differ only at one position,
which holds `w[i] = w[i+p]`. So within a maximal run of square positions (fixed `p`) only
one child is distinct, and the kernel looks up one child per run.

**F6. Mean number of move classes `= (n−2)/2 + 2^(−⌈n/2⌉)`** (found in the data). By
linearity of expectation over a uniformly random word, a run of period-`p` squares starts at
position 0 with probability `2^(−p)`, and at `j ≥ 1` with probability
`P(square at j) − P(squares at j−1 and j) = 2^(−p) − 2^(−p−1) = 2^(−p−1)`. Summing over the
`n−2p+1` positions and over `p ≤ ⌊n/2⌋` gives `Σ_p 2^(−p−1)(n−2p+2)`, which telescopes to
the closed form. The measured values agree exactly for every `n ≤ 39`.

**F7. Upper bound from partial deduplication** (inequality (3) of the paper). While the
word has length `≥ a`, reduce its first `a` letters to length `≤ b`. That takes `f(a,b)`
steps, and deduplications inside a factor are deduplications of the whole word. Each round
removes `≥ a−b` letters, so
`f(n) ≤ f(a,b)·⌈(n−a+1)/(a−b)⌉ + max_{i<a} f(i)` and `c₂ ≤ f(a,b)/(a−b)`.
With `f(34, 16) = 7` this gives **`c₂ ≤ 7/18 ≈ 0.3889`** and `f(n) ≤ (7/18)n + 15`.

## 3. The kernel (`native/kernel.c`)

A canonical word of length `n` is the integer `v < 2^(n−1)` (bit `n−1` = first letter = 0).

### 3.1 Bit-parallel square detection

For a period `p`, `z = ¬(v ⊕ (v ≫ p))`, restricted to the low `n−p` bits, has bit `j` set
iff letters `j` and `j+p` are equal. A square with period `p` whose lower block starts at bit
`j` exists iff bits `j … j+p−1` of `z` are all set. Runs of `p` ones are found with
`⌈log₂ p⌉` shift-and steps (`r &= r ≫ len`, doubling `len`). The first position of every
run (F5) is `r & ¬(r ≪ 1)`, and the child is `((v ≫ (j+p)) ≪ j) | (v mod 2ʲ)`. The cost is
`O(n log n)` word operations per word instead of `O(n²)` letter comparisons.

### 3.2 Grouped SWAR evaluation (the "v2" path)

The 16 words `H|0 … H|15` share all bits above bit 4. A square starting at bit `j ≥ 4`
therefore exists in all 16 words, and their 16 children are the consecutive indices
`C_H + 0 … C_H + 15`. That is one aligned 8-byte load of sixteen 4-bit values. Those
values are folded into 16 per-word minima using byte-lane arithmetic in a 64-bit register
(SIMD within a register: a borrow-free byte-wise `min` and a byte-wise equality count).
Only squares that start in the low 4 bits are handled word by word:

* `p < 4` — the generic detection of 3.1, restricted to the low window;
* `p ≥ 4` — the low squares form one interval of positions `[4−u, 4+t−p]`, where `t` is the
  run of equal pairs starting at bit 4 (shared by the group) and `u` the leading run of
  equal pairs in the low nibble (a 16-entry table). This is `O(1)` per word and period.

A low run that continues into a shared run at bit 4 is the same move class and is not
counted twice, so the statistics stay identical to the scalar path. On 24 threads the
grouped path runs at 310–370 M words/s with exact statistics, 2.3–2.8× the scalar path.

### 3.3 Statistics in the same pass

Each shard records the histogram of `F` per root class, the transition matrix
`(F(w without last letter), F(w))`, histograms of move classes and of optimal move classes,
the 64 smallest canonical witnesses of the maximum, and the F4 violation counter. Shard
statistics merge exactly into layer statistics, independent of thread scheduling.

### 3.4 Segment table and bounds checks

Children are read through a table indexed by the move `(p, j)`: `seg[p][j] = {data, start,
len}`. When the whole layer is in RAM, every entry points at the layer. In gather mode
(§5) each entry points at the exact slice that move needs. **Every lookup is
bounds-checked.** An out-of-segment access stops the computation with an error; it never
reads wrong data. The checks cost about 5 %.

## 4. Storage (`storage/`)

* **Layer `(n, m)` → shards** of `2²⁸` canonical words (contiguous index ranges = fixed
  prefixes).
* **Shard file**: a 4 KiB header (alphabet, `n`, `m`, bit width, base, range, codec,
  lengths, CRC32C of the decoded values and of the statistics, header CRC), then the
  payload, then the statistics as JSON. Writes are atomic (temp file, fsync, rename). Files
  are self-describing, so the SQLite catalog can be rebuilt from them and shards from other
  machines can be merged.
* **Codec**: zstd in independent 8 MiB frames with per-frame checksums. Frames compress
  and decompress in parallel and can be decoded selectively for range reads. The
  compression ratio is 3.7× because `F` has about 2 bits of entropy per word.
* **Tiers**: the archive of record (here a USB HDD) plus an optional fast tier (NVMe) with
  identical copies that readers prefer (§5.3).

## 5. Layers larger than memory: shard-local gathering (`gather.py`)

Layer `n` needs child layers holding `≈ 2^(n−2)` bytes (16 GiB at `n = 36`, 256 GiB at
`n = 40`), far more than the 15 GB of RAM.

### 5.1 The interval lemma

For a fixed move `(p, j)` the child map `c(v) = ((v ≫ (j+p)) ≪ j) | (v mod 2ʲ)` sends the
words of a shard `[lo, hi)` (fixed prefix above bit `s`) into one contiguous interval:

* if `j + p ≤ s`: the interval is near `[lo/2ᵖ, hi/2ᵖ)`, the *local window*, `2^(−p)` of
  a shard;
* if `j ≥ s`: both copies of the square lie in the fixed prefix. Either the square is
  absent from the whole shard (nothing is read) or present in every word, and then the
  interval has exactly `hi − lo` children, a *far range*;
* otherwise the interval has `2ʲ ≤ 2ˢ` children.

`move_interval` computes these intervals exactly. They are merged per child layer and
read from the store, decoding only the overlapping zstd frames. The kernel then receives
the segment table of §3.4. The resulting volume per shard is
`E(n) ≈ 1 + Σ_p (n−2p−s)·2^(−p)` shard sizes: 4.3 at `n = 35`, 7.8 at `n = 40`. Memory
is therefore `O(n · shard size)`, independent of the layer size, and the next shard's
ranges are prefetched while the current shard is computed.

![gather anatomy](figures/gather-light.png)

### 5.2 Correctness of the gather

1. The intervals are supersets of all children: this is checked exhaustively against
   brute-force square enumeration in `tests/test_gather.py`.
2. Every lookup is bounds-checked (§3.4).
3. Gathered computation is bit-identical to whole-layer computation in tests, for `f` and
   `f_m`, on the CPU and on OpenCL.

### 5.3 Fast tier as a fractional knapsack

Staging child layer `c` on the NVMe saves archive reads in proportion to how often `c` is
read per byte. That density is nearly equal across child layers (reads per layer
`∝ E_p ~ 2^(−p)`, size `∝ 2^(−p)`). The engine therefore estimates the reads exactly from
sampled shard plans and fills the fast tier by density, **including part of the last
layer that does not fit**. New layers are written through shard by shard while room
remains. On this machine this made `n = 37` CPU-bound instead of HDD-bound (gather
throughput 470 → 840 MB/s).

## 6. GPU (`opencl.py`, `native/kernel.cl`)

The OpenCL kernel is the grouped algorithm of §3.2 with one work-item per 16-word group,
reading children through the same segment table. A shard's working set (≈ 1 GiB) fits
any GPU, so the GPU path also covers gather mode. Segments are packed into ≤ 4 device
allocations. Move histograms are reduced in local memory. All other statistics come
from the CPU code applied to the GPU's output, so they are identical by construction. The
tests compare it bit for bit with the native kernel on a CPU OpenCL device (PoCL).

## 7. Verification strategy

| layer of defence | what it guarantees |
|---|---|
| BFS oracle and pure-Python DP (tests) | the kernels compute the definition, on all small words |
| scalar v1 = grouped v2 = OpenCL (tests) | three implementations agree bit for bit |
| F4 self-check on every word (production) | no inconsistent value is ever stored silently |
| CRC32C of header, values and statistics, zstd frame checksums | storage corruption is detected |
| `dedupgraph audit` | re-derives a whole chain with the independent scalar kernel plus naive Python checks and certificates (done for `f(34, 16)`) |
| legacy database (n ≤ 30) | an independent earlier implementation agrees word for word |
| Table I of the paper (n ≤ 32) | published values reproduced |
| UBSan / ASan builds | no undefined behaviour or memory errors in the kernel |

## 8. Complexity and limits

* Time `Θ(2ⁿ · n)` word operations per layer; the observed growth is ≈ 2.2× per letter.
* Disk `≈ 2^(n−2)/3.7` bytes per layer. On this machine the external drive caps the
  store at `n = 43`.
* Memory: `O(n · 2²⁸)` bytes in gather mode, independent of `n`.
* Supported `n ≤ 62` (64-bit words); values above `bound + 15` switch a layer to 8 bits.

See [SCALING.md](SCALING.md) for calibrated time predictions and [../RESULTS.md](../RESULTS.md)
for the findings.
