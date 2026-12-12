// [wcw] Unit tests for the Rendering mode rules (src/config/graphics_rules).
// Built and run as part of every recompui build (RECOMPUI_WCW_TESTS); a failure fails the build.

#include "graphics_rules.h"

#include "wcw_test.h"

using ultramodern::renderer::Resolution;
using namespace recompui::graphics_rules;

template <typename T>
static int val(T value) {
    return static_cast<int>(value);
}

TEST_CASE("rendering: Legacy is Original2x at 2x, Native is Auto at 1x, SS2/SS4 scale Auto") {
    const RenderModeConfig legacy = render_mode_config(0);
    CHECK_EQ(val(legacy.resolution), val(Resolution::Original2x));
    CHECK_EQ(legacy.multiplier, 2);

    const RenderModeConfig native = render_mode_config(1);
    CHECK_EQ(val(native.resolution), val(Resolution::Auto));
    CHECK_EQ(native.multiplier, 1);

    const RenderModeConfig ss2 = render_mode_config(2);
    CHECK_EQ(val(ss2.resolution), val(Resolution::Auto));
    CHECK_EQ(ss2.multiplier, 2);

    const RenderModeConfig ss4 = render_mode_config(4);
    CHECK_EQ(val(ss4.resolution), val(Resolution::Auto));
    CHECK_EQ(ss4.multiplier, 4);
}

TEST_CASE("rendering: unknown values fall back to Native") {
    for (int mode : { -3, 3, 99 }) {
        const RenderModeConfig config = render_mode_config(mode);
        CHECK_EQ(val(config.resolution), val(Resolution::Auto));
        CHECK_EQ(config.multiplier, 1);
    }
}
