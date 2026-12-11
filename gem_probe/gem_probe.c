/* gem_probe: read-only probe for the Blood Gem reroll work. It changes nothing in the game.
 *
 * Once the param tables are loaded it logs, once:
 *   - which engine symbols from a guessed list the host knows (api->symbol) - the host's
 *     include/bbhost/engine/symbols.hpp has the real list; this only shows which guesses hit
 *   - the raw bytes of a few rows of the gem tables (GemGenParam, GemeffectParam, GemCategoryParam,
 *     GemDropModifyParam, GemDropDopingParam), to learn how a gem's shape, level and effects are rolled
 *
 * It also walks the player's inventory and dumps each Blood Gem entry and its gem object. The route comes
 * from reading the gem-extended-pickup-info patch's code cave (its addresses are Binary Ninja addresses):
 *   [G = 0x593e878 = WORLD_CHR_MAN_SINGLETON_PTR] -> [G+0x60] = P (the player) -> P's vtable slot 0x1c8
 *   (call_guest, rdi = P) = an object holding the inventory
 *   inventory: count at +0x34c, entries (16 bytes: handle, item id, quantity, ?) at [+0x380]
 *   a gem entry's item id has 8 in its top nibble; the gem objects are at [[0x593e990] + 8 + 8 * index],
 *   the object holding the gem's four effect ids at +0x20..+0x2c (-1 = empty)
 *
 * Put gem_probe.dll in the plugins folder, start the game, and send the bbhost log (lines "gem_probe:").
 */
#include "bbhost_plugin.h"

#include <stdint.h>
#include <string.h>

static const BbHostApi* api;
static unsigned g_tick;

static void dump_row(const char* table, uint32_t id) {
    size_t bytes = 0;
    const uint8_t* r = (const uint8_t*)api->param_row(table, id, &bytes);
    if (!r) return;
    api->log("gem_probe: %s row %u, %u bytes", table, (unsigned)id, (unsigned)bytes);
    for (size_t o = 0; o < bytes; o += 32) {
        char line[32 * 3 + 1];
        size_t n = bytes - o < 32 ? bytes - o : 32, p = 0;
        for (size_t i = 0; i < n; ++i) {
            static const char hx[] = "0123456789abcdef";
            line[p++] = hx[r[o + i] >> 4];
            line[p++] = hx[r[o + i] & 15];
            line[p++] = ' ';
        }
        line[p] = 0;
        api->log("gem_probe:   +%02x %s", (unsigned)o, line);
    }
}

/* the first `max` row ids of a table (all of them when the table is smaller) */
static void dump_table(const char* table, size_t max) {
    static uint32_t ids[64];
    size_t count = 0;
    if (max > 64) max = 64;
    if (api->param_ids(table, ids, max, &count) != 0) {
        api->log("gem_probe: %s: not loaded", table);
        return;
    }
    api->log("gem_probe: %s: %u rows, showing %u", table, (unsigned)count, (unsigned)(count < max ? count : max));
    for (size_t i = 0; i < count && i < max; ++i) dump_row(table, ids[i]);
}

static void probe_symbols(void) {
    /* guesses: the names are not known from here, only the one in the header is */
    static const char* names[] = {"WORLD_CHR_MAN_SINGLETON_PTR", "GAME_DATA_MAN_SINGLETON_PTR",
                                  "PLAYER_GAME_DATA_PTR", "EQUIP_INVENTORY_DATA", "GAME_DATA_MAN",
                                  "ITEM_INVENTORY", "GEM_INVENTORY", "SPRJ_GAME_DATA_MAN_PTR"};
    for (size_t i = 0; i < sizeof(names) / sizeof(names[0]); ++i) {
        const uint64_t a = api->symbol(names[i]);
        api->log("gem_probe: symbol %s = 0x%llx%s", names[i], (unsigned long long)a, a ? "" : " (unknown)");
    }
}


