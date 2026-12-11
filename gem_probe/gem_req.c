/* gem_req 0.9.1: read-only. One log line per Blood Gem the game makes. Changes nothing.
 *
 * Hooks the wrapper of the gem roll (ELF 0x1a87e20 + 0x400000 = BN 0x1e87e20) and logs, after the roll:
 *   gem_req: DROP #n frame F row R mask M effects a b c ...
 * R = GemGenParam row (item id - 1000000), M = the shape mask the roll chose (+0x10), effects = GemeffectParam ids.
 * The gen call (before the roll) adds: gen <rdx desc int> <rcx desc int> <r9>.
 * New gem objects (the game's gem table at BN 0x593e990) are logged once with their first 0x38 bytes:
 *   gem_req: OBJ idx I item X bytes ...   (the shape of a gem may be stored there)
 * Calls with no item (item id -1, the game's load-time calls) are not counted or logged.
 * Use it with drop_rate cap/cap_min = 0; get gems one at a time and write down each one's shape.
 *
 * 0.9.1: on_roll only saves the six register values now (no api->read, no pointer chasing at the roll's entry): 0.9 read
 * memory there on every roll and lost every DROP line, 0.8 (which stopped doing that after 60 calls) did not. The memory
 * the registers point to (rsi = rng state, rcx, r8) is read later, from on_frame, once per DROP.
 */
#include "bbhost_plugin.h"

#include <stdint.h>
#include <string.h>

static const BbHostApi* api;
static unsigned g_frame, g_n;
static int32_t g_gen_a, g_gen_b, g_gen_r9;
static uint64_t g_gem_vtable;
#define TABLE_N 4096
#define OBJ_BYTES 0x40
#define OBJ_MIN 0x38
static uint64_t g_ptr[TABLE_N];
static uint8_t g_seen[TABLE_N];
static int g_baseline, g_window;
/* 0.5 and 0.6 lost every DROP line, 0.4 did not. The hook callbacks (on_wrap, on_gen) are kept as small as 0.4's and
 * aligned to a 16-byte stack on entry; the big dumps are only copied to static queues there and printed from on_frame. */
#define HOOK_FN __attribute__((force_align_arg_pointer))
static char g_hl[0x80 * 3 + 1];
/* the roll's own arguments (0.8): six registers and what each points to, printed from on_frame */
typedef struct { unsigned seq; uint64_t reg[6]; } RollCall;
static RollCall g_ring[8]; /* the last 8 roll calls; the last 3 are copied into each DROP's dump */
static unsigned g_ringw, g_roll_seq;
static uint64_t g_last_roll[6];
typedef struct { unsigned n; unsigned roll_seq; unsigned eqmask; unsigned nrc; RollCall rc[3]; int ok_raw, ok_gd, ok_gc; uint8_t raw[0x100], gd[0x40], gc[0x40]; } Dump;
static Dump g_q[8];
static unsigned g_qw, g_qr;


static uint8_t g_gd[0x40], g_gc[0x40];
static int g_gd_ok, g_gc_ok;

static int rd32(uint64_t a, int32_t* v) { return api->read(a, v, 4); }

static void hexline(const uint8_t* b, size_t n, char* out) {
    static const char hx[] = "0123456789abcdef";
    size_t p = 0;
    for (size_t k = 0; k < n; ++k) {
        out[p++] = hx[b[k] >> 4];
        out[p++] = hx[b[k] & 15];
        out[p++] = ' ';
    }
    out[p] = 0;
}

static HOOK_FN int on_wrap(const BbHookFrame* f, void* u) {
    (void)u;
    const uint64_t r = f->rdx;
    int32_t item = -1, mask = 0;
    rd32(r, &item); /* the return code is not tested: 0.2 did the same and worked */
    if (item == -1) return 0;
    rd32(r + 0x10, &mask);
    int32_t e[6];
    for (int k = 0; k < 6; ++k) {
        e[k] = -1;
        rd32(r + 0x18 + 0x10u * (unsigned)k, &e[k]);
    }
    api->log("gem_req: DROP #%u frame %u row %d mask %d effects %d %d %d %d %d %d gen %d %d %d", ++g_n, g_frame,
             (int)(item - 1000000), (int)mask, (int)e[0], (int)e[1], (int)e[2], (int)e[3], (int)e[4], (int)e[5],
             (int)g_gen_a, (int)g_gen_b, (int)g_gen_r9);
    {
        Dump* d = &g_q[g_qw++ & 7u];
        d->n = g_n;
        d->roll_seq = g_roll_seq;
        d->eqmask = 0;
        for (int k = 0; k < 6; ++k)
            if (g_last_roll[k] == r) d->eqmask |= 1u << k;
        d->nrc = g_ringw < 3u ? g_ringw : 3u;
        for (unsigned i = 0; i < d->nrc; ++i) d->rc[i] = g_ring[(g_ringw - d->nrc + i) & 7u];
        d->ok_raw = api->read(r, d->raw, sizeof d->raw) == 0;
        d->ok_gd = g_gd_ok;
        d->ok_gc = g_gc_ok;
        memcpy(d->gd, g_gd, sizeof d->gd);
        memcpy(d->gc, g_gc, sizeof d->gc);
    }
    g_window = 240; /* look at the gem table every frame for the next ~4 s */
    return 0;
}

