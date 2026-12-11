/* gem_row 0.6: read-only. Finds out which GemGenParam row the game really used for each Blood Gem it makes.
 * Hooks only the gem wrapper (BN 0x1e87e20, the same prologue as gem_req) and, in the hook, only COPIES values
 * (item id, the row pointer at +8, mask, effects, the row's first 0x90 bytes) into a queue. Everything else is
 * done from on_frame:
 *   gem_row: DROP #n item I mask M effects a b c ... rowptr P
 *   gem_row: DROP #n row bytes equal to GemGenParam id (item-1000000)=X: yes/no, to id item=I: yes/no
 *   gem_row: DROP #n row +0x00 <hex of the first 0x40 bytes of the row the game used>
 * 0.6 adds a hook on the roll itself (BN 0x1e8f400, the same prologue as gem_req's roll hook). At its entry the hook only COPIES
 * (no api->read, no pointer chasing beyond a range check): the roll object's first 0xf0 bytes, the 0x48 bytes of the row at
 * object+0x80 (the GemDropDoping row the roll takes the level range from: +0x00 min, +0x04 max), and the GemGen row pointer at
 * +0xe8. on_frame prints:
 *   gem_row: ROLL #n frame F obj P item(+0xe0) I gemrow(+0xe8) G dopptr(+0x80) D min A max B off(+0x28 of gemrow) O
 *   gem_row: ROLL #n doping row <hex 0x48 bytes>
 * Changes nothing. Do not run it together with gem_req or roll_probe (they hook the same functions). */
#include "bbhost_plugin.h"

#include <stdint.h>
#include <string.h>

#define HOOK_FN __attribute__((force_align_arg_pointer))
#define ROW_BYTES 144

static const BbHostApi* api;
static unsigned g_n, g_frame;
static volatile unsigned g_calls, g_skip, g_shown_calls, g_shown_skip;
static volatile uint64_t g_lastrdx;
static int g_alive;
typedef struct { unsigned n; uint64_t reg[6]; int rc[3]; uint8_t b[3][0x30]; } R;
static R g_r[256];
static unsigned g_rw, g_rr;
typedef struct { unsigned n, frame; int32_t item, mask, e[6]; uint64_t rowptr; int ok_row; uint8_t row[ROW_BYTES]; } Q;
static Q g_q[16];
static unsigned g_qw, g_qr;
static char g_hl[256];
/* roll hook (0.6) */
#define OBJ_BYTES 0xf0
#define DOP_BYTES 0x48
typedef struct { unsigned n, frame; uint64_t obj; int ok_obj, ok_dop; uint8_t o[OBJ_BYTES]; uint8_t dop[DOP_BYTES]; int8_t off; int ok_off; } L;
static L g_l[32];
static unsigned g_lw, g_lr, g_roll_calls, g_roll_logged;
#define ROLL_LOG_MAX 400

static void hexline(const uint8_t* b, size_t n, char* out) {
    static const char hx[] = "0123456789abcdef";
    size_t p = 0;
    for (size_t k = 0; k < n && p + 4 < sizeof g_hl; ++k) {
        out[p++] = hx[b[k] >> 4];
        out[p++] = hx[b[k] & 15];
        out[p++] = ' ';
    }
    out[p] = 0;
}

/* api->read refuses guest stack addresses (rdx is one). The hook runs inside the guest process, so an 8-aligned address
 * inside the guest's own range is read directly. */
static int rd(uint64_t a, void* out, size_t n) {
    if (api->read(a, out, n) == 0) return 0;
    if ((a & 7u) == 0 && a >= 0x100000000ull && a + n < 0x300000000ull) {
        memcpy(out, (const void*)(uintptr_t)a, n);
        return 0;
    }
    return 1;
}

