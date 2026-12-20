#include "host/bindings.h"

#include "core/config.h"
#include "engine/debug_menu.h"
#include "engine/menu_pointer.h"
#include "host/settings.h"
#include "host/window.h"
#include "log.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstring>
#include <string>
#include <utility>

#if defined(BBHOST_HAVE_SDL3)
#include <SDL3/SDL.h>
#endif

namespace {

// Bloodborne's pad, for the record, since every row below is one of these:
// R1 attacks, R2 is the strong attack, L1 transforms the weapon, L2 is the
// firearm (and the parry), Circle dodges and sprints, Triangle drinks a Blood
// Vial ("KG_R_U: Restore HP (Uses Blood Vial)" in the game's own help text),
// Square uses the quick item ("KG_R_L: Use item"), Cross interacts, the d-pad
// switches weapons and items, R3 locks on, the touchpad's two sides are
// Gestures and Personal Effects. That is the US disc's layout; the Japanese
// region swaps Circle and Cross, in play and in the menus alike, and the
// region comes from param.sfo (hle/system.cpp).
constexpr std::uint32_t kL3 = 0x2, kR3 = 0x4, kOptions = 0x8, kUp = 0x10, kRight = 0x20, kDown = 0x40, kLeft = 0x80,
                        kL2 = 0x100, kR2 = 0x200, kL1 = 0x400, kR1 = 0x800, kTriangle = 0x1000, kCircle = 0x2000,
                        kCross = 0x4000, kSquare = 0x8000, kTouchPad = 0x100000;

// The defaults are DS3's shape - WASD, Space to roll, E to interact, R for the
// healing item, F for the quick item, Q to lock on, Shift as the strong
// modifier, the mouse's buttons for the hands - put on Bloodborne's buttons.
const BindingInfo kInfo[kBindCount] = {
    {"move_forward", "Move Forward", "Left stick up.", 0, "W", 0},
    {"move_back", "Move Back", "Left stick down.", 0, "S", 0},
    {"move_left", "Move Left", "Left stick left.", 0, "A", 0},
    {"move_right", "Move Right", "Left stick right.", 0, "D", 0},
    // Held with the movement keys, as Dark Souls III's Left Alt: a walk.
    {"walk", "Walk", "Hold with the movement keys to walk.", 0, "Left Alt", 0},
    {"roll", "Dodge / Sprint", "Circle. Tap to dodge, hold to sprint.", kCircle, "Space", 0},
    // Circle for a short pulse only: the dodge without the sprint (roll_tap_pulse).
    {"roll_tap", "Dodge (tap only)", "Circle, a short press: dodge only, holding it does not sprint.", kCircle, nullptr, 0},

    {"attack", "Attack", "R1. With the strong attack modifier held, R2.", kR1, nullptr, 1},
    {"strong_attack", "Strong Attack", "R2. Hold to charge.", kR2, "V", 0},
    {"strong_modifier", "Strong Attack Modifier", "Held with Attack, attacks strong (R2).", 0, "Left Shift", 0},
    // The middle button is Camera Zoom Reset's, beside the wheel's zoom.
    {"transform", "Transform", "L1. Transform the trick weapon.", kL1, "C", 0},
    {"firearm", "Firearm / Parry", "L2. Shoot the left-hand weapon.", kL2, "X", 2},
    {"blood_vial", "Blood Vial", "Triangle. Restore HP with a Blood Vial.", kTriangle, "R", 0},
    {"use_item", "Use Item", "Square. Use the selected quick item.", kSquare, "F", 0},

    {"interact", "Interact", "Cross. Talk, examine, pick up, open.", kCross, "E", 0},
    {"switch_item", "Switch Item", "D-pad down. Cycle the quick items.", kDown, "Down", 0},
    {"switch_right", "Switch Right Weapon", "D-pad right.", kRight, "Right", 0},
    {"switch_left", "Switch Left Weapon", "D-pad left.", kLeft, "Left", 0},
    {"dpad_up", "D-pad Up", "D-pad up.", kUp, "Up", 0},
    // The touchpad is a button with a side: the game's key guide reads
    // "<KG_TP_L> : Gestures" and "<KG_TP_R> : Personal Effects". A press alone
    // cannot say which, so these place a finger as well (apply below).
    {"gestures", "Gestures", "The touchpad's left side.", kTouchPad, "G", 0},
    {"personal_effects", "Personal Effects", "The touchpad's right side.", kTouchPad, "T", 0},

    {"look_up", "Look Up", "Right stick up, for the camera without the mouse.", 0, "I", 0},
    {"look_down", "Look Down", "Right stick down.", 0, "K", 0},
    {"look_left", "Look Left", "Right stick left.", 0, "J", 0},
    {"look_right", "Look Right", "Right stick right.", 0, "L", 0},
    {"menu", "Menu", "Options. Open the menu.", kOptions, "Escape", 0},
    // Menus need an OK and a Back that are not the gameplay keys sharing their
    // pad bits: nobody reaches for Space to accept or E to back out.
    // Their buttons are the region's (engine/menu_pointer.h), set in apply.
    {"confirm", "Menu Confirm", "OK, in menus.", 0, "Return", 0},
    {"back", "Menu Back", "Return, in menus.", 0, "Backspace", 0},

    // What a menu reads from the shoulders and two face buttons - its pages,
    // its two shortcuts, its display and status switches - on keys of its own.
    // In play those buttons are the attacks, the firearm, Transform, the Blood
    // Vial and the quick item, whose keys stay out of the menus
    // (host_binding_in_menus): the storage box's Show Storage / Show Inventory
    // (L2 and R2) was on the firearm's X and Strong Attack's V, and a menu's
    // next page or tab (R1) on Attack's left mouse button, which in a menu is
    // the pointer's click. The game's own key guides name them
    // (engine/key_prompts.cpp).
    {"menu_page_left", "Menu Previous Page", "L1 in menus: the previous page, tab or category.", kL1, "PageUp", 0},
    {"menu_page_right", "Menu Next Page", "R1 in menus: the next page, tab or category.", kR1, "PageDown", 0},
    {"menu_shortcut_left", "Menu Shortcut (L2)", "L2 in menus: the storage box's Show Storage, the rankings' top.", kL2,
     "Home", 0},
    {"menu_shortcut_right", "Menu Shortcut (R2)", "R2 in menus: the storage box's Show Storage, your own grades.", kR2,
     "End", 0},
    {"menu_display", "Menu Toggle Display", "Square in menus: Toggle Display, Unequip, Remove, Delete.", kSquare, "F",
     0},
    {"menu_status", "Menu Toggle Status", "Triangle in menus: Toggle Status, Switch, Initialize.", kTriangle, "R", 0},

    {"lock_on", "Lock On", "R3. Lock on to a target, or reset the camera.", kR3, "Q", 0},
    {"l3", "Left Stick Press", "L3.", kL3, "Left Ctrl", 0},
    // The follow camera's distance, in the world: each press a step of the
    // Camera distance setting (10%), Reset the game's own. No pad press.
    {"zoom_in", "Camera Zoom In", "Brings the camera a step closer.", 0, nullptr, 6},
    {"zoom_out", "Camera Zoom Out", "Takes the camera a step further out.", 0, nullptr, 7},
    {"zoom_reset", "Camera Zoom Reset", "The camera back to the game's own distance.", 0, nullptr, 3},
    // The developers' debug menu: not a pad press at all. The patch opens it
    // on the touchpad's left side, which is also Gestures; this key toggles
    // the menu itself (engine/debug_menu.h), when the Debug Menu plugin is
    // on. The Key Bindings screen lists it only then.
    {"debug_menu", "Debug Menu", "Opens and closes the developers' debug menu (the Debug Menu plugin).", 0, "`", 0},
};

// The controller's seventeen buttons (host_pad_*), in PadInput's order: their
// names on the Controls page and in [pad], and the pad bit each one is.
const char* const kPadNames[kPadInputs] = {"Cross", "Circle", "Square", "Triangle", "L1", "R1", "L2", "R2",
                                           "L3", "R3", "Options", "Touchpad", "D-pad Up", "D-pad Down", "D-pad Left", "D-pad Right",
                                           "Back / Select / Share"};
const char* const kPadTokens[kPadInputs] = {"Cross", "Circle", "Square", "Triangle", "L1", "R1", "L2", "R2",
                                            "L3", "R3", "Options", "Touchpad", "Up", "Down", "Left", "Right", "Back"};
const std::uint32_t kPadBits[kPadInputs] = {kCross, kCircle, kSquare, kTriangle, kL1, kR1, kL2, kR2,
                                            kL3, kR3, kOptions, kTouchPad, kUp, kDown, kLeft, kRight,
                                            kTouchPad};  // Back: the touchpad's press, whose left side it holds
// What each button gives in play: the button whose bit it presses, itself
// until rebound. Always a permutation (a rebind swaps two).
std::atomic<int> g_pad_gives[kPadInputs] = {kPadCross, kPadCircle, kPadSquare, kPadTriangle, kPadL1, kPadR1, kPadL2, kPadR2,
                                            kPadL3, kPadR3, kPadOptions, kPadTouchpad, kPadUp, kPadDown, kPadLeft, kPadRight,
                                            kPadBack};
std::atomic<int> g_pad_capture{-1};
// Personal Effects' own button (host_pad_effects_extra).
std::atomic<int> g_effects_extra{kPadExtraTouchpad};
const char* const kExtraNames[kPadExtras] = {"Touchpad (right)", "Share", "Paddle 1", "Paddle 2", "Paddle 3", "Paddle 4"};
const char* const kExtraTokens[kPadExtras] = {"Touchpad", "Share", "Paddle1", "Paddle2", "Paddle3", "Paddle4"};
std::atomic<std::int64_t> g_pad_capture_ms{0};

int pad_input_of_bit(std::uint32_t bit) {
    for (int i = 0; i < kPadInputs; ++i) {
        if (kPadBits[i] == bit) return i;
    }
    return -1;
}

// Earlier names a bbhost.toml may still use.
const struct {
    const char* old_name;
    int action;
} kAliases[] = {
    {"dpad_down", kBindSwitchItem}, {"dpad_left", kBindSwitchLeft}, {"dpad_right", kBindSwitchRight},
};

std::atomic<int> g_key[kBindCount];
// What has to be held with the action's own key or button (Ctrl + V, Tab + Left Button): a keyboard
// key or a mouse button, 0 for none. Both must be down.
std::atomic<int> g_wkey[kBindCount];
std::atomic<int> g_wmouse[kBindCount];
// Whether that input is down, as the keyboard and the mouse last read it (each device is read on its own).
std::atomic<bool> g_with_kbd[kBindCount], g_with_mouse_down[kBindCount];
std::atomic<bool> g_chord_dev[2][kBindCount];  // a chord's action held, per device
std::atomic<int> g_mouse[kBindCount];

std::atomic<int> g_capture{-1};
std::atomic<int> g_capture_slot{0};  // what a capture fills: 0 the action's own key or button, 1 the input held with it
// The Debug Menu key: held per device (keyboard, mouse), since each device's
// actions are read on their own, and a press queued for the pad read.
std::atomic<bool> g_debug_held[2], g_debug_toggle{false};

void note_debug_key(int device, bool down) {
    if (!down) {
        g_debug_held[device].store(false, std::memory_order_relaxed);
    } else if (!g_debug_held[device].exchange(true) && debug_menu_active()) {
        g_debug_toggle.store(true);
    }
}
// The zoom actions likewise: held per device, each press queued for the pad
// read as a step (Out +1, In -1) or a reset (host_bind_take_zoom).
std::atomic<bool> g_zoom_held[2][3];
std::atomic<int> g_zoom_steps{0};
std::atomic<bool> g_zoom_reset{false};

void note_zoom_keys(int device, const bool held[kBindCount]) {
    const int actions[3] = {kBindZoomIn, kBindZoomOut, kBindZoomReset};
    for (int k = 0; k < 3; ++k) {
        const bool down = held[actions[k]];
        if (g_zoom_held[device][k].exchange(down) || !down) continue;
        if (k == 2) {
            g_zoom_reset.store(true);
        } else {
            g_zoom_steps.fetch_add(k == 0 ? -1 : 1);
        }
    }
}
std::atomic<int> g_capture_done{-1};
std::atomic<bool> g_hold{false};  // after a capture: blocked until nothing is held
std::atomic<std::int64_t> g_hold_ms{0};  // when that hold began
std::atomic<std::int64_t> g_capture_ms{0};  // when the capture began

std::int64_t now_ms() {
    return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch())
        .count();
}