static HOOK_FN int on_gen(const BbHookFrame* f, void* u) {
    (void)u;
    int32_t a = -1, b = -1;
    rd32(f->rdx + 4, &a);
    rd32(f->rcx + 4, &b);
    g_gen_a = a;
    g_gen_b = b;
    g_gen_r9 = (int32_t)f->r9;
    g_gd_ok = api->read(f->rdx, g_gd, sizeof g_gd) == 0;
    g_gc_ok = api->read(f->rcx, g_gc, sizeof g_gc) == 0;
    return 0;
}

static HOOK_FN int on_roll(const BbHookFrame* f, void* u) {
    (void)u;
    const uint64_t r[6] = {f->rdi, f->rsi, f->rdx, f->rcx, f->r8, f->r9};
    ++g_roll_seq;
    for (int k = 0; k < 6; ++k) g_last_roll[k] = r[k];
    RollCall* c = &g_ring[g_ringw++ & 7u];
    c->seq = g_roll_seq;
    for (int k = 0; k < 6; ++k) c->reg[k] = r[k];
    return 0;
}

static void scan_table(void) {
    uint64_t mgr = 0;
    if (api->read(0x593e990ull, &mgr, 8) != 0 || !mgr) return;
    if (api->read(mgr + 8, g_ptr, sizeof(g_ptr)) != 0) return;
    int fresh = 0;
    for (int i = 0; i < TABLE_N; ++i) {
        if (!g_ptr[i]) {
            g_seen[i] = 0;
            continue;
        }
        uint8_t cur[OBJ_BYTES];
        size_t got = OBJ_BYTES;
        if (api->read(g_ptr[i], cur, OBJ_BYTES) != 0) {
            got = OBJ_MIN;
            memset(cur, 0xee, sizeof cur);
            if (api->read(g_ptr[i], cur, OBJ_MIN) != 0) continue;
        }
        uint64_t vt;
        memcpy(&vt, cur, 8);
        if (g_gem_vtable && vt != g_gem_vtable) continue; /* not a gem object */
        if (g_seen[i]) continue;
        g_seen[i] = 1;
        if (!g_baseline) continue;
        if (++fresh > 8) continue; /* a character load makes many at once: say nothing */
        uint32_t item;
        memcpy(&item, cur + 0xc, 4);
        api->log("gem_req: OBJ frame %u idx %d ptr 0x%llx item 0x%08x len 0x%x", g_frame, i,
                 (unsigned long long)g_ptr[i], (unsigned)item, (unsigned)got);
        hexline(cur, 0x40, g_hl);
        api->log("gem_req: OBJ idx %d +0x00 %s", i, g_hl);
    }
    g_baseline = 1;
}

static void print_roll(unsigned drop_n, const RollCall* c) {
    api->log("gem_req: ROLL for DROP #%u call %u rdi=0x%llx rsi=0x%llx rdx=0x%llx rcx=0x%llx r8=0x%llx r9=0x%llx", drop_n,
             c->seq, (unsigned long long)c->reg[0], (unsigned long long)c->reg[1], (unsigned long long)c->reg[2],
             (unsigned long long)c->reg[3], (unsigned long long)c->reg[4], (unsigned long long)c->reg[5]);
}

