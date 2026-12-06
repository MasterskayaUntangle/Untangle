#pragma once

#include <algorithm>  // std::max, std::min
#include <cstdint>    // std::int32_t, std::int64_t
#include <limits>     // std::numeric_limits

#include "point2d.h"  // Point2D

namespace common::math {

struct Vec2 {
    std::int32_t dx{0};
    std::int32_t dy{0};

    [[nodiscard]] constexpr bool operator==(const Vec2& other) const noexcept = default;
    [[nodiscard]] constexpr Vec2 operator+(const Vec2 other) const noexcept {
        return Vec2{dx + other.dx, dy + other.dy};
    }
    [[nodiscard]] constexpr Vec2 operator-(const Vec2 other) const noexcept {
        return Vec2{dx - other.dx, dy - other.dy};
    }
    [[nodiscard]] constexpr Vec2 operator*(const std::int32_t scalar) const noexcept {
        return Vec2{dx * scalar, dy * scalar};
    }

    [[nodiscard]] static constexpr Vec2 fromPoints(Point2D from, Point2D to) noexcept {
        const auto dx = std::max(0u, to.x - from.x);
        const auto dy = std::max(0u, to.y - from.y);
        constexpr auto int32max = std::numeric_limits<std::int32_t>::max();
        return Vec2{
            static_cast<std::int32_t>(std::min(dx, static_cast<std::uint32_t>(int32max))),
            static_cast<std::int32_t>(std::min(dy, static_cast<std::uint32_t>(int32max))),
        };
    }
    /** |a| * |b| * cos(theta) */
    [[nodiscard]] constexpr std::int64_t dot(const Vec2& other) const noexcept {
        return static_cast<std::int64_t>(dx) * other.dx + static_cast<std::int64_t>(dy) * other.dy;
    }
    /** |a| * |b| * sin(theta) */
    [[nodiscard]] constexpr std::int64_t cross(const Vec2& other) const noexcept {
        return static_cast<std::int64_t>(dx) * other.dy - static_cast<std::int64_t>(dy) * other.dx;
    }
    /** |a|^2 */
    [[nodiscard]] constexpr std::int64_t lengthSquared() const noexcept {
        return dot(*this);
    }
};

}  // namespace common::math
