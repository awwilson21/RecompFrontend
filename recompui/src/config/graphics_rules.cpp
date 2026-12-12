#include "graphics_rules.h"

namespace recompui::graphics_rules {
    RenderModeConfig render_mode_config(int render_mode) {
        switch (render_mode) {
        case 0:
            // Legacy: fixed 480p-class output (960p rendered, box-filtered down to 480p).
            return { ultramodern::renderer::Resolution::Original2x, 2 };
        case 2:
            return { ultramodern::renderer::Resolution::Auto, 2 };
        case 4:
            return { ultramodern::renderer::Resolution::Auto, 4 };
        default:
            // Native (and anything unknown): the window/fullscreen size, unfiltered.
            return { ultramodern::renderer::Resolution::Auto, 1 };
        }
    }
};
