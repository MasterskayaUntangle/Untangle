#include "geometry.h"

#include <algorithm>
#include <cmath>
#include <cstdint>

#include "vec2.h"


namespace common::math {

namespace {
enum class Orientation { LEFT = -1, STRAIGHT = 0, RIGHT = 1 };
bool pointsEqual(Point2D a, Point2D b) {
    return a == b;
}
bool isStrictlyBetween(Point2D p, Point2D q, Point2D r) {
    if (pointsEqual(p, r) || pointsEqual(q, r)) {
        return false;
    }
    return r.x >= std::min(p.x, q.x) && r.x <= std::max(p.x, q.x) && r.y >= std::min(p.y, q.y) &&
           r.y <= std::max(p.y, q.y);
}

}  // namespace

bool Geometry::isPointInCircle(Point2D point, Point2D center, std::uint32_t radius) {
    const auto dx = point.x >= center.x ? static_cast<std::uint64_t>(point.x - center.x)
                                        : static_cast<std::uint64_t>(center.x - point.x);
    const auto dy = point.y >= center.y ? static_cast<std::uint64_t>(point.y - center.y)
                                        : static_cast<std::uint64_t>(center.y - point.y);
    const auto radius_as_u64 = static_cast<std::uint64_t>(radius);

    if (dx > radius_as_u64 || dy > radius_as_u64) {
        return false;
    }

    const auto dx_squared = dx * dx;
    const auto dy_squared = dy * dy;
    const auto radius_squared = radius_as_u64 * radius_as_u64;

    return dx_squared <= radius_squared - dy_squared;
}

bool Geometry::segmentsIntersect(Point2D a1, Point2D a2, Point2D b1, Point2D b2) {
    if (!boundingBoxesOverlap(a1, a2, b1, b2)) {
        return false;
    }
    const auto o_1 = orientation(a1, a2, b1);
    const auto o_2 = orientation(a1, a2, b2);
    const auto o_3 = orientation(b1, b2, a1);
    const auto o_4 = orientation(b1, b2, a2);

    bool shareVertex = pointsEqual(a1, b1) || pointsEqual(a1, b2) || pointsEqual(a2, b1) || pointsEqual(a2, b2);
    if (!shareVertex && o_1 != o_2 && o_3 != o_4) {
        return true;
    }
    const int straight = static_cast<int>(Orientation::STRAIGHT);
    if (o_1 == straight && isStrictlyBetween(a1, a2, b1))
        return true;
    if (o_2 == straight && isStrictlyBetween(a1, a2, b2))
        return true;
    if (o_3 == straight && isStrictlyBetween(b1, b2, a1))
        return true;
    if (o_4 == straight && isStrictlyBetween(b1, b2, a2))
        return true;

    if ((pointsEqual(a1, b1) && pointsEqual(a2, b2)) || (pointsEqual(a1, b2) && pointsEqual(a2, b1))) {
        return true;
    }
    return false;
}

bool Geometry::boundingBoxesOverlap(Point2D a1, Point2D a2, Point2D b1, Point2D b2) {
    return std::max(a1.x, a2.x) >= std::min(b1.x, b2.x) && std::max(b1.x, b2.x) >= std::min(a1.x, a2.x) &&
           std::max(a1.y, a2.y) >= std::min(b1.y, b2.y) && std::max(b1.y, b2.y) >= std::min(a1.y, a2.y);
}

int Geometry::orientation(Point2D p, Point2D q, Point2D r) {
    Vec2 vec1 = Vec2::fromPoints(p, q);
    Vec2 vec2 = Vec2::fromPoints(q, r);
    int64_t cross = vec1.cross(vec2);
    if (cross < 0) {
        return static_cast<int>(Orientation::RIGHT);
    } else if (cross > 0) {
        return static_cast<int>(Orientation::LEFT);
    }
    return static_cast<int>(Orientation::STRAIGHT);
}

}  // namespace common::math
