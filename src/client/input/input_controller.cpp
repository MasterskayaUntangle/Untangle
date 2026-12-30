#include "client/input/input_controller.h"

#include "common/math/geometry.h"

namespace client::app_ui {
namespace {

std::optional<std::uint32_t> nodeAt(common::math::Point2D position, const session::GameViewState& state) {
    for (auto it = state.nodes.rbegin(); it != state.nodes.rend(); ++it) {
        const auto& node = *it;
        if (common::math::Geometry::isPointInCircle(position, node.position, node.radius)) {
            return node.id;
        }
    }
    return std::nullopt;
}

}  // namespace

void InputController::handleMousePress(common::math::Point2D world_pos, session::IGameSession& session) {
    const auto& state = session.getViewState();
    if (state.is_read_only) {
        active_node_id_.reset();
        return;
    }
    if (active_node_id_) {
        return;
    }

    hovered_node_id_ = nodeAt(world_pos, state);
    if (hovered_node_id_) {
        active_node_id_ = hovered_node_id_;
        session.onNodeGrab(*active_node_id_);
    }
}

void InputController::handleMouseMove(common::math::Point2D world_pos, session::IGameSession& session) {
    const auto& state = session.getViewState();
    if (state.is_read_only) {
        active_node_id_.reset();
    }
    if (active_node_id_) {
        session.onNodeDrag(*active_node_id_, world_pos);
        return;
    }
    hovered_node_id_ = nodeAt(world_pos, state);
}

void InputController::handleMouseRelease(session::IGameSession& session) {
    if (!active_node_id_) {
        return;
    }
    const auto id = *active_node_id_;
    active_node_id_.reset();
    if (!session.getViewState().is_read_only) {
        session.onNodeRelease(id);
    }
}

std::optional<std::uint32_t> InputController::getHoveredNode() const noexcept {
    return hovered_node_id_;
}

}  // namespace client::app_ui
