#include "host/controls_page.h"

#include "engine/debug_menu.h"
#include "host/bindings.h"
#include "host/i18n.h"
#include "host/launcher_ui.h"
#include "host/options.h"
#include "host/window.h"

#include "imgui.h"

#include <string>
#include <SDL3/SDL.h>

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>

namespace ui = launcher_ui;

namespace {

// A choice the page began (and not the game's Key Bindings screen), which
// ends with the menu.
bool g_page_capture = false;
// The bindings as last saved: a change made on the page is written at once,
// as the game's screen writes its own.
std::uint64_t g_saved_serial = 0;

struct Section {
    const char* name;
    int first, last;  // BindAction, inclusive
};
constexpr Section kSections[] = {
    {"MOVEMENT", kBindMoveF, kBindRollTap},
    {"COMBAT", kBindAttack, kBindUseItem},
    {"ITEMS AND GESTURES", kBindInteract, kBindEffects},
    {"CAMERA AND MENUS", kBindLookU, kBindBack},
    {"MENU PAGES AND OPTIONS", kBindMenuPageL, kBindMenuStatus},
    {"OTHER", kBindLockOn, kBindDebugMenu},
};

// What the controller column says for an action without a button of its own
// to move: the stick it is, a menu's fixed button, or nothing.
const char* pad_fixed(int a) {
    if (a >= kBindMoveF && a <= kBindMoveR) return i18n::tr("Left stick");
    if (a >= kBindLookU && a <= kBindLookR) return i18n::tr("Right stick");
    if (const int m = host_pad_shown_slot(host_pad_menu_input(a)); m >= 0) return host_pad_input_label(m);
    return nullptr;
}

// One cell: the binding as a button, "Press ..." while it is being chosen.
bool cell(const char* id, const char* text, bool choosing, float w, bool enabled) {
    ImGui::PushID(id);
    if (!enabled) ImGui::BeginDisabled();
    if (choosing) ImGui::PushStyleColor(ImGuiCol_Button, ImGui::GetStyleColorVec4(ImGuiCol_ButtonActive));
    const bool clicked = ImGui::Button(choosing ? (std::strcmp(id, "##pad") == 0 ? i18n::tr("Press a button") : i18n::tr("Press a key")) : text,
                                       ImVec2(w, 0.0f));
    if (choosing) ImGui::PopStyleColor();
    if (!enabled) ImGui::EndDisabled();
    ImGui::PopID();
    return clicked && enabled;
}

// A PlayStation face button's symbol, drawn rather than typed: the font's own symbols differ in size
// (and may be missing), these four share one box. pos: 0 bottom (cross), 1 right (circle), 2 left
// (square), 3 top (triangle). c: the centre, r: half the box.
void draw_face_shape(ImDrawList* dl, ImVec2 c, float r, int pos, ImU32 col) {
    const float th = std::max(1.5f, r * 0.22f);
    switch (pos) {
        case 0: {
            const float e = r * 0.78f;
            dl->AddLine(ImVec2(c.x - e, c.y - e), ImVec2(c.x + e, c.y + e), col, th);
            dl->AddLine(ImVec2(c.x - e, c.y + e), ImVec2(c.x + e, c.y - e), col, th);
            break;
        }
        case 1: dl->AddCircle(c, r * 0.90f, col, 0, th); break;
        case 2: {
            const float e = r * 0.78f;
            dl->AddRect(ImVec2(c.x - e, c.y - e), ImVec2(c.x + e, c.y + e), col, 0.0f, 0, th);
            break;
        }
        default: {
            const float w = r * 0.92f, h = r * 0.82f;  // as wide as the circle, centred on its box
            dl->AddTriangle(ImVec2(c.x, c.y - h), ImVec2(c.x - w, c.y + h), ImVec2(c.x + w, c.y + h), col, th);
            break;
        }
    }
}

// The controller column's cell for a pad slot: a PlayStation face button as its symbol, any other
// button, and an Xbox pad's face buttons (A B X Y), by name. The face buttons follow input.swap_ab.
bool pad_cell(const char* id, int input, bool choosing, float w, bool enabled) {
    const int pos = host_pad_face_pos(input);
    if (choosing || pos < 0 || host_pad_is_xbox()) return cell(id, host_pad_input_label(input), choosing, w, enabled);
    const bool clicked = cell(id, "", false, w, enabled);
    const ImVec2 a = ImGui::GetItemRectMin(), b = ImGui::GetItemRectMax();
    draw_face_shape(ImGui::GetWindowDrawList(), ImVec2((a.x + b.x) * 0.5f, (a.y + b.y) * 0.5f), ImGui::GetFontSize() * 0.5f,
                    pos, ImGui::GetColorU32(enabled ? ImGuiCol_Text : ImGuiCol_TextDisabled));
    return clicked;
}

void save_if_changed() {
    if (host_bind_capturing() >= 0 || host_pad_capturing() >= 0) return;
    if (const std::uint64_t s = host_bindings_serial(); s != g_saved_serial) {
        g_saved_serial = s;
        host_options_save_now();
    }
}

// The controller's short / long press: four sets, each a short action and the action
// it gives held past a time, and one time for all. Chosen by what they do (as the rows
// above are), not by the buttons' names; each choice shows the button it is on now
// (PlayStation / Xbox names). Read on every frame, so a change applies at once; the
// bindings' serial makes the page save it with the rest.
const char* pad_input_hint(int in) {
    // The face buttons by where they sit (input.swap_ab exchanges two of them).
    static const char* const kFace[4] = {"Cross / A", "Circle / B", "Square / X", "Triangle / Y"};
    if (const int pos = host_pad_face_pos(in); pos >= 0) return kFace[pos];
    static const char* const kHint[kPadInputs] = {
        "Cross / A", "Circle / B", "Square / X", "Triangle / Y", "L1 / LB", "R1 / RB", "L2 / LT", "R2 / RT",
        "L3 / LS", "R3 / RS", "Options / Menu", "Touchpad", "D-pad Up", "D-pad Down", "D-pad Left", "D-pad Right",
        "View"};
    return in >= 0 && in < kPadInputs ? kHint[in] : nullptr;
}

const char* pad_long_status_text(int status) {
    switch (status) {
        case kPadLongSameAction: return i18n::tr("Short and long are the same action.");
        case kPadLongUnbound: return i18n::tr("An action here is not on a controller button.");
        case kPadLongTrigger: return i18n::tr("An action on L2 or R2 is not taken.");
        case kPadLongSameButton: return i18n::tr("Short and long are on the same button.");
        case kPadLongTaken: return i18n::tr("An earlier set already uses one of these buttons.");
        default: return nullptr;
    }
}

void pad_short_long_card() {
    const float sc = ui::scale();
    int src_c[kBindCount + 1], long_c[kBindCount + 1];
    bool src_off[kBindCount + 2] = {}, long_off[kBindCount + 2] = {};
    const char* src_items[kBindCount + 2];
    const char* long_items[kBindCount + 2];
    std::string src_text[kBindCount + 2], long_text[kBindCount + 2];
    int ns = 0, nl = 0;
    src_items[0] = long_items[0] = i18n::tr("None");
    for (int c = 0; c <= kPadLongBack; ++c) {
        // An action on a trigger is shown greyed: the triggers are not taken.
        const int in = c == kPadLongBack ? -1 : host_pad_input_of(c);
        const bool trigger = in == kPadL2 || in == kPadR2;
        const bool as_src = host_pad_long_src_allowed(c), as_long = host_pad_long_target_allowed(c);
        std::string text;
        if (as_src || as_long) {
            text = host_pad_long_name(c);
            const char* hint = c == kPadLongBack ? "View" : pad_input_hint(in);
            if (hint) {
                text += " (";
                text += hint;
                text += ")";
            }
        }
        if (as_src) {
            src_c[ns] = c;
            src_off[ns + 1] = trigger;
            ++ns;
            src_text[ns] = text;
            src_items[ns] = src_text[ns].c_str();
        }
        if (as_long) {
            long_c[nl] = c;
            long_off[nl + 1] = trigger;
            ++nl;
            long_text[nl] = text;
            long_items[nl] = long_text[nl].c_str();
        }
    }
    const auto index_of = [](const int* choices, int n, int choice) {
        for (int i = 0; i < n; ++i) {
            if (choices[i] == choice) return i + 1;
        }
        return 0;
    };
    ImGui::Spacing();
    ui::card_begin("##padlong", ImVec2(ImGui::GetContentRegionAvail().x, 0.0f), i18n::tr("SHORT / LONG PRESS (CONTROLLER)"));
    ImGui::PushTextWrapPos(0.0f);
    ImGui::TextDisabled("%s", i18n::tr("The button of the short action gives that action when pressed briefly; held longer than the "
                        "time, it gives the long action instead. Actions on L2 and R2 are not taken. If two sets "
                        "use the same button, the earlier set wins."));
    ImGui::PopTextWrapPos();
    ImGui::Spacing();
    const ImGuiStyle& st = ImGui::GetStyle();
    const float gap = st.ItemSpacing.x;
    const float t_num = ImGui::CalcTextSize("4").x;
    const float t_short = ImGui::CalcTextSize(i18n::tr("Short")).x, t_long = ImGui::CalcTextSize(i18n::tr("Long")).x;
    const float row_spare = ImGui::GetContentRegionAvail().x - t_num - t_short - t_long - gap * 5.0f;
    const float cw = std::max(row_spare * 0.5f, 90.0f * sc);
    for (int set = 0; set < kPadLongSets; ++set) {
        ImGui::PushID(set);
        int src = -1, lng = -1;
        host_pad_long_get(set, &src, &lng);
        int want_src = index_of(src_c, ns, src), want_lng = index_of(long_c, nl, lng);
        const int had_src = want_src, had_lng = want_lng;
        ImGui::AlignTextToFramePadding();
        ImGui::Text("%d", set + 1);
        ImGui::SameLine();
        ImGui::AlignTextToFramePadding();
        ImGui::TextUnformatted(i18n::tr("Short"));
        ImGui::SameLine();
        ImGui::SetNextItemWidth(cw);
        ui::combo("##plsrc", &want_src, src_items, ns + 1, nullptr, src_off);
        ImGui::SameLine();
        ImGui::AlignTextToFramePadding();
        ImGui::TextUnformatted(i18n::tr("Long"));
        ImGui::SameLine();
        ImGui::SetNextItemWidth(cw);
        ui::combo("##pllong", &want_lng, long_items, nl + 1, nullptr, long_off);
        if (want_src != had_src || want_lng != had_lng)
            host_pad_long_set(set, want_src > 0 ? src_c[want_src - 1] : -1, want_lng > 0 ? long_c[want_lng - 1] : -1);
        if (const char* why = pad_long_status_text(host_pad_long_status(set))) {
            ImGui::PushTextWrapPos(0.0f);
            ImGui::TextDisabled("    %s", why);
            ImGui::PopTextWrapPos();
        }
        ImGui::PopID();
    }
    ImGui::Spacing();
    const float t_held = ImGui::CalcTextSize(i18n::tr("Held longer than")).x;
    const float sw = std::max(ImGui::GetContentRegionAvail().x - t_held - ui::reset_width() - gap * 3.0f, 80.0f * sc);
    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted(i18n::tr("Held longer than"));
    ImGui::SameLine();
    ImGui::SetNextItemWidth(sw);
    int ms = host_pad_long_ms();
    if (ImGui::SliderInt("##plms", &ms, 100, 1000, "%d ms", ImGuiSliderFlags_AlwaysClamp) && ms != host_pad_long_ms())
        host_pad_long_set_ms(ms);
    ImGui::SameLine();
    if (ui::reset_button("##plreset", host_pad_long_at_default())) host_pad_long_reset();
    ui::card_end();
}

}  // namespace

