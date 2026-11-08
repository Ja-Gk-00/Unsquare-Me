/*
 * dedupgraph native kernel — binary alphabet.
 *
 * Computes one shard of a layer of the tandem-deduplication DAG:
 *
 *     F(w) = 0                                   if  |w| <= m          (m >= 1, "f_m")
 *     F(w) = 0                                   if  w square-free     (m == 0, "f")
 *     F(w) = 1 + min { F(c) : w --dd--> c }      otherwise
 *
 * Words are canonical: first letter is 0 (complement symmetry).  Every
 * deduplication preserves the first AND last letter, so the children of a
 * canonical word are canonical — no re-canonicalisation is ever needed.  A
 * canonical word of length n is stored at index v in [0, 2^(n-1)), where v is
 * the word read MSB-first (bit n-1 = first letter = 0).
 *
 * Values are stored as (F - base) in 4-bit nibbles (two words per byte, the
 * even index in the low nibble) or bytes.  base is a provable lower bound on
 * F for the layer so the nibble range covers [base, base+15].  If a value does
 * not fit, the kernel returns
 * DD_E_OVERFLOW and the caller re-runs with 8 bits.
 *
 * Square detection is bit-parallel.  For period p,
 *     z = ~(v ^ (v >> p))  restricted to bits [0, n-p)
 * has bit j set iff letter j equals letter j+p (LSB-indexed).  A square with
 * period p whose lower block starts at bit j exists iff bits j..j+p-1 of z are
 * all set; runs of p ones are found with log2(p) shift-and steps.  Inside a
 * maximal run of consecutive square positions (same p) every deletion yields
 * the same child, so only the first position of each run is looked up.
 *
 * Build:  cc -O3 -march=native -fopenmp -fPIC -shared kernel.c -o kernel.so
 */
#include <limits.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#ifdef _OPENMP
#include <omp.h>
#endif
#if defined(__SSE4_2__)
#include <nmmintrin.h>
#endif

#define DD_ABI_VERSION 4
#define DD_MAXV 64  /* histogram width (values 0..63)                   */
#define DD_MAXN 62  /* longest supported word (fits a uint64 with slack)  */
#define DD_NWIT 64  /* extremal witnesses kept per shard                  */

#define DD_OK 0
#define DD_E_OVERFLOW 1
#define DD_E_CANCELLED 2
#define DD_E_PARAMS 3
#define DD_E_INFINITE 4
#define DD_E_NOMEM 5
#define DD_E_RANGE 6 /* a child index fell outside the supplied segment */

#define DD_FLAG_FULLSCAN 1 /* look at every move: exact move/optimal stats */
#define DD_FLAG_SCALAR 2   /* disable the grouped SWAR path (reference / testing) */

#define DD_G 4                /* low bits that vary inside a group */
#define DD_GW (1 << DD_G)     /* words per group                   */

typedef struct {
    const uint8_t *data; /* NULL for a virtual all-zero layer (len <= m)   */
    int32_t base;        /* stored value + base = F                         */
    int32_t bits;        /* 4 or 8 (ignored when data == NULL)              */
    int32_t min_value;   /* exact minimum of F over the layer (for pruning) */
    int32_t _pad;
} dd_layer;

/* A resident slice of a child layer: data[0] holds canonical index `start`
 * (even), `len` indices are available.  Segments are addressed by the move
 * that reads them — period p and position j of the deleted block — so a shard
 * can be computed from exactly the child ranges it needs ("gather" mode). */
typedef struct {
    const uint8_t *data;
    uint64_t start;
    uint64_t len;
} dd_seg;

#define DD_SEGJ 64 /* stride of the segment table: segs[p * DD_SEGJ + j] */

typedef struct {
    int32_t n;               /* word length of the layer being computed      */
    int32_t m;               /* 0: distance to root, >=1: distance to len<=m */
    uint64_t lo, hi;         /* canonical index range [lo, hi), lo even      */
    const dd_layer *layers;  /* layers[l] for l = 0..n-1                     */
    uint8_t *out;            /* output buffer; out[0] holds index lo         */
    int32_t out_bits;        /* 4 or 8                                       */
    int32_t out_base;
    int32_t threads;         /* <= 0: OpenMP default                         */
    int32_t flags;
    volatile int32_t *cancel;    /* optional: set non-zero to abort        */
    volatile uint64_t *progress; /* optional: words finished (atomic add)  */
    uint64_t block;              /* words per scheduling block (even)      */
    const dd_seg *segs;          /* optional segment table (NULL: whole layers) */
} dd_params;

