#include <gtest/gtest.h>

#include <array>
#include <cstddef>

#include "host/app_icon_decode.h"
#include "host/ui/icons/app_icon_png.h"

TEST(AppIconDecode, DecodesEmbeddedIconToRgba) {
    const auto [width, height, rgba] = oid::host::decode_png_rgba(
        oid::host::icons::APP_ICON_PNG, oid::host::icons::APP_ICON_PNG_SIZE);

    EXPECT_EQ(width, 256);
    EXPECT_EQ(height, 256);
    EXPECT_EQ(rgba.size(), static_cast<std::size_t>(256) * 256 * 4);
}

TEST(AppIconDecode, ReturnsEmptyOnGarbage) {
    constexpr std::array<unsigned char, 4> garbage = {0x00, 0x01, 0x02, 0x03};
    const auto [width, height, rgba] =
        oid::host::decode_png_rgba(garbage.data(), garbage.size());

    EXPECT_EQ(width, 0);
    EXPECT_EQ(height, 0);
    EXPECT_TRUE(rgba.empty());
}
