/* gem_trace: watches how the game gives a Blood Gem its effects. It changes nothing: every hook runs the game's
 * function as it is.
 *
 * What it does:
 *   - hooks the gem-making function (the one that creates the empty gem object, effects -1) and the functions around it:
 *     the item-category dispatcher, its wrapper and their callers. Every hit goes into a ring of the last 64 calls.
 *   - when the gem-making function runs, it logs "CREATE", the ring (what ran just before) and, for the next
 *     ~4 seconds, every later hit of a hooked function with the frame it happened in.
 *   - each frame of that window (and twice a second otherwise) it reads the whole gem object table and logs
 *     every new gem object and every change of the effect ids (+0x20..+0x37) with the frame number.
 *
 * Version 0.2: the game makes every gem of a loaded character in one frame (about 100 calls): that burst is
 * recognised and kept quiet (and what the log shows is limited), repeated hits are folded into one line, and only
 * objects with the gem object's vtable are looked at.
 *
 * Use it with drop_rate's cap/cap_min = 0 and shape = 1 (the game's own rolls), get a few gems (kill enemies,
 * open a chest), then send the bbhost log (lines "gem_trace:").
 */
#include "bbhost_plugin.h"

#include <stdint.h>
#include <string.h>

static const BbHostApi* api;

typedef struct {
    const char* name;
    uint64_t bn;
    const char* hex;
} Target;

static const Target k_targets[] = {
    {"creator", 0x1e87590ull, "554889e54157415641554154534883ec28"},
    {"dispatch", 0x1e86ff0ull, "554889e54157415641554154534883ec38"},
    {"wrap_caller_1a876d0", 0x1e876d0ull, "554889e54157415641554154534881ecd8080000"},
    {"wrap_caller_1a88130", 0x1e88130ull, "554889e54157415641554154534881ec98010000"},
    {"disp_caller_14cd1c0", 0x18cd1c0ull, "554889e54157415641554154534881ec98000000"},
    {"disp_caller_14cdfd0", 0x18cdfd0ull, "554889e54157415641554154534881ec18010000"},
    {"disp_caller_14db2d0", 0x18db2d0ull, "554889e54157415641554154534883ec18"},
    {"disp_caller_14db5f0", 0x18db5f0ull, "554889e54157415641554154534883ec38"},
    {"disp_caller_14db770", 0x18db770ull, "554889e54157415641554154534883ec28"},
    {"disp_caller_14db970", 0x18db970ull, "554889e54157415641554154534883ec28"},
    {"disp_caller_14dd070", 0x18dd070ull, "554889e54157415641554154534883ec48"},
    {"disp_caller_14e7510", 0x18e7510ull, "554889e54157415641554154534883ec58"},
    {"disp_caller_14e8de0", 0x18e8de0ull, "554889e54157415641554154534883ec38"},
    {"disp_caller_15dc100", 0x19dc100ull, "554889e54157415641554154534883ec78"},
    {"disp_caller_15ddd10", 0x19ddd10ull, "554889e54157415641554154534881eca8000000"},
    {"disp_caller_15e2cf0", 0x19e2cf0ull, "554889e5415741564154534883ec40"},
    {"disp_caller_163b6a0", 0x1a3b6a0ull, "554889e54157415641554154534881ec98000000"},
    {"disp_caller_1895760", 0x1c95760ull, "554889e54157415641554154534883ec58"},
    {"disp_caller_1895a00", 0x1c95a00ull, "554889e54157415641554154534883ec28"},
    {"disp_caller_1896090", 0x1c96090ull, "554889e54157415641554154534883ec58"},
    {"disp_caller_18961f0", 0x1c961f0ull, "554889e54157415641554154534883ec58"},
    {"disp_caller_1a90f10", 0x1e90f10ull, "554889e5415741564154534883ec20"},
    {"disp_caller_1a991a0", 0x1e991a0ull, "554889e5415741564154534883ec30"},
    {"disp_caller_1b5c8c0", 0x1f5c8c0ull, "554889e5415741564154534883ec30"},
    {"disp_caller_1c61590", 0x2061590ull, "554889e54157415641554154534881ecb8000000"},
    {"wrapper", 0x1e87e20ull, "554889e5415741564154534883ec30"},
    {"disp_caller_16331e0", 0x1a331e0ull, "554889e54157415641554154534883ec18"},
    {"disp_caller_1c61a10", 0x2061a10ull, "554889e541574156534883ec284989fe"},
};
#define N_TARGETS (sizeof(k_targets) / sizeof(k_targets[0]))

