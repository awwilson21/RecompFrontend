#pragma once

#include "ultramodern/config.hpp"

// [wcw] The Rendering mode rules, kept free of UI state so they can be
// unit tested (recompui/tests). The graphics tab calls these; a change to the rules belongs here, with a test.
namespace recompui::graphics_rules {
    // What a Rendering mode selects: the resolution class and how many times larger than the output
    // the game renders before RT64 box-filters it down (1 = native size, no supersampling).
    struct RenderModeConfig {
        ultramodern::renderer::Resolution resolution;
        int multiplier;
    };

    // RenderModeOption values in the graphics tab: 0 = Legacy, 1 = Native, 2 = SS 2x, 4 = SS 4x.
    // Anything else falls back to Native.
    RenderModeConfig render_mode_config(int render_mode);
};
