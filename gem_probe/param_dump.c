/* param_dump 0.2: read-only. Prints the gem param tables into the bbhost log, once, a few seconds after the game starts.
 * "pdump <table> <row id> <bytes> <hex>" per row. GemeffectParam (16101 rows) is only listed as ids and its first rows.
 * Changes nothing. */
#include "bbhost_plugin.h"

#include <stdint.h>
#include <string.h>

static const BbHostApi* api;
static unsigned g_frame;
static int g_done;
static uint32_t g_ids[32768];
static char g_hl[1024];

static void hexline(const uint8_t* b, size_t n, char* out) {
    static const char hx[] = "0123456789abcdef";
    size_t p = 0;
    for (size_t k = 0; k < n && p + 3 < sizeof g_hl; ++k) {
        out[p++] = hx[b[k] >> 4];
        out[p++] = hx[b[k] & 15];
    }
    out[p] = 0;
}

static void dump_table(const char* name, size_t max_rows) {
    size_t count = 0;
    if (api->param_ids(name, g_ids, 32768, &count) != 0) {
        api->log("pdump %s: param_ids failed", name);
        return;
    }
    if (count > 32768) count = 32768;
    api->log("pdump %s: %u rows", name, (unsigned)count);
    for (size_t i = 0; i < count && i < max_rows; ++i) {
        size_t bytes = 0;
        const uint8_t* r = (const uint8_t*)api->param_row(name, g_ids[i], &bytes);
        if (!r) continue;
        hexline(r, bytes > 512 ? 512 : bytes, g_hl);
        api->log("pdump %s %u %u %s", name, (unsigned)g_ids[i], (unsigned)bytes, g_hl);
    }
}

static uint32_t g_eff[8192];
static size_t g_neff;
static void add_eff(uint32_t id) {
    for (size_t i = 0; i < g_neff; ++i)
        if (g_eff[i] == id) return;
    if (g_neff < 8192) g_eff[g_neff++] = id;
}
static void dump_effects(void) {
    size_t count = 0;
    if (api->param_ids("GemGenParam", g_ids, 32768, &count) != 0) return;
    if (count > 32768) count = 32768;
    for (size_t i = 0; i < count; ++i) {
        size_t bytes = 0;
        const uint8_t* r = (const uint8_t*)api->param_row("GemGenParam", g_ids[i], &bytes);
        if (!r || bytes < 0x84) continue;
        for (int k = 0; k < 6; ++k) {
            int32_t id;
            memcpy(&id, r + 0x30 + 0x10 * k, 4);
            if (id >= 0) add_eff((uint32_t)id);
        }
    }
    api->log("pdump: %u distinct effect ids in GemGenParam", (unsigned)g_neff);
    for (size_t i = 0; i < g_neff; ++i) {
        size_t bytes = 0;
        const uint8_t* r = (const uint8_t*)api->param_row("GemeffectParam", g_eff[i], &bytes);
        if (!r) {
            api->log("pdump GemeffectParam %u missing", (unsigned)g_eff[i]);
            continue;
        }
        hexline(r, bytes > 512 ? 512 : bytes, g_hl);
        api->log("pdump GemeffectParam %u %u %s", (unsigned)g_eff[i], (unsigned)bytes, g_hl);
    }
}

static void on_frame(void* user) {
    (void)user;
    if (g_done || ++g_frame < 900) return; /* the tables are loaded long before this */
    g_done = 1;
    dump_effects(); /* 0.2: the GemeffectParam rows that GemGenParam rows point to (ids at +0x30, +0x40 ... +0x80) */
    api->log("pdump: done");
}

BB_PLUGIN_EXPORT const BbPluginInfo bb_plugin_info = {BB_PLUGIN_API_VERSION, 0, "param_dump", "Gem Param Dump", "0.2.0", "",
    "Read-only: prints the gem param tables into the log once. Changes nothing."};

BB_PLUGIN_EXPORT int bb_plugin_image(const BbHostApi* host) {
    if (host->version < 9 || host->size < sizeof(BbHostApi)) return 1;
    api = host;
    return api->on_frame(on_frame, 0);
}

BB_PLUGIN_EXPORT int bb_plugin_init(const BbHostApi* host) {
    (void)host;
    return 0;
}
