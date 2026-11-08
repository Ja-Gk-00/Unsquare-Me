"""Independent re-verification of stored layers (for results worth publishing).

Two checks, each independent of the grouped (v2) kernel that normally writes the data:

1. ``recompute``: every shard of layer (n, m) is recomputed from the *stored* child
   layers with the scalar (v1) kernel and compared byte for byte.  Applied to all
   layers m+1..n this re-derives the whole chain from the base case (lengths <= m are 0,
   resp. square-free words are 0) — an inductive proof that the stored values satisfy
   the defining recursion F(w) = 1 + min F(child).
2. ``sample``: for random words the recursion is checked with the naive pure-Python
   square enumeration (no bit tricks, no move classes), reading child values from disk;
   and for the extremal witnesses an explicit optimal deduplication sequence is replayed
   and every step re-validated as a genuine tandem deduplication (a certificate of the
   upper bound for that word).
"""

from __future__ import annotations

import itertools
import logging
import random
import time
from dataclasses import dataclass, field

import numpy as np

from dedupgraph import words
from dedupgraph.graph import Graph
from dedupgraph.kernels import NativeBinaryKernel, required_children
from dedupgraph.storage import Store, StoreError

log = logging.getLogger("dedupgraph")


@dataclass
class AuditReport:
    n: int
    m: int
    shards_checked: int = 0
    words_recomputed: int = 0
    samples_checked: int = 0
    certificates_checked: int = 0
    problems: list[str] = field(default_factory=list)

    @property
    def ok(self) -> bool:
        return not self.problems


def recompute_layer(store: Store, n: int, m: int = 0, threads: int = 0) -> AuditReport:
    """Recompute layer (n, m) shard by shard with the scalar kernel and compare."""
    if store.alphabet != 2:
        raise NotImplementedError("recompute audit is implemented for the binary alphabet")
    rep = AuditReport(n, m)
    plan = store.plan(n, m)
    if not store.is_complete(n, m):
        rep.problems.append(f"layer n={n} m={m} is not complete")
        return rep
    children = {c: store.load_layer(c, m) for c in required_children(n, m)}
    kernel = NativeBinaryKernel(scalar=True)
    for shard in range(plan.num_shards):
        lo, hi = plan.shard_range(shard)
        stored = np.empty(plan.payload_bytes(shard), dtype=np.uint8)
        store.read_shard_into(plan, shard, stored)
        fresh = np.empty_like(stored)
        st = kernel.compute(
            n=n, m=m, lo=lo, hi=hi, children=children, out=fresh, out_bits=plan.bits,
            out_base=plan.base, threads=threads,
        )  # fmt: skip
        if not np.array_equal(stored, fresh):
            bad = int(np.count_nonzero(stored != fresh))
            rep.problems.append(f"n={n} m={m} shard {shard}: {bad} bytes differ")
        ref = store.shard_stats(n, m)[shard]
        if st.to_json() != ref.to_json():
            rep.problems.append(f"n={n} m={m} shard {shard}: statistics differ")
        rep.shards_checked += 1
        rep.words_recomputed += hi - lo
    return rep


def sample_layer(
    store: Store, n: int, m: int = 0, samples: int = 2000, seed: int = 0
) -> AuditReport:
    """Check the recursion on random words with the naive square enumeration, and
    replay certificates (optimal deduplication sequences) for the extremal witnesses."""
    rep = AuditReport(n, m)
    rng = random.Random(seed)
    k = store.alphabet
    g = Graph(store, m)

    def target(w: words.Word) -> bool:
        return len(w) <= m if m > 0 else words.is_square_free(w)

    total = words.layer_size(n, k)
    for _ in range(samples):
        w = words.word_of(n, rng.randrange(total), k)
        stored = g.value(w)
        kids = words.children(w)
        if target(w):
            expect = 0
        elif not kids:
            rep.problems.append(f"{words.fmt(w)} cannot reach the target")
            continue
        else:
            expect = 1 + min(g.value(c) for c in kids)
        if stored != expect:
            rep.problems.append(f"{words.fmt(w)}: stored {stored}, recursion gives {expect}")
        rep.samples_checked += 1

    st = store.stats(n, m)
    for idx in st.witnesses:
        w = words.word_of(n, idx, k)
        path = g.shortest_path(w)
        steps = len(path) - 1
        for (cur, mv), (nxt, _) in itertools.pairwise(path):
            if mv is None or words.deduplicate(cur, mv.i, mv.p) != nxt:
                rep.problems.append(f"invalid certificate step from {words.fmt(cur)}")
        if not target(path[-1][0]):
            rep.problems.append(f"certificate for {words.fmt(w)} ends outside the target")
        if steps != st.max_value:
            rep.problems.append(
                f"certificate for {words.fmt(w)} has {steps} steps, stored max is {st.max_value}"
            )
        rep.certificates_checked += 1
    return rep


def audit_chain(
    store: Store, n_max: int, m: int = 0, samples: int = 500, threads: int = 0
) -> list[AuditReport]:
    """Audit every layer of quantity m up to n_max (full recompute + samples)."""
    start = m + 1 if m > 0 else 1
    out = []
    for n in range(start, n_max + 1):
        if not store.is_complete(n, m):
            raise StoreError(f"layer n={n} m={m} is missing")
        t0 = time.perf_counter()
        rep = recompute_layer(store, n, m, threads)
        srep = sample_layer(store, n, m, samples=samples, seed=n)
        rep.samples_checked = srep.samples_checked
        rep.certificates_checked = srep.certificates_checked
        rep.problems += srep.problems
        log.info(
            "audit n=%d m=%d: %s (%d words recomputed, %d samples, %d certificates, %.1fs)",
            n,
            m,
            "OK" if rep.ok else "FAILED",
            rep.words_recomputed,
            rep.samples_checked,
            rep.certificates_checked,
            time.perf_counter() - t0,
        )
        out.append(rep)
    return out


__all__ = ["AuditReport", "audit_chain", "recompute_layer", "sample_layer"]