typedef struct {
    uint64_t words;
    uint64_t hist[3][DD_MAXV];       /* [class][F]: 0 = 0^n, 1 = ends in 0, 2 = ends in 1 */
    uint64_t trans[DD_MAXV][DD_MAXV];/* [F(prefix)][F(w)], prefix = w minus last letter */
    uint64_t moves[DD_MAXV];         /* number of distinct move classes (capped)  */
    uint64_t optimal[DD_MAXV];       /* number of optimal move classes (capped)   */
    uint64_t witnesses[DD_NWIT];     /* canonical indices attaining max_value     */
    int32_t n_witnesses;
    int32_t max_value;
    int32_t min_value;
    int32_t has_trans;
    int32_t has_moves;
    int32_t _pad;
    uint64_t bound_violations;       /* #w with F(w) > F(prefix)+1 — must be 0    */
} dd_stats;

/* ------------------------------------------------------------------ ABI */

int32_t dd_abi_version(void) { return DD_ABI_VERSION; }
int64_t dd_sizeof_stats(void) { return (int64_t)sizeof(dd_stats); }
int64_t dd_sizeof_params(void) { return (int64_t)sizeof(dd_params); }
int64_t dd_sizeof_layer(void) { return (int64_t)sizeof(dd_layer); }
int64_t dd_sizeof_seg(void) { return (int64_t)sizeof(dd_seg); }
int32_t dd_max_n(void) { return DD_MAXN; }
int32_t dd_max_threads(void) {
#ifdef _OPENMP
    return omp_get_max_threads();
#else
    return 1;
#endif
}

/* -------------------------------------------------------------- CRC32C */

static uint32_t crc32c_table[256];
static int crc32c_table_ready = 0;

static void crc32c_init_table(void) {
    for (uint32_t i = 0; i < 256; i++) {
        uint32_t c = i;
        for (int k = 0; k < 8; k++) c = (c & 1) ? (c >> 1) ^ 0x82F63B78u : c >> 1;
        crc32c_table[i] = c;
    }
    crc32c_table_ready = 1;
}

uint32_t dd_crc32c(const uint8_t *p, uint64_t n, uint32_t crc) {
    crc = ~crc;
#if defined(__SSE4_2__)
    uint64_t c64 = crc;
    while (n >= 8) {
        uint64_t x;
        memcpy(&x, p, 8);
        c64 = _mm_crc32_u64(c64, x);
        p += 8;
        n -= 8;
    }
    crc = (uint32_t)c64;
    while (n--) crc = _mm_crc32_u8(crc, *p++);
#else
    if (!crc32c_table_ready) crc32c_init_table();
    while (n--) crc = crc32c_table[(crc ^ *p++) & 0xFF] ^ (crc >> 8);
#endif
    return ~crc;
}

/* table variant, exported so tests can cross-check the hardware path */
uint32_t dd_crc32c_portable(const uint8_t *p, uint64_t n, uint32_t crc) {
    if (!crc32c_table_ready) crc32c_init_table();
    crc = ~crc;
    while (n--) crc = crc32c_table[(crc ^ *p++) & 0xFF] ^ (crc >> 8);
    return ~crc;
}

/* ---------------------------------------------------------- the kernel */

typedef struct {
    dd_seg seg[DD_MAXN / 2 + 1][DD_SEGJ]; /* [p][j] */
    int32_t present[DD_MAXN + 1];         /* layer usable as a child */
    int32_t base[DD_MAXN + 1];
    int32_t nib[DD_MAXN + 1];   /* 1: 4-bit, 0: 8-bit */
    int32_t zero[DD_MAXN + 1];  /* 1: virtual all-zero layer */
    int32_t sufmin[DD_MAXN + 2];/* min F over child lengths >= l (and < n) */
} dd_ctx;

static _Thread_local int32_t dd_range_err; /* set by an out-of-segment access */

static inline int32_t lookup(const dd_ctx *C, int cl, int p, int j, uint64_t c) {
    const dd_seg *S = &C->seg[p][j];
    const uint64_t i = c - S->start; /* start is even: nibble parity is kept */
    if (i >= S->len) {
        dd_range_err = 1;
        return 0;
    }
    if (C->nib[cl]) return C->base[cl] + ((S->data[i >> 1] >> ((i & 1u) << 2)) & 15);
    return C->base[cl] + S->data[i];
}

