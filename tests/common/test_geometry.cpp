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

}  // namespace common::math
