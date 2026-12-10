#include "common/math/geometry.h"

#include <gtest/gtest.h>

namespace common::math {
    TEST(GeometryTestIsPointInCircle, IsPointInCircle) {
        Point2D point{5,5};
        Point2D center{0,0};
        std::uint32_t radius = 10;
        bool result = common::math::Geometry::isPointInCircle(point, center, radius);
        EXPECT_TRUE(result);
    }

    TEST(GeometryTestIsPointInCircle, IsPointInFrontierRadius) {
        Point2D point{10,0};
        Point2D center{0,0};
        std::uint32_t radius = 10;
        bool result = common::math::Geometry::isPointInCircle(point, center, radius);
        EXPECT_TRUE(result);
    }

    TEST(GeometryTestIsPointInCircle, IsPointOneUnitOutsideCircle) {
        Point2D point{11,0};
        Point2D center{0,0};
        std::uint32_t radius = 10;
        bool result = common::math::Geometry::isPointInCircle(point, center, radius);
        EXPECT_FALSE(result);
    }

    TEST(GeometryTestIsPointInCircle, IsPointOutsideCircle) {
        Point2D point{10,10};
        Point2D center{0,0};
        std::uint32_t radius = 0;
        bool result = common::math::Geometry::isPointInCircle(point, center, radius);
        EXPECT_FALSE(result);
    }

    TEST(GeometryTestIsPointInCircle, IsCenterPointInsideZeroRadiusCircle) {
        Point2D point{10,10};
        Point2D center{10,10};
        std::uint32_t radius = 0;
        bool result = common::math::Geometry::isPointInCircle(point, center, radius);
        EXPECT_TRUE(result);
    }

    TEST(GeometryTestIsPointInCircle, IsBigCoordinates) {
        Point2D point{10000,10000};
        Point2D center{0,0};
        std::uint32_t radius = 0;
        bool result = common::math::Geometry::isPointInCircle(point, center, radius);
        EXPECT_FALSE(result);
    }

    TEST(GeometryTestIsPointInCircle, IsPointLeftTopCircle) {
        Point2D point{4,5};
        Point2D center{5,5};
        std::uint32_t radius = 5;
        bool result = common::math::Geometry::isPointInCircle(point, center, radius);
        EXPECT_TRUE(result);
    }

    TEST(GeometryTestIsPointInCircle, isPointAndCenterOfTheCircleWereDiagonallyOppositeEachOther) {
        Point2D point{3,3};
        Point2D center{0,0};
        std::uint32_t radius = 4;
        bool result = common::math::Geometry::isPointInCircle(point, center, radius);
        EXPECT_FALSE(result);
    }


} // namespace common::math