static HOOK_FN int on_wrap(const BbHookFrame* f, void* u) {
    (void)u;
    const uint64_t r = f->rdx;
    int32_t item = -1;
    ++g_calls;
    g_lastrdx = r;
    if (g_calls <= 10) {
        R* x = &g_r[g_rw++ & 255u];
        const uint64_t rg[6] = {f->rdi, f->rsi, f->rdx, f->rcx, f->r8, f->r9};
        const uint64_t pt[3] = {f->rdi, f->rsi, f->rdx};
        x->n = g_calls;
        for (int k = 0; k < 6; ++k) x->reg[k] = rg[k];
        for (int k = 0; k < 3; ++k) {
            memset(x->b[k], 0, 0x30);
            x->rc[k] = k == 2 ? rd(pt[k], x->b[k], 0x30) : api->read(pt[k], x->b[k], 0x30);
        }
    }
    const int rc_item = rd(r, &item, 4);
    if (rc_item != 0 || item == -1) { ++g_skip; return 0; }
    Q* q = &g_q[g_qw++ & 15u];
    q->n = ++g_n;
    q->frame = g_frame;
    q->item = item;
    q->mask = 0;
    rd(r + 0x10, &q->mask, 4);
    for (int k = 0; k < 6; ++k) {
        q->e[k] = -1;
        rd(r + 0x18 + 0x10u * (unsigned)k, &q->e[k], 4);
    }
    q->rowptr = 0;
    rd(r + 8, &q->rowptr, 8);
    q->ok_row = q->rowptr && api->read(q->rowptr, q->row, ROW_BYTES) == 0;
    return 0;
}

static HOOK_FN int on_roll(const BbHookFrame* f, void* u) {
    (void)u;
    ++g_roll_calls;
    if (g_roll_logged >= ROLL_LOG_MAX) return 0;
    L* l = &g_l[g_lw & 31u];
    if (g_lw - g_lr >= 32u) return 0; /* queue full: drop this one */
    l->ok_obj = l->ok_dop = l->ok_off = 0;
    l->off = 0;
    l->obj = f->rdi;
    l->ok_obj = rd(f->rdi, l->o, OBJ_BYTES) == 0;
    if (l->ok_obj) {
        uint64_t dp = 0, gp = 0;
        memcpy(&dp, l->o + 0x80, 8);
        memcpy(&gp, l->o + 0xe8, 8);
        if (dp) l->ok_dop = rd(dp, l->dop, DOP_BYTES) == 0;
        if (gp) {
            uint8_t row[8];
            if (rd(gp + 0x28, row, 8) == 0) { l->off = (int8_t)row[0]; l->ok_off = 1; }
        }
    }
    l->n = ++g_roll_logged;
    l->frame = g_frame;
    ++g_lw;
    return 0;
}

