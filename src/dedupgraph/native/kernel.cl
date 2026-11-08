/*
 * dedupgraph OpenCL kernel — binary alphabet, grouped evaluation.
 *
 * One work-item evaluates the 16 canonical words H|0 .. H|15 exactly like the
 * grouped (v2) path of kernel.c: squares in the shared high bits are detected
 * once and their 16 children are one 8-byte nibble load; squares touching the
 * low 4 bits are handled per word.  Child values are read through the same
 * segment table (period p, deletion position j) as the CPU kernel, so gather
 * mode (per-shard child ranges) works unchanged on the GPU.
 *
 * Outputs: packed values (4-bit) and per-work-group histograms of move classes
 * and optimal move classes.  All other statistics are derived on the host from
 * the values (dd_stats_from_values), identical to the CPU path by construction.
 *
 * Error flags (atomic_or into err[0]): 1 = value overflow, 2 = child index
 * outside its segment, 4 = no move from a word longer than m.
 */
#define G 4
#define GW 16
#define SEGJ 64
#define INFV 1000000
#define LO8 0x0F0F0F0F0F0F0F0FUL
#define ONES8 0x0101010101010101UL
#define HI8 0x8080808080808080UL
#define INF8 0x7F7F7F7F7F7F7F7FUL
#define MAXP 32
#define CAP 63

typedef struct {
    ulong off;   /* byte offset of the segment inside its arena */
    ulong start; /* first canonical index (even) */
    ulong len;   /* number of indices */
    int arena;
    int pad;
} seg_t;

#define ARENAS                                                                       \
    __global const uchar *A0, __global const uchar *A1, __global const uchar *A2, \
        __global const uchar *A3
#define ARGS A0, A1, A2, A3

inline __global const uchar *arena_of(int a, ARENAS) {
    return a == 0 ? A0 : (a == 1 ? A1 : (a == 2 ? A2 : A3));
}

inline int ctz64(ulong x) { return 63 - (int)clz(x & (~x + 1UL)); }

inline ulong runs_of(ulong z, int p) {
    ulong r = z;
    int len = 1;
    while (2 * len <= p && r) {
        r &= r >> len;
        len <<= 1;
    }
    if (len < p) r &= r >> (p - len);
    return r;
}

inline ulong child_of(ulong v, int j, int p) {
    return ((v >> (j + p)) << j) | (v & ((1UL << j) - 1UL));
}

inline int lookup(__global const seg_t *segs, __global const int *base, int cl, int p, int j,
                  ulong c, ARENAS, __global int *err) {
    __global const seg_t *S = &segs[p * SEGJ + j];
    const ulong i = c - S->start;
    if (i >= S->len) {
        atomic_or(err, 2);
        return 0;
    }
    __global const uchar *d = arena_of(S->arena, ARGS) + S->off;
    return base[cl] + ((d[i >> 1] >> ((i & 1UL) << 2)) & 15);
}

inline ulong load16(__global const seg_t *segs, int p, int j, ulong c, ARENAS,
                    __global int *err) {
    __global const seg_t *S = &segs[p * SEGJ + j];
    const ulong i = c - S->start;
    if (i + GW > S->len) {
        atomic_or(err, 2);
        return 0;
    }
    __global const uchar *d = arena_of(S->arena, ARGS) + S->off + (i >> 1);
    return as_ulong(vload8(0, d));
}

inline ulong bmin8(ulong a, ulong b) {
    const ulong ge = ((a | HI8) - b) & HI8;
    const ulong mask = (ge >> 7) * 0xFFUL;
    return (b & mask) | (a & ~mask);
}

inline ulong beq8(ulong a, ulong b) {
    const ulong x = a ^ b;
    const ulong nz = ((x | HI8) - ONES8) & HI8;
    return (~nz & HI8) >> 7;
}

__constant char LEAD1[16] = {0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 3, 4};