/* read later, from on_frame (not at the roll's entry): rsi (rng state, now a few calls further on), rcx, r8 */
static void print_roll_mem(unsigned drop_n, const RollCall* c) {
    static const struct { int k; const char* nm; } w[3] = {{1, "rsi"}, {3, "rcx"}, {4, "r8"}};
    for (int i = 0; i < 3; ++i) {
        const uint64_t a = c->reg[w[i].k];
        uint8_t m[0x40];
        if (a < 0x10000ull || a >= 0x0000800000000000ull) continue;
        if (api->read(a, m, sizeof m) != 0) continue;
        hexline(m, sizeof m, g_hl);
        api->log("gem_req: ROLLMEM for DROP #%u call %u %s -> %s", drop_n, c->seq, w[i].nm, g_hl);
    }
}

static void flush_dumps(void) {
    while (g_qr != g_qw) {
        const Dump* d = &g_q[g_qr++ & 7u];
        if (g_qw - g_qr >= 8u) g_qr = g_qw - 7u; /* overrun: keep the newest */
        for (unsigned i = 0; i < d->nrc; ++i) print_roll(d->n, &d->rc[i]);
        if (d->nrc) print_roll_mem(d->n, &d->rc[d->nrc - 1]);
        if (d->ok_raw) {
            hexline(d->raw, 0x80, g_hl);
            api->log("gem_req: OUT #%u roll_call %u wrapper_rdx_equals_roll_arg_mask 0x%x", d->n, d->roll_seq, d->eqmask);
            api->log("gem_req: OUT #%u +0x00 %s", d->n, g_hl);
            hexline(d->raw + 0x80, 0x80, g_hl);
            api->log("gem_req: OUT #%u +0x80 %s", d->n, g_hl);
        }
        if (d->ok_gd) {
            hexline(d->gd, sizeof d->gd, g_hl);
            api->log("gem_req: GEN #%u rdx %s", d->n, g_hl);
        }
        if (d->ok_gc) {
            hexline(d->gc, sizeof d->gc, g_hl);
            api->log("gem_req: GEN #%u rcx %s", d->n, g_hl);
        }
    }
}

static void on_frame(void* user) {
    (void)user;
    ++g_frame;
    flush_dumps();
    if (g_window > 0) {
        --g_window;
        scan_table();
    } else if ((g_frame % 30u) == 0) {
        scan_table();
    }
}

static int hex_bytes(const char* h, uint8_t* out, size_t max) {
    size_t n = 0;
    while (h[0] && h[1] && n < max) {
        unsigned v = 0;
        for (int i = 0; i < 2; ++i) {
            char c = h[i];
            v = v * 16 + (unsigned)(c <= '9' ? c - '0' : (c | 32) - 'a' + 10);
        }
        out[n++] = (uint8_t)v;
        h += 2;
    }
    return (int)n;
}

BB_PLUGIN_EXPORT const BbPluginInfo bb_plugin_info = {
    BB_PLUGIN_API_VERSION, 0, "gem_req", "Blood Gem Request Trace", "0.9.1", "",
    "Read-only: one log line per Blood Gem the game makes (row, shape mask, effects). Changes nothing."};

BB_PLUGIN_EXPORT int bb_plugin_image(const BbHostApi* host) {
    if (host->version < 9 || host->size < sizeof(BbHostApi)) return 1;
    api = host;
    if (!api->eboot_is_109()) {
        api->log("gem_req: not the 1.09 build: left alone");
        return 1;
    }
    /* the same three hooks as 0.2 (gen and roll do nothing now), so the game runs exactly as it did there */
    static const struct { uint64_t bn; const char* hex; BbHookFn fn; } t[] = {
        {0x1e88130ull, "554889e54157415641554154534881ec98010000", on_gen},
        {0x1e8f400ull, "554889e54157415641554154534881ece8020000", on_roll},
        {0x1e87e20ull, "554889e5415741564154534883ec30", on_wrap},
    };
    g_gem_vtable = api->guest_addr(0x5336180ull + 0x400000ull);
    int ok = 0;
    for (size_t i = 0; i < sizeof(t) / sizeof(t[0]); ++i) {
        uint8_t pro[64];
        const int n = hex_bytes(t[i].hex, pro, sizeof pro);
        const int rc = api->hook(t[i].bn, pro, (size_t)n, t[i].fn, 0);
        if (rc == 0) ++ok;
        else api->log("gem_req: hook at 0x%llx failed (%d)", (unsigned long long)t[i].bn, rc);
    }
    api->log("gem_req 0.9.1: %d of 3 hooks placed", ok);
    return api->on_frame(on_frame, 0);
}

BB_PLUGIN_EXPORT int bb_plugin_init(const BbHostApi* host) {
    (void)host;
    return 0;
}
