#include <cstdint>
#include <gtest/gtest.h>

#include "common/math/point2d.h"
#include "common/math/vec2.h"

using common::math::Point2D;
using common::math::Vec2;

TEST(CommonSuite, Point2DContract) {
    static_assert(sizeof(Point2D) == 2 * sizeof(std::uint32_t));

    constexpr Point2D a{10, 20};
    constexpr Point2D b{30, 40};
    constexpr Point2D c{10, 20};
    constexpr Point2D max{UINT32_MAX, UINT32_MAX};
    constexpr Point2D zero{0, 0};
    constexpr Point2D zero_init{};

    static_assert(max * 1 == max);
    static_assert(max * 0 == zero);
    static_assert(max - max == zero);
    static_assert(max + zero == max);
    static_assert(zero == zero_init);

    EXPECT_EQ(a + b, (Point2D{40, 60}));
    static_assert(a + b == Point2D{40, 60});

    EXPECT_EQ(b - a, (Point2D{20, 20}));
    static_assert(b - a == Point2D{20, 20});

    EXPECT_EQ(a * 3, (Point2D{30, 60}));
    static_assert(a * 3 == Point2D{30, 60});

    EXPECT_TRUE(c == a);
    static_assert(c == a);

    EXPECT_FALSE(a == b);
    static_assert(a != b);

    EXPECT_EQ(a - a, zero);
    static_assert(a - a == zero);

    EXPECT_EQ(a * 0, zero);
    static_assert(a * 0 == zero);

    EXPECT_EQ(a * 1, a);
    static_assert(a * 1 == a);
}

TEST(CommonSuite, Vec2Contract) {
    static_assert(sizeof(Vec2) == 2 * sizeof(std::int32_t));

    constexpr Vec2 a{3, 4};
    constexpr Vec2 b{1, 2};
    constexpr Vec2 c{3, 4};
    constexpr Vec2 zero{0, 0};
    constexpr Vec2 zero_init{};

    static_assert(zero == zero_init);
    static_assert(zero.lengthSquared() == 0);
    static_assert(a.cross(a) == 0);
    static_assert(a.dot(zero) == 0);
    static_assert(b.cross(a) == -2);

    EXPECT_EQ(a + b, (Vec2{4, 6}));
    static_assert(a + b == Vec2{4, 6});

    EXPECT_EQ(a + zero, a);
    static_assert(a + zero == a);

    EXPECT_EQ(a - a, zero);
    static_assert(a - a == zero);

    EXPECT_EQ(b - a, (Vec2{-2, -2}));
    static_assert(b - a == Vec2{-2, -2});

    EXPECT_EQ(a - b, (Vec2{2, 2}));
    static_assert(a - b == Vec2{2, 2});

    EXPECT_EQ(a * 0, zero);
    static_assert(a * 0 == zero);

    EXPECT_EQ(a * 1, a);
    static_assert(a * 1 == a);

    EXPECT_EQ(a * 2, (Vec2{6, 8}));
    static_assert(a * 2 == Vec2{6, 8});

    EXPECT_EQ(a * (-2), (Vec2{-6, -8}));
    static_assert(a * (-2) == Vec2{-6, -8});

    EXPECT_TRUE(a == c);
    static_assert(a == c);

    EXPECT_FALSE(a == b);
    static_assert(a != b);

    EXPECT_EQ(a.dot(b), 11);
    static_assert(a.dot(b) == 11);

    EXPECT_EQ(a.cross(b), 2);
    static_assert(a.cross(b) == 2);

    EXPECT_EQ(a.lengthSquared(), 25);
    static_assert(a.lengthSquared() == 25);
}

TEST(CommonSuite, Vec2FromPoints) {
    constexpr Point2D a{10, 20};
    constexpr Point2D b{30, 40};
    constexpr Point2D c{10, 40};
    constexpr Point2D d{30, 20};
    constexpr Point2D zero{};

    EXPECT_EQ(Vec2::fromPoints(a, b), (Vec2{20, 20}));
    static_assert(Vec2::fromPoints(a, b) == Vec2{20, 20});

    EXPECT_EQ(Vec2::fromPoints(b, a), (Vec2{-20, -20}));
    static_assert(Vec2::fromPoints(b, a) == Vec2{-20, -20});

    EXPECT_EQ(Vec2::fromPoints(c, d), (Vec2{20, -20}));
    static_assert(Vec2::fromPoints(c, d) == Vec2{20, -20});

    EXPECT_EQ(Vec2::fromPoints(d, c), (Vec2{-20, 20}));
    static_assert(Vec2::fromPoints(d, c) == Vec2{-20, 20});

    EXPECT_EQ(Vec2::fromPoints(a, a), (Vec2{0, 0}));
    static_assert(Vec2::fromPoints(a, a) == Vec2{0, 0});

    EXPECT_EQ(Vec2::fromPoints(zero, zero), (Vec2{0, 0}));
    static_assert(Vec2::fromPoints(zero, zero) == Vec2{0, 0});
}

TEST(CommonSuite, Vec2Overflow) {
    constexpr Vec2 a{60000, 60000};
    constexpr Vec2 b{60000, 0};
    constexpr Vec2 c{0, 60000};

    EXPECT_EQ(a.dot(a), 7200000000LL);
    EXPECT_EQ(b.cross(c), 3600000000LL);
    EXPECT_EQ(c.cross(b), -3600000000LL);
    EXPECT_EQ(a.lengthSquared(), 7200000000LL);

    static_assert(a.dot(a) == 7200000000LL);
    static_assert(b.cross(c) == 3600000000LL);
    static_assert(c.cross(b) == -3600000000LL);
    static_assert(a.lengthSquared() == 7200000000LL);
}

TEST(CommonSuite, Vec2FromPointsLimits) {
    constexpr Point2D zero{0, 0};
    constexpr Point2D max{UINT32_MAX, UINT32_MAX};

    constexpr Point2D max_x{UINT32_MAX, 0};
    constexpr Point2D max_y{0, UINT32_MAX};

    EXPECT_EQ(Vec2::fromPoints(zero, max), (Vec2{INT32_MAX, INT32_MAX}));
    EXPECT_EQ(Vec2::fromPoints(max, zero), (Vec2{INT32_MIN, INT32_MIN}));
    EXPECT_EQ(Vec2::fromPoints(max_x, max_y), (Vec2{INT32_MIN, INT32_MAX}));
    EXPECT_EQ(Vec2::fromPoints(max_y, max_x), (Vec2{INT32_MAX, INT32_MIN}));
    EXPECT_EQ(Vec2::fromPoints(max, max), (Vec2{0, 0}));

    static_assert(Vec2::fromPoints(zero, max) == (Vec2{INT32_MAX, INT32_MAX}));
    static_assert(Vec2::fromPoints(max, zero) == (Vec2{INT32_MIN, INT32_MIN}));
    static_assert(Vec2::fromPoints(max_x, max_y) == (Vec2{INT32_MIN, INT32_MAX}));
    static_assert(Vec2::fromPoints(max_y, max_x) == (Vec2{INT32_MAX, INT32_MIN}));
    static_assert(Vec2::fromPoints(max, max) == (Vec2{0, 0}));
}
