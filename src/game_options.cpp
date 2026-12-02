// The "Game" tab and the host functions the guest patches call
// (game_patches/, RecompiledPatches/). The options, names and meanings follow
// oneup03/Tooie3D (include/tooie_options.h is its list), so settings read the
// same on both ports. Everything defaults to off: with no option set the
// patched game behaves as the unpatched one.
#include "game_options.hpp"

#include <algorithm>
#include <atomic>
#include <cstdint>
#include <cmath>
#include <cstring>
#include <string>
#include <variant>
#include <vector>

#include "recomp.h"
#include "recompinput/input_state.h"
#include "recompinput/profiles.h"
#include "recompui/config.h"
#include "tooie_options.h"

namespace {
    std::atomic<int32_t> g_options[TOOIE_OPT_COUNT];
    std::atomic<bool> g_trot_active{false};   // a toggled Talon Trot is running (tooie_trot_active)

    using recomp::config::ConfigOptionEnumOption;
    using recomp::config::ConfigValueVariant;
    using recomp::config::OptionChangeContext;

    const char *const kTabId = "game";

    struct Entry {
        std::string id;
        TooieOption option;
        // For the warp: not restored from the saved settings (a one-shot).
        bool one_shot;
    };
    std::vector<Entry> g_entries;

    void apply_input_state() {
        // With the analog camera on, the patches read the right stick
        // themselves, so it must not also press the C buttons.
        recompinput::set_right_analog_suppressed(g_options[TOOIE_OPT_ANALOG_CAMERA].load() != 0);
    }

    int32_t to_int(const ConfigValueVariant &value) {
        if (std::holds_alternative<uint32_t>(value)) return static_cast<int32_t>(std::get<uint32_t>(value));
        if (std::holds_alternative<double>(value)) return static_cast<int32_t>(std::lround(std::get<double>(value)));
        if (std::holds_alternative<bool>(value)) return std::get<bool>(value) ? 1 : 0;
        return 0;
    }

    std::vector<ConfigOptionEnumOption> make_enum(const std::vector<std::string> &names) {
        std::vector<ConfigOptionEnumOption> out;
        for (size_t i = 0; i < names.size(); ++i) {
            out.push_back({static_cast<uint32_t>(i), "v" + std::to_string(i), names[i]});
        }
        return out;
    }

    recomp::config::Config *g_config = nullptr;

    void add_enum(const char *id, TooieOption opt, const char *name, const char *desc,
                  const std::vector<std::string> &names, bool one_shot = false, uint32_t default_value = 0) {
        g_config->add_enum_option(id, name, desc, make_enum(names), default_value, false);
        g_entries.push_back({id, opt, one_shot});
    }
    void add_bool(const char *id, TooieOption opt, const std::string &name, const std::string &desc) {
        g_config->add_bool_option(id, name, desc, false, false);
        g_entries.push_back({id, opt, false});
    }
}

// The move list under the Controls page's button descriptions. The {TOKENS} are drawn as the
// icons of whatever the shown profile has bound, so they fit any controller.
static void register_controls_help() {
    using E = recompui::config::controls::HelpEntry;
    using S = recompui::config::controls::HelpSection;
    recompui::config::controls::set_help({
        S{"Moves", {
            E{"{A}", "Jump", "Hold to jump higher."},
            E{"{B}", "Rat-a-tat Rap", "Attack."},
            E{"{Z}", "Crouch", "Turn with the stick while crouched."},
            E{"{Z} + {A}", "Flap Flip", "Crouch, then jump."},
            E{"{Z} + {B}", "Beak Barge", "Crouch, then attack."},
            E{"{Z} + {C_LEFT}", "Talon Trot", "Hold Z while it lasts (or use the Toggle in the Game tab)."},
        }},
        S{"Camera", {
            E{"{C_UP}", "First person", "Press again to leave it."},
            E{"{C_LEFT} / {C_RIGHT}", "Turn the camera", ""},
            E{"{C_DOWN}", "Change the camera view", ""},
        }},
        S{"Text", {
            E{"Hold {L} + {R}, then {B}", "Cancel the text", "{B} alone does not skip the more important text."},
        }},
        S{"Gold feathers", {
            E{"{Z} + {C_RIGHT}", "Wonderwing", "Spends gold feathers while it is active."},
        }},
    });
}

