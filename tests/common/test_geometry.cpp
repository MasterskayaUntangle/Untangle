#include <gtest/gtest.h>
#include <limits>

#include "common/math/geometry.h"

namespace common::math {
TEST(GeometrySuite, IsPointInCircle) {
    Point2D point{5, 5};
    Point2D center{0, 0};
    std::uint32_t radius = 10;
    bool result = Geometry::isPointInCircle(point, center, radius);
    EXPECT_TRUE(result);
}

TEST(GeometrySuite, IsPointInFrontierRadius) {
    Point2D point{10, 0};
    Point2D center{0, 0};
    std::uint32_t radius = 10;
    bool result = Geometry::isPointInCircle(point, center, radius);
    EXPECT_TRUE(result);
}

TEST(GeometrySuite, IsPointOneUnitOutsideCircle) {
    Point2D point{11, 0};
    Point2D center{0, 0};
    std::uint32_t radius = 10;
    bool result = Geometry::isPointInCircle(point, center, radius);
    EXPECT_FALSE(result);
}

TEST(GeometrySuite, IsPointOutsideCircle) {
    Point2D point{10, 10};
    Point2D center{0, 0};
    std::uint32_t radius = 0;
    bool result = Geometry::isPointInCircle(point, center, radius);
    EXPECT_FALSE(result);
}

TEST(GeometrySuite, IsCenterPointInsideZeroRadiusCircle) {
    Point2D point{10, 10};
    Point2D center{10, 10};
    std::uint32_t radius = 0;
    bool result = Geometry::isPointInCircle(point, center, radius);
    EXPECT_TRUE(result);
}

TEST(GeometrySuite, IsBigCoordinates) {
    Point2D point{10000, 10000};
    Point2D center{0, 0};
    std::uint32_t radius = 0;
    bool result = Geometry::isPointInCircle(point, center, radius);
    EXPECT_FALSE(result);
}

TEST(GeometrySuite, IsPointLeftTopCircle) {
    Point2D point{4, 5};
    Point2D center{5, 5};
    std::uint32_t radius = 5;
    bool result = Geometry::isPointInCircle(point, center, radius);
    EXPECT_TRUE(result);
}

TEST(GeometrySuite, IsPointAndCenterOfTheCircleDiagonallyOpposite) {
    Point2D point{3, 3};
    Point2D center{0, 0};
    std::uint32_t radius = 4;
    bool result = Geometry::isPointInCircle(point, center, radius);
    EXPECT_FALSE(result);
}

TEST(GeometrySuite, LargeCoordinatesOnBoundaryReturnsTrue) {
    Point2D point{100000, 50000};
    Point2D center{50000, 50000};
    std::uint32_t radius = 50000;
    bool result = Geometry::isPointInCircle(point, center, radius);
    EXPECT_TRUE(result);
}

TEST(GeometrySuite, IsMaxCoordinatesOutsideCircleWithoutOverflow) {
    const auto maxCoordinate = std::numeric_limits<std::uint32_t>::max();
    Point2D point{maxCoordinate, maxCoordinate};
    Point2D center{0, 0};
    bool result = Geometry::isPointInCircle(point, center, maxCoordinate);
    EXPECT_FALSE(result);
}

TEST(GeometrySuite, IsPointInsideCircleWithNegativeDifferences) {
    Point2D point{2, 1};
    Point2D center{5, 5};
    std::uint32_t radius = 5;
    bool result = Geometry::isPointInCircle(point, center, radius);
    EXPECT_TRUE(result);
}

TEST(GeometrySuite, IsPointOnCircleBoundaryWithDiagonalOffset) {
    Point2D point{103, 104};
    Point2D center{100, 100};
    std::uint32_t radius = 5;
    bool result = Geometry::isPointInCircle(point, center, radius);
    EXPECT_TRUE(result);
}

TEST(GeometrySuite, IsPointOutsideCircleWithDiagonalOffset) {
    Point2D point{103, 104};
    Point2D center{100, 100};
    std::uint32_t radius = 4;
    bool result = Geometry::isPointInCircle(point, center, radius);
    EXPECT_FALSE(result);
}

TEST(GeometrySuite, SegmentsIntersect) {
    constexpr std::uint32_t MAX = std::numeric_limits<std::int32_t>::max();
    EXPECT_FALSE(Geometry::segmentsIntersect({1, 4}, {1, 6}, {2, 4}, {2, 6}));
    EXPECT_FALSE(Geometry::segmentsIntersect({4, 1}, {6, 1}, {4, 2}, {6, 2}));
    EXPECT_FALSE(Geometry::segmentsIntersect({6, 6}, {4, 4}, {4, 4}, {5, 3}));
    EXPECT_TRUE(Geometry::segmentsIntersect({6, 6}, {4, 4}, {3, 6}, {6, 4}));
    EXPECT_TRUE(Geometry::segmentsIntersect({0, 0}, {10, 10}, {0, 10}, {10, 0}));
    EXPECT_FALSE(Geometry::segmentsIntersect({0, 0}, {10, 10}, {0, 0}, {10, 0}));
    EXPECT_FALSE(Geometry::segmentsIntersect({0, 0}, {5, 5}, {5, 5}, {10, 10}));
    EXPECT_TRUE(Geometry::segmentsIntersect({0, 5}, {10, 5}, {5, 0}, {5, 5}));
    EXPECT_TRUE(Geometry::segmentsIntersect({2, 2}, {8, 8}, {8, 8}, {2, 2}));
    EXPECT_TRUE(Geometry::segmentsIntersect({0, 0}, {10, 0}, {3, 0}, {7, 0}));
    EXPECT_TRUE(Geometry::segmentsIntersect({0, 0}, {6, 0}, {4, 0}, {10, 0}));
    EXPECT_FALSE(Geometry::segmentsIntersect({0, 0}, {4, 4}, {6, 6}, {10, 10}));
    EXPECT_FALSE(Geometry::segmentsIntersect({0, 0}, {10, 10}, {8, 0}, {10, 2}));
    EXPECT_TRUE(Geometry::segmentsIntersect({0, 0}, {MAX, MAX}, {0, MAX}, {MAX, 0}));
    EXPECT_FALSE(Geometry::segmentsIntersect({0, 0}, {MAX, MAX - 1}, {0, 1}, {MAX - 1, MAX}));
}

}  // namespace common::math