int scancode_from_name(const std::string& name) {
#if defined(BBHOST_HAVE_SDL3)
    return static_cast<int>(SDL_GetScancodeFromName(name.c_str()));
#else
    (void)name;
    return 0;
#endif
}

const char* scancode_name(int sc) {
#if defined(BBHOST_HAVE_SDL3)
    const char* n = SDL_GetScancodeName(static_cast<SDL_Scancode>(sc));
    return n && *n ? n : nullptr;
#else
    (void)sc;
    return nullptr;
#endif
}

// Mouse 1..5 are the buttons; 6 and 7 the wheel turned up and down, which the
// pad read makes a short press of each notch (hle/system.cpp).
constexpr int kMouseInputs = 7;
const char* const kMouseNames[kMouseInputs + 1] = {nullptr,  "Left Button", "Right Button", "Middle Button",
                                                   "Button 4", "Button 5", "Wheel Up", "Wheel Down"};
// The same where the name has to fit in a sentence.
const char* const kMouseShort[kMouseInputs + 1] = {nullptr, "L Mouse", "R Mouse", "M Mouse", "Mouse 4", "Mouse 5", "Wheel Up", "Wheel Down"};
// Their names in [keys]: Mouse1..Mouse5, WheelUp, WheelDown.
std::string mouse_token(int m) { return m == 6 ? "WheelUp" : m == 7 ? "WheelDown" : "Mouse" + std::to_string(m); }

std::string trim(std::string v) {
    while (!v.empty() && (v.back() == ' ' || v.back() == '\t' || v.back() == '"')) v.pop_back();
    std::size_t i = 0;
    while (i < v.size() && (v[i] == ' ' || v[i] == '\t' || v[i] == '"')) ++i;
    return v.substr(i);
}

int action_named(const char* name) {
    for (int a = 0; a < kBindCount; ++a) {
        if (std::strcmp(name, kInfo[a].key) == 0) return a;
    }
    for (const auto& al : kAliases) {
        if (std::strcmp(name, al.old_name) == 0) return al.action;
    }
    return -1;
}

// Bumped by every change, for consumers that cache what they built from a
// binding (host_bindings_serial).
std::atomic<std::uint64_t> g_serial{1};

// One input: a key name, Mouse1..Mouse5, WheelUp or WheelDown ("none" and "" are no input).
// False, with a log line, when it is none of them.
bool parse_input(int a, const std::string& tok, const std::string& text, const char* where, int* key, int* mouse) {
    *key = 0;
    *mouse = 0;
    if (tok.empty() || tok == "none") return true;
    if (tok.size() == 6 && tok.rfind("Mouse", 0) == 0 && tok[5] >= '1' && tok[5] <= '5') {
        *mouse = tok[5] - '0';
        return true;
    }
    if (tok == "WheelUp" || tok == "WheelDown") {
        *mouse = tok == "WheelUp" ? 6 : 7;
        return true;
    }
    const int sc = scancode_from_name(tok);
    if (!sc) {
        host_log("keys: %s: %s = \"%s\" - \"%s\" is not an SDL key name", where, kInfo[a].key, text.c_str(), tok.c_str());
        return false;
    }
    *key = sc;
    return true;
}

// "E", "Mouse2", "X, Mouse2", "Left Ctrl + V", "Tab + Mouse1", "none": the whole binding. The
// action's own key and mouse button, either of which works (comma), and - after a " + " - the
// input that has to be held with them: "Left Ctrl + V" is V held with Left Ctrl, "Tab + Mouse1"
// the left button held with Tab. The held-with input is a key or a mouse button, and goes for the
// action's key and its button both. 0 for none.
void parse_binding(int a, const std::string& text, const char* where, int* key_out, int* mouse_out, int* wkey_out,
                   int* wmouse_out) {
    int key = 0, mouse = 0, wkey = 0, wmouse = 0;
    std::size_t pos = 0;
    while (pos <= text.size()) {
        std::size_t end = text.find(',', pos);
        if (end == std::string::npos) end = text.size();
        std::string tok = trim(text.substr(pos, end - pos));
        pos = end + 1;
        if (const std::size_t plus = tok.find(" + "); plus != std::string::npos) {
            int wk = 0, wm = 0;
            if (parse_input(a, trim(tok.substr(0, plus)), text, where, &wk, &wm)) {
                if (wk) { wkey = wk; wmouse = 0; }
                if (wm) { wmouse = wm; wkey = 0; }
            }
            tok = trim(tok.substr(plus + 3));
        }
        int k = 0, m = 0;
        if (!parse_input(a, tok, text, where, &k, &m)) continue;
        if (k) key = k;
        if (m) mouse = m;
    }
    *key_out = key;
    *mouse_out = mouse;
    *wkey_out = wkey;
    *wmouse_out = wmouse;
}

void set_from_text(int a, const std::string& text, const char* where) {
    int key = 0, mouse = 0, wkey = 0, wmouse = 0;
    parse_binding(a, text, where, &key, &mouse, &wkey, &wmouse);
    g_key[a].store(key, std::memory_order_relaxed);
    g_wkey[a].store(wkey, std::memory_order_relaxed);
    g_wmouse[a].store(wmouse, std::memory_order_relaxed);
    g_mouse[a].store(mouse, std::memory_order_relaxed);
    g_serial.fetch_add(1, std::memory_order_relaxed);
}

}  // namespace

std::uint64_t host_bindings_serial() { return g_serial.load(std::memory_order_relaxed); }

const BindingInfo& host_binding_info(int action) { return kInfo[action < 0 || action >= kBindCount ? 0 : action]; }

int host_binding_in_menus(int action) {
    switch (action) {
        case kBindConfirm:
        case kBindBack:
        case kBindMenuPageL:
        case kBindMenuPageR:
        case kBindMenuShortL:
        case kBindMenuShortR:
        case kBindMenuDisplay:
        case kBindMenuStatus:
            return 1;
        case kBindAttack:
        case kBindStrong:
        case kBindStrongMod:
        case kBindTransform:
        case kBindFirearm:
        case kBindBloodVial:
        case kBindUseItem:
            return -1;
        default:
            return 0;
    }
}

void host_bindings_load_defaults() {
    for (int a = 0; a < kBindCount; ++a) {
        g_key[a].store(kInfo[a].def_key ? scancode_from_name(kInfo[a].def_key) : 0, std::memory_order_relaxed);
        g_wkey[a].store(0, std::memory_order_relaxed);
        g_wmouse[a].store(0, std::memory_order_relaxed);
        g_mouse[a].store(kInfo[a].def_mouse, std::memory_order_relaxed);
    }
    for (const auto& [name, value] : config().keys) {
        const int a = action_named(name.c_str());
        if (a < 0) {
            host_log("keys: bbhost.toml names no action \"%s\"", name.c_str());
            continue;
        }
        set_from_text(a, value, "bbhost.toml");
    }
}