void tooie::game::create_config_tab() {
    register_controls_help();
    g_config = &recompui::config::create_config_tab("Game", kTabId, false);
    const std::vector<std::string> invert = {"Off", "Left/Right", "Up/Down", "Both"};

    add_enum("tooie_text_speed", TOOIE_OPT_TEXT_SPEED, "Text Speed",
        "How fast the game's dialogue text is written. <recomp-color primary>Page at once</recomp-color> shows a whole box immediately.",
        {"Normal", "Twice", "4 times", "Page at once"});
    add_enum("tooie_trot_toggle", TOOIE_OPT_TROT_TOGGLE, "Talon Trot",
        "<recomp-color primary>Toggle</recomp-color>: press Z once to start the Talon Trot and again to stop it, instead of holding Z; L (the Home button on a controller by default) starts it, as if you pressed Z + C-Left, and stops it. "
        "Recommended with the Analog Camera, so the trot does not need a C button held.",
        {"Hold", "Toggle"});
    add_bool("tooie_quiet_trot", TOOIE_OPT_QUIET_TROT, "Quiet Talon Trot",
        "Mutes Kazooie's squawk on the Talon Trot's and the Wading Boots' steps.");

    add_enum("tooie_analog_camera", TOOIE_OPT_ANALOG_CAMERA, "Analog Camera",
        "Uses the controller's right stick for the camera. <recomp-color primary>Turn</recomp-color> turns it left and right like the C buttons; "
        "<recomp-color primary>Free</recomp-color> orbits it around Banjo with the stick (hold R to return to the game's camera). "
        "The stick also aims in first person and while using the Egg Aim and the Breegull Blaster. While on, the right stick no longer presses the C buttons; the controller's default button set for them (Controls tab) is C-Up on Y / Triangle, C-Down on B / Circle, C-Left on LB / L1 and C-Right on RB / R1, and L is on the Home button. "
        "Turning on the <recomp-color primary>Talon Trot</recomp-color> toggle is recommended with this camera.",
        {"Off", "Turn", "Free"});
    add_enum("tooie_invert_camera", TOOIE_OPT_INVERT_CAMERA, "Invert Third-Person Camera",
        "Inverts the third-person camera: left/right (also the C buttons) and/or up/down (the Free camera's tilt).", invert);
    add_enum("tooie_invert_aim", TOOIE_OPT_INVERT_AIM, "Invert First-Person Aim",
        "Inverts the first-person aim.", invert);
    g_config->add_number_option("tooie_gyro_aim", "Gyro Aim",
        "Aims by turning the controller, as a percent of its turn. <recomp-color primary>0</recomp-color> is off. Uses the controller's gyroscope; the amount needed depends on the controller, so adjust to taste.",
        0, 500, 25, 0, true, 0, false);
    g_entries.push_back({"tooie_gyro_aim", TOOIE_OPT_GYRO_AIM, false});
    add_enum("tooie_blaster", TOOIE_OPT_BLASTER_CONTROLS, "Breegull Blaster",
        "<recomp-color primary>Strafe</recomp-color>: the stick walks and strafes, the right stick and C buttons turn and look. <recomp-color primary>Original</recomp-color>: the game's own controls.",
        {"Strafe", "Original"}, false, 1);

    std::vector<std::string> warp = {"-"};
#define WARP_NAME(name, map, exit) warp.push_back(name);
    TOOIE_WARP_PLACES(WARP_NAME)
#undef WARP_NAME
    add_enum("tooie_warp", TOOIE_OPT_WARP, "Warp To",
        "Warps to a place once a save file is loaded and you are in a level. A one-shot: choose <recomp-color primary>-</recomp-color> and the place again to warp again.",
        warp, true);

    add_bool("tooie_inf_eggs", TOOIE_OPT_INF_EGGS, "Infinite Eggs", "Keeps every egg type full.");
    add_bool("tooie_inf_feathers", TOOIE_OPT_INF_FEATHERS, "Infinite Feathers", "Keeps the red and gold feathers full.");
    add_bool("tooie_inf_glowbos", TOOIE_OPT_INF_GLOWBOS, "Infinite Glowbos", "Keeps the Glowbo count full.");
    add_bool("tooie_inf_ice_keys", TOOIE_OPT_INF_ICE_KEYS, "Infinite Ice Keys", "Keeps ice keys in stock.");
    add_bool("tooie_all_moves", TOOIE_OPT_ALL_MOVES, "All Moves Learned",
        "Every move counts as learned. The save file keeps its own record.");
    add_bool("tooie_stop_n_swop", TOOIE_OPT_STOP_N_SWOP, "Stop 'n' Swop Eggs",
        "The blue and pink mystery eggs, as if from Banjo-Kazooie.");

    int cheato = 0;
#define CHEATO(name, flag) \
    add_bool(("tooie_cheato_" + std::to_string(cheato)).c_str(), \
             static_cast<TooieOption>(TOOIE_OPT_CHEATO_FIRST + cheato), std::string("Cheato: ") + name, \
             std::string("The Cheato code ") + name + " as if entered in the Code Chamber."); \
    ++cheato;
    TOOIE_CHEATOS(CHEATO)
#undef CHEATO

    for (const Entry &entry : g_entries) {
        const TooieOption opt = entry.option;
        g_config->add_option_change_callback(entry.id,
            [opt](ConfigValueVariant cur, ConfigValueVariant, OptionChangeContext) {
                g_options[opt].store(to_int(cur));
                if (opt == TOOIE_OPT_ANALOG_CAMERA) {
                    apply_input_state();
                }
            });
    }
}