/* Runs of p consecutive ones: bit j of result set iff z_j..z_{j+p-1} all set. */
static inline uint64_t runs_of(uint64_t z, int p) {
    uint64_t r = z;
    int len = 1;
    while (2 * len <= p && r) {
        r &= r >> len;
        len <<= 1;
    }
    if (len < p) r &= r >> (p - len);
    return r;
}

#define INF_VALUE (INT32_MAX / 2)

/*
 * Evaluate one canonical word.  Returns F(w) (INF_VALUE if w is square-free
 * and must reach length <= m).  *moves / *opt receive move-class counts
 * (exact only with fullscan).
 */
static inline int32_t eval_word(const dd_ctx *C, uint64_t v, int n, int m, int fullscan,
                                int32_t *moves_out, int32_t *opt_out) {
    int32_t best = INF_VALUE;
    int32_t moves = 0, opt = 0;
    const int half = n >> 1;
    for (int p = half; p >= 1; --p) { /* short children first */
        const int cl = n - p;
        if (!fullscan && best <= C->sufmin[cl]) break; /* nothing left can improve */
        const uint64_t mask = (1ULL << cl) - 1ULL;
        const uint64_t z = ~(v ^ (v >> p)) & mask;
        uint64_t r = runs_of(z, p);
        if (!r) continue;
        uint64_t s = r & ~(r << 1); /* first position of each run */
        if (C->zero[cl]) {
            const int32_t k = __builtin_popcountll(s);
            moves += k;
            if (best > 0) {
                best = 0;
                opt = k;
            } else {
                opt += k;
            }
            continue;
        }
        do {
            const int j = __builtin_ctzll(s);
            s &= s - 1;
            const uint64_t c = ((v >> (j + p)) << j) | (v & ((1ULL << j) - 1ULL));
            const int32_t d = lookup(C, cl, p, j, c);
            ++moves;
            if (d < best) {
                best = d;
                opt = 1;
            } else if (d == best) {
                ++opt;
            }
        } while (s);
    }
    *moves_out = moves;
    *opt_out = opt;
    if (best == INF_VALUE) return (m == 0) ? 0 : INF_VALUE;
    return best + 1;
}

static inline int cap(int32_t x) { return x < 0 ? 0 : (x >= DD_MAXV ? DD_MAXV - 1 : x); }

static int cmp_u64(const void *a, const void *b);

/* keep the DD_NWIT smallest indices of the union (deterministic under any schedule) */
static void merge_witnesses(dd_stats *dst, const dd_stats *src) {
    uint64_t buf[2 * DD_NWIT];
    int k = 0;
    for (int i = 0; i < dst->n_witnesses; i++) buf[k++] = dst->witnesses[i];
    for (int i = 0; i < src->n_witnesses; i++) buf[k++] = src->witnesses[i];
    qsort(buf, (size_t)k, sizeof(uint64_t), cmp_u64);
    dst->n_witnesses = k < DD_NWIT ? k : DD_NWIT;
    memcpy(dst->witnesses, buf, (size_t)dst->n_witnesses * sizeof(uint64_t));
}

static void stats_merge(dd_stats *dst, const dd_stats *src) {
    dst->words += src->words;
    for (int c = 0; c < 3; c++)
        for (int i = 0; i < DD_MAXV; i++) dst->hist[c][i] += src->hist[c][i];
    for (int i = 0; i < DD_MAXV; i++) {
        for (int j = 0; j < DD_MAXV; j++) dst->trans[i][j] += src->trans[i][j];
        dst->moves[i] += src->moves[i];
        dst->optimal[i] += src->optimal[i];
    }
    dst->bound_violations += src->bound_violations;
    if (src->words) {
        if (src->min_value < dst->min_value) dst->min_value = src->min_value;
        if (src->max_value > dst->max_value) {
            dst->max_value = src->max_value;
            dst->n_witnesses = 0;
        }
        if (src->max_value == dst->max_value) merge_witnesses(dst, src);
    }
}

static int cmp_u64(const void *a, const void *b) {
    uint64_t x = *(const uint64_t *)a, y = *(const uint64_t *)b;
    return (x > y) - (x < y);
}