static void on_frame(void* user) {
    (void)user;
    ++g_frame;
    if (!g_alive) { g_alive = 1; api->log("gem_row: on_frame running"); }
    if (g_calls != g_shown_calls || g_skip != g_shown_skip) {
        g_shown_calls = g_calls; g_shown_skip = g_skip;
        api->log("gem_row: wrapper calls %u, skipped (read failed or item -1) %u, last rdx 0x%llx, roll calls %u", g_calls, g_skip, (unsigned long long)g_lastrdx, g_roll_calls);
    }
    while (g_lr != g_lw) {
        const L* l = &g_l[g_lr++ & 31u];
        if (!l->ok_obj) {
            api->log("gem_row: ROLL #%u frame %u obj 0x%llx unreadable", l->n, l->frame, (unsigned long long)l->obj);
            continue;
        }
        int32_t item = 0;
        uint64_t dp = 0, gp = 0;
        memcpy(&item, l->o + 0xe0, 4);
        memcpy(&dp, l->o + 0x80, 8);
        memcpy(&gp, l->o + 0xe8, 8);
        if (l->ok_dop) {
            int32_t mn, mx;
            memcpy(&mn, l->dop, 4);
            memcpy(&mx, l->dop + 4, 4);
            api->log("gem_row: ROLL #%u frame %u obj 0x%llx item(+0xe0) %d gemrow(+0xe8) 0x%llx dopptr(+0x80) 0x%llx min %d max %d off %d%s", l->n,
                     l->frame, (unsigned long long)l->obj, (int)item, (unsigned long long)gp, (unsigned long long)dp, (int)mn,
                     (int)mx, (int)l->off, l->ok_off ? "" : " (off unread)");
            hexline(l->dop, DOP_BYTES, g_hl);
            api->log("gem_row: ROLL #%u doping row %s", l->n, g_hl);
        } else {
            api->log("gem_row: ROLL #%u frame %u obj 0x%llx item(+0xe0) %d gemrow(+0xe8) 0x%llx dopptr(+0x80) 0x%llx (doping row not readable)", l->n,
                     l->frame, (unsigned long long)l->obj, (int)item, (unsigned long long)gp, (unsigned long long)dp);
        }
    }
    while (g_rr != g_rw) {
        const R* x = &g_r[g_rr++ & 255u];
        api->log("gem_row: RAW #%u rdi %llx rsi %llx rdx %llx rcx %llx r8 %llx r9 %llx", x->n,
                 (unsigned long long)x->reg[0], (unsigned long long)x->reg[1], (unsigned long long)x->reg[2],
                 (unsigned long long)x->reg[3], (unsigned long long)x->reg[4], (unsigned long long)x->reg[5]);
        static const char* nm[3] = {"rdi", "rsi", "rdx"};
        for (int k = 0; k < 3; ++k) {
            hexline(x->b[k], 0x30, g_hl);
            api->log("gem_row: RAW #%u [%s] rc %d %s", x->n, nm[k], x->rc[k], g_hl);
        }
    }
    while (g_qr != g_qw) {
        const Q* q = &g_q[g_qr++ & 15u];
        api->log("gem_row: DROP #%u frame %u item %d mask %d effects %d %d %d %d %d %d rowptr 0x%llx", q->n, q->frame,
                 (int)q->item, (int)q->mask, (int)q->e[0], (int)q->e[1], (int)q->e[2], (int)q->e[3], (int)q->e[4],
                 (int)q->e[5], (unsigned long long)q->rowptr);
        if (!q->ok_row) continue;
        const int32_t cand[2] = {q->item - 1000000, q->item};
        int eq[2] = {-1, -1};
        for (int i = 0; i < 2; ++i) {
            size_t bytes = 0;
            const uint8_t* r = (const uint8_t*)api->param_row("GemGenParam", (uint32_t)cand[i], &bytes);
            if (r && bytes == ROW_BYTES) eq[i] = memcmp(r, q->row, ROW_BYTES) == 0;
        }
        api->log("gem_row: DROP #%u row bytes equal to GemGenParam id %d: %s, to id %d: %s (missing = no such row)", q->n,
                 (int)cand[0], eq[0] < 0 ? "missing" : eq[0] ? "yes" : "no", (int)cand[1],
                 eq[1] < 0 ? "missing" : eq[1] ? "yes" : "no");
        if (eq[0] == 0) {
            size_t bytes = 0;
            const uint8_t* base = (const uint8_t*)api->param_row("GemGenParam", (uint32_t)cand[0], &bytes);
            if (base && bytes == ROW_BYTES) {
                int nd = 0;
                for (size_t o = 0; o < ROW_BYTES; o += 4) {
                    uint32_t a, b;
                    float fa, fb;
                    memcpy(&a, q->row + o, 4);
                    memcpy(&b, base + o, 4);
                    if (a == b) continue;
                    memcpy(&fa, &a, 4);
                    memcpy(&fb, &b, 4);
                    api->log("gem_row: DIFF #%u item %d vs id %d: +0x%02x used 0x%08x (%g) base 0x%08x (%g)", q->n,
                             (int)q->item, (int)cand[0], (unsigned)o, (unsigned)a, (double)fa, (unsigned)b, (double)fb);
                    ++nd;
                }
                api->log("gem_row: DIFF #%u %d differing 4-byte fields", q->n, nd);
            }
        }
        hexline(q->row, 0x40, g_hl);
        api->log("gem_row: DROP #%u row +0x00 %s", q->n, g_hl);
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

BB_PLUGIN_EXPORT const BbPluginInfo bb_plugin_info = {BB_PLUGIN_API_VERSION, 0, "gem_row", "Blood Gem Row Trace", "0.6.0", "",
    "Read-only: logs which GemGenParam row the game used for each Blood Gem. Changes nothing."};

BB_PLUGIN_EXPORT int bb_plugin_image(const BbHostApi* host) {
    if (host->version < 9 || host->size < sizeof(BbHostApi)) return 1;
    api = host;
    if (!api->eboot_is_109()) {
        api->log("gem_row: not the 1.09 build: left alone");
        return 1;
    }
    uint8_t pro[64];
    const int n = hex_bytes("554889e5415741564154534883ec30", pro, sizeof pro);
    const int rc = api->hook(0x1e87e20ull, pro, (size_t)n, on_wrap, 0);
    api->log("gem_row 0.6: wrapper hook %s (%d)", rc == 0 ? "placed" : "FAILED", rc);
    uint8_t pro2[64];
    const int n2 = hex_bytes("554889e54157415641554154534881ece8020000", pro2, sizeof pro2);
    const int rc2 = api->hook(0x1e8f400ull, pro2, (size_t)n2, on_roll, 0);
    api->log("gem_row 0.6: roll hook %s (%d)", rc2 == 0 ? "placed" : "FAILED", rc2);
    return api->on_frame(on_frame, 0);
}

BB_PLUGIN_EXPORT int bb_plugin_init(const BbHostApi* host) {
    (void)host;
    return 0;
}
