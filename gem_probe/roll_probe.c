/* roll_probe 0.6.1: edit_idx 0 (the default) = the newest gem the dump saw, so no number has to be typed.
 *
 * roll_probe 0.6.0: edit test. Writes a new shape mask and/or effect ids straight into one owned gem object, to see
 * whether the inventory screen shows it (and whether it survives a save). Options edit_idx (the "idx" of an
 * "OBJ have|new" log line), edit_mask (0 = leave; 1 2 4 8 63), edit_e0 / edit_e1 (0 = leave; must be an existing
 * GemeffectParam row), then edit_go = 1. Logs the object's 0x38 bytes before and after and every write's return code.
 *
 * roll_probe 0.5.2: adds one REGS line per DROP (the six raw argument registers, with dump = 1).
 *
 * roll_probe 0.5.1: 0.5.0 lost every DROP line once dump was on (the wrapper hook read five 0x60-byte blocks, and kept a
 * 13 KB queue). Now the wrapper hook is as small as 0.4's again: it only copies the six argument registers; the
 * ARGMEM blocks (0x100 bytes each) are read in on_frame, when the DROP is printed.
 *
 * roll_probe 0.5: experiment for the shape re-roll. Step 2 of the plan.
 *
 * Question: can the gem roll (BN 0x1e8f400) be called one more time from inside its own hook, with the same
 * arguments, without breaking the game, and does the game's rng advance (so the second result is a new one)?
 *
 * mode 0  off: hooks placed, nothing done.
 * mode 1  log: roll hook only saves its six argument registers (same as gem_req 0.9.1's on_roll); the wrapper hook
 *         logs one DROP line per gem as gem_req 0.2 did.
 * mode 2  recall: the roll hook also calls the roll once more through call_guest with the same registers, then lets
 *         the game's own call run. At most `extra_max` extra calls in total (default 20), then it goes back to mode 1.
 *
 * Nothing is read in the roll hook (0.9 lost its DROP lines doing that). The wrapper hook reads exactly what 0.2 and
 * 0.9.1 read there. The rng state (rsi of the roll) and the arguments are printed from on_frame.
 *
 * 0.2: the extra roll is made only for the first roll after a DROP (the game's 200-roll bursts used up 0.1's budget);
 * every DROP also logs 16 words of the wrapper's rdx struct and which roll argument registers equal that rdx
 * (eq mask: bit k = rdi rsi rdx rcx r8 r9), so the roll's output buffer can be told apart.
 *
 * 0.3 mode 3: re-roll from the wrapper hook. At the wrapper's entry the game's result is already in its rdx struct (and
 * rdx == the roll's rdi, eq 0x1 in every 0.2 log). In mode 3, when exactly one roll came since the previous DROP and
 * the saved roll's rdi is that struct, the roll is called once more with its saved registers; the struct is read
 * before and after and printed as "REROLL". The wrapper then goes on with the new result. Whether the saved
 * argument pointers are still valid at that point is exactly what this tests. At most `extra_max` rerolls.
 *
 * 0.4: option want_mask (0 = off) with tries (default 500): in mode 3 the roll is repeated until the struct's mask equals
 * want_mask or `tries` calls were made. want_mask 8 (circle, about 3% of normal rolls on row 51900) makes the test
 * unmistakable: a gem that really comes out a circle after the REROLL line says so was made by the re-roll.
 * extra_max counts gems re-rolled, not roll calls.
 *
 * 0.5: option dump (0/1), read-only, for the owned-gem reroll. With dump = 1:
 *   - every DROP also logs what the roll's argument registers point to ("ARGMEM #n rsi|rdx|rcx|r8|r9 0xPTR <0x60 bytes>"),
 *     read in the wrapper hook (a drop-time roll call has to be rebuilt later: this is what it needs);
 *   - the game's gem table (BN 0x593e990) is scanned every 15 frames: the gems already owned are listed once
 *     ("OBJ have ..." up to 48, each with its first 0x100 bytes), the gems made afterwards as "OBJ new ...".
 *   Switching dump from 0 to 1 lists the owned gems again, so switch it on in the game once a save is loaded.
 *
 * Read what comes out:
 *   probe: ROLLS n extra e fail f last_rc rc last_ret 0x..     (every ~2 s while something happened)
 *   probe: DROP #n ... rolls_since_prev k mask M ok|BAD effects ...
 *   probe: RNG #n 16 bytes at the roll's rsi, read from on_frame
 * mode 2 is right when: no crash, fail 0, rolls_since_prev 2 per DROP, masks all in {1,2,4,8,63}, RNG bytes differ
 * from DROP to DROP. If the game stops printing DROP lines or hangs in mode 2: the roll is not safe to call from its
 * hook (stack arguments, or not the main thread); then the re-roll has to be built differently.
 */