/* Record one finished word in the thread-local statistics. */
static inline int32_t record(dd_stats *T, const dd_ctx *C, int n, int have_prefix, int fullscan,
                             uint64_t v, int32_t f, int32_t mv, int32_t op, int32_t out_base,
                             int32_t out_max) {
    if (f >= INF_VALUE) return DD_E_INFINITE;
    if (f < out_base || f > out_max) return DD_E_OVERFLOW;
    const int cls = (v == 0) ? 0 : ((v & 1u) ? 2 : 1);
    T->hist[cls][cap(f)]++;
    if (have_prefix) {
        const int32_t fp = C->zero[n - 1] ? 0 : lookup(C, n - 1, 1, 0, v >> 1);
        T->trans[cap(fp)][cap(f)]++;
        if (f > fp + 1) T->bound_violations++;
    }
    if (fullscan) {
        T->moves[cap(mv)]++;
        T->optimal[cap(op)]++;
    }
    if (f < T->min_value) T->min_value = f;
    if (f > T->max_value) {
        T->max_value = f;
        T->n_witnesses = 0;
    }
    if (f == T->max_value && T->n_witnesses < DD_NWIT) T->witnesses[T->n_witnesses++] = v;
    return DD_OK;
}

/* ------------------------------------------------ grouped (SWAR) evaluation
 *
 * The 16 canonical words H|L (L = 0..15, H a multiple of 16) share every bit
 * above bit DD_G = 4.  A square whose lower block starts at bit j >= 4 depends
 * only on H and is present in all 16 words; its 16 children are the
 * consecutive indices C_H + L, i.e. one aligned 8-byte load of nibbles.  Their
 * values are folded into per-word minima with SIMD-within-a-register byte
 * arithmetic.  Only squares starting in the low 4 bits are handled per word:
 *   p <  4 : generic bit-parallel detection, restricted to the low window;
 *   p >= 4 : the low squares form one interval [4-u, 4+t-p] where t = run of
 *            equal pairs starting at bit 4 (shared) and u = leading run of
 *            equal pairs in the low nibble (table lookup) — O(1) per word.
 * Move classes are kept identical to the scalar kernel: a low run that
 * continues into a shared run at bit 4 is the same class and is not recounted.
 */
#define LO8 0x0F0F0F0F0F0F0F0FULL
#define ONES8 0x0101010101010101ULL
#define HI8 0x8080808080808080ULL
#define INF8 0x7F7F7F7F7F7F7F7FULL
#define DD_MAXSH 1024
#define DD_MAXLOW 64

static const int8_t LEAD1[16] = {0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 3, 4};

/* bytewise unsigned min, all bytes < 128 */
static inline uint64_t bmin8(uint64_t a, uint64_t b) {
    const uint64_t ge = ((a | HI8) - b) & HI8; /* bit 7 set where a >= b */
    const uint64_t mask = (ge >> 7) * 0xFFu;
    return (b & mask) | (a & ~mask);
}

/* 1 in every byte where a == b (bytes < 128) */
static inline uint64_t beq8(uint64_t a, uint64_t b) {
    const uint64_t x = a ^ b;
    const uint64_t nonzero = ((x | HI8) - ONES8) & HI8;
    return (~nonzero & HI8) >> 7;
}

static inline uint64_t child_of(uint64_t v, int j, int p) {
    return ((v >> (j + p)) << j) | (v & ((1ULL << j) - 1ULL));
}

