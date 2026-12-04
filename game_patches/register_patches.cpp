// Registers the guest patches (RecompiledPatches/) with the runtime. Built into
// the RecompiledPatches library so it sees that directory's funcs.h, not the
// game's.
#include "recomp.h"
#include "funcs.h"
#include "librecomp/overlays.hpp"
#include "recomp_overlays.inl"

extern "C" {
    extern const char tooie_patches_bin[];
    extern const size_t tooie_patches_bin_size;
}

namespace tooie {
    void register_patches() {
        recomp::overlays::register_patches(tooie_patches_bin, tooie_patches_bin_size, section_table, ARRLEN(section_table));
        recomp::overlays::register_base_exports(export_table);
        recomp::overlays::register_base_events(event_names);
        recomp::overlays::register_manual_patch_symbols(manual_patch_symbols);
    }
}