bool host_bindings_parse(const char* name, const char* value) {
    const int a = action_named(name);
    if (a < 0) return false;
    set_from_text(a, value, "options");
    return true;
}

static void pad_save(std::FILE* f);  // below

void host_bindings_save(std::FILE* f) {
    std::fprintf(f, "\n[keys]\n");
    for (int a = 0; a < kBindCount; ++a) {
        std::string v;
        if (const char* n = scancode_name(g_key[a].load(std::memory_order_relaxed))) v = n;
        if (const int m = g_mouse[a].load(std::memory_order_relaxed)) {
            v += v.empty() ? "" : ", ";
            v += mouse_token(m);
        }
        // What is held with it, as "Left Ctrl + V".
        const int wk = g_wkey[a].load(std::memory_order_relaxed), wm = g_wmouse[a].load(std::memory_order_relaxed);
        const char* wn = wk ? scancode_name(wk) : nullptr;
        const std::string with = wn ? std::string(wn) : wm ? mouse_token(wm) : std::string();
        if (!with.empty()) v = with + " + " + (v.empty() ? "none" : v);
        std::fprintf(f, "%s = \"%s\"\n", kInfo[a].key, v.empty() ? "none" : v.c_str());
    }
    pad_save(f);
}

int host_binding_key(int action) { return action >= 0 && action < kBindCount ? g_key[action].load() : 0; }
int host_binding_with_key(int action) { return action >= 0 && action < kBindCount ? g_wkey[action].load() : 0; }
int host_binding_with_mouse(int action) { return action >= 0 && action < kBindCount ? g_wmouse[action].load() : 0; }
int host_binding_mouse(int action) { return action >= 0 && action < kBindCount ? g_mouse[action].load() : 0; }

void host_binding_describe(int action, char* out, std::size_t n) {
    if (!n) return;
    // A lone ` is a speck in the menu's font.
    const auto key_text = [](int sc) -> const char* {
        const char* k = scancode_name(sc);
        return k && std::strcmp(k, "`") == 0 ? "` (backtick)" : k;
    };
    std::string text;
    const auto add = [&text](const char* part) {
        if (!part) return;
        if (!text.empty()) text += "  /  ";
        text += part;
    };
    add(key_text(host_binding_key(action)));
    const int m = host_binding_mouse(action);
    add(m >= 1 && m <= kMouseInputs ? kMouseNames[m] : nullptr);
    const int wk = host_binding_with_key(action), wm = host_binding_with_mouse(action);
    const char* with = wk ? key_text(wk) : (wm >= 1 && wm <= kMouseInputs ? kMouseNames[wm] : nullptr);
    if (with) text = std::string(with) + " + " + (text.empty() ? "..." : text);
    std::snprintf(out, n, "%s", text.empty() ? "Unbound" : text.c_str());
}

void host_binding_prompt(int action, char* out, std::size_t n) {
    if (!n) return;
    out[0] = '\0';
    const char* k = scancode_name(host_binding_key(action));
    const int m = host_binding_mouse(action);
    // The key first: a player who bound both reads the key in a sentence more
    // easily than "Left Button", and the prompt has room for one.
    const char* what = k ? k : m >= 1 && m <= kMouseInputs ? kMouseShort[m] : nullptr;
    if (!what) return;
    const int wk = host_binding_with_key(action), wm = host_binding_with_mouse(action);
    const char* with = wk ? scancode_name(wk) : (wm >= 1 && wm <= kMouseInputs ? kMouseShort[wm] : nullptr);
    if (with) std::snprintf(out, n, "%s + %s", with, what);
    else std::snprintf(out, n, "%s", what);
}

namespace {

// Two opposite directions held at once cancel, as Dark Souls III's keyboard
// does (its digital-to-analog converter sums each axis's keys). Pressing A
// while sprinting on W+D so runs straight on until D is let go - two turns of
// 45 degrees. Letting the newer key win instead (#51's first cut) turned the
// stick 90 degrees in one frame, past the character script's 90-degree
// sprint-turn threshold, and the character spun as if told to turn round.
constexpr int kOpposites[4][2] = {
    {kBindMoveF, kBindMoveB}, {kBindMoveL, kBindMoveR}, {kBindLookU, kBindLookD}, {kBindLookL, kBindLookR}};

// Walk and Dodge / Sprint held on a mouse button, for the keyboard's movement
// keys (the mouse is read on the pad read, the keyboard on the window's update).
std::atomic<bool> g_walk_on_mouse{false}, g_roll_on_mouse{false};

// How far the movement keys push the stick while Walk is held, of a full push.
// Measured in the Hunter's Dream: under 35% the character stands, from 40% to
// 80% it walks (1.65 m/s), at a full push it runs (3.7 m/s) - so the middle of
// the walk, with room either side.
constexpr float kWalkPush = 0.6f;

// The keyboard's movement keys - whichever keys Move Forward, Back, Left and
// Right are bound to - move the stick as a thumb does rather than in one step.
// The keyboard's only (device 0, the window's thread): the mouse's buttons push
// at once, and a pad's sticks are its own and never come through here.
//  - From standing the push ramps up to full over kMoveRampMs.
//  - While Dodge / Sprint is held, a change of direction turns the stick
//    round the edge at its push, by at most 90 degrees in kMoveTurnMs (about
//    45 between two of the game's frames at 30 fps, as much as D added to W
//    always turned at once), and right round by the front (W+A to S+D goes
//    through W+D). The character script stops a sprint whose stick swings 90
//    degrees or more between two frames: W+A and W+D swapped at once ended
//    it, and W+D meeting A spun the hunter round (f9227ee5).
//  - A straight reversal - a key to its opposite with the other axis idle, A
//    to D or W to S, typed with a gap (up to kMoveRestMs) or with the two
//    cancelling between - flips the stick at once, as a thumb flicks a stick
//    across: the game's quick turn, as with a pad and v0.2.21's push. The keys
//    decide it, not where the stick is, so a reversal that comes while the
//    stick is still turning (W, D, then A at once) flips as well.
//  - Without it the stick points where the keys do at once, as it always has,
//    so letting go - the dodge - goes the way the keys point, never part of
//    the way round.
//  - Letting go of every movement key puts the stick at rest at once, but the
//    push and the direction are kept for kMoveRestMs: a change of direction is
//    typed as one key let go and the next pressed a few milliseconds later,
//    and starting from rest there took the stick through the walk for several
//    frames (v0.2.22) - a sprint turning from W to D slowed. Longer than that,
//    the next key is a start from standing.
constexpr float kMoveRampMs = 66.0f;
constexpr float kMoveTurnMs = 70.0f;
constexpr float kMoveRestMs = 150.0f;
constexpr float kQuarterTurn = 1.5707963f, kHalfTurn = 3.1415927f, kFullTurn = 6.2831853f;
float g_move_push = 0.0f;   // 0 at rest, 1 the full push
float g_move_angle = 0.0f;  // where the stick points: 0 forward, positive to the right (radians)
int g_move_x = 0, g_move_y = 0;  // the keys' last direction, kept over a gap as the push is
std::chrono::steady_clock::time_point g_move_at{}, g_move_held_at{};

// The stick for the movement keys held (x, y each -1, 0 or 1) at `now`, in a
// sprint or not: how far it is pushed (0..1) and which way (g_move_angle).
float move_stick(int x, int y, bool sprint, std::chrono::steady_clock::time_point now) {
    const float ms = std::clamp(std::chrono::duration<float, std::milli>(now - g_move_at).count(), 0.0f, kMoveTurnMs);
    g_move_at = now;
    if (x == 0 && y == 0) {
        if (std::chrono::duration<float, std::milli>(now - g_move_held_at).count() > kMoveRestMs) g_move_push = 0.0f;
        return 0.0f;
    }
    const float want = std::atan2(static_cast<float>(x), static_cast<float>(-y));
    const bool flip = (x != 0 && y == 0 && g_move_y == 0 && x == -g_move_x) ||
                      (y != 0 && x == 0 && g_move_x == 0 && y == -g_move_y);
    g_move_x = x;
    g_move_y = y;
    if (g_move_push <= 0.0f || !sprint || flip) {
        g_move_angle = want;  // from standing, not sprinting, or a straight reversal: where the keys point
    } else {
        float turn = std::remainder(want - g_move_angle, kFullTurn);
        if (std::fabs(turn) > kHalfTurn - 0.01f) {
            // Right round, both axes (W+A to S+D): by the front, whichever side that is.
            turn = std::fabs(std::remainder(g_move_angle + kQuarterTurn, kFullTurn)) <=
                           std::fabs(std::remainder(g_move_angle - kQuarterTurn, kFullTurn))
                       ? kHalfTurn
                       : -kHalfTurn;
        }
        const float step = kQuarterTurn * ms / kMoveTurnMs;
        g_move_angle =
            std::fabs(turn) <= step ? want : std::remainder(g_move_angle + std::copysign(step, turn), kFullTurn);
    }
    g_move_push = std::min(1.0f, g_move_push + std::min(ms, kMoveRampMs) / kMoveRampMs);
    g_move_held_at = now;
    return g_move_push;
}

}  // namespace

