#include "geometry.h"

namespace common::math {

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

}  // namespace common::math
