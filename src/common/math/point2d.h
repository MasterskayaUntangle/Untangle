#pragma once
#include <cstdint>

namespace common::math {

struct Point2D {
    std::uint32_t x{0};
    std::uint32_t y{0};

    [[nodiscard]] constexpr Point2D operator+(const Point2D& other) const noexcept {
        return Point2D{x + other.x, y + other.y};
    }

    [[nodiscard]] constexpr Point2D operator-(const Point2D& other) const noexcept {
        return Point2D{x - other.x, y - other.y};
    }

    [[nodiscard]] constexpr Point2D operator*(const std::uint32_t scalar) const noexcept {
        return Point2D{scalar * x, scalar * y};
    }

    [[nodiscard]] constexpr bool operator==(const Point2D& other) const noexcept {
        return (x == other.x && y == other.y);
    }
};

}  // namespace common::math
