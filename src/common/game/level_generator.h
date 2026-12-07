#pragma once
#include <cstdint>

#include "graph.h"

namespace common::game {
class LevelGenerator {
public:
    static constexpr std::uint32_t kDefaultFieldSize = 10000;

    /**
     * @brief Generates a Graph for the level.
     */
    static Graph generateLevel(std::uint32_t level_index,
                               std::uint32_t width = kDefaultFieldSize,
                               std::uint32_t height = kDefaultFieldSize);
};
}  // namespace common::game
