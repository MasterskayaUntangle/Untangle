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
        constexpr auto minVal = static_cast<std::int64_t>(std::numeric_limits<std::int32_t>::min());
        constexpr auto maxVal = static_cast<std::int64_t>(std::numeric_limits<std::int32_t>::max());

        const auto dx = static_cast<std::int64_t>(to.x) - from.x;
        const auto dy = static_cast<std::int64_t>(to.y) - from.y;

        return Vec2{
            static_cast<std::int32_t>(std::clamp(dx, minVal, maxVal)),
            static_cast<std::int32_t>(std::clamp(dy, minVal, maxVal))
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
