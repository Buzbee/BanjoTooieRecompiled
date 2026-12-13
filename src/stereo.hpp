#ifndef __TOOIE_STEREO_HPP__
#define __TOOIE_STEREO_HPP__

#include "librecomp/config.hpp"

namespace tooie::stereo {
    // Adds the stereoscopic 3D options to the graphics tab. Call between
    // create_graphics_tab() and recompui::config::finalize().
    void add_graphics_options(recomp::config::Config &config);

    // Sends the current settings to the renderer. Call once after finalize() so
    // the saved settings apply from the first frame.
    void push_config_to_renderer();

    // The hotkeys: Ctrl or Alt with the arrows (separation, convergence) and Page Up and Page Down (HUD depth). Call once
    // a frame.
    void poll_hotkeys();

    // Extra widening for the game's frustum culling planes so that objects seen
    // by only one eye aren't culled. 1.0 when stereo is off. Safe to call from
    // any thread.
    float frustum_margin();

    // The aspect ratio RT64 draws each eye at for a display of this aspect: half of it with SbS (Full), at most 16:9
    // with the other stereo modes, and the display's own with stereo off. Safe to call from any thread.
    float eye_aspect_ratio(float display_aspect);
}

#endif
