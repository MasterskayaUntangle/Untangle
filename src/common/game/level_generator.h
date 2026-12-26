#pragma once
#include <cstdint>

#include "graph.h"

namespace common::game {
class LevelGenerator {
public:
    static constexpr std::uint32_t kDefaultFieldSize = 10000;

    /**
     * @brief Generates a game level using a triangulated grid graph.
     * Generates a graph with the number of nodes depending on the level index.
     * Randomly rearranges node positions until at least one edge intersection
     * is found or the maximum number of attempts is reached.
     *
     * @param level_index Index of the level.
     * @param width Field width.
     * @param height Field height.
     * @return Generated graph containing at least one edge intersection.
     * @throws std::invalid_argument If field dimensions are invalid
     * or nodes cannot be placed without overlapping.
     * @throws std::runtime_error If no intersections are found
     * within the maximum number of attempts.
     *
     * @details
     * Let V be the number of nodes, E the number of edges,
     * and K the maximum number of shuffle attempts.
     *
     * Graph construction: O(V + E).
     * Position shuffling per attempt: O(V).
     * Intersection recalculation per attempt: O(E^2).
     *
     * Total complexity: O(V + E + K * (V + E^2)).
     * Since E = O(V) for a grid graph, this simplifies to O(K * V^2).
     */
    static Graph generateLevel(std::uint32_t level_index,
                               std::uint32_t width = kDefaultFieldSize,
                               std::uint32_t height = kDefaultFieldSize);
};
}  // namespace common::game
