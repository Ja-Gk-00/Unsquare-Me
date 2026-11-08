# Time and resource scaling — predictions

Written for: anyone planning larger runs (n > 40, the full f(n, m) grid, other machines).
**These are predictions from a calibrated model, not measurements**, except where a row says
"measured". All calibration points come from the n ≤ 37 runs on the reference machine.

## Reference machine and calibration points

i7-14650HX (16 cores / 24 threads), 15 GB RAM, internal NVMe (≈ 218 GB free), external USB
HDD (exFAT, 128 MB/s write / 140 MB/s read, store of record), NVIDIA RTX-50-class laptop GPU
(PCI 10de:2d19; not usable yet — no kernel module loaded).

| quantity | value | source |
|---|---|---|
| kernel throughput (grouped SWAR, exact statistics, bounds-checked) | 310–340 M words/s | measured, n = 33, data in RAM |
| compression (zstd-3, 4-bit values) | 3.7× | measured, 91 shards |
| n = 34, children resident, raw writes to HDD | 84 s | measured (scalar kernel) |
| n = 35, gather mode, children read from HDD | 86 s (200 M words/s) | measured |
| n = 36, gather mode, children read from HDD | 189 s (181 M words/s) | measured — HDD-bound |
| n = 37, gather mode, children staged on NVMe | 1.17 s / shard (≈ 230 M words/s) | measured — CPU-bound |
| gather read volume E(n), in shard units per shard | 4.28, 4.91, 5.73, 6.35, 7.21, 7.84 for n = 35…40 | computed exactly from the shard plans |

## The model

For layer n (canonical words W = 2^(n−1), shards of 2^28 words, S = 2^(n−29) shards):

* **Children fit in RAM** (2^(n−2) bytes of child layers ≤ memory budget, i.e. n ≤ 34 here):
  time ≈ W / 330 M words/s, overlapped with writing 2^(n−2)/3.7 bytes.
* **Gather mode** (n ≥ 35 here): every shard reads E(n) shard-sized child ranges
  (E grows ≈ +0.65 per n), decoded at ≈ 0.84 GB/s from NVMe or ≈ 0.47 GB/s from the USB HDD,
  overlapped with the kernel. Per shard:
  * staged on NVMe (CPU-bound): t ≈ 0.80 s·(n/33)^0.7 + 0.061 s·E(n);
  * read from the HDD (I/O-bound): t ≈ max(kernel, E(n)·134 MB / 470 MB/s).
* **Memory** in gather mode is independent of n: ≈ 2 × E(n) × 128 MiB (current shard plus
  prefetch) + 0.8 GiB frame cache + small whole layers. That is ≈ 3–4 GiB up to n ≈ 45.
* **Disk**: layer n is 2^(n−2) bytes raw, ≈ 2^(n−2)/3.7 compressed; a complete f-store up to
  n is ≈ 2× its top layer.

## Predictions: one f layer on the reference machine

| n | canonical words | layer (zstd) | E(n) | CPU + NVMe staging | CPU, HDD only | GPU estimate¹ |
|---|---|---|---|---|---|---|
| 34 | 8.6·10⁹ | 1.1 GiB | resident | ≈ 30 s | ≈ 30 s | 5–10 s |
| 35 | 1.7·10¹⁰ | 2.2 GiB | 4.3 | ≈ 1.1 min | 1.4 min (measured) | ≈ 0.5 min |
| 36 | 3.4·10¹⁰ | 4.3 GiB | 4.9 | ≈ 2.3 min | 3.2 min (measured) | ≈ 1 min |
| 37 | 6.9·10¹⁰ | 8.6 GiB | 5.7 | 5 min (measured) | ≈ 7 min | ≈ 2 min |
| 38 | 1.4·10¹¹ | 17 GiB | 6.4 | ≈ 11 min | ≈ 15 min | ≈ 4 min |
| 39 | 2.7·10¹¹ | 35 GiB | 7.2 | ≈ 23 min | ≈ 35 min | ≈ 9 min |
| 40 | 5.5·10¹¹ | 69 GiB | 7.8 | ≈ 48 min | ≈ 76 min | ≈ 19 min |
| 41 | 1.1·10¹² | 138 GiB | ≈ 8.5 | ≈ 1.7 h | ≈ 2.7 h | ≈ 40 min |
| 42 | 2.2·10¹² | 277 GiB | ≈ 9.1 | ≈ 3.4 h² | ≈ 5.7 h | ≈ 1.4 h² |
| 43 | 4.4·10¹² | 553 GiB | ≈ 9.8 | ≈ 7 h² | ≈ 12 h | ≈ 3 h² |
| 44 | 8.8·10¹² | 1.1 TiB | ≈ 10.4 | ✗ disk³ | ✗ disk³ | ✗ disk³ |