// ---- Held-with inputs (Ctrl + V, Tab + Left Button) --------------------------------
namespace {
// An action whose own input is down counts only with its held-with input down too, on the keyboard
// or the mouse: `with_key_down` is the keyboard's state of it, read here; the mouse's is the last
// read of host_bindings_mouse_held.
bool with_satisfied(int a, bool with_key_down) {
    if (g_wkey[a].load(std::memory_order_relaxed)) return with_key_down;
    if (g_wmouse[a].load(std::memory_order_relaxed)) return g_with_mouse_down[a].load(std::memory_order_relaxed);
    return true;
}

// An input that serves as some chord's held-with input (the left button of Tab + Left Button, the Left
// Ctrl of Ctrl + V) is pressed before the chord's own key, so its plain action must not go out at once:
// it waits kChordGraceMs. A chord that comes in that time takes the press (the plain action does not
// go out at all, for as long as the press lasts); let go sooner, it is a tap, given as a short pulse;
// held longer, it goes out from then on.
constexpr int kChordGraceMs = 200;
constexpr int kChordTapMs = 100;

// While a chord is held, the actions that sit on the same key or button alone, or on the key held
// with it, stand down: Ctrl + V is not also V, and not the Left Ctrl's own action either. An
// action with a held-with input of its own is a chord itself and is left to its own rule.
void chords_take_over(int device, bool held[kBindCount]) {
    using clk = std::chrono::steady_clock;
    static bool was_down[2][kBindCount], cancelled[2][kBindCount];
    static clk::time_point down_since[2][kBindCount], pulse_until[2][kBindCount];
    bool raw[kBindCount];
    for (int a = 0; a < kBindCount; ++a) {
        raw[a] = held[a];
        if (g_wkey[a].load(std::memory_order_relaxed) || g_wmouse[a].load(std::memory_order_relaxed))
            g_chord_dev[device][a].store(held[a], std::memory_order_relaxed);
    }
    for (int a = 0; a < kBindCount; ++a) {
        const int wk = g_wkey[a].load(std::memory_order_relaxed), wm = g_wmouse[a].load(std::memory_order_relaxed);
        if (!wk && !wm) continue;
        if (!g_chord_dev[0][a].load(std::memory_order_relaxed) && !g_chord_dev[1][a].load(std::memory_order_relaxed)) continue;
        const int ak = g_key[a].load(std::memory_order_relaxed), am = g_mouse[a].load(std::memory_order_relaxed);
        for (int b = 0; b < kBindCount; ++b) {
            if (b == a || !held[b] || g_wkey[b].load(std::memory_order_relaxed) || g_wmouse[b].load(std::memory_order_relaxed))
                continue;
            const int bk = g_key[b].load(std::memory_order_relaxed), bm = g_mouse[b].load(std::memory_order_relaxed);
            const bool same = device == 0 ? bk != 0 && (bk == ak || bk == wk) : bm != 0 && (bm == am || bm == wm);
            if (same) held[b] = false;
        }
    }
    // The wait for a chord's held-with input's own action.
    const auto now = clk::now();
    for (int b = 0; b < kBindCount; ++b) {
        if (g_wkey[b].load(std::memory_order_relaxed) || g_wmouse[b].load(std::memory_order_relaxed)) {
            was_down[device][b] = false;
            continue;
        }
        const int x = device == 0 ? g_key[b].load(std::memory_order_relaxed) : g_mouse[b].load(std::memory_order_relaxed);
        bool is_with = false, chord_on = false;
        for (int a = 0; x != 0 && a < kBindCount; ++a) {
            if (a == b || (device == 0 ? g_wkey[a] : g_wmouse[a]).load(std::memory_order_relaxed) != x) continue;
            is_with = true;
            if (g_chord_dev[0][a].load(std::memory_order_relaxed) || g_chord_dev[1][a].load(std::memory_order_relaxed)) chord_on = true;
        }
        if (!is_with) {
            was_down[device][b] = false;
            continue;
        }
        const bool down = raw[b];
        if (down && !was_down[device][b]) {
            down_since[device][b] = now;
            cancelled[device][b] = false;
        }
        if (down && chord_on) cancelled[device][b] = true;
        const bool waiting = now - down_since[device][b] < std::chrono::milliseconds(kChordGraceMs);
        if (down) {
            if (cancelled[device][b] || waiting) held[b] = false;
        } else {
            if (was_down[device][b] && !cancelled[device][b] && waiting)
                pulse_until[device][b] = now + std::chrono::milliseconds(kChordTapMs);
            held[b] = now < pulse_until[device][b];
        }
        was_down[device][b] = down;
    }
}
}  // namespace

// ---- Dodge (tap only) ------------------------------------------------------------
namespace {
// A press of its key or mouse button gives the dodge button a short pulse and
// nothing more, however long it is held, so it never sprints. The pulse's
// length is the "Dodge only press" setting (host_settings_ref().dodge_tap_ms).
// One state per device (0 the keyboard, 1 the mouse), read on every frame.
// With a Dodge (tap only) key or button set, Dodge / Sprint is the sprint alone:
// the game rolls when a short press of the button is let go, so the press is
// held back until a direction is held and it has lasted kSprintStartDelayMs,
// then given for as long as the key stays down, and for at least
// kSprintMinHoldMs - let go sooner the game would read it as a roll. Standing
// still it is never given: the game would read the release as a backstep.
// 350 and 500 still rolled on a short press; 700 does not.
constexpr int kSprintMinHoldMs = 700;
// How long the press is held back before it is given, so a brush of the key is not a sprint.
constexpr int kSprintStartDelayMs = 80;
// Keyboard movement keys, so the mouse sprint also knows a direction is held.
std::atomic<bool> g_move_held{false};
void roll_sprint_only(int device, bool held[kBindCount]) {
    using clk = std::chrono::steady_clock;
    static bool was_down[2], on[2];
    static clk::time_point down_since[2], on_since[2];
    if (g_key[kBindRollTap].load(std::memory_order_relaxed) == 0 &&
        g_mouse[kBindRollTap].load(std::memory_order_relaxed) == 0) {
        was_down[device] = on[device] = false;
        return;
    }
    const auto now = clk::now();
    const bool down = held[kBindRoll];
    // Standing still the game reads the release as a backstep, so the press waits for a direction.
    const bool keys_move = held[kBindMoveF] || held[kBindMoveB] || held[kBindMoveL] || held[kBindMoveR];
    if (device == 0) g_move_held.store(keys_move, std::memory_order_relaxed);
    const bool moving = device == 0 ? keys_move : g_move_held.load(std::memory_order_relaxed);
    if (down && !was_down[device]) down_since[device] = now;
    was_down[device] = down;
    if (down && !on[device] && moving && now - down_since[device] >= std::chrono::milliseconds(kSprintStartDelayMs)) {
        on[device] = true;
        on_since[device] = now;
    }
    if (on[device] && !down && now - on_since[device] >= std::chrono::milliseconds(kSprintMinHoldMs)) on[device] = false;
    held[kBindRoll] = on[device];
}

// Dodging out of a sprint: the sprint holds the dodge button down, and a button
// that is already down cannot be pressed again, so the dodge would wait for the
// sprint key to be let go. So the sprint's press is lifted for kDodgeGapMs, the
// dodge pulse follows, then another gap; if the sprint key is still down by
// then the sprint goes on, held for at least kSprintMinHoldMs so the game does
// not read the new short press as a roll. roll_down: the Dodge / Sprint key
// itself is down, before the sprint-only filter held it back or kept it on.
constexpr int kDodgeGapMs = 60;
void roll_tap_pulse(int device, bool held[kBindCount], bool roll_down) {
    using clk = std::chrono::steady_clock;
    static bool was_down[2], resume[2];
    static clk::time_point pulse_from[2], pulse_until[2], cut_until[2], keep_until[2];
    const auto now = clk::now();
    const auto ms = [](int n) { return std::chrono::milliseconds(n); };
    const int pulse_ms = std::clamp(host_settings_ref().dodge_tap_ms, 5, 150);  // the Dodge only press slider
    const bool down = held[kBindRollTap];
    if (down && !was_down[device]) {
        const bool sprinting = held[kBindRoll] || now < keep_until[device];
        keep_until[device] = clk::time_point{};
        if (sprinting) {
            pulse_from[device] = now + ms(kDodgeGapMs);
            cut_until[device] = pulse_from[device] + ms(pulse_ms + kDodgeGapMs);
            resume[device] = true;
        } else {
            pulse_from[device] = now;
            cut_until[device] = now;
            resume[device] = false;
        }
        pulse_until[device] = pulse_from[device] + ms(pulse_ms);
    }
    was_down[device] = down;
    held[kBindRollTap] = now >= pulse_from[device] && now < pulse_until[device];
    if (now >= cut_until[device] && resume[device]) {
        resume[device] = false;
        if (roll_down) keep_until[device] = now + ms(kSprintMinHoldMs);
    }
    if (now < keep_until[device]) held[kBindRoll] = true;
    if (now < cut_until[device]) held[kBindRoll] = false;
}
}  // namespace

void host_bindings_keys_held(const bool* keys, int nkeys, bool held[kBindCount]) {
    for (int a = 0; a < kBindCount; ++a) {
        const int sc = g_key[a].load(std::memory_order_relaxed), wk = g_wkey[a].load(std::memory_order_relaxed);
        const bool with_on = wk > 0 && wk < nkeys && keys[wk];
        g_with_kbd[a].store(with_on, std::memory_order_relaxed);
        held[a] = sc > 0 && sc < nkeys && keys[sc] && with_satisfied(a, with_on);
    }
    chords_take_over(0, held);
    for (const auto& pair : kOpposites) {
        if (held[pair[0]] && held[pair[1]]) held[pair[0]] = held[pair[1]] = false;
    }
    const bool roll_down_keys = held[kBindRoll];
    roll_sprint_only(0, held);
    roll_tap_pulse(0, held, roll_down_keys);
    held[kBindWalk] = held[kBindWalk] || g_walk_on_mouse.load(std::memory_order_relaxed);
    note_debug_key(0, held[kBindDebugMenu]);
    note_zoom_keys(0, held);
}