typedef struct {
    uint32_t seq, frame, count;
    int which;
    uint64_t a[3];
} Hit;

#define RING 64
static Hit g_ring[RING];
static unsigned g_seq, g_frame;
static int g_creator = -1;
static int g_window;   /* frames left of the watch after a gem was made */
static int g_lines;    /* log lines used */
#define MAX_LINES 8000
#define RING_SHOW 24

#define BN_GEM_MGR 0x593e990ull
#define TABLE_N 4096
#define OBJ_BYTES 0x38

static uint64_t g_ptr[TABLE_N];
static uint8_t g_snap[TABLE_N][OBJ_BYTES];
static uint8_t g_valid[TABLE_N];
static int g_baseline;
static uint64_t g_gem_vtable;  /* runtime address of the gem object's vtable */
static unsigned g_last_create = 0xffffffffu, g_burst, g_quiet_until;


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

static int same_hit(const Hit* p, int which, const BbHookFrame* f) {
    return p->which == which && p->a[0] == f->rdi && p->a[1] == f->rsi && p->a[2] == f->rdx;
}

static int on_hit(const BbHookFrame* f, void* user) {
    const int which = (int)(intptr_t)user;
    Hit* h;
    if (g_seq > 0 && same_hit(&g_ring[(g_seq - 1) % RING], which, f)) {
        h = &g_ring[(g_seq - 1) % RING]; /* the same call again: count it */
        ++h->count;
    } else {
        h = &g_ring[g_seq % RING];
        h->seq = g_seq++;
        h->frame = g_frame;
        h->count = 1;
        h->which = which;
        h->a[0] = f->rdi;
        h->a[1] = f->rsi;
        h->a[2] = f->rdx;
    }
    if (which == g_creator) {
        /* many gems in a few frames = a character being loaded: keep that quiet */
        if (g_last_create != 0xffffffffu && g_frame - g_last_create <= 20) ++g_burst; else g_burst = 1;
        g_last_create = g_frame;
        if (g_burst > 3) {
            g_quiet_until = g_frame + 600; /* a load: say nothing for ~10 s after its last gem */
            g_window = 0;
            return 0;
        }
        if (g_lines < MAX_LINES) {
            api->log("gem_trace: ==== CREATE gem item=0x%llx at frame %u. What ran before (oldest first):",
                     (unsigned long long)f->rdx, g_frame);
            unsigned shown = 0, idx = g_seq;
            Hit* pick[RING_SHOW];
            while (idx > 0 && shown < RING_SHOW && g_seq - idx < RING) { /* newest first, then print reversed */
                --idx;
                pick[shown++] = &g_ring[idx % RING];
            }
            for (unsigned k = shown; k-- > 0;) {
                const Hit* p = pick[k];
                api->log("gem_trace:   frame %u %s x%u rdi=0x%llx rsi=0x%llx rdx=0x%llx", p->frame,
                         k_targets[p->which].name, p->count, (unsigned long long)p->a[0], (unsigned long long)p->a[1],
                         (unsigned long long)p->a[2]);
                ++g_lines;
            }
        }
        if (g_frame >= g_quiet_until) g_window = 240;
    } else if (g_window > 0 && g_frame >= g_quiet_until && g_lines < MAX_LINES) {
        api->log("gem_trace:   after: frame %u %s rdi=0x%llx rsi=0x%llx rdx=0x%llx", g_frame, k_targets[which].name,
                 (unsigned long long)f->rdi, (unsigned long long)f->rsi, (unsigned long long)f->rdx);
        ++g_lines;
    }
    return 0; /* run the game's function */
}

