
#pragma once

#include <cstdint>

namespace common::math {

/**
 * @brief Represents a two-dimensional point with unsigned integer coordinates.
 */
struct Point2D {
    std::uint32_t x{0};  ///< X coordinate.
    std::uint32_t y{0};  ///< Y coordinate.

    /**
     * @brief Adds two points component-wise.
     * @param other The point to add.
     * @return A point containing the sum of the corresponding coordinates.
     * @note Unsigned arithmetic wraps modulo 2^32.
     */
    [[nodiscard]] constexpr Point2D operator+(const Point2D& other) const noexcept {
        return Point2D{x + other.x, y + other.y};
    }

    /**
     * @brief Subtracts another point component-wise.
     * @param other The point to subtract.
     * @return A point containing the difference of the corresponding coordinates.
     * @note Negative mathematical results wrap modulo 2^32.
     */
    [[nodiscard]] constexpr Point2D operator-(const Point2D& other) const noexcept {
        return Point2D{x - other.x, y - other.y};
    }

    /**
     * @brief Multiplies both coordinates by an unsigned scalar.
     * @param scalar The multiplication factor.
     * @return A point with scaled coordinates.
     * @note Unsigned arithmetic wraps modulo 2^32.
     */
    [[nodiscard]] constexpr Point2D operator*(const std::uint32_t scalar) const noexcept {
        return Point2D{scalar * x, scalar * y};
    }

    /**
     * @brief Compares two points for equality.
     * @param other The point to compare with.
     * @return True if both corresponding coordinates are equal, false otherwise.
     */
    [[nodiscard]] constexpr bool operator==(const Point2D& other) const noexcept {
        return (x == other.x && y == other.y);
    }
};

}  // namespace common::math
