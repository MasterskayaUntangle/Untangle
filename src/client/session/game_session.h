#pragma once

#include <cstdint>  // std::uint32_t
#include <vector>

#include "common/game/edge.h"     // Edge
#include "common/game/node.h"     // Node
#include "common/math/point2d.h"  // Point2D

namespace client::session {

struct GameViewState {
    std::vector<common::game::Node> nodes;
    std::vector<common::game::Edge> edges;
    double elapsed_seconds{0.0};
    std::uint32_t intersections_count{0};
    bool is_solved{false};
    bool is_read_only{false};
};

class IGameSession {
public:
    virtual ~IGameSession() = default;

    virtual void onNodeGrab(std::uint32_t node_id) = 0;
    virtual void onNodeDrag(std::uint32_t node_id, common::math::Point2D new_pos) = 0;
    virtual void onNodeRelease(std::uint32_t node_id) = 0;
    virtual void update(double dt) = 0;
    virtual const GameViewState& getViewState() const noexcept = 0;
};

}  // namespace client::session
