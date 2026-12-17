#include <catch2/catch_test_macros.hpp>

#include <cmath>

#include "libslic3r/GCode/ThumbnailData.hpp"

using namespace Slic3r;

// The 8-bit alpha a renderer stores for `slot`.
static unsigned char stored_alpha(int slot) { return (unsigned char) std::lround(no_light_thumbnail_alpha(slot) * 255.f); }

TEST_CASE("The no-light thumbnail alpha records the filament slots that fit in it and no others", "[ThumbnailData]")
{
    for (int slot = 0; slot < NO_LIGHT_THUMBNAIL_SLOTS; ++slot)
        CHECK(no_light_thumbnail_slot(stored_alpha(slot)) == slot);
    // Slots past the last code record none, rather than one of the slots below them.
    for (const int slot : {NO_LIGHT_THUMBNAIL_SLOTS, 256, 300, 511})
        CHECK(no_light_thumbnail_slot(stored_alpha(slot)) == -1);
    // A volume with no filament set renders as the first slot.
    CHECK(no_light_thumbnail_slot(stored_alpha(-1)) == 0);
}