void tooie::game::load_saved_options() {
    if (!g_config) return;
    for (const Entry &entry : g_entries) {
        if (entry.one_shot) {
            g_options[entry.option].store(0);
        } else {
            g_options[entry.option].store(to_int(g_config->get_option_value(entry.id)));
        }
    }
    apply_input_state();
}

// --- Host functions for the guest patches (game_patches/syms.ld) -------------

namespace {
    void put_float(uint8_t *rdram, gpr addr, float value) {
        uint32_t bits;
        std::memcpy(&bits, &value, sizeof(bits));
        MEM_W(0, addr) = static_cast<int32_t>(bits);
    }
}

// s32 tooie_option(u32 id)
extern "C" void tooie_option(uint8_t *, recomp_context *ctx) {
    const uint32_t id = static_cast<uint32_t>(ctx->r4);
    ctx->r2 = id < TOOIE_OPT_COUNT ? g_options[id].load() : 0;
}

// void tooie_option_clear(u32 id): a one-shot option (the warp) is done.
extern "C" void tooie_option_clear(uint8_t *, recomp_context *ctx) {
    const uint32_t id = static_cast<uint32_t>(ctx->r4);
    if (id < TOOIE_OPT_COUNT) {
        g_options[id].store(0);
    }
}

// void tooie_right_stick(f32 *x, f32 *y): the right stick, -1..1, up positive.
extern "C" void tooie_right_stick(uint8_t *rdram, recomp_context *ctx) {
    float x = 0.0f, y = 0.0f;
    recompinput::get_right_analog(0, &x, &y);
    put_float(rdram, ctx->r4, x);
    put_float(rdram, ctx->r5, -y);   // SDL's Y is down-positive
}

// void tooie_cstick_buttons(s32 on): the patches say whether the stick may
// press C buttons. On PC the right stick's C-button mapping is off for as long
// as the analog camera is on (apply_input_state), so there is nothing to do.
extern "C" void tooie_cstick_buttons(uint8_t *, recomp_context *) {}

// void tooie_gyro(f32 *turn_right, f32 *look_up): degrees the controller
// turned since the last call, times the Gyro Aim percent; 0 with the option off.
extern "C" void tooie_gyro(uint8_t *rdram, recomp_context *ctx) {
    float right = 0.0f, up = 0.0f;
    const int32_t percent = g_options[TOOIE_OPT_GYRO_AIM].load();
    if (percent > 0) {
        float x = 0.0f, y = 0.0f;
        recompinput::get_gyro_deltas(0, &x, &y);
        const float scale = static_cast<float>(percent) / 100.0f;
        right = x * scale;
        up = y * scale;
    }
    put_float(rdram, ctx->r4, right);
    put_float(rdram, ctx->r5, up);
}

// void tooie_shooter_buttons(s32 on): the Breegull Blaster's controls started or
// stopped. Only the 3DS needs to remap buttons for it.
extern "C" void tooie_shooter_buttons(uint8_t *, recomp_context *) {}

// void tooie_trot_active(s32 on): whether a toggled Talon Trot is running.
extern "C" void tooie_trot_active(uint8_t *, recomp_context *ctx) {
    g_trot_active.store(static_cast<int32_t>(ctx->r4) != 0);
}

bool tooie::game::get_n64_input(int player_index, uint16_t *buttons_out, float *x_out, float *y_out) {
    const bool result = recompinput::profiles::get_n64_input(player_index, buttons_out, x_out, y_out);
    if (player_index != 0 || buttons_out == nullptr) {
        return result;
    }

    constexpr uint16_t kL = 0x0020, kZ = 0x2000, kCLeft = 0x0002;
    static bool l_before = false;
    static bool hide_l = false;   // L stays hidden from the game until it is let go
    static int macro = 0;         // polls left: Z alone for 3, then Z + C-Left for 5

    const bool l = (*buttons_out & kL) != 0;
    if (l && !l_before && g_options[TOOIE_OPT_TROT_TOGGLE].load() != 0 && !g_trot_active.load()) {
        macro = 8;
        hide_l = true;
    }
    l_before = l;
    if (hide_l) {
        *buttons_out &= static_cast<uint16_t>(~kL);
        hide_l = l;
    }
    if (macro > 0) {
        *buttons_out |= kZ;
        if (macro <= 5) {
            *buttons_out |= kCLeft;
        }
        macro--;
    }
    return result;
}