static void eval_group(const dd_ctx *C, uint64_t H, int n, int m, int fullscan, int32_t f[DD_GW],
                       int32_t mv[DD_GW], int32_t op[DD_GW]) {
    const int half = n >> 1;
    uint64_t acc_e = INF8, acc_o = INF8;
    uint64_t sv_e[DD_MAXSH], sv_o[DD_MAXSH];
    int ns = 0, shared_moves = 0;
    int32_t tval[DD_MAXN / 2 + 2];
    uint8_t sqg[DD_MAXN / 2 + 2];

    for (int p = 1; p <= half; p++) {
        const int cl = n - p;
        const uint64_t z = ~(H ^ (H >> p)) & ((1ULL << cl) - 1ULL);
        const uint64_t r = runs_of(z, p);
        const uint64_t rH = r & ~(uint64_t)(DD_GW - 1);
        tval[p] = __builtin_ctzll(~(z >> DD_G));
        sqg[p] = (uint8_t)((rH >> DD_G) & 1u);
        uint64_t s = rH & ~(rH << 1);
        while (s) {
            const int j = __builtin_ctzll(s);
            s &= s - 1;
            uint64_t ve = 0, vo = 0;
            if (!C->zero[cl]) {
                const uint64_t c = child_of(H, j, p);
                uint64_t X = 0;
                const dd_seg *Sg = &C->seg[p][j];
                const uint64_t i = c - Sg->start;
                if (i + DD_GW > Sg->len) dd_range_err = 1;
                else memcpy(&X, Sg->data + (i >> 1), 8);
                const uint64_t b = (uint64_t)C->base[cl] * ONES8;
                ve = (X & LO8) + b;
                vo = ((X >> 4) & LO8) + b;
            }
            acc_e = bmin8(acc_e, ve);
            acc_o = bmin8(acc_o, vo);
            if (ns < DD_MAXSH) {
                sv_e[ns] = ve;
                sv_o[ns] = vo;
                ns++;
            }
            shared_moves++;
        }
    }

    /* periods p >= 4 whose low interval can be non-empty for some word */
    int plist[DD_MAXN / 2 + 2], tlist[DD_MAXN / 2 + 2], hlist[DD_MAXN / 2 + 2], np_ = 0;
    for (int p = DD_G; p <= half; p++) {
        if (sqg[p] || p - tval[p] > DD_G) continue;
        plist[np_] = p;
        tlist[np_] = tval[p];
        hlist[np_] = (int)((H >> p) & 15u);
        np_++;
    }

    int32_t best[DD_GW];
    int32_t lowv[DD_GW][DD_MAXLOW];
    int nl[DD_GW];
    const int psmall = half < DD_G - 1 ? half : DD_G - 1;
    for (int L = 0; L < DD_GW; L++) {
        const uint64_t v = H | (uint64_t)L;
        const uint64_t lane = (L & 1) ? acc_o : acc_e;
        int32_t b = (int32_t)((lane >> (8 * (L >> 1))) & 0xFFu);
        if (b == 0x7F) b = INF_VALUE;
        int k = 0;
        for (int p = 1; p <= psmall; p++) {
            const int cl = n - p;
            const uint64_t z = ~(v ^ (v >> p)) & ((1ULL << cl) - 1ULL);
            const uint64_t r = runs_of(z, p);
            const uint64_t rL = r & (DD_GW - 1);
            if (!rL) continue;
            uint64_t s = rL & ~(rL << 1);
            if (((rL >> (DD_G - 1)) & 1u) && ((r >> DD_G) & 1u))
                s &= ~(1ULL << (63 - __builtin_clzll(s))); /* merges with the shared class */
            while (s) {
                const int j = __builtin_ctzll(s);
                s &= s - 1;
                const int32_t d = C->zero[cl] ? 0 : lookup(C, cl, p, j, child_of(v, j, p));
                if (d < b) b = d;
                if (k < DD_MAXLOW) lowv[L][k++] = d;
            }
        }
        for (int q = 0; q < np_; q++) {
            /* (periods with a shared square at bit 4 were dropped: low squares join it) */
            const int p = plist[q], t = tlist[q];
            const int u = LEAD1[(~(L ^ hlist[q])) & 15];
            if (u + t < p) continue;
            const int cl = n - p;
            const int32_t d =
                C->zero[cl] ? 0 : lookup(C, cl, p, DD_G - u, child_of(v, DD_G - u, p));
            if (d < b) b = d;
            if (k < DD_MAXLOW) lowv[L][k++] = d;
        }
        best[L] = b;
        nl[L] = k;
        mv[L] = shared_moves + k;
        f[L] = (b >= INF_VALUE) ? ((m == 0) ? 0 : INF_VALUE) : b + 1;
    }

    if (!fullscan) {
        for (int L = 0; L < DD_GW; L++) op[L] = 0;
        return;
    }
    /* optimal-move counts: shared moves via SWAR equality, low moves per word */
    uint64_t be = 0, bo = 0;
    for (int L = 0; L < DD_GW; L++) {
        const uint64_t b8 = best[L] >= INF_VALUE ? 0xFFu : (uint64_t)best[L];
        if (L & 1) bo |= b8 << (8 * (L >> 1));
        else be |= b8 << (8 * (L >> 1));
    }
    uint64_t ce = 0, co = 0;
    for (int i = 0; i < ns; i++) {
        ce += beq8(sv_e[i], be & ~HI8) & ~((be & HI8) >> 7);
        co += beq8(sv_o[i], bo & ~HI8) & ~((bo & HI8) >> 7);
    }
    for (int L = 0; L < DD_GW; L++) {
        int cnt = (int)((((L & 1) ? co : ce) >> (8 * (L >> 1))) & 0xFFu);
        for (int i = 0; i < nl[L]; i++) cnt += lowv[L][i] == best[L];
        op[L] = best[L] >= INF_VALUE ? 0 : cnt;
    }
}