#define BNA(x) ((uint64_t)(x)) /* the patch's addresses are already Binary Ninja addresses (0x593e878 is WORLD_CHR_MAN_SINGLETON_PTR) */

static int rd(uint64_t a, void* out, size_t n) { return api->read(a, out, n); }
static uint64_t rd64(uint64_t a) {
    uint64_t v = 0;
    if (rd(a, &v, 8) != 0) return 0;
    return v;
}
static uint32_t rd32(uint64_t a) {
    uint32_t v = 0;
    rd(a, &v, 4);
    return v;
}

static void dump_bytes(const char* what, uint64_t a, size_t n) {
    uint8_t buf[256];
    if (n > sizeof(buf)) n = sizeof(buf);
    if (rd(a, buf, n) != 0) {
        api->log("gem_probe: %s at 0x%llx: cannot read", what, (unsigned long long)a);
        return;
    }
    api->log("gem_probe: %s at 0x%llx, %u bytes", what, (unsigned long long)a, (unsigned)n);
    for (size_t o = 0; o < n; o += 32) {
        char line[32 * 3 + 1];
        size_t m = n - o < 32 ? n - o : 32, p = 0;
        for (size_t i = 0; i < m; ++i) {
            static const char hx[] = "0123456789abcdef";
            line[p++] = hx[buf[o + i] >> 4];
            line[p++] = hx[buf[o + i] & 15];
            line[p++] = ' ';
        }
        line[p] = 0;
        api->log("gem_probe:   +%02x %s", (unsigned)o, line);
    }
}

/* a runtime address inside the image -> its Binary Ninja address (call_guest takes those) */
static uint64_t to_bn(uint64_t runtime) {
    const uint64_t base = api->guest_addr(0x400000u);
    return base ? runtime - base + 0x400000u : 0;
}

static int g_inv_tries;
#define FAIL(...) do { if (g_inv_tries % 20 == 1) api->log(__VA_ARGS__); } while (0)