#include "bbhost_plugin.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define ROLL_BN 0x1e8f400ull
#define WRAP_BN 0x1e87e20ull
#define HOOK_FN __attribute__((force_align_arg_pointer))

static const BbHostApi* api;
static int g_dump;
static char g_hl[0x100 * 3 + 1];
#define TABLE_N 4096
static uint64_t g_ptr[TABLE_N], g_gem_vtable;
static uint8_t g_seen[TABLE_N];
static int g_baseline, g_listed;
static int g_mode;
static int g_extra_max = 20;
static int g_want_mask, g_tries = 500;
static int g_busy;
static int g_last_new = -1;
static int g_edit_idx = 0, g_edit_mask, g_edit_e0, g_edit_e1, g_edit_go;
static unsigned g_frame, g_rolls, g_extra, g_fail, g_since, g_drops, g_shown_rolls;
static int g_last_rc = -1;
static uint64_t g_last_ret;
static uint64_t g_reg[6], g_xmm[8];

typedef struct {
    unsigned n, frame, since;
    int32_t item, mask, e[6];
    uint64_t rsi;
    unsigned eq;
    uint32_t w[16];
    int rr, rc, tries;
    uint64_t areg[6];
    int32_t mask2, e2[6];
} Drop;
static Drop g_q[16];
static unsigned g_qw, g_qr;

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

static HOOK_FN int on_roll(BbHookCtx* c, void* u) {
    (void)u;
    if (g_busy || g_mode == 0) return 0; /* our own extra call, or off: the game's roll runs untouched */
    ++g_rolls;
    ++g_since;
    memcpy(g_reg, c->arg, sizeof g_reg);
    memcpy(g_xmm, c->xmm, sizeof g_xmm);
    if (g_mode == 2 && g_since == 1 && (int)g_extra < g_extra_max) {
        BbCallRegs r;
        memset(&r, 0, sizeof r);
        memcpy(r.arg, c->arg, sizeof r.arg);
        memcpy(r.xmm, c->xmm, sizeof r.xmm);
        g_busy = 1;
        const int rc = api->call_guest(ROLL_BN, &r);
        g_busy = 0;
        ++g_extra;
        g_last_rc = rc;
        g_last_ret = r.ret;
        if (rc != 0) ++g_fail;
    }
    return 0; /* then the game's own call runs */
}

static HOOK_FN int on_wrap(const BbHookFrame* f, void* u) {
    (void)u;
    int32_t item = -1;
    api->read(f->rdx, &item, 4);
    if (item == -1) return 0;
    Drop* d = &g_q[g_qw++ & 15u];
    d->n = ++g_drops;
    d->frame = g_frame;
    d->since = g_since;
    d->item = item;
    d->mask = 0;
    api->read(f->rdx + 0x10, &d->mask, 4);
    for (int k = 0; k < 6; ++k) {
        d->e[k] = -1;
        api->read(f->rdx + 0x18 + 0x10u * (unsigned)k, &d->e[k], 4);
    }
    d->rsi = g_reg[1];
    d->eq = 0;
    for (int k = 0; k < 6; ++k)
        if (g_reg[k] == f->rdx) d->eq |= 1u << k;
    for (int k = 0; k < 16; ++k) {
        d->w[k] = 0xeeeeeeeeu;
        api->read(f->rdx + 4u * (unsigned)k, &d->w[k], 4);
    }
    for (int k = 0; k < 6; ++k) d->areg[k] = g_reg[k]; /* 0.5.1: registers only; the memory is read in flush() */
    d->rr = 0;
    if (g_mode == 3 && (d->eq & 1u) && d->since == 1 && (int)g_extra < g_extra_max) {
        BbCallRegs r;
        d->tries = 0;
        d->mask2 = 0;
        do {
            memset(&r, 0, sizeof r);
            memcpy(r.arg, g_reg, sizeof r.arg);
            memcpy(r.xmm, g_xmm, sizeof r.xmm);
            g_busy = 1;
            d->rc = api->call_guest(ROLL_BN, &r);
            g_busy = 0;
            ++d->tries;
            if (d->rc != 0) {
                ++g_fail;
                break;
            }
            d->mask2 = 0;
            api->read(f->rdx + 0x10, &d->mask2, 4);
        } while (g_want_mask && d->mask2 != g_want_mask && d->tries < g_tries);
        ++g_extra;
        d->rr = 1;
        for (int k = 0; k < 6; ++k) {
            d->e2[k] = -1;
            api->read(f->rdx + 0x18 + 0x10u * (unsigned)k, &d->e2[k], 4);
        }
    }
    g_since = 0;
    return 0;
}

