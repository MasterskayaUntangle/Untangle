#pragma once

#include "point2d.h"
#include "vec2.h"

#include <cstdint>

namespace common::math {

/**
 * @brief geometry algorithms.
 * @note All point coordinates passed to the methods of this class are expected
 *       to be within the range [0, INT32_MAX]
 */
class Geometry {
public:
    /**
     * @brief Checks whether a point (e.g., cursor) lies inside or on the boundary of a circle (e.g., node).
     * @param point Coordinates of the point to test.
     * @param center Coordinates of the circle's center.
     * @param radius Radius of the circle.
     * @return @c true if the point is inside or on the circle's boundary, @c false otherwise.
     */
    [[nodiscard]] static bool isPointInCircle(Point2D point, Point2D center, std::uint32_t radius);

    /**
     * @brief Checks whether two line segments intersect on a 2D plane.
     * Determines if segments [a1, a2] and [b1, b2] share at least one common point,
     * including edge cases such as endpoint contact and collinear overlap.
     * @param a1 Start point of the first segment.
     * @param a2 End point of the first segment.
     * @param b1 Start point of the second segment.
     * @param b2 End point of the second segment.
     * @return @c true if the segments intersect, @c false otherwise.
     */
    [[nodiscard]] static bool segmentsIntersect(Point2D a1, Point2D a2, Point2D b1, Point2D b2);

private:
    /**
     * @brief Checks whether the axis-aligned bounding boxes (AABBs) of two segments overlap.
     *
     * Bounding boxes are considered overlapping if they share at least one point (including edges/corners).
     *
     * @param a1 Start point of the first segment.
     * @param a2 End point of the first segment.
     * @param b1 Start point of the second segment.
     * @param b2 End point of the second segment.
     * @return @c true if the bounding boxes overlap, @c false otherwise.
     */
    [[nodiscard]] static bool boundingBoxesOverlap(Point2D a1, Point2D a2, Point2D b1, Point2D b2);

    /**
     * @brief Determines the orientation of an ordered triplet of 2D points (p, q, r).
     * Computes the turn direction when moving from vector pq to vector qr.
     * @param p First (start) point.
     * @param q Second (pivot) point.
     * @param r Third (end) point.
     * @return 0 if the points are collinear;
     *         1 if the orientation is counterclockwise;
     *        -1 if the orientation is clockwise.
     */
    [[nodiscard]] static int orientation(Point2D p, Point2D q, Point2D r);
};

} // namespace common::math