/* returns 1 once the inventory was found and dumped */
static int probe_inventory(void) {
    const uint64_t G = rd64(BNA(0x593e878));
    if (!G) { FAIL("gem_probe: waiting: WorldChrMan (0x593e878) reads 0"); return 0; }
    const uint64_t P = rd64(G + 0x60);
    if (!P) { FAIL("gem_probe: waiting: WorldChrMan 0x%llx +0x60 reads 0", (unsigned long long)G); return 0; }
    const uint64_t vt = rd64(P); /* a runtime address inside the (slid) image: read() takes Binary Ninja ones there */
    const uint64_t vt_bn = vt ? to_bn(vt) : 0;
    const uint64_t fn = vt_bn ? rd64(vt_bn + 0x1c8) : 0;
    if (!fn) { FAIL("gem_probe: waiting: player 0x%llx has no vtable slot 0x1c8 (vtable 0x%llx)", (unsigned long long)P, (unsigned long long)vt); return 0; }
    const uint64_t fn_bn = to_bn(fn);
    if (!fn_bn) {
        api->log("gem_probe: inventory getter 0x%llx is not inside the image", (unsigned long long)fn);
        return 1;
    }
    BbCallRegs regs;
    memset(&regs, 0, sizeof(regs));
    regs.arg[0] = P;
    if (api->call_guest(fn_bn, &regs) != 0 || !regs.ret) { FAIL("gem_probe: waiting: getter 0x%llx returned 0", (unsigned long long)fn_bn); return 0; }
    const uint64_t inv = regs.ret;
    api->log("gem_probe: G=0x%llx P=0x%llx getter(bn)=0x%llx inventory=0x%llx", (unsigned long long)G,
             (unsigned long long)P, (unsigned long long)fn_bn, (unsigned long long)inv);
    const uint32_t cnt = rd32(inv + 0x34c), last = rd32(inv + 0x3b0);
    const uint64_t list1 = rd64(inv + 0x380), list2 = rd64(inv + 0x370);
    api->log("gem_probe: inventory +34c=%u +3b0=%u list1(+380)=0x%llx list2(+370)=0x%llx", (unsigned)cnt,
             (unsigned)last, (unsigned long long)list1, (unsigned long long)list2);
    const uint64_t tbl = rd64(BNA(0x593e990));
    api->log("gem_probe: gem object table (0x593e990) = 0x%llx", (unsigned long long)tbl);

    int shown = 0;
    for (int w = 0; w < 2; ++w) {
        const uint64_t list = w ? list2 : list1;
        int32_t n = w ? (int32_t)(last + 1 - cnt) : (int32_t)cnt;
        if (!list || n <= 0 || n > 0x2000) continue;
        for (int32_t i = 0; i < n && shown < 12; ++i) {
            uint32_t e[4];
            if (rd(list + 16u * (uint32_t)i, e, 16) != 0) break;
            if (e[0] == 0 || (e[1] >> 28) != 8) continue; /* only gems */
            api->log("gem_probe: list%d[%d] handle=0x%08x item=0x%08x qty=%d x=0x%08x", w + 1, (int)i, (unsigned)e[0],
                     (unsigned)e[1], (int)e[2], (unsigned)e[3]);
            if (tbl) {
                const uint64_t oa = rd64(tbl + 8 + 8ull * (e[0] & 0xffff)); /* confirmed by the first dump */
                if (oa) {
                    dump_bytes("gem object", oa, 0x60);
                    for (int k = 0; k < 6; ++k) { /* +0x20..+0x34: effect ids, -1 = empty */
                        const int32_t id = (int32_t)rd32(oa + 0x20 + 4u * (uint32_t)k);
                        if (id == -1) continue;
                        api->log("gem_probe:   slot %d effect id %d (%%100 = %d)", k, (int)id, (int)(id % 100));
                        size_t bytes = 0;
                        if (api->param_row("GemeffectParam", (uint32_t)id, &bytes))
                            dump_row("GemeffectParam", (uint32_t)id);
                        else
                            api->log("gem_probe:   GemeffectParam has no row %d", (int)id);
                    }
                }
            }
            ++shown;
        }
    }
    api->log("gem_probe: %d gem entries shown", shown);
    return 1;
}

static int g_tables_done, g_inv_done;

static void on_frame(void* user) {
    (void)user;
    if ((g_tick++ % 30u) != 0) return; /* twice a second */
    if (!g_tables_done) {
        size_t count = 0;
        if (api->param_ids("GemGenParam", 0, 0, &count) != 0) return; /* not loaded yet */
        g_tables_done = 1;
        probe_symbols();
        dump_table("GemGenParam", 3);
        dump_table("GemeffectParam", 3);
        dump_table("GemCategoryParam", 3);
        dump_table("GemDropModifyParam", 11);
        dump_table("GemDropDopingParam", 2);
        api->log("gem_probe: tables done; the inventory is dumped once a character is loaded");
    }
    if (!g_inv_done && g_inv_tries < 600) { /* about five minutes of tries, then give up */
        ++g_inv_tries;
        int pl = 0;
        int64_t lvl = 0;
        if (api->player_stat_get("level", &lvl) != 0) { FAIL("gem_probe: waiting: no character loaded yet (load a save)"); return; }
        (void)pl;
        if (probe_inventory()) {
            g_inv_done = 1;
            api->log("gem_probe: done");
        }
    }
}

BB_PLUGIN_EXPORT const BbPluginInfo bb_plugin_info = {
    BB_PLUGIN_API_VERSION, 0, "gem_probe", "Blood Gem Probe", "0.1.0", "",
    "Read-only: logs the gem tables' raw rows and which engine symbols exist. Changes nothing."};

BB_PLUGIN_EXPORT int bb_plugin_image(const BbHostApi* host) {
    if (host->version < 9 || host->size < sizeof(BbHostApi)) return 1;
    api = host;
    return api->on_frame(on_frame, 0);
}

BB_PLUGIN_EXPORT int bb_plugin_init(const BbHostApi* host) {
    (void)host;
    return 0;
}
