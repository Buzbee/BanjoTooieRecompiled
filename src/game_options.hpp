#ifndef __TOOIE_GAME_OPTIONS_HPP__
#define __TOOIE_GAME_OPTIONS_HPP__

#include "librecomp/config.hpp"

namespace tooie::game {
    // Adds the "Game" tab (quality-of-life options, camera and aiming, cheats,
    // warp). Call after the other tabs are created and before
    // recompui::config::finalize().
    void create_config_tab();

    // Reads the saved values into the option table the game patches read. Call
    // once after finalize().
    void load_saved_options();
}

#endif