/* Validate parameters and build the lookup context (layers, segment table, pruning
 * bounds).  Shared by the compute kernel and the statistics pass. */
static int32_t ctx_init(const dd_params *P, dd_ctx *Cp, int *have_prefix) {
    if (!P || !P->layers) return DD_E_PARAMS;
    const int n = P->n, m = P->m;
    if (n < 1 || n > DD_MAXN || m < 0 || (m > 0 && n <= m)) return DD_E_PARAMS;
    if (P->out_bits != 4 && P->out_bits != 8) return DD_E_PARAMS;
    const uint64_t total = 1ULL << (n - 1);
    if (P->lo > P->hi || P->hi > total || (P->lo & 1u)) return DD_E_PARAMS;
    for (int l = 1; l < n; l++) {
        const dd_layer *L = &P->layers[l];
        const int virt = (m > 0 && l <= m);
        Cp->zero[l] = virt;
        if (!virt && l >= n - n / 2) {
            if ((L->bits != 4 && L->bits != 8) || (!P->segs && !L->data)) {
                return DD_E_PARAMS;
            }
            Cp->present[l] = 1;
            Cp->base[l] = L->base;
            Cp->nib[l] = (L->bits == 4);
        }
    }
    /* segment table: either supplied (gather mode) or whole resident layers */
    for (int p = 1; p <= n / 2; p++) {
        const int cl = n - p;
        if (Cp->zero[cl]) continue;
        for (int j = 0; j <= n - 2 * p; j++) {
            dd_seg sg;
            if (P->segs) {
                sg = P->segs[p * DD_SEGJ + j];
                if ((sg.len && !sg.data) || (sg.start & 1u)) {
                    return DD_E_PARAMS;
                }
            } else {
                sg.data = P->layers[cl].data;
                sg.start = 0;
                sg.len = 1ULL << (cl - 1);
            }
            Cp->seg[p][j] = sg;
        }
    }
    Cp->sufmin[n] = INF_VALUE;
    for (int l = n - 1; l >= 1; l--) {
        const int32_t mv = Cp->zero[l] ? 0 : (Cp->present[l] ? P->layers[l].min_value : INF_VALUE);
        Cp->sufmin[l] = mv < Cp->sufmin[l + 1] ? mv : Cp->sufmin[l + 1];
    }
    /* prefix layer (length n-1) for transition statistics */
    *have_prefix = (n >= 2) && (Cp->zero[n - 1] || Cp->present[n - 1]);
    return DD_OK;

}

