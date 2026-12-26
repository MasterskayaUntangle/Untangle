#include <cmath>
#include <cstdint>
#include <gtest/gtest.h>

#include "client/ui/sfml_renderer.h"

namespace client::app_ui {

// В широком окне игровое поле должно занимать квадрат 900x900
// и центрироваться, оставляя горизонтальные отступы по 350 пикселей.
TEST(SFMLRenderer, CentersSquareFieldInWideWindow) {
    const WorldViewport viewport(1600, 900);

    const auto top_left = viewport.worldToScreen({0, 0});
    const auto bottom_right = viewport.worldToScreen({10000, 10000});

    EXPECT_DOUBLE_EQ(top_left[0], 350.0);
    EXPECT_DOUBLE_EQ(top_left[1], 0.0);
    EXPECT_DOUBLE_EQ(bottom_right[0], 1250.0);
    EXPECT_DOUBLE_EQ(bottom_right[1], 900.0);
}

// В высоком окне поле также остаётся квадратным и центрируется
// с вертикальными отступами по 350 пикселей.
TEST(SFMLRenderer, CentersSquareFieldInTallWindow) {
    const WorldViewport viewport(900, 1600);

    const auto top_left = viewport.worldToScreen({0, 0});
    const auto bottom_right = viewport.worldToScreen({10000, 10000});

    EXPECT_DOUBLE_EQ(top_left[0], 0.0);
    EXPECT_DOUBLE_EQ(top_left[1], 350.0);
    EXPECT_DOUBLE_EQ(bottom_right[0], 900.0);
    EXPECT_DOUBLE_EQ(bottom_right[1], 1250.0);
}

// Проверяет преобразование координат туда и обратно.
// Округление до целого пикселя не позволяет ожидать полного совпадения.
TEST(SFMLRenderer, ConvertsWorldToScreenAndBack) {
    const WorldViewport viewport(1600, 900);
    const common::math::Point2D original{1234, 8765};

    const auto screen = viewport.worldToScreen(original);
    const auto result =
        viewport.screenToWorld(static_cast<int>(std::lround(screen[0])), static_cast<int>(std::lround(screen[1])));

    // Допуск учитывает половину пикселя, переведённую обратно в мировые единицы,
    // и округление результата screenToWorld до целого.
    const auto tolerance = static_cast<std::uint32_t>(std::ceil(0.5 / viewport.scale()) + 1.0);

    EXPECT_LE(std::abs(static_cast<int>(result.x) - static_cast<int>(original.x)), static_cast<int>(tolerance));
    EXPECT_LE(std::abs(static_cast<int>(result.y) - static_cast<int>(original.y)), static_cast<int>(tolerance));
}

TEST(SFMLRenderer, ClampsLetterboxPixelsToWorldBounds) {
    const WorldViewport viewport(1600, 900);

    EXPECT_EQ(viewport.screenToWorld(0, 450), (common::math::Point2D{0, 5000}));
    EXPECT_EQ(viewport.screenToWorld(1599, 450), (common::math::Point2D{10000, 5000}));
}
}  // namespace client::app_ui