Cumulative for the f chain on this machine with NVMe staging: n ≤ 40 ≈ 1.5 h, n ≤ 41 ≈ 3.2 h,
n ≤ 42 ≈ 7 h, n ≤ 43 ≈ 14 h.

¹ **GPU numbers are unmeasured estimates**, because the GPU cannot run here yet. Assumptions:
an RTX-50-class laptop GPU delivers 1–3·10⁹ words/s on the grouped kernel (64-bit integer
work is emulated on 32-bit ALUs; per-word divergence), i.e. 3–8× the CPU. In gather mode the
CPU still decodes ≈ E(n)·64 MB per shard. That caps the speed-up near 2.5–3× once n ≥ 37,
unless child layers are stored raw on NVMe (`--codec none` for a staging copy). VRAM: per-shard
working sets are ≈ 1 GiB, so any GPU with ≥ 4 GB handles every n in gather mode. Resident mode
fits VRAM only up to n = 34 (4 GiB of children) on an 8 GB card.
² The NVMe staging budget (150 GiB) no longer holds all child layers from n = 42 on (the largest
alone is 277 GiB compressed at n = 43). The biggest child layer is then read from the HDD and
the time moves toward the HDD column.
³ The f-store up to 44 needs ≈ 2.2 TiB; the external drive has ≈ 1.6 TB free.

## Predictions: the f(n, m) grid

Each quantity f_m is its own chain of layers m+1 … n. Its cost is dominated by the top two
layers, i.e. ≈ 1.3–1.5 × the f layer n (sizes are the same; m-chains start higher).

| target | CPU + NVMe | disk (zstd) |
|---|---|---|
| all 3 ≤ m < n ≤ 34 (31 chains) | 37 min (measured) | 42 GiB (measured) |
| one m chain up to n = 37 | ≈ 7 min | ≈ 17 GiB |
| one m chain up to n = 40 | ≈ 1.2 h | ≈ 140 GiB |
| m ∈ {13…20} up to n = 40 (8 chains, the band that bounds c₂) | ≈ 10 h | ≈ 1.1 TiB (fits) |
| all m up to n = 40 (37 chains) | ≈ 45 h | ≈ 5 TiB ✗ |

Recommendation: to look for a better bound than 7/18, run the band m ≈ 0.45·n ± 3 (f(34, 16)
gave the record), and **don't persist chains you won't extend** (delete them after reading
f(n, m), or compute them on a second disk).

## Other machines / clusters

* **More RAM** (≥ 2^(n−2) bytes of children): resident mode, ≈ W / 330 M words/s on a
  24-thread CPU — e.g. n = 36 in ≈ 1.7 min with 24 GB, n = 38 in ≈ 7 min with 80 GB.
* **K machines**: each needs the child layers (≈ 2 × layer n−1 compressed, e.g. 70 GiB for
  n = 40) and computes S/K shards; `dedupgraph merge` joins the results. Wall time ≈ layer time
  / K + copying the child layers once.
* **Scaling law**: everything doubles per n (2× words, 2× bytes) with an additional slow factor
  ≈ (n/33)^0.7 · E(n)/E(n−1) ≈ 1.1 per n. Asymptotically one more letter costs ≈ 2.2× time.

## Maximum n on the reference machine: 43

| limit | value | binding at |
|---|---|---|
| word representation (64-bit kernel) | n ≤ 62 | — |
| value range (4-bit, base ⌈log₂(n/3)⌉ + 15) | f(n) ≤ 19 for 25 ≤ n ≤ 48 | not before ≈ 48 (8-bit fallback beyond) |
| memory (gather mode) | ≈ 2–4 GiB at any n | — |
| archive disk (1.7 TB free on the USB drive) | layers 41 + 42 + 43 ≈ 0.97 TiB fit; 44 adds 1.1 TiB | **n = 44** |
| fast tier (NVMe, ≈ 170 GB free) | stages ≈ 70 % of n = 42's child data, ≈ 35 % of n = 43's | slows n = 43 (HDD reads) |
| time | n = 41 ≈ 1.7 h, n = 42 ≈ 3.5 h, n = 43 ≈ 8–12 h | — |

So **n = 43** is the largest length this laptop can store. n = 44 would need ≈ 2.2 TiB of
archive space (or deleting lower f_m chains), and ≈ 1 day of compute.
