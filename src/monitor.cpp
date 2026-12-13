// Which monitor the game opens on. SDL puts the window on the primary display, and with several displays (a duplicated
// TV, a virtual desktop for AR glasses) that is not always the one the player means; a duplicated display at another
// refresh rate also shows a tear moving through the picture. The option names the monitor by its number: 0 leaves the
// window where Windows puts it, 1 is the main monitor, 2 the next, and a number past the last one means the last one.
#include "monitor.hpp"

#include <algorithm>
#include <cstdio>
#include <variant>

#include "recompui/config.h"

namespace {
    const char *const monitor_key = "monitor";

    int applied_monitor() {
        recomp::config::Config &config = recompui::config::get_graphics_config();
        const double value = std::get<double>(config.get_option_value(monitor_key));
        return std::clamp(static_cast<int>(value + 0.5), 0, 8);
    }
}

void tooie::monitor::add_graphics_options(recomp::config::Config &config) {
    config.add_number_option(
        monitor_key,
        "Monitor",
        "Which monitor the game's window opens and goes fullscreen on. <recomp-color primary>0</recomp-color> leaves it to Windows. "
        "<recomp-color primary>1</recomp-color> is your main monitor, <recomp-color primary>2</recomp-color> the next one, and so on; "
        "a number past your last monitor means the last one. Use this when the game opens on the wrong screen, for example "
        "with a duplicated TV or a virtual desktop for AR glasses. A picture shown on a duplicated display at another refresh "
        "rate can tear, so run the game on one monitor.",
        0, 8, 1, 0, false, 0
    );
}

void tooie::monitor::poll(SDL_Window *window) {
    static int last_applied = -1;
    if (window == nullptr) {
        return;
    }
    const int wanted = applied_monitor();
    if (wanted == last_applied) {
        return;
    }
    last_applied = wanted;
    if (wanted == 0) {
        return;
    }

    const int displays = SDL_GetNumVideoDisplays();
    if (displays <= 0) {
        return;
    }
    const int index = std::min(wanted, displays) - 1;
    if (SDL_GetWindowDisplayIndex(window) == index) {
        return;
    }

    SDL_Rect bounds{};
    if (SDL_GetDisplayBounds(index, &bounds) != 0) {
        std::fprintf(stderr, "[monitor] no bounds for display %d: %s\n", index, SDL_GetError());
        return;
    }

    const Uint32 flags = SDL_GetWindowFlags(window);
    if ((flags & SDL_WINDOW_FULLSCREEN) != 0) {
        // A fullscreen window follows the display it is on: leave fullscreen, move onto the other display, go back.
        const Uint32 fullscreen_mode = flags & SDL_WINDOW_FULLSCREEN_DESKTOP;
        int width = 0;
        int height = 0;
        SDL_SetWindowFullscreen(window, 0);
        SDL_GetWindowSize(window, &width, &height);
        SDL_SetWindowPosition(window, bounds.x + std::max((bounds.w - width) / 2, 0), bounds.y + std::max((bounds.h - height) / 2, 0));
        SDL_SetWindowFullscreen(window, fullscreen_mode);
    }
    else {
        SDL_SetWindowPosition(window, SDL_WINDOWPOS_CENTERED_DISPLAY(index), SDL_WINDOWPOS_CENTERED_DISPLAY(index));
    }
    std::fprintf(stderr, "[monitor] window moved to monitor %d of %d\n", index + 1, displays);
}
