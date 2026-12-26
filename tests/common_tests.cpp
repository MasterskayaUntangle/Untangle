#include <gtest/gtest.h>
#include "common/math/vec2.h"
#include "common/math/geometry.h"

#include <limits>

TEST(CommonSuite, Vec2Contract) {
    static_assert(sizeof(common::math::Vec2) == 2 * sizeof(std::int32_t));

    constexpr common::math::Vec2 a{3, 4};
    constexpr common::math::Vec2 b{1, 2};
    EXPECT_EQ(a + b, (common::math::Vec2{4, 6}));
    EXPECT_EQ(a - b, (common::math::Vec2{2, 2}));
    EXPECT_EQ(a * 2, (common::math::Vec2{6, 8}));
    EXPECT_EQ(a.dot(b), 11);
    EXPECT_EQ(a.cross(b), 2);
    EXPECT_EQ(a.lengthSquared(), 25);
}