void controls_page_draw(bool setup_window) {
    if (!g_saved_serial) g_saved_serial = host_bindings_serial();
    const float sc = ui::scale();
    if (g_page_capture && host_bind_capturing() < 0 && host_pad_capturing() < 0) g_page_capture = false;
    save_if_changed();

    // The settings' Input page's rows first.
    for (int i = 0; i < host_options_page_count(); ++i) {
        if (std::strcmp(host_options_page_name(i), "Input") != 0) continue;
        if (setup_window) host_options_draw_setup_page(i);
        else host_options_draw_page(i);
    }
    ImGui::Spacing();

    // The bindings on a card of their own, as the settings above sit on
    // theirs: the menus' glass under them, not the painting.
    ui::card_begin("##bindings", ImVec2(ImGui::GetContentRegionAvail().x, 0.0f), i18n::tr("BINDINGS"));
    // Its bar: Reset all on the left, and beside it how to choose a binding -
    // or, while one is being chosen, which and how to back out.
    const int key_choosing = host_bind_capturing(), pad_choosing = host_pad_capturing();
    if (ui::ghost_button(i18n::tr("Reset all to defaults"), ImVec2(0.0f, 0.0f))) ImGui::OpenPopup("##reset_all");
    ui::tooltip_for_item("Reset all to defaults", "Every key, mouse button and controller button back to its default "
                                                  "(bbhost.toml's [keys] for the keys and the mouse).");
    if (ImGui::BeginPopup("##reset_all")) {
        ImGui::TextUnformatted(i18n::tr("Put every binding back to its default?"));
        if (ui::primary_button(i18n::tr("Reset all"), ImVec2(130.0f * sc, 0.0f))) {
            host_bindings_reset_all();
            ImGui::CloseCurrentPopup();
        }
        ImGui::SameLine();
        if (ui::ghost_button(i18n::tr("Cancel"), ImVec2(130.0f * sc, 0.0f))) ImGui::CloseCurrentPopup();
        ImGui::EndPopup();
    }
    ImGui::SameLine(0.0f, 14.0f * sc);
    ImGui::AlignTextToFramePadding();
    ImGui::PushTextWrapPos(0.0f);
    if (key_choosing >= 0) {
        ImGui::TextUnformatted(i18n::tf("%s: press the new key or mouse button. Escape cancels.", i18n::tr(host_binding_info(key_choosing).label)).c_str());
    } else if (pad_choosing >= 0) {
        ImGui::TextUnformatted(i18n::tf("%s: press the new controller button. Escape cancels.", i18n::tr(host_binding_info(pad_choosing).label)).c_str());
    } else {
        ImGui::TextDisabled("%s", i18n::tr("Click a box, then press the new key, mouse button or controller button; Escape cancels. "
                            "Right-click clears a key or a mouse button, and the arrow at the end of a line puts that "
                            "action back to its default. The controller's buttons move in play only: in menus each is "
                            "itself, so Confirm and Back stay where they were."));
    }
    ImGui::PopTextWrapPos();
    ImGui::Spacing();

    const ImGuiTableFlags flags = ImGuiTableFlags_RowBg | ImGuiTableFlags_PadOuterX | ImGuiTableFlags_SizingFixedFit;
    if (!ImGui::BeginTable("##controls", 6, flags)) {
        ui::card_end();
        return;
    }
    // The three binding columns share what the action's name and the reset
    // leave, up to 170 each: a narrow menu or a large text size keeps every
    // column, the reset's too, on the page.
    const float reset_w = std::max(ui::reset_width(), ImGui::CalcTextSize(i18n::tr("Reset")).x);
    const float spare = ImGui::GetContentRegionAvail().x - 150.0f * sc - reset_w - ImGui::GetStyle().CellPadding.x * 12.0f;
    const float cw = std::clamp(spare / 4.0f, 72.0f * sc, 170.0f * sc);
    ImGui::TableSetupColumn(i18n::tr("Action"), ImGuiTableColumnFlags_WidthStretch);
    ImGui::TableSetupColumn(i18n::tr("Keyboard"), ImGuiTableColumnFlags_WidthFixed, cw);
    ImGui::TableSetupColumn(i18n::tr("Hold with"), ImGuiTableColumnFlags_WidthFixed, cw);
    ImGui::TableSetupColumn(i18n::tr("Mouse"), ImGuiTableColumnFlags_WidthFixed, cw);
    ImGui::TableSetupColumn(i18n::tr("Controller"), ImGuiTableColumnFlags_WidthFixed, cw);
    ImGui::TableSetupColumn(i18n::tr("Reset"), ImGuiTableColumnFlags_WidthFixed, reset_w);
    ImGui::TableHeadersRow();
    for (const Section& sec : kSections) {
        ImGui::TableNextRow();
        ImGui::TableSetColumnIndex(0);
        ImGui::Spacing();
        ui::caption(i18n::tr(sec.name));
        for (int a = sec.first; a <= sec.last; ++a) {
            if (a == kBindDebugMenu && !debug_menu_active()) continue;  // as the game's screen lists it
            const BindingInfo& info = host_binding_info(a);
            ImGui::PushID(a);
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::AlignTextToFramePadding();
            ImGui::TextUnformatted(i18n::tr(info.label));
            ui::tooltip_for_item(info.label, info.help);

            // The key and the mouse button: one choice takes either, as the
            // game's screen has it.
            const int k = host_binding_key(a), m = host_binding_mouse(a);
            const char* key = k ? host_key_name(k) : nullptr;
            const char* mouse = m ? host_mouse_name(m) : nullptr;
            const int wk = host_binding_with_key(a), wm = host_binding_with_mouse(a);
            const char* with = wk ? host_key_name(wk) : wm ? host_mouse_name(wm) : nullptr;
            const int cap_slot = host_bind_capture_slot();
            ImGui::TableSetColumnIndex(1);
            if (cell("##key", key ? key : "-", key_choosing == a && cap_slot == 0, cw, true)) {
                host_bind_capture_begin(a, 0);
                g_page_capture = true;
            }
            if (ImGui::IsItemClicked(ImGuiMouseButton_Right) && k) host_binding_clear_key(a);
            // The input held with the action's own key or button (Ctrl + V, Tab + Left Button): both must be down.
            ImGui::TableSetColumnIndex(2);
            if (cell("##with", with ? with : "-", key_choosing == a && cap_slot == 1, cw, true)) {
                host_bind_capture_begin(a, 1);
                g_page_capture = true;
            }
            if (ImGui::IsItemClicked(ImGuiMouseButton_Right) && (wk || wm)) host_binding_clear_with(a);
            ui::tooltip_for_item("Hold with", "A key or mouse button that has to be held together with this action's own key or button: put Left Ctrl here and V in the Keyboard box for Ctrl + V, or Tab here and the left button in the Mouse box for Tab + Left Button. Right-click clears it.");
            ImGui::TableSetColumnIndex(3);
            if (cell("##mouse", mouse ? mouse : "-", key_choosing == a && cap_slot == 0, cw, true)) {
                host_bind_capture_begin(a);
                g_page_capture = true;
            }
            if (ImGui::IsItemClicked(ImGuiMouseButton_Right) && m) host_binding_clear_mouse(a);

            // The controller: its button, or what it is fixed to.
            ImGui::TableSetColumnIndex(4);
            const int pad = host_pad_shown_slot(host_pad_input_of(a));
            if (a == kBindEffects) {
                // Its own button: the touchpad's right side, Share or a paddle.
                if (cell("##pad", host_pad_extra_name(host_pad_effects_extra()), pad_choosing == a, cw, true)) {
                    host_pad_capture_begin(a);
                    g_page_capture = true;
                }
                ui::tooltip_for_item(info.label, "The touchpad's right side, or Share or a back paddle (Xbox Elite, "
                                                 "Steam Deck): press the one you want. For a controller with none of "
                                                 "those, the Select settings above open it with Select.");
            } else if (pad >= 0) {
                if (pad_cell("##pad", pad, pad_choosing == a, cw, true)) {
                    host_pad_capture_begin(a);
                    g_page_capture = true;
                }
                if (a == kBindGestures)
                    ui::tooltip_for_item(info.label, "The touchpad (its left side) - and Select, unless the Select "
                                                     "settings above give Select to Personal Effects.");
            } else {
                const int menu_in = host_pad_shown_slot(host_pad_menu_input(a));
                if (menu_in >= 0 && host_pad_face_pos(menu_in) >= 0) {
                    pad_cell("##pad", menu_in, false, cw, false);
                } else {
                    const char* fixed = pad_fixed(a);
                    cell("##pad", fixed ? fixed : "-", false, cw, false);
                }
                if (a == kBindConfirm || a == kBindBack)
                    ui::tooltip_for_item(info.label, "Follows the button the game's own OK or Back is on in play "
                                                     "(Interact or Dodge): move that action to move this.");
                else if (host_pad_menu_input(a) >= 0)
                    ui::tooltip_for_item(info.label, "A menu's own button: it moves only to make way for Menu Confirm "
                                                     "and Menu Back.");
            }

            ImGui::TableSetColumnIndex(5);
            const bool at_default = host_binding_at_default(a);
            ImGui::BeginDisabled(at_default);
            if (ui::icon_button("##reset", ui::Icon::Refresh, 0.0f)) host_binding_reset(a);
            ImGui::EndDisabled();
            if (ImGui::IsItemHovered(ImGuiHoveredFlags_ForTooltip | ImGuiHoveredFlags_AllowWhenDisabled))
                ui::tooltip(info.label, at_default ? "Its default key, mouse button and controller button."
                                                   : "Back to its default key, mouse button and controller button.");
            ImGui::PopID();
            // Dodge (tap only)'s press length, on a line of its own right under it.
            if (a == kBindRollTap) {
                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0);
                ImGui::AlignTextToFramePadding();
                ImGui::TextDisabled("    %s", i18n::tr("Dodge only press"));
                ui::tooltip_for_item("Dodge only press", "How long the Dodge (tap only) key holds the dodge button, 5 to 150 ms. "
                                                         "Raise it if the dodge does not come out, lower it if it turns into a sprint.");
                ImGui::TableSetColumnIndex(1);
                host_options_dodge_slider(cw);
                ImGui::TableSetColumnIndex(4);
                host_options_dodge_reset();
            }
        }
    }
    ImGui::EndTable();
    ui::card_end();
    pad_short_long_card();
}

