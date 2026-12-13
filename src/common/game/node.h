#pragma once
#include "../math/point2d.h"
#include <cstdint>
#include <optional>

namespace common::game {

    struct Node {
        std::uint32_t id;
        common::math::Point2D position;
        std::uint32_t radius = 140;
        std::optional<std::uint32_t> locked_by = std::nullopt;

        bool operator==(const Node&) const = default;
    };
}