void host_bindings_mouse_held(std::uint32_t buttons, bool held[kBindCount]) {
    for (int a = 0; a < kBindCount; ++a) {
        const int m = g_mouse[a].load(std::memory_order_relaxed), wm = g_wmouse[a].load(std::memory_order_relaxed);
        const bool with_on = wm >= 1 && wm <= kMouseInputs && (buttons & (1u << (wm - 1)));
        g_with_mouse_down[a].store(with_on, std::memory_order_relaxed);
        const bool with_ok = g_wkey[a].load(std::memory_order_relaxed) ? g_with_kbd[a].load(std::memory_order_relaxed)
                             : wm                                       ? with_on
                                                                        : true;
        held[a] = m >= 1 && m <= kMouseInputs && (buttons & (1u << (m - 1))) && with_ok;
    }
    chords_take_over(1, held);
    const bool roll_down_mouse = held[kBindRoll];
    roll_sprint_only(1, held);
    g_walk_on_mouse.store(held[kBindWalk], std::memory_order_relaxed);
    g_roll_on_mouse.store(held[kBindRoll], std::memory_order_relaxed);
    roll_tap_pulse(1, held, roll_down_mouse);
    note_debug_key(1, held[kBindDebugMenu]);
    note_zoom_keys(1, held);
}

void host_bindings_apply(const bool held[kBindCount], bool strong, PadState& p, int device,
                         std::chrono::steady_clock::time_point now) {
    bool any = false;
    const std::uint32_t before = p.buttons;  // what a controller holds, which a menu keeps
    // The Asian releases swap Cross and Circle in play as well as in the menus. The rows are actions,
    // so the buttons are exchanged here, for the keyboard and the mouse alike, whenever swap_ab is on
    // (menu_region_confirm_button follows it); Confirm and Back follow menu_confirm_button.
    const bool swap_ab = menu_region_confirm_button() == kCircle;
    for (int a = 0; a < kBindCount; ++a) {
        // The Debug Menu key and the zoom set no pad bit: their presses were
        // queued when they were read, and the pad read acts on them on the
        // game's thread (host_bind_take_debug_toggle, host_bind_take_zoom).
        if (!held[a] || a == kBindDebugMenu || a == kBindZoomIn || a == kBindZoomOut || a == kBindZoomReset) continue;
        any = true;
        std::uint32_t bit = kInfo[a].button;
        // Shift is the strong-attack modifier, as in DS3: one key rather than
        // a second binding for every attack.
        if (a == kBindAttack && strong) bit = kR2;
        if (a == kBindConfirm) {
            bit = menu_confirm_button();
        } else if (a == kBindBack) {
            bit = menu_back_button();
        } else if (swap_ab) {
            if (bit == kCross) bit = kCircle;
            else if (bit == kCircle) bit = kCross;
        }
        const int where = host_binding_in_menus(a);
        if (where > 0) {
            // A menu's alone: the pad read adds it while a menu has the input.
            p.menu_buttons |= bit;
            continue;
        }
        p.buttons |= bit;
        if (where < 0) p.play_buttons |= bit & ~before;
        if (bit == kR2) p.r2 = 255;  // the triggers are analogue as well as buttons
        if (bit == kL2) p.l2 = 255;
        switch (a) {
            case kBindLookU: p.ry = kStickLow; break;
            case kBindLookD: p.ry = kStickHigh; break;
            case kBindLookL: p.rx = kStickLow; break;
            case kBindLookR: p.rx = kStickHigh; break;
            case kBindGestures:
            case kBindEffects:
                // One quarter in from the edge, half way down, and a stable id
                // for as long as it is held: the game tracks fingers by id, so a
                // new one every frame would read as tapping.
                if (p.touch_count < 2) {
                    PadState::Touch& t = p.touch[p.touch_count++];
                    t.x = static_cast<std::uint16_t>(a == kBindEffects ? kPadTouchW * 3 / 4 : kPadTouchW / 4);
                    t.y = static_cast<std::uint16_t>(kPadTouchH / 2);
                    t.id = 200;
                    t.down = true;
                }
                break;
            default: break;
        }
    }
    // The movement keys: a full push each way, a diagonal the square's corner
    // (as Dark Souls III's keys give) - or, with Walk held, a gentle push the
    // game reads as a walk, a diagonal's two axes shortened so that its reach,
    // and so the walk, is the same. Opposite keys cancel (keys_held above).
    // The keyboard's stick ramps, and in a sprint turns, as a thumb moves it
    // (move_stick): between the keys' own directions it runs along the
    // square's edge (the walk's circle), never inside it.
    const int x = (held[kBindMoveR] ? 1 : 0) - (held[kBindMoveL] ? 1 : 0);
    const int y = (held[kBindMoveB] ? 1 : 0) - (held[kBindMoveF] ? 1 : 0);
    if (device == 0) {
        const float push = move_stick(x, y, held[kBindRoll] || g_roll_on_mouse.load(std::memory_order_relaxed), now);
        if (push > 0.0f) {
            const float sx = std::sin(g_move_angle), sy = -std::cos(g_move_angle);
            const float edge = held[kBindWalk] ? kWalkPush : 1.0f / std::max(std::fabs(sx), std::fabs(sy));
            const float r = static_cast<float>(kStickHigh - kStickRest) * push * edge;
            // An axis the keys do not push is left as a controller has it.
            const long ix = std::lround(sx * r), iy = std::lround(sy * r);
            if (ix != 0) p.lx = static_cast<std::uint8_t>(kStickRest + ix);
            if (iy != 0) p.ly = static_cast<std::uint8_t>(kStickRest + iy);
        }
    } else if (x != 0 || y != 0) {
        float r = static_cast<float>(kStickHigh - kStickRest);
        if (held[kBindWalk]) r *= kWalkPush / (x != 0 && y != 0 ? std::sqrt(2.0f) : 1.0f);
        const int reach = static_cast<int>(std::lround(r));
        if (x != 0) p.lx = static_cast<std::uint8_t>(kStickRest + x * reach);
        if (y != 0) p.ly = static_cast<std::uint8_t>(kStickRest + y * reach);
    }
    if (any) p.connected = true;
}

void host_bindings_menu_pad(PadState& p) {
    // The triggers are analogue as well as buttons.
    if (p.play_buttons & kL2) p.l2 = 0;
    if (p.play_buttons & kR2) p.r2 = 0;
    p.buttons = (p.buttons & ~p.play_buttons) | p.menu_buttons;
    if (p.menu_buttons & kL2) p.l2 = 255;
    if (p.menu_buttons & kR2) p.r2 = 255;
}

void host_bind_capture_begin(int action, int slot) {
    if (action < 0 || action >= kBindCount) return;
    g_capture_ms.store(now_ms(), std::memory_order_relaxed);
    g_capture_slot.store(slot == 1 ? 1 : 0, std::memory_order_relaxed);
    g_capture.store(action, std::memory_order_relaxed);
    host_log("keys: rebinding %s - press a key or a mouse button, or turn the wheel (Escape cancels, Delete unbinds)",
             kInfo[action].key);
}

int host_bind_capturing() { return g_capture.load(std::memory_order_relaxed); }
int host_bind_capture_slot() { return g_capture_slot.load(std::memory_order_relaxed); }

namespace {
// Whether two actions can work at the same time, so must not share a key.
bool contexts_meet(int a, int b) { return host_binding_in_menus(a) * host_binding_in_menus(b) != -1; }
// Two actions clash on a key or button only when they ask for the same held-with input as well (none
// and none included): Ctrl + V and V are two bindings, and so are V and Tab + V.
bool same_with(int a, int b) {
    return g_wkey[a].load(std::memory_order_relaxed) == g_wkey[b].load(std::memory_order_relaxed) &&
           g_wmouse[a].load(std::memory_order_relaxed) == g_wmouse[b].load(std::memory_order_relaxed);
}
bool clash(int a, int b) { return b != a && contexts_meet(a, b) && same_with(a, b); }
// After `a`'s held-with input changed: whoever else has its key or button under the same held-with gives it up.
void strip_same_chord(int a) {
    const int k = g_key[a].load(std::memory_order_relaxed), m = g_mouse[a].load(std::memory_order_relaxed);
    for (int b = 0; b < kBindCount; ++b) {
        if (!clash(a, b)) continue;
        if (k && g_key[b].load(std::memory_order_relaxed) == k) {
            g_key[b].store(0, std::memory_order_relaxed);
            host_log("keys: %s gives up that key", kInfo[b].key);
        }
        if (m && g_mouse[b].load(std::memory_order_relaxed) == m) {
            g_mouse[b].store(0, std::memory_order_relaxed);
            host_log("keys: %s gives up that button", kInfo[b].key);
        }
    }
}

void finish(int a, const char* what) {
    g_serial.fetch_add(1, std::memory_order_relaxed);
    g_capture.store(-1, std::memory_order_relaxed);
    g_hold_ms.store(now_ms(), std::memory_order_relaxed);
    g_hold.store(true, std::memory_order_relaxed);
    g_capture_done.store(a, std::memory_order_relaxed);
    char d[96];
    host_binding_describe(a, d, sizeof(d));
    host_log("keys: %s %s, now %s", kInfo[a].key, what, d);
}
}  // namespace