int32_t dd_compute_binary(const dd_params *P, dd_stats *S) {
    if (!P || !S || !P->out) return DD_E_PARAMS;
    const int n = P->n, m = P->m;

    dd_ctx *Cp = (dd_ctx *)calloc(1, sizeof(dd_ctx));
    if (!Cp) return DD_E_NOMEM;
    int have_prefix = 0;
    const int32_t rc0 = ctx_init(P, Cp, &have_prefix);
    if (rc0 != DD_OK) {
        free(Cp);
        return rc0;
    }

    const int fullscan = (P->flags & DD_FLAG_FULLSCAN) != 0;
    const int nib_out = (P->out_bits == 4);
    const int32_t out_base = P->out_base;
    const int32_t out_max = out_base + (nib_out ? 15 : 254);
    uint64_t block = P->block ? P->block : (1ULL << 14);
    if (block & 1u) block++;
    const uint64_t span = P->hi - P->lo;
    const int64_t nblocks = (int64_t)((span + block - 1) / block);

    /* the grouped (SWAR) path needs 4-bit output and 4-bit (or virtual) children */
    int use_group = !(P->flags & DD_FLAG_SCALAR) && nib_out && n >= 12;
    for (int l = n - n / 2; l < n && use_group; l++)
        if (!Cp->zero[l] && !Cp->nib[l]) use_group = 0;

    memset(S, 0, sizeof *S);
    S->min_value = INT32_MAX;
    S->max_value = -1;
    S->has_trans = have_prefix;
    S->has_moves = fullscan;

    int32_t err = DD_OK;
#ifdef _OPENMP
    const int nthreads = P->threads > 0 ? P->threads : omp_get_max_threads();
#pragma omp parallel num_threads(nthreads) shared(err)
#endif
    {
        dd_stats *T = (dd_stats *)calloc(1, sizeof(dd_stats));
        if (!T) {
#ifdef _OPENMP
#pragma omp atomic write
#endif
            err = DD_E_NOMEM;
        } else {
            T->min_value = INT32_MAX;
            T->max_value = -1;
        }
#ifdef _OPENMP
#pragma omp for schedule(dynamic, 1)
#endif
        for (int64_t b = 0; b < nblocks; b++) {
            int32_t e;
#ifdef _OPENMP
#pragma omp atomic read
#endif
            e = err;
            if (e != DD_OK || !T) continue;
            if (P->cancel && *P->cancel) {
#ifdef _OPENMP
#pragma omp atomic write
#endif
                err = DD_E_CANCELLED;
                continue;
            }
            const uint64_t v0 = P->lo + (uint64_t)b * block;
            const uint64_t v1 = (v0 + block < P->hi) ? v0 + block : P->hi;
            int32_t local_err = DD_OK;
            dd_range_err = 0;
            uint64_t v = v0;
            while (v < v1 && local_err == DD_OK) {
                if (use_group && (v & (DD_GW - 1)) == 0 && v + DD_GW <= v1) {
                    int32_t fg[DD_GW], mg[DD_GW], og[DD_GW];
                    eval_group(Cp, v, n, m, fullscan, fg, mg, og);
                    if (dd_range_err) {
                        local_err = DD_E_RANGE;
                        break;
                    }
                    uint64_t packed = 0;
                    for (int L = 0; L < DD_GW && local_err == DD_OK; L++) {
                        local_err = record(T, Cp, n, have_prefix, fullscan, v + L, fg[L], mg[L],
                                           og[L], out_base, out_max);
                        packed |= (uint64_t)(uint8_t)(fg[L] - out_base) << (4 * L);
                    }
                    if (local_err == DD_OK) memcpy(&P->out[(v - P->lo) >> 1], &packed, 8);
                    v += DD_GW;
                    continue;
                }
                int32_t mv, op;
                const int32_t f = eval_word(Cp, v, n, m, fullscan, &mv, &op);
                if (dd_range_err) {
                    local_err = DD_E_RANGE;
                    break;
                }
                local_err = record(T, Cp, n, have_prefix, fullscan, v, f, mv, op, out_base,
                                   out_max);
                if (local_err != DD_OK) break;
                const uint64_t off = v - P->lo;
                const uint8_t sv = (uint8_t)(f - out_base);
                if (nib_out) {
                    uint8_t *byte = &P->out[off >> 1];
                    if ((off & 1u) == 0) *byte = sv;
                    else *byte = (uint8_t)(*byte | (sv << 4));
                } else {
                    P->out[off] = sv;
                }
                v++;
            }
            if (local_err == DD_OK && dd_range_err) local_err = DD_E_RANGE;
            if (local_err != DD_OK) {
#ifdef _OPENMP
#pragma omp atomic write
#endif
                err = local_err;
            } else {
                T->words += v1 - v0;
                if (P->progress) {
#ifdef _OPENMP
#pragma omp atomic update
#endif
                    *P->progress += v1 - v0;
                }
            }
        }
        if (T) {
#ifdef _OPENMP
#pragma omp critical(dd_merge)
#endif
            stats_merge(S, T);
            free(T);
        }
    }
    free(Cp);
    if (err != DD_OK) return err;
    if (S->words == 0) {
        S->min_value = 0;
        S->max_value = 0;
    }
    /* deterministic witness order regardless of thread scheduling */
    qsort(S->witnesses, (size_t)S->n_witnesses, sizeof(uint64_t), cmp_u64);
    return DD_OK;
}

/* Statistics of an already computed shard (e.g. by the OpenCL kernel): class
 * histograms, prefix transitions, min/max, witnesses and the F(ua) <= F(u)+1
 * self-check, exactly as dd_compute_binary records them.  ``P->out`` holds the
 * packed values of [lo, hi); move statistics are left empty (has_moves = 0). */