static void scan_table(void) {
    uint64_t mgr = 0;
    if (api->read(0x593e990ull, &mgr, 8) != 0 || !mgr) return;
    if (api->read(mgr + 8, g_ptr, sizeof g_ptr) != 0) return;
    int fresh = 0;
    for (int i = 0; i < TABLE_N; ++i) {
        if (!g_ptr[i]) {
            g_seen[i] = 0;
            continue;
        }
        if (g_seen[i]) continue;
        uint8_t cur[0x100];
        size_t got = 0x100;
        memset(cur, 0xee, sizeof cur);
        if (api->read(g_ptr[i], cur, got) != 0) {
            got = 0x40;
            if (api->read(g_ptr[i], cur, got) != 0) {
                got = 0x38;
                if (api->read(g_ptr[i], cur, got) != 0) continue;
            }
        }
        uint64_t vt;
        memcpy(&vt, cur, 8);
        if (g_gem_vtable && vt != g_gem_vtable) continue; /* not a gem object */
        g_seen[i] = 1;
        if (g_baseline) {
            if (++fresh > 8) continue;
        } else if (++g_listed > 48) {
            continue;
        }
        if (g_baseline) g_last_new = i;
        uint32_t item;
        memcpy(&item, cur + 0xc, 4);
        api->log("probe: OBJ %s frame %u idx %d ptr 0x%llx item 0x%08x len 0x%x", g_baseline ? "new" : "have", g_frame, i,
                 (unsigned long long)g_ptr[i], (unsigned)item, (unsigned)got);
        hexline(cur, got < 0x80 ? got : 0x80, g_hl);
        api->log("probe: OBJ idx %d +0x00 %s", i, g_hl);
        if (got > 0x80) {
            hexline(cur + 0x80, got - 0x80, g_hl);
            api->log("probe: OBJ idx %d +0x80 %s", i, g_hl);
        }
    }
    g_baseline = 1;
}

static void flush(void) {
    while (g_qr != g_qw) {
        const Drop* d = &g_q[g_qr++ & 15u];
        if (g_qw - g_qr >= 16u) g_qr = g_qw - 15u;
        const int ok = d->mask == 1 || d->mask == 2 || d->mask == 4 || d->mask == 8 || d->mask == 63;
        api->log("probe: DROP #%u frame %u row %d rolls_since_prev %u mask %d %s effects %d %d %d %d %d %d", d->n,
                 d->frame, (int)(d->item - 1000000), d->since, (int)d->mask, ok ? "ok" : "BAD", (int)d->e[0],
                 (int)d->e[1], (int)d->e[2], (int)d->e[3], (int)d->e[4], (int)d->e[5]);
        api->log("probe: OUT #%u eq 0x%x %08x %08x %08x %08x %08x %08x %08x %08x %08x %08x %08x %08x %08x %08x %08x %08x",
                 d->n, d->eq, d->w[0], d->w[1], d->w[2], d->w[3], d->w[4], d->w[5], d->w[6], d->w[7], d->w[8],
                 d->w[9], d->w[10], d->w[11], d->w[12], d->w[13], d->w[14], d->w[15]);
        if (g_dump)
            api->log("probe: REGS #%u rdi=0x%llx rsi=0x%llx rdx=0x%llx rcx=0x%llx r8=0x%llx r9=0x%llx", d->n,
                     (unsigned long long)d->areg[0], (unsigned long long)d->areg[1], (unsigned long long)d->areg[2],
                     (unsigned long long)d->areg[3], (unsigned long long)d->areg[4], (unsigned long long)d->areg[5]);
        for (int k = 1; g_dump && k < 6; ++k) { /* 0.5.1: read here, from on_frame, not in the wrapper hook */
            static const char* const nm[6] = {"rdi", "rsi", "rdx", "rcx", "r8", "r9"};
            static uint8_t am[0x100];
            const uint64_t a = d->areg[k];
            size_t got = sizeof am;
            if (a < 0x10000ull || a >= 0x0000800000000000ull) continue;
            memset(am, 0xee, sizeof am);
            if (api->read(a, am, got) != 0) {
                got = 0x40;
                if (api->read(a, am, got) != 0) continue;
            }
            hexline(am, got, g_hl);
            api->log("probe: ARGMEM #%u %s 0x%llx len 0x%x %s", d->n, nm[k], (unsigned long long)a, (unsigned)got, g_hl);
        }
        if (d->rr)
            api->log("probe: REROLL #%u rc %d tries %d mask %d -> %d effects %d %d %d %d %d %d -> %d %d %d %d %d %d", d->n, d->rc, d->tries,
                     (int)d->mask, (int)d->mask2, (int)d->e[0], (int)d->e[1], (int)d->e[2], (int)d->e[3], (int)d->e[4],
                     (int)d->e[5], (int)d->e2[0], (int)d->e2[1], (int)d->e2[2], (int)d->e2[3], (int)d->e2[4],
                     (int)d->e2[5]);
        uint8_t m[16];
        if (d->rsi >= 0x10000ull && d->rsi < 0x0000800000000000ull && api->read(d->rsi, m, sizeof m) == 0) {
            hexline(m, sizeof m, g_hl);
            api->log("probe: RNG #%u %s", d->n, g_hl);
        }
    }
}

