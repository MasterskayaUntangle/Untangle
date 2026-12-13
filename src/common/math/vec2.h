
#pragma once

#include <algorithm>  // std::clamp
#include <cstdint>    // std::int32_t, std::int64_t

#include "point2d.h"  // Point2D

namespace common::math {

/**
 * @brief Represents a two-dimensional vector with signed integer components.
 */
struct Vec2 {
    std::int32_t dx{0}; ///< Horizontal displacement.
    std::int32_t dy{0}; ///< Vertical displacement.

    /**
     * @brief Compares two vectors for equality.
     * @param other The vector to compare with.
     * @return True if both corresponding components are equal, false otherwise.
     */
    [[nodiscard]] constexpr bool operator==(const Vec2& other) const noexcept = default;

    /**
     * @brief Adds two vectors component-wise.
     * @param other The vector to add.
     * @return A vector containing the sum of the corresponding components.
     * @pre Both resulting components must fit within the std::int32_t range.
     */
    [[nodiscard]] constexpr Vec2 operator+(const Vec2 other) const noexcept {
        return Vec2{dx + other.dx, dy + other.dy};
    }

    /**
     * @brief Subtracts another vector component-wise.
     * @param other The vector to subtract.
     * @return A vector containing the difference of the corresponding components.
     * @pre Both resulting components must fit within the std::int32_t range.
     */
    [[nodiscard]] constexpr Vec2 operator-(const Vec2 other) const noexcept {
        return Vec2{dx - other.dx, dy - other.dy};
    }

    /**
     * @brief Multiplies both vector components by a signed scalar.
     * @param scalar The multiplication factor.
     * @return A vector with scaled components.
     * @pre Both resulting components must fit within the std::int32_t range.
     */
    [[nodiscard]] constexpr Vec2 operator*(const std::int32_t scalar) const noexcept {
        return Vec2{dx * scalar, dy * scalar};
    }

    /**
     * @brief Constructs a displacement vector from two points.
     * @param from The starting point.
     * @param to The destination point.
     * @return A vector directed from the starting point to the destination point.
     * @note Coordinate differences are calculated using std::int64_t to avoid
     *       unsigned wraparound and preserve negative displacements.
     * @note Each resulting component is clamped to the std::int32_t range.
     */
    [[nodiscard]] static constexpr Vec2 fromPoints(Point2D from, Point2D to) noexcept {
        const auto dx = static_cast<std::int64_t>(to.x) - static_cast<std::int64_t>(from.x);
        const auto dy = static_cast<std::int64_t>(to.y) - static_cast<std::int64_t>(from.y);

        const auto clampedDx = std::clamp(
            dx, static_cast<std::int64_t>(INT32_MIN), static_cast<std::int64_t>(INT32_MAX));
        const auto clampedDy = std::clamp(
            dy, static_cast<std::int64_t>(INT32_MIN), static_cast<std::int64_t>(INT32_MAX));

        return Vec2{
            static_cast<std::int32_t>(clampedDx),
            static_cast<std::int32_t>(clampedDy)
        };
    }

    /**
     * @brief Calculates the dot product of two vectors.
     * @param other The second vector.
     * @return The scalar product calculated as dx * other.dx + dy * other.dy.
     * @note Multiplications are performed using std::int64_t to avoid
     *       32-bit integer overflow.
     * @pre The final result must fit within the std::int64_t range.
     */
    [[nodiscard]] constexpr std::int64_t dot(const Vec2& other) const noexcept {
        return static_cast<std::int64_t>(dx) * other.dx + static_cast<std::int64_t>(dy) * other.dy;
    }

    /**
     * @brief Calculates the signed two-dimensional cross product.
     * @param other The second vector.
     * @return The determinant calculated as dx * other.dy - dy * other.dx.
     * @note Multiplications are performed using std::int64_t to avoid
     *       32-bit integer overflow.
     */
    [[nodiscard]] constexpr std::int64_t cross(const Vec2& other) const noexcept {
        return static_cast<std::int64_t>(dx) * other.dy - static_cast<std::int64_t>(dy) * other.dx;
    }

    /**
     * @brief Calculates the squared Euclidean length of the vector.
     * @return The squared length calculated as dx * dx + dy * dy.
     * @note Avoids computing a square root and preserves integer precision.
     * @pre The squared length must fit within the std::int64_t range.
     */
    [[nodiscard]] constexpr std::int64_t lengthSquared() const noexcept {
        return dot(*this);
    }
};

}  // namespace common::math
