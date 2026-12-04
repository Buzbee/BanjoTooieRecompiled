#ifndef __TOOIE_GAME_OPTIONS_HPP__
#define __TOOIE_GAME_OPTIONS_HPP__

#include <cstdint>

#include "librecomp/config.hpp"

namespace tooie::game {
    // Adds the "Game" tab (quality-of-life options, camera and aiming, cheats,
    // warp). Call after the other tabs are created and before
    // recompui::config::finalize().
    void create_config_tab();

    // Reads the saved values into the option table the game patches read. Call
    // once after finalize().
    void load_saved_options();

    // The game's controller read: the profiles' N64 input, plus the Home-button
    // macro. With the Talon Trot on Toggle, L (the Home button by default) while no
    // trot runs presses Z, then Z + C-Left, like the combination by hand.
    bool get_n64_input(int player_index, uint16_t *buttons_out, float *x_out, float *y_out);
}

#endif