static void do_edit(void) {
    uint64_t mgr = 0, ptr = 0, vt = 0;
    uint8_t b[0x38], a[0x38];
    int idx = g_edit_idx ? g_edit_idx : g_last_new; /* 0 = the newest gem the dump saw */
    if (idx <= 0) { /* none seen: the owned gem object with the highest table index (usually the latest one got) */
        uint64_t m2 = 0;
        if (api->read(0x593e990ull, &m2, 8) == 0 && m2 && api->read(m2 + 8, g_ptr, sizeof g_ptr) == 0) {
            for (int i = TABLE_N - 1; i > 0 && idx <= 0; --i) {
                uint64_t v2 = 0;
                if (g_ptr[i] && api->read(g_ptr[i], &v2, 8) == 0 && (!g_gem_vtable || v2 == g_gem_vtable)) idx = i;
            }
        }
        api->log("probe: EDIT: no new gem seen, using the highest gem object idx %d", idx);
    }
    if (idx < 0 || idx >= TABLE_N) { api->log("probe: EDIT: edit_idx %d is not an object index", idx); return; }
    if (api->read(0x593e990ull, &mgr, 8) != 0 || !mgr || api->read(mgr + 8 + 8ull * (unsigned)idx, &ptr, 8) != 0 || !ptr) {
        api->log("probe: EDIT: no object at idx %d", idx);
        return;
    }
    if (api->read(ptr, b, sizeof b) != 0) { api->log("probe: EDIT: cannot read 0x%llx", (unsigned long long)ptr); return; }
    memcpy(&vt, b, 8);
    if (g_gem_vtable && vt != g_gem_vtable) { api->log("probe: EDIT: idx %d is not a gem object", idx); return; }
    if (g_edit_mask && g_edit_mask != 1 && g_edit_mask != 2 && g_edit_mask != 4 && g_edit_mask != 8 && g_edit_mask != 63) {
        api->log("probe: EDIT: mask %d is not 1 2 4 8 63", g_edit_mask);
        return;
    }
    const int32_t ev[2] = {g_edit_e0, g_edit_e1};
    for (int k = 0; k < 2; ++k)
        if (ev[k] && !api->param_row("GemeffectParam", (uint32_t)ev[k], 0)) {
            api->log("probe: EDIT: GemeffectParam has no row %d", (int)ev[k]);
            return;
        }
    hexline(b, sizeof b, g_hl);
    api->log("probe: EDIT idx %d ptr 0x%llx before %s", idx, (unsigned long long)ptr, g_hl);
    if (g_edit_mask) {
        const int32_t m = g_edit_mask;
        const int rc = api->write(ptr + 0x1c, &m, 4);
        api->log("probe: EDIT write mask %d rc %d", (int)m, rc);
        if (rc != 0) { /* the host refuses heap pages: the guest heap is in this process, write straight into it */
            *(volatile int32_t*)(uintptr_t)(ptr + 0x1c) = m;
            api->log("probe: EDIT direct write of mask %d done", (int)m);
        }
    }
    for (int k = 0; k < 2; ++k)
        if (ev[k]) {
            const int rc = api->write(ptr + 0x20 + 4u * (unsigned)k, &ev[k], 4);
            api->log("probe: EDIT write effect%d %d rc %d", k, (int)ev[k], rc);
            if (rc != 0) {
                *(volatile int32_t*)(uintptr_t)(ptr + 0x20 + 4u * (unsigned)k) = ev[k];
                api->log("probe: EDIT direct write of effect%d done", k);
            }
        }
    if (api->read(ptr, a, sizeof a) == 0) {
        hexline(a, sizeof a, g_hl);
        api->log("probe: EDIT idx %d after  %s", idx, g_hl);
    }
}