static void scan_table(void) {
    const uint64_t mgr_ptr_addr = BN_GEM_MGR;
    uint64_t mgr = 0;
    if (api->read(mgr_ptr_addr, &mgr, 8) != 0 || !mgr) return;
    if (api->read(mgr + 8, g_ptr, sizeof(g_ptr)) != 0) return;
    for (int i = 0; i < TABLE_N; ++i) {
        if (!g_ptr[i]) {
            g_valid[i] = 0;
            continue;
        }
        uint8_t cur[OBJ_BYTES];
        if (api->read(g_ptr[i], cur, OBJ_BYTES) != 0) continue;
        uint64_t vt;
        memcpy(&vt, cur, 8);
        if (g_gem_vtable && vt != g_gem_vtable) { /* not a gem object */
            g_valid[i] = 0;
            continue;
        }
        const int loud = g_baseline && g_frame >= g_quiet_until;
        if (!g_valid[i]) {
            g_valid[i] = 1;
            memcpy(g_snap[i], cur, OBJ_BYTES);
            if (loud && g_lines < MAX_LINES) {
                int32_t e[6];
                memcpy(e, cur + 0x20, 24);
                uint32_t item;
                memcpy(&item, cur + 0xc, 4);
                api->log("gem_trace: frame %u NEW gem object idx %d at 0x%llx item=0x%08x effects %d %d %d %d %d %d", g_frame, i,
                         (unsigned long long)g_ptr[i], (unsigned)item, (int)e[0], (int)e[1], (int)e[2], (int)e[3], (int)e[4],
                         (int)e[5]);
                ++g_lines;
            }
            continue;
        }
        if (memcmp(g_snap[i] + 0x20, cur + 0x20, 24) != 0) {
            if (loud && g_lines < MAX_LINES) {
                int32_t o[6], e[6];
                memcpy(o, g_snap[i] + 0x20, 24);
                memcpy(e, cur + 0x20, 24);
                api->log("gem_trace: frame %u CHANGED gem object idx %d: effects %d %d %d %d %d %d -> %d %d %d %d %d %d", g_frame, i,
                         (int)o[0], (int)o[1], (int)o[2], (int)o[3], (int)o[4], (int)o[5], (int)e[0], (int)e[1], (int)e[2],
                         (int)e[3], (int)e[4], (int)e[5]);
                ++g_lines;
            }
        }
        memcpy(g_snap[i], cur, OBJ_BYTES);
    }
    g_baseline = 1;
}

static void on_frame(void* user) {
    (void)user;
    ++g_frame;
    if (g_window > 0) {
        scan_table();
        if (--g_window == 0 && g_lines < MAX_LINES) api->log("gem_trace: ---- watch window over (frame %u)", g_frame);
    } else if ((g_frame % 30u) == 0) {
        scan_table();
    }
}

BB_PLUGIN_EXPORT const BbPluginInfo bb_plugin_info = {
    BB_PLUGIN_API_VERSION, 0, "gem_trace", "Blood Gem Trace", "0.2.0", "",
    "Read-only: logs how the game gives a new Blood Gem its effects. Changes nothing."};

BB_PLUGIN_EXPORT int bb_plugin_image(const BbHostApi* host) {
    if (host->version < 9 || host->size < sizeof(BbHostApi)) return 1;
    api = host;
    if (!api->eboot_is_109()) {
        api->log("gem_trace: not the 1.09 build: left alone");
        return 1;
    }
    g_gem_vtable = api->guest_addr(0x5336180ull + 0x400000ull);
    int ok = 0;
    for (size_t i = 0; i < N_TARGETS; ++i) {
        uint8_t pro[64];
        const int n = hex_bytes(k_targets[i].hex, pro, sizeof(pro));
        if (strcmp(k_targets[i].name, "creator") == 0) g_creator = (int)i;
        const int rc = api->hook(k_targets[i].bn, pro, (size_t)n, on_hit, (void*)(intptr_t)i);
        if (rc == 0) ++ok;
        else api->log("gem_trace: hook %s at 0x%llx failed (%d)", k_targets[i].name, (unsigned long long)k_targets[i].bn, rc);
    }
    api->log("gem_trace: %d of %d hooks placed (creator is #%d)", ok, (int)N_TARGETS, g_creator);
    return api->on_frame(on_frame, 0);
}

BB_PLUGIN_EXPORT int bb_plugin_init(const BbHostApi* host) {
    (void)host;
    return 0;
}
