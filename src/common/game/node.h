#pragma once
#include <cstdint>
#include <optional>

#include "../math/point2d.h"

namespace common::game {

struct Node {
    std::uint32_t id;
    common::math::Point2D position;
    std::uint32_t radius = 140;
    std::optional<std::uint32_t> locked_by = std::nullopt;

    bool operator==(const Node&) const = default;
};
}  // namespace common::game
