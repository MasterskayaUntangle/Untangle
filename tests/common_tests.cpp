#include <gtest/gtest.h>

#include "common/math/vec2.h"
#include"common/math/geometry.h"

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

TEST(TestGeometry, test_segments_intersect){
    using namespace common::math;
    constexpr std::uint32_t MAX = std::numeric_limits<std::int32_t>::max();
    EXPECT_EQ(common::math::Geometry::segmentsIntersect({1,4},{1,6},{2,4},{2,6}), false);
    EXPECT_EQ(Geometry::segmentsIntersect({4,1},{6,1},{4,2},{6,2}), false);
    EXPECT_EQ(Geometry::segmentsIntersect({6,6},{4,4},{4,4},{5,3}), false);
    EXPECT_EQ(Geometry::segmentsIntersect({6,6},{4,4},{3,6},{6,4}), true);
    EXPECT_EQ(Geometry::segmentsIntersect({0, 0}, {10, 10}, {0, 10}, {10, 0}), true);
    EXPECT_EQ(Geometry::segmentsIntersect({0, 0}, {10, 10}, {0, 0}, {10, 0}), false);
    EXPECT_EQ(Geometry::segmentsIntersect({0, 0}, {5, 5}, {5, 5}, {10, 10}), false);
    EXPECT_EQ(Geometry::segmentsIntersect({0, 5}, {10, 5}, {5, 0}, {5, 5}), true);
    EXPECT_EQ(Geometry::segmentsIntersect({2, 2}, {8, 8}, {8, 8}, {2, 2}), true);
    EXPECT_EQ(Geometry::segmentsIntersect({0, 0}, {10, 0}, {3, 0}, {7, 0}),true);
    EXPECT_EQ(Geometry::segmentsIntersect({0, 0}, {6, 0}, {4, 0}, {10, 0}), true);
    EXPECT_EQ(Geometry::segmentsIntersect({0, 0}, {4, 4}, {6, 6}, {10, 10}), false);
    EXPECT_EQ(Geometry::segmentsIntersect({0, 0}, {10, 10}, {8, 0}, {10, 2}), false);
    EXPECT_EQ(Geometry::segmentsIntersect({0, 0}, {MAX, MAX}, {0, MAX}, {MAX, 0}), true);
    EXPECT_EQ(Geometry::segmentsIntersect({0, 0}, {MAX, MAX - 1}, {0, 1}, {MAX - 1, MAX}), false);
}