static void on_frame(void* user) {
    (void)user;
    ++g_frame;
    if (g_edit_go) {
        g_edit_go = 0;
        do_edit();
    }
    flush();
    if (g_dump && g_frame > 300 && (g_frame % 15u) == 0) scan_table();
    if ((g_frame % 120u) == 0 && g_rolls != g_shown_rolls) {
        g_shown_rolls = g_rolls;
        api->log("probe: ROLLS %u extra %u fail %u last_rc %d last_ret 0x%llx mode %d", g_rolls, g_extra, g_fail,
                 g_last_rc, (unsigned long long)g_last_ret, g_mode);
    }
}

static void set_option(const char* key, const char* value) {
    if (!key || !value) return;
    if (strcmp(key, "mode") == 0) {
        long v = strtol(value, 0, 10);
        g_mode = v < 0 ? 0 : v > 3 ? 3 : (int)v;
        if (g_mode >= 2) g_extra = 0; /* a fresh budget each time mode 2 is switched on */
    } else if (strcmp(key, "edit_idx") == 0) {
        g_edit_idx = (int)strtol(value, 0, 10);
    } else if (strcmp(key, "edit_mask") == 0) {
        g_edit_mask = (int)strtol(value, 0, 10);
    } else if (strcmp(key, "edit_e0") == 0) {
        g_edit_e0 = (int)strtol(value, 0, 10);
    } else if (strcmp(key, "edit_e1") == 0) {
        g_edit_e1 = (int)strtol(value, 0, 10);
    } else if (strcmp(key, "edit_go") == 0) {
        g_edit_go = strtol(value, 0, 10) != 0;
        api->log("probe: edit_go=%d idx %d mask %d e0 %d e1 %d", g_edit_go, g_edit_idx, g_edit_mask, g_edit_e0, g_edit_e1);
        return;
    } else if (strcmp(key, "dump") == 0) {
        const int v = strtol(value, 0, 10) != 0;
        if (v && !g_dump) { /* switched on: list the owned gems again */
            g_baseline = 0;
            g_listed = 0;
            memset(g_seen, 0, sizeof g_seen);
        }
        g_dump = v;
    } else if (strcmp(key, "want_mask") == 0) {
        long v = strtol(value, 0, 10);
        g_want_mask = v < 0 ? 0 : v > 63 ? 63 : (int)v;
    } else if (strcmp(key, "tries") == 0) {
        long v = strtol(value, 0, 10);
        g_tries = v < 1 ? 1 : v > 5000 ? 5000 : (int)v;
    } else if (strcmp(key, "extra_max") == 0) {
        long v = strtol(value, 0, 10);
        g_extra_max = v < 0 ? 0 : v > 1000 ? 1000 : (int)v;
    } else
        return;
    api->log("probe: mode=%d extra_max=%d want_mask=%d tries=%d dump=%d", g_mode, g_extra_max, g_want_mask, g_tries, g_dump);
}

static void on_option(const char* key, const char* value, void* user) {
    (void)user;
    set_option(key, value);
}

BB_PLUGIN_EXPORT const BbPluginInfo bb_plugin_info = {BB_PLUGIN_API_VERSION, BB_PLUGIN_OPT_IN | BB_PLUGIN_GAMEPLAY,
    "roll_probe", "Gem Roll Probe", "0.6.4", "",
    "Test: calls the Blood Gem roll one extra time per drop to see if that is safe. Mode 1 only logs."};