__kernel void dd_group(const int n, const int m, const ulong lo, const ulong ngroups,
                       const int fullscan, const int out_base, __global const seg_t *segs,
                       __global const int *base, __global const int *zero, ARENAS,
                       __global uchar *out, __global int *err, __global uint *hmoves,
                       __global uint *hopt) {
    __local uint lmv[64], lop[64];
    const int lid = (int)get_local_id(0);
    for (int k = lid; k < 64; k += (int)get_local_size(0)) {
        lmv[k] = 0;
        lop[k] = 0;
    }
    barrier(CLK_LOCAL_MEM_FENCE);

    const ulong gid = get_global_id(0);
    if (gid < ngroups) {
        const ulong H = lo + gid * GW;
        const int hp = n >> 1;
        ulong acc_e = INF8, acc_o = INF8;
        int shared_moves = 0;
        int tval[MAXP];
        int sqg[MAXP];

        /* ---- pass 0: shared squares (bits >= 4), minima per lane ---- */
        for (int p = 1; p <= hp; p++) {
            const int cl = n - p;
            const ulong z = ~(H ^ (H >> p)) & ((1UL << cl) - 1UL);
            const ulong r = runs_of(z, p);
            const ulong rH = r & ~(ulong)(GW - 1);
            tval[p] = ctz64(~(z >> G));
            sqg[p] = (int)((rH >> G) & 1UL);
            ulong s = rH & ~(rH << 1);
            while (s) {
                const int j = ctz64(s);
                s &= s - 1;
                ulong ve = 0, vo = 0;
                if (!zero[cl]) {
                    const ulong X = load16(segs, p, j, child_of(H, j, p), ARGS, err);
                    const ulong b = (ulong)base[cl] * ONES8;
                    ve = (X & LO8) + b;
                    vo = ((X >> 4) & LO8) + b;
                }
                acc_e = bmin8(acc_e, ve);
                acc_o = bmin8(acc_o, vo);
                shared_moves++;
            }
        }
        int plist[MAXP], tlist[MAXP], hlist[MAXP], np_ = 0;
        for (int p = G; p <= hp; p++) {
            if (sqg[p] || p - tval[p] > G) continue;
            plist[np_] = p;
            tlist[np_] = tval[p];
            hlist[np_] = (int)((H >> p) & 15UL);
            np_++;
        }
        const int psmall = hp < G - 1 ? hp : G - 1;

        /* ---- per word: low squares ---- */
        int best[GW], nmv[GW];
        for (int L = 0; L < GW; L++) {
            const ulong v = H | (ulong)L;
            const ulong lane = (L & 1) ? acc_o : acc_e;
            int b = (int)((lane >> (8 * (L >> 1))) & 0xFFUL);
            if (b == 0x7F) b = INFV;
            int k = 0;
            for (int p = 1; p <= psmall; p++) {
                const int cl = n - p;
                const ulong z = ~(v ^ (v >> p)) & ((1UL << cl) - 1UL);
                const ulong r = runs_of(z, p);
                const ulong rL = r & (ulong)(GW - 1);
                if (!rL) continue;
                ulong s = rL & ~(rL << 1);
                if (((rL >> (G - 1)) & 1UL) && ((r >> G) & 1UL))
                    s &= ~(1UL << (63 - (int)clz(s)));
                while (s) {
                    const int j = ctz64(s);
                    s &= s - 1;
                    const int d = zero[cl] ? 0
                                           : lookup(segs, base, cl, p, j, child_of(v, j, p), ARGS,
                                                    err);
                    b = min(b, d);
                    k++;
                }
            }
            for (int q = 0; q < np_; q++) {
                const int p = plist[q], t = tlist[q];
                const int u = LEAD1[(~(L ^ hlist[q])) & 15];
                if (u + t < p) continue;
                const int cl = n - p;
                const int d = zero[cl] ? 0
                                       : lookup(segs, base, cl, p, G - u, child_of(v, G - u, p),
                                                ARGS, err);
                b = min(b, d);
                k++;
            }
            best[L] = b;
            nmv[L] = shared_moves + k;
        }

        /* ---- values ---- */
        ulong packed = 0;
        for (int L = 0; L < GW; L++) {
            int f;
            if (best[L] >= INFV) {
                if (m > 0) atomic_or(err, 4);
                f = 0;
            } else {
                f = best[L] + 1;
            }
            const int raw = f - out_base;
            if (raw < 0 || raw > 15) atomic_or(err, 1);
            packed |= (ulong)(raw & 15) << (4 * L);
        }
        vstore8(as_uchar8(packed), 0, out + ((H - lo) >> 1));

        /* ---- pass 1 (fullscan): count optimal move classes ---- */
        if (fullscan) {
            ulong be = 0, bo = 0;
            for (int L = 0; L < GW; L++) {
                const ulong b8 = best[L] >= INFV ? 0xFFUL : (ulong)best[L];
                if (L & 1) bo |= b8 << (8 * (L >> 1));
                else be |= b8 << (8 * (L >> 1));
            }
            ulong ce = 0, co = 0;
            for (int p = 1; p <= hp; p++) {
                const int cl = n - p;
                const ulong z = ~(H ^ (H >> p)) & ((1UL << cl) - 1UL);
                const ulong r = runs_of(z, p);
                const ulong rH = r & ~(ulong)(GW - 1);
                ulong s = rH & ~(rH << 1);
                while (s) {
                    const int j = ctz64(s);
                    s &= s - 1;
                    ulong ve = 0, vo = 0;
                    if (!zero[cl]) {
                        const ulong X = load16(segs, p, j, child_of(H, j, p), ARGS, err);
                        const ulong b = (ulong)base[cl] * ONES8;
                        ve = (X & LO8) + b;
                        vo = ((X >> 4) & LO8) + b;
                    }
                    ce += beq8(ve, be & ~HI8) & ~((be & HI8) >> 7);
                    co += beq8(vo, bo & ~HI8) & ~((bo & HI8) >> 7);
                }
            }
            for (int L = 0; L < GW; L++) {
                const ulong v = H | (ulong)L;
                int cnt = (int)((((L & 1) ? co : ce) >> (8 * (L >> 1))) & 0xFFUL);
                for (int p = 1; p <= psmall; p++) {
                    const int cl = n - p;
                    const ulong z = ~(v ^ (v >> p)) & ((1UL << cl) - 1UL);
                    const ulong r = runs_of(z, p);
                    const ulong rL = r & (ulong)(GW - 1);
                    if (!rL) continue;
                    ulong s = rL & ~(rL << 1);
                    if (((rL >> (G - 1)) & 1UL) && ((r >> G) & 1UL))
                        s &= ~(1UL << (63 - (int)clz(s)));
                    while (s) {
                        const int j = ctz64(s);
                        s &= s - 1;
                        const int d = zero[cl] ? 0
                                               : lookup(segs, base, cl, p, j, child_of(v, j, p),
                                                        ARGS, err);
                        cnt += d == best[L];
                    }
                }
                for (int q = 0; q < np_; q++) {
                    const int p = plist[q], t = tlist[q];
                    const int u = LEAD1[(~(L ^ hlist[q])) & 15];
                    if (u + t < p) continue;
                    const int cl = n - p;
                    const int d = zero[cl] ? 0
                                           : lookup(segs, base, cl, p, G - u,
                                                    child_of(v, G - u, p), ARGS, err);
                    cnt += d == best[L];
                }
                if (best[L] >= INFV) cnt = 0;
                atomic_inc(&lmv[min(nmv[L], CAP)]);
                atomic_inc(&lop[min(cnt, CAP)]);
            }
        }
    }
    barrier(CLK_LOCAL_MEM_FENCE);
    const ulong grp = get_group_id(0);
    for (int k = lid; k < 64; k += (int)get_local_size(0)) {
        hmoves[grp * 64 + k] = lmv[k];
        hopt[grp * 64 + k] = lop[k];
    }
}