int32_t dd_stats_from_values(const dd_params *P, dd_stats *S) {
    if (!P || !S || !P->out) return DD_E_PARAMS;
    dd_ctx *Cp = (dd_ctx *)calloc(1, sizeof(dd_ctx));
    if (!Cp) return DD_E_NOMEM;
    int have_prefix = 0;
    const int32_t rc0 = ctx_init(P, Cp, &have_prefix);
    if (rc0 != DD_OK) {
        free(Cp);
        return rc0;
    }
    const int n = P->n;
    const int nib = (P->out_bits == 4);
    const int32_t out_base = P->out_base;
    const int32_t out_max = out_base + (nib ? 15 : 254);
    memset(S, 0, sizeof *S);
    S->min_value = INT32_MAX;
    S->max_value = -1;
    S->has_trans = have_prefix;
    const uint64_t block = 1ULL << 16;
    const int64_t nblocks = (int64_t)((P->hi - P->lo + block - 1) / block);
    int32_t err = DD_OK;
#ifdef _OPENMP
    const int nthreads = P->threads > 0 ? P->threads : omp_get_max_threads();
#pragma omp parallel num_threads(nthreads) shared(err)
#endif
    {
        dd_stats *T = (dd_stats *)calloc(1, sizeof(dd_stats));
        if (T) {
            T->min_value = INT32_MAX;
            T->max_value = -1;
        }
#ifdef _OPENMP
#pragma omp for schedule(dynamic, 1)
#endif
        for (int64_t b = 0; b < nblocks; b++) {
            if (!T) continue;
            const uint64_t v0 = P->lo + (uint64_t)b * block;
            const uint64_t v1 = (v0 + block < P->hi) ? v0 + block : P->hi;
            int32_t local_err = DD_OK;
            dd_range_err = 0;
            for (uint64_t v = v0; v < v1 && local_err == DD_OK; v++) {
                const uint64_t off = v - P->lo;
                const int32_t raw = nib ? (P->out[off >> 1] >> ((off & 1u) << 2)) & 15
                                        : P->out[off];
                local_err = record(T, Cp, n, have_prefix, 0, v, out_base + raw, 0, 0, out_base,
                                   out_max);
            }
            if (local_err == DD_OK && dd_range_err) local_err = DD_E_RANGE;
            if (local_err != DD_OK) {
#ifdef _OPENMP
#pragma omp atomic write
#endif
                err = local_err;
            } else {
                T->words += v1 - v0;
            }
        }
        if (T) {
#ifdef _OPENMP
#pragma omp critical(dd_merge2)
#endif
            stats_merge(S, T);
            free(T);
        } else {
#ifdef _OPENMP
#pragma omp atomic write
#endif
            err = DD_E_NOMEM;
        }
    }
    free(Cp);
    if (err != DD_OK) return err;
    if (S->words == 0) {
        S->min_value = 0;
        S->max_value = 0;
    }
    qsort(S->witnesses, (size_t)S->n_witnesses, sizeof(uint64_t), cmp_u64);
    return DD_OK;
}

/* ---------------------------------------------------- bulk helpers */

/* Histogram of a stored nibble/byte layer slice: hist[value - base] counts. */
int32_t dd_histogram(const uint8_t *data, uint64_t count, int32_t bits, uint64_t *hist256,
                     int32_t threads) {
    if (!data || !hist256 || (bits != 4 && bits != 8)) return DD_E_PARAMS;
    memset(hist256, 0, 256 * sizeof(uint64_t));
#ifdef _OPENMP
    const int nthreads = threads > 0 ? threads : omp_get_max_threads();
#pragma omp parallel num_threads(nthreads)
#endif
    {
        uint64_t h[256];
        memset(h, 0, sizeof h);
#ifdef _OPENMP
#pragma omp for schedule(static)
#endif
        for (int64_t i = 0; i < (int64_t)count; i++) {
            const uint64_t u = (uint64_t)i;
            const uint8_t x = (bits == 4) ? (uint8_t)((data[u >> 1] >> ((u & 1u) << 2)) & 15)
                                          : data[u];
            h[x]++;
        }
#ifdef _OPENMP
#pragma omp critical(dd_hist)
#endif
        for (int k = 0; k < 256; k++) hist256[k] += h[k];
    }
    return DD_OK;
}

/* Collect up to `cap` canonical indices in [lo,hi) whose stored value == raw. */
int64_t dd_find_value(const uint8_t *data, uint64_t lo, uint64_t hi, int32_t bits, int32_t raw,
                      uint64_t *out, int64_t cap_) {
    int64_t k = 0;
    for (uint64_t i = lo; i < hi && k < cap_; i++) {
        const int32_t x =
            (bits == 4) ? (int32_t)((data[i >> 1] >> ((i & 1u) << 2)) & 15) : (int32_t)data[i];
        if (x == raw) out[k++] = i;
    }
    return k;
}