BB_PLUGIN_EXPORT const BbOption bb_plugin_options[] = {
    {BB_OPT_INT | BB_OPT_LIVE, "mode", "Probe mode", "0 = off, 1 = log only, 2 = one extra roll per gem (test), 3 = reroll from the wrapper (test).", "0", 0,
     3, 0},
    {BB_OPT_INT | BB_OPT_LIVE, "extra_max", "Extra rolls, at most",
     "Mode 2 stops after this many extra rolls (switching mode 2 on again starts a new count).", "20", 0, 1000, 0},
    {BB_OPT_INT | BB_OPT_LIVE, "want_mask", "Mode 3: wanted shape mask",
     "0 = any. Otherwise mode 3 repeats the roll until the mask is this (1 radial, 2 triangle, 4 chipped, 8 circle, 63 droplet).",
     "0", 0, 63, 0},
    {BB_OPT_INT | BB_OPT_LIVE, "dump", "Dump gems and roll arguments (read-only)",
     "1 = list the owned gems and what each roll's arguments point to in the log.", "0", 0, 1, 0},
    {BB_OPT_INT | BB_OPT_LIVE, "edit_idx", "Edit test: object idx", "0 = the gem you got last (needs dump = 1). Else the idx of an OBJ log line.", "0", 0, 4095, 0},
    {BB_OPT_INT | BB_OPT_LIVE, "edit_mask", "Edit test: new shape mask", "0 = leave. 1 radial, 2 triangle, 4 chipped, 8 circle, 63 droplet.", "0", 0, 63, 0},
    {BB_OPT_INT | BB_OPT_LIVE, "edit_e0", "Edit test: new effect 1 id", "0 = leave. An existing GemeffectParam row id.", "0", 0, 999999, 0},
    {BB_OPT_INT | BB_OPT_LIVE, "edit_e1", "Edit test: new effect 2 id", "0 = leave. An existing GemeffectParam row id.", "0", 0, 999999, 0},
    {BB_OPT_INT | BB_OPT_LIVE, "edit_go", "Edit test: write now", "Set to 1 to write the values above into that gem (once).", "0", 0, 1, 0},
    {BB_OPT_INT | BB_OPT_LIVE, "tries", "Mode 3: roll calls at most", "Per gem, when a mask is wanted.", "500", 1, 5000, 0},
    {0}};

static int hex_bytes(const char* h, uint8_t* out, size_t max) {
    size_t n = 0;
    while (h[0] && h[1] && n < max) {
        unsigned v = 0;
        for (int i = 0; i < 2; ++i) {
            const char c = h[i];
            v = v * 16 + (unsigned)(c <= '9' ? c - '0' : (c | 32) - 'a' + 10);
        }
        out[n++] = (uint8_t)v;
        h += 2;
    }
    return (int)n;
}

BB_PLUGIN_EXPORT int bb_plugin_image(const BbHostApi* host) {
    if (host->version < 9 || host->size < sizeof(BbHostApi)) return 1;
    api = host;
    if (!api->eboot_is_109()) {
        api->log("roll_probe: not the 1.09 build: left alone");
        return 1;
    }
    g_gem_vtable = api->guest_addr(0x5336180ull + 0x400000ull); /* as gem_req 0.9.1 */
    static const char* keys[] = {"mode", "extra_max", "want_mask", "tries", "dump", "edit_mask", "edit_e0", "edit_e1"};
    for (int i = 0; i < 8; ++i) {
        char full[48], val[48];
        strcpy(full, "roll_probe.");
        strcat(full, keys[i]);
        const char* v = api->config(full); /* valid only until the next config() call */
        if (!v || !v[0]) continue;
        strncpy(val, v, sizeof(val) - 1);
        val[sizeof(val) - 1] = 0;
        set_option(keys[i], val);
    }
    /* prologues as gem_req 0.9.1 matched them on 1.09 */
    uint8_t pro[64];
    int n = hex_bytes("554889e54157415641554154534881ece8020000", pro, sizeof pro);
    const int rc1 = api->hook2(ROLL_BN, pro, (size_t)n, on_roll, 0);
    n = hex_bytes("554889e5415741564154534883ec30", pro, sizeof pro);
    const int rc2 = api->hook(WRAP_BN, pro, (size_t)n, on_wrap, 0);
    api->log("roll_probe 0.6.4: roll hook rc=%d, wrapper hook rc=%d, mode=%d", rc1, rc2, g_mode);
    if (rc1 != 0 || rc2 != 0) return 1;
    if (api->on_option("roll_probe", on_option, 0) != 0) return 1;
    return api->on_frame(on_frame, 0);
}

BB_PLUGIN_EXPORT int bb_plugin_init(const BbHostApi* host) {
    (void)host;
    return 0;
}