bool host_bind_capture_key(int scancode) {
    const int a = g_capture.load(std::memory_order_relaxed);
    if (a < 0) return false;
#if defined(BBHOST_HAVE_SDL3)
    if (scancode == SDL_SCANCODE_ESCAPE) {
        finish(a, "unchanged");
        return true;
    }
    if (scancode == SDL_SCANCODE_DELETE) {
        if (g_capture_slot.load(std::memory_order_relaxed) == 1) {
            g_wkey[a].store(0, std::memory_order_relaxed);  // the held-with box: only that input
            g_wmouse[a].store(0, std::memory_order_relaxed);
        } else {
            g_key[a].store(0, std::memory_order_relaxed);
            g_mouse[a].store(0, std::memory_order_relaxed);
        }
        finish(a, "unbound");
        return true;
    }
#endif
    // One key, one action: whatever had it gives it up, which is what a
    // player rebinding a key means - but a menu's action and play's may share
    // one, since they never work at the same time.
    if (g_capture_slot.load(std::memory_order_relaxed) == 1) {
        // The key held with the action's own (a mouse button comes by host_bind_capture_mouse).
        g_wkey[a].store(scancode, std::memory_order_relaxed);
        g_wmouse[a].store(0, std::memory_order_relaxed);
        if (g_key[a].load(std::memory_order_relaxed) == scancode) g_key[a].store(0, std::memory_order_relaxed);
        strip_same_chord(a);
    } else {
        for (int b = 0; b < kBindCount; ++b) {
            if (!clash(a, b) || g_key[b].load(std::memory_order_relaxed) != scancode) continue;
            g_key[b].store(0, std::memory_order_relaxed);
            host_log("keys: %s gives up that key", kInfo[b].key);
        }
        g_key[a].store(scancode, std::memory_order_relaxed);
        if (g_wkey[a].load(std::memory_order_relaxed) == scancode) g_wkey[a].store(0, std::memory_order_relaxed);
    }
    finish(a, "rebound");
    return true;
}

bool host_bind_capture_mouse(int button) {
    const int a = g_capture.load(std::memory_order_relaxed);
    if (a < 0 || button < 1 || button > kMouseInputs) return false;
    // A click that starts a capture is often a double click, and its second
    // press is not a choice: it bound the left button to whatever row was
    // clicked, taking it from Attack. For the first 300 ms a button press is
    // swallowed; a deliberate one comes after the row reads "Press a key".
    if (now_ms() - g_capture_ms.load(std::memory_order_relaxed) < 300) {
        host_log("keys: a mouse press %d ms into the capture taken as part of the click that started it",
                 static_cast<int>(now_ms() - g_capture_ms.load(std::memory_order_relaxed)));
        return true;
    }
    if (g_capture_slot.load(std::memory_order_relaxed) == 1) {
        // The button held with the action's own.
        g_wmouse[a].store(button, std::memory_order_relaxed);
        g_wkey[a].store(0, std::memory_order_relaxed);
        if (g_mouse[a].load(std::memory_order_relaxed) == button) g_mouse[a].store(0, std::memory_order_relaxed);
        strip_same_chord(a);
    } else {
        for (int b = 0; b < kBindCount; ++b) {
            if (!clash(a, b) || g_mouse[b].load(std::memory_order_relaxed) != button) continue;
            g_mouse[b].store(0, std::memory_order_relaxed);
            host_log("keys: %s gives up that button", kInfo[b].key);
        }
        g_mouse[a].store(button, std::memory_order_relaxed);
        if (g_wmouse[a].load(std::memory_order_relaxed) == button) g_wmouse[a].store(0, std::memory_order_relaxed);
    }
    finish(a, "rebound");
    return true;
}

int host_bind_capture_take_done() { return g_capture_done.exchange(-1); }

bool host_bind_take_debug_toggle() { return g_debug_toggle.exchange(false); }

int host_bind_take_zoom(bool* reset) {
    *reset = g_zoom_reset.exchange(false);
    return g_zoom_steps.exchange(0);
}

void host_bind_queue_zoom(int steps, bool reset) {
    g_zoom_steps.fetch_add(steps);
    if (reset) g_zoom_reset.store(true);
}

void host_bindings_migrate_zoom() {
    // Transform's old default, the middle button: Camera Zoom Reset's now.
    if (g_mouse[kBindTransform].load() == 3 && g_mouse[kBindZoomReset].load() == 3) {
        g_mouse[kBindTransform].store(0);
        host_log("keys: the middle button is Camera Zoom Reset's now; Transform keeps its key");
    }
    // A wheel the player bound to an action stays that action's.
    for (const int z : {static_cast<int>(kBindZoomIn), static_cast<int>(kBindZoomOut)}) {
        const int m = g_mouse[z].load();
        if (m < 1 || m > kMouseInputs) continue;
        for (int a = 0; a < kBindCount; ++a) {
            if (a == z || g_mouse[a].load() != m) continue;
            g_mouse[z].store(0);
            host_log("keys: %s is %s's: %s left without it", kMouseNames[m], kInfo[a].key, kInfo[z].key);
            break;
        }
    }
    g_serial.fetch_add(1, std::memory_order_relaxed);
}

void host_bindings_migrate_menu_keys() {
    // The menu pages and options are new: an options file from before them
    // carries none, so they start on their defaults - unless the player put a
    // key there on an action that works in menus too, which keeps it.
    for (int a = kBindMenuPageL; a <= kBindMenuStatus; ++a) {
        const int k = g_key[a].load();
        if (!k) continue;
        for (int b = 0; b < kBindCount; ++b) {
            if (b == a || g_key[b].load() != k || !contexts_meet(a, b)) continue;
            g_key[a].store(0);
            host_log("keys: %s is %s's: %s left without it", scancode_name(k) ? scancode_name(k) : "?", kInfo[b].key, kInfo[a].key);
            break;
        }
    }
    g_serial.fetch_add(1, std::memory_order_relaxed);
}

bool host_bind_capture_blocking() {
    return g_capture.load(std::memory_order_relaxed) >= 0 || g_hold.load(std::memory_order_relaxed);
}

namespace {
std::atomic<std::int64_t> g_clear_ms{0};
}  // namespace

void host_bind_note_clear_key() { g_clear_ms.store(now_ms(), std::memory_order_relaxed); }

bool host_bind_take_clear_key() {
    const std::int64_t at = g_clear_ms.exchange(0);
    return at && now_ms() - at < 250;
}

void host_binding_clear(int action) {
    if (action < 0 || action >= kBindCount) return;
    g_key[action].store(0, std::memory_order_relaxed);
    g_wkey[action].store(0, std::memory_order_relaxed);
    g_wmouse[action].store(0, std::memory_order_relaxed);
    g_mouse[action].store(0, std::memory_order_relaxed);
    g_serial.fetch_add(1, std::memory_order_relaxed);
    host_log("keys: %s cleared", kInfo[action].key);
}

void host_bind_capture_note_held(bool any_down) {
    // Released, or a second and a half gone: a key the window system reports
    // held with no end must not keep the pad away from the game.
    if (g_hold.load(std::memory_order_relaxed) &&
        (!any_down || now_ms() - g_hold_ms.load(std::memory_order_relaxed) > 1500)) {
        g_hold.store(false, std::memory_order_relaxed);
    }
}

void host_binding_clear_key(int action) {
    if (action < 0 || action >= kBindCount) return;
    g_key[action].store(0, std::memory_order_relaxed);
    g_serial.fetch_add(1, std::memory_order_relaxed);
    host_log("keys: %s's key cleared", kInfo[action].key);
}

void host_binding_clear_with(int action) {
    if (action < 0 || action >= kBindCount) return;
    g_wkey[action].store(0, std::memory_order_relaxed);
    g_wmouse[action].store(0, std::memory_order_relaxed);
    g_serial.fetch_add(1, std::memory_order_relaxed);
    host_log("keys: %s's held-with input cleared", kInfo[action].key);
}

void host_binding_clear_mouse(int action) {
    if (action < 0 || action >= kBindCount) return;
    g_mouse[action].store(0, std::memory_order_relaxed);
    g_serial.fetch_add(1, std::memory_order_relaxed);
    host_log("keys: %s's mouse button cleared", kInfo[action].key);
}

namespace {
// An action's default key and mouse input: the table's, unless bbhost.toml's
// [keys] names it (host_bindings_load_defaults).
void default_of(int action, int* key, int* mouse, int* wkey, int* wmouse) {
    *key = kInfo[action].def_key ? scancode_from_name(kInfo[action].def_key) : 0;
    *mouse = kInfo[action].def_mouse;
    *wkey = 0;
    *wmouse = 0;
    for (const auto& [name, value] : config().keys) {
        if (action_named(name.c_str()) == action) parse_binding(action, value, "bbhost.toml", key, mouse, wkey, wmouse);
    }
}
}  // namespace

bool host_binding_at_default(int action) {
    if (action < 0 || action >= kBindCount) return true;
    int key = 0, mouse = 0, wkey = 0, wmouse = 0;
    default_of(action, &key, &mouse, &wkey, &wmouse);
    const int own = pad_input_of_bit(kInfo[action].button);
    const int pad = host_pad_input_of(action);
    if (action == kBindEffects && g_effects_extra.load() != kPadExtraTouchpad) return false;
    return g_key[action].load() == key && g_mouse[action].load() == mouse && g_wkey[action].load() == wkey &&
           g_wmouse[action].load() == wmouse && (pad < 0 || pad == own);
}

const char* host_key_name(int scancode) {
    const char* k = scancode_name(scancode);
    return k && std::strcmp(k, "`") == 0 ? "` (backtick)" : k;  // a lone ` is a speck
}
const char* host_mouse_name(int mouse) { return mouse >= 1 && mouse <= kMouseInputs ? kMouseNames[mouse] : nullptr; }