bool controls_capture_event(const SDL_Event& e) {
    if (host_pad_capturing() >= 0) {
        if (e.type == SDL_EVENT_KEY_DOWN && e.key.scancode == SDL_SCANCODE_ESCAPE) {
            host_pad_capture_cancel();
            return true;
        }
        if (const int in = host_pad_input_of_event(e); in >= 0) {
            host_pad_capture_input(in);
            return true;
        }
        if (const int x = host_pad_extra_of_event(e); x >= 0) {
            host_pad_capture_extra(x);
            return true;
        }
        // Nothing of the controller reaches the menu while one is chosen.
        return e.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN || e.type == SDL_EVENT_GAMEPAD_BUTTON_UP;
    }
    if (host_bind_capturing() < 0) return false;
    switch (e.type) {
        case SDL_EVENT_KEY_DOWN:
            if (!e.key.repeat) host_bind_capture_key(e.key.scancode);
            return true;
        case SDL_EVENT_KEY_UP:
            return true;
        case SDL_EVENT_MOUSE_BUTTON_DOWN: {
            const std::uint8_t b = e.button.button;
            const int n = b == SDL_BUTTON_LEFT ? 1 : b == SDL_BUTTON_RIGHT ? 2 : b == SDL_BUTTON_MIDDLE ? 3 : b == SDL_BUTTON_X1 ? 4
                        : b == SDL_BUTTON_X2 ? 5 : 0;
            if (n) host_bind_capture_mouse(n);
            return true;
        }
        case SDL_EVENT_MOUSE_WHEEL:
            host_bind_capture_mouse(e.wheel.y > 0.0f ? 6 : 7);
            return true;
        default:
            return false;
    }
}

void controls_menu_closed() {
    if (!g_page_capture) return;
    g_page_capture = false;
    if (host_pad_capturing() >= 0) host_pad_capture_cancel();
    if (host_bind_capturing() >= 0) host_bind_capture_key(SDL_SCANCODE_ESCAPE);
}
