#pragma once
#include <cstdint>

namespace common::game {

struct Edge {
    std::uint32_t id;
    std::uint32_t from_node_id;
    std::uint32_t to_node_id;
    bool is_intersecting = false;

    bool operator==(const Edge&) const = default;
};
}  // namespace common::game