void host_binding_reset(int action) {
    if (action < 0 || action >= kBindCount) return;
    int key = 0, mouse = 0, wkey = 0, wmouse = 0;
    default_of(action, &key, &mouse, &wkey, &wmouse);
    for (int b = 0; b < kBindCount; ++b) {
        if (b == action || !contexts_meet(action, b)) continue;
        // Only one under the same held-with input gives up what the default takes.
        if (g_wkey[b].load(std::memory_order_relaxed) != wkey || g_wmouse[b].load(std::memory_order_relaxed) != wmouse) continue;
        if (key && g_key[b].load(std::memory_order_relaxed) == key) g_key[b].store(0, std::memory_order_relaxed);
        if (mouse && g_mouse[b].load(std::memory_order_relaxed) == mouse) g_mouse[b].store(0, std::memory_order_relaxed);
    }
    g_key[action].store(key, std::memory_order_relaxed);
    g_wkey[action].store(wkey, std::memory_order_relaxed);
    g_wmouse[action].store(wmouse, std::memory_order_relaxed);
    g_mouse[action].store(mouse, std::memory_order_relaxed);
    if (const int own = pad_input_of_bit(kInfo[action].button); own >= 0 && host_pad_input_of(action) >= 0) {
        // Its button back on itself: whichever button gives it now takes the
        // one its own button gave.
        for (int p = 0; p < kPadInputs; ++p) {
            if (g_pad_gives[p].load() != own) continue;
            g_pad_gives[p].store(g_pad_gives[own].load());
            g_pad_gives[own].store(own);
            break;
        }
    }
    if (action == kBindEffects) g_effects_extra.store(kPadExtraTouchpad);
    g_serial.fetch_add(1, std::memory_order_relaxed);
    host_log("keys: %s back to its defaults", kInfo[action].key);
}

void host_bindings_reset_all() {
    host_bindings_load_defaults();
    for (int p = 0; p < kPadInputs; ++p) g_pad_gives[p].store(p);
    g_effects_extra.store(kPadExtraTouchpad);
    g_serial.fetch_add(1, std::memory_order_relaxed);
    host_log("keys: every binding back to its default");
}

const char* host_pad_input_name(int input) { return input >= 0 && input < kPadInputs ? kPadNames[input] : nullptr; }
std::uint32_t host_pad_input_bit(int input) { return input >= 0 && input < kPadInputs ? kPadBits[input] : 0; }
std::uint32_t host_pad_play_bit(int input) {
    return input >= 0 && input < kPadInputs ? kPadBits[g_pad_gives[input].load(std::memory_order_relaxed)] : 0;
}

std::uint32_t host_pad_menu_bit(int input) {
    if (input < 0 || input >= kPadInputs) return 0;
    // Every button itself, then the OK's and the Back's moved in turn to the
    // button that gives them in play, the one that had them taking that
    // button's own: two swaps, so still a permutation.
    int gives[kPadInputs];
    for (int p = 0; p < kPadInputs; ++p) gives[p] = p;
    for (const std::uint32_t bit : {menu_confirm_button(), menu_back_button()}) {
        const int f = pad_input_of_bit(bit);
        int from = -1, to = -1;
        for (int p = 0; p < kPadInputs; ++p) {
            if (g_pad_gives[p].load(std::memory_order_relaxed) == f) from = p;
            if (gives[p] == f) to = p;
        }
        if (from >= 0 && to >= 0) std::swap(gives[from], gives[to]);
    }
    return kPadBits[gives[input]];
}

namespace {
// The button whose press an action's is: its pad bit's, for an action that
// works in play and has one (Gestures and Personal Effects share the
// touchpad's).
int pad_function_of(int action) {
    if (action < 0 || action >= kBindCount || host_binding_in_menus(action) > 0) return -1;
    if (action == kBindRollTap) return -1;  // Circle's press like Dodge / Sprint's: it follows that row's button, not a second one
    // The rows are actions, so under swap_ab their Cross and Circle are exchanged, as host_bindings_apply
    // does for the keyboard: in the Asian release the button that gives Dodge is the one that gives Cross.
    std::uint32_t bit = kInfo[action].button;
    if (menu_region_confirm_button() == kCircle) {
        if (bit == kCross) bit = kCircle;
        else if (bit == kCircle) bit = kCross;
    }
    return pad_input_of_bit(bit);
}
}  // namespace

int host_pad_input_of(int action) {
    const int f = pad_function_of(action);
    if (f < 0) return -1;
    for (int p = 0; p < kPadInputs; ++p) {
        if (g_pad_gives[p].load(std::memory_order_relaxed) == f) return p;
    }
    return -1;
}

int host_pad_menu_input(int action) {
    if (action < 0 || action >= kBindCount || host_binding_in_menus(action) <= 0) return -1;
    std::uint32_t bit = kInfo[action].button;
    if (action == kBindConfirm) bit = menu_confirm_button();
    if (action == kBindBack) bit = menu_back_button();
    for (int p = 0; p < kPadInputs; ++p) {
        if (host_pad_menu_bit(p) == bit) return p;
    }
    return -1;
}

void host_pad_capture_begin(int action) {
    if (pad_function_of(action) < 0) return;
    g_capture.store(-1, std::memory_order_relaxed);  // one capture at a time
    g_pad_capture_ms.store(now_ms(), std::memory_order_relaxed);
    g_pad_capture.store(action, std::memory_order_relaxed);
    host_log("pad: rebinding %s - press a controller button", kInfo[action].key);
}

int host_pad_capturing() { return g_pad_capture.load(std::memory_order_relaxed); }

void host_pad_capture_cancel() {
    const int a = g_pad_capture.exchange(-1);
    if (a >= 0) host_log("pad: %s unchanged", kInfo[a].key);
}

bool host_pad_capture_input(int input) {
    const int a = g_pad_capture.load(std::memory_order_relaxed);
    if (a < 0 || input < 0 || input >= kPadInputs) return false;
    if (now_ms() - g_pad_capture_ms.load(std::memory_order_relaxed) < 300) return true;  // the press that began it
    if (a == kBindEffects) {
        // Its own button, not one of the sixteen's: the touchpad puts it back
        // on the right side; the others are taken and stay their own.
        if (input != kPadTouchpad) {
            host_log("pad: personal_effects: %s is taken - press the touchpad, Share or a back paddle, or Select's "
                     "settings on the Input page", kPadNames[input]);
            return true;
        }
        return host_pad_capture_extra(kPadExtraTouchpad);
    }
    const int f = pad_function_of(a);
    for (int p = 0; p < kPadInputs; ++p) {
        if (g_pad_gives[p].load() != f) continue;
        // The pressed button gives the action's press; the one that gave it
        // takes what the pressed button gave.
        g_pad_gives[p].store(g_pad_gives[input].load());
        g_pad_gives[input].store(f);
        break;
    }
    g_pad_capture.store(-1, std::memory_order_relaxed);
    g_serial.fetch_add(1, std::memory_order_relaxed);
    host_log("pad: %s on %s", kInfo[a].key, kPadNames[input]);
    return true;
}

// A [pad] token names the physical button the same way in every swap_ab state (Cross: the pad's A,
// Circle: its B). Under swap_ab the slots are exchanged, so the token and the slot are swapped.
static int pad_token_slot(int i) {
    if (menu_region_confirm_button() == kCircle) {
        if (i == kPadCross) return kPadCircle;
        if (i == kPadCircle) return kPadCross;
    }
    return i;
}

bool host_pad_capture_extra(int extra) {
    if (g_pad_capture.load(std::memory_order_relaxed) != kBindEffects || extra < 0 || extra >= kPadExtras) return false;
    if (now_ms() - g_pad_capture_ms.load(std::memory_order_relaxed) < 300) return true;
    g_effects_extra.store(extra);
    g_pad_capture.store(-1, std::memory_order_relaxed);
    g_serial.fetch_add(1, std::memory_order_relaxed);
    host_log("pad: personal_effects on %s", kExtraNames[extra]);
    return true;
}

int host_pad_effects_extra() { return g_effects_extra.load(std::memory_order_relaxed); }
const char* host_pad_extra_name(int extra) { return extra >= 0 && extra < kPadExtras ? kExtraNames[extra] : nullptr; }

bool host_pad_parse(const char* name, const char* value) {
    const int a = action_named(name);
    if (a == kBindEffects) {
        const std::string v = trim(value ? value : "");
        for (int x = 0; x < kPadExtras; ++x) {
            if (v != kExtraTokens[x]) continue;
            g_effects_extra.store(x);
            g_serial.fetch_add(1, std::memory_order_relaxed);
            return true;
        }
        host_log("pad: personal_effects = \"%s\" - Touchpad, Share or Paddle1 to Paddle4", v.c_str());
        return false;
    }
    const int f = pad_function_of(a);
    if (f < 0) return false;
    const std::string v = trim(value ? value : "");
    for (int input = 0; input < kPadInputs; ++input) {
        if (v != kPadTokens[input]) continue;
        const int slot = pad_token_slot(input);
        for (int p = 0; p < kPadInputs; ++p) {
            if (g_pad_gives[p].load() != f) continue;
            g_pad_gives[p].store(g_pad_gives[slot].load());
            g_pad_gives[slot].store(f);
            break;
        }
        g_serial.fetch_add(1, std::memory_order_relaxed);
        return true;
    }
    host_log("pad: %s = \"%s\" - not a controller button", name, v.c_str());
    return false;
}

// [pad]: the play actions with a button of their own, each on its button,
// Gestures standing for the touchpad; Personal Effects' own button when it is
// not the touchpad's right side.
static void pad_save(std::FILE* f) {
    std::fprintf(f, "\n[pad]\n");
    for (int a = 0; a < kBindCount; ++a) {
        if (a == kBindEffects) {
            if (const int x = g_effects_extra.load(); x != kPadExtraTouchpad) std::fprintf(f, "%s = \"%s\"\n", kInfo[a].key, kExtraTokens[x]);
            continue;
        }
        const int p = host_pad_input_of(a);
        if (p >= 0) std::fprintf(f, "%s = \"%s\"\n", kInfo[a].key, kPadTokens[pad_token_slot(p)]);
    }
}


// ---- Short / long press on controller buttons (see bindings.h) ----------------
namespace {
std::atomic<int> g_pl_src[kPadLongSets] = {-1, -1, -1, -1};
std::atomic<int> g_pl_long[kPadLongSets] = {-1, -1, -1, -1};
std::atomic<int> g_pl_ms{kPadLongDefaultMs};
bool pad_long_action(int a) { return a >= 0 && a < kBindCount && host_pad_input_of(a) >= 0; }
bool pad_long_usable(int input) { return input >= 0 && input < kPadInputs && input != kPadL2 && input != kPadR2; }

// One set as it stands now: the one judgement the filter and the Controls page share.
struct PadLongPlan {
    int status = kPadLongIdle;
    int sin = -1;  // the button of the short choice
    int lin = -1;  // the button of the long action (-1 for the touchpad's sides)
    bool src_side = false;
    bool side = false;
};

PadLongPlan pad_long_plan(int s, int l, std::uint32_t used) {
    PadLongPlan p;
    if (s < 0 || l < 0) return p;
    // The buttons the actions are on now: a rebind moves them, and a trigger is not taken.
    p.src_side = s == kBindGestures || s == kBindEffects;  // the touchpad's left or right side
    p.side = l == kBindGestures || l == kBindEffects;
    p.sin = s == kPadLongBack ? kPadBack : (!host_pad_long_src_allowed(s) ? -1 : host_pad_input_of(s));
    p.lin = p.side || !host_pad_long_target_allowed(l) ? -1 : host_pad_input_of(l);
    if (s == l) {
        p.status = kPadLongSameAction;
    } else if (p.sin < 0 || (!p.side && p.lin < 0)) {
        p.status = kPadLongUnbound;
    } else if (!pad_long_usable(p.sin) || (!p.side && !pad_long_usable(p.lin))) {
        p.status = kPadLongTrigger;
    } else if (!p.side && !p.src_side && p.sin == p.lin) {
        p.status = kPadLongSameButton;
    } else if ((used & (1u << p.sin)) != 0 || (p.lin >= 0 && (used & (1u << p.lin)) != 0)) {
        p.status = kPadLongTaken;
    } else {
        p.status = kPadLongOk;
    }
    return p;
}

std::uint32_t pad_long_claim(const PadLongPlan& p) {
    return (1u << p.sin) | (p.lin >= 0 ? (1u << p.lin) : 0u);
}

// "short" / "long" -> set 0; "short2".."short4" / "long2".."long4" -> sets 1..3; else -1.
int pad_long_key_set(const char* name, const char* base) {
    const std::size_t n = std::strlen(base);
    if (std::strncmp(name, base, n) != 0) return -1;
    const char* r = name + n;
    if (*r == '\0') return 0;
    if (r[0] >= '2' && r[0] < '1' + kPadLongSets && r[1] == '\0') return r[0] - '1';
    return -1;
}
}  // namespace

bool host_pad_long_src_allowed(int c) {
    return c == kPadLongBack || pad_long_action(c);
}

bool host_pad_long_target_allowed(int c) { return pad_long_action(c); }

const char* host_pad_long_name(int c) {
    if (c == kPadLongBack) return "Back / Select / Share";
    return c >= 0 && c < kBindCount ? kInfo[c].label : nullptr;
}

void host_pad_long_get(int set, int* src, int* lng) {
    if (set < 0 || set >= kPadLongSets) set = 0;
    if (src) *src = g_pl_src[set].load(std::memory_order_relaxed);
    if (lng) *lng = g_pl_long[set].load(std::memory_order_relaxed);
}

void host_pad_long_set(int set, int src, int lng) {
    if (set < 0 || set >= kPadLongSets) return;
    g_pl_src[set].store(host_pad_long_src_allowed(src) ? src : -1, std::memory_order_relaxed);
    g_pl_long[set].store(host_pad_long_target_allowed(lng) ? lng : -1, std::memory_order_relaxed);
    g_serial.fetch_add(1, std::memory_order_relaxed);
}

void host_pad_long_get(int* src, int* lng) { host_pad_long_get(0, src, lng); }

void host_pad_long_set(int src, int lng) { host_pad_long_set(0, src, lng); }

int host_pad_long_status(int set) {
    if (set < 0 || set >= kPadLongSets) return kPadLongIdle;
    std::uint32_t used = 0;
    for (int k = 0; k <= set; ++k) {
        const PadLongPlan p = pad_long_plan(g_pl_src[k].load(std::memory_order_relaxed),
                                            g_pl_long[k].load(std::memory_order_relaxed), used);
        if (k == set) return p.status;
        if (p.status == kPadLongOk) used |= pad_long_claim(p);
    }
    return kPadLongIdle;
}

int host_pad_long_ms() { return g_pl_ms.load(std::memory_order_relaxed); }

void host_pad_long_set_ms(int ms) {
    g_pl_ms.store(ms < 100 ? 100 : (ms > 2000 ? 2000 : ms), std::memory_order_relaxed);
    g_serial.fetch_add(1, std::memory_order_relaxed);
}

bool host_pad_long_at_default() {
    for (int k = 0; k < kPadLongSets; ++k) {
        if (g_pl_src[k].load(std::memory_order_relaxed) >= 0 || g_pl_long[k].load(std::memory_order_relaxed) >= 0)
            return false;
    }
    return g_pl_ms.load(std::memory_order_relaxed) == kPadLongDefaultMs;
}

void host_pad_long_reset() {
    for (int k = 0; k < kPadLongSets; ++k) host_pad_long_set(k, -1, -1);
    host_pad_long_set_ms(kPadLongDefaultMs);
}

bool host_pad_long_parse(const char* name, const char* value) {
    if (std::strcmp(name, "long_ms") == 0) {
        int n = 0;
        for (const char* c = value; *c >= '0' && *c <= '9'; ++c) n = n * 10 + (*c - '0');
        if (n > 0) g_pl_ms.store(n < 100 ? 100 : (n > 2000 ? 2000 : n), std::memory_order_relaxed);
        return true;
    }
    int set = pad_long_key_set(name, "short");
    const bool is_src = set >= 0;
    if (!is_src) set = pad_long_key_set(name, "long");
    if (set >= 0) {
        const bool none = std::strcmp(value, "none") == 0;
        int c = none ? -1 : (std::strcmp(value, "back") == 0 ? kPadLongBack : action_named(value));
        if (c < 0 && !none) host_log("pad: [pad_long] %s = \"%s\" - not an action; ignored", name, value);
        // The actions' buttons are known when the filter runs; here only the kind is checked.
        if (!(c == kPadLongBack ? is_src : (c >= 0 && c < kBindCount))) c = -1;
        (is_src ? g_pl_src : g_pl_long)[set].store(c, std::memory_order_relaxed);
        return true;
    }
    host_log("pad: [pad_long] has no setting \"%s\"; ignored", name);
    return false;
}

void host_pad_long_save(std::FILE* f) {
    const auto token = [](int c) { return c == kPadLongBack ? "back" : (c >= 0 && c < kBindCount ? kInfo[c].key : "none"); };
    std::fprintf(f, "\n[pad_long]\n");
    std::fprintf(f, "# Controller buttons, short and long: held longer than long_ms, a button gives the long action.\n");
    std::fprintf(f, "# Four sets (short/long, short2/long2 ...); an earlier set wins a button two sets share.\n");
    std::fprintf(f, "long_ms = \"%d\"\n", g_pl_ms.load(std::memory_order_relaxed));
    for (int k = 0; k < kPadLongSets; ++k) {
        const int s = g_pl_src[k].load(std::memory_order_relaxed), l = g_pl_long[k].load(std::memory_order_relaxed);
        const char* suffix = k == 0 ? "" : (k == 1 ? "2" : (k == 2 ? "3" : "4"));
        std::fprintf(f, "short%s = \"%s\"\n", suffix, token(s));
        std::fprintf(f, "long%s = \"%s\"\n", suffix, token(l));
    }
}

void host_pad_long_filter(int pad, bool held[kPadInputs], bool* gestures, bool* effects) {
    using clk = std::chrono::steady_clock;
    constexpr int kPads = 4;
    static bool was_down[kPadLongSets][kPads];
    static clk::time_point down_since[kPadLongSets][kPads], pulse_until[kPadLongSets][kPads];
    if (pad < 0 || pad >= kPads) return;
    const auto now = clk::now();
    const auto limit = std::chrono::milliseconds(g_pl_ms.load(std::memory_order_relaxed));
    std::uint32_t used = 0;
    for (int k = 0; k < kPadLongSets; ++k) {
        const int s = g_pl_src[k].load(std::memory_order_relaxed), l = g_pl_long[k].load(std::memory_order_relaxed);
        const PadLongPlan p = pad_long_plan(s, l, used);
        if (p.status != kPadLongOk) {
            was_down[k][pad] = false;
            continue;
        }
        used |= pad_long_claim(p);
        const int sin = p.sin, lin = p.lin;
        const bool down = held[sin];
        // The short press: the button's own press, or - for Gestures and Personal Effects, which sit
        // on the touchpad's one press - that side's finger as well.
        const auto give = [&](bool on) {
            if (p.src_side && on) {
                (s == kBindGestures ? *gestures : *effects) = true;
                return;
            }
            held[sin] = on;
        };
        if (down && !was_down[k][pad]) down_since[k][pad] = now;
        if (!down && was_down[k][pad] && now - down_since[k][pad] < limit)
            pulse_until[k][pad] = now + std::chrono::milliseconds(120);
        was_down[k][pad] = down;
        if (down) {
            give(false);
            if (now - down_since[k][pad] >= limit) {
                if (l == kBindGestures) *gestures = true;
                else if (l == kBindEffects) *effects = true;
                else held[lin] = true;
            }
        } else if (now < pulse_until[k][pad]) {
            give(true);
        }
    }
}
