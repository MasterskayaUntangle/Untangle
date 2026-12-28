#include "local_game_session.h"

namespace client::session {
LocalGameSession::LocalGameSession(std::uint32_t level_index) :
    level_index_(level_index), engine_(common::game::LevelGenerator::generateLevel(level_index),
                                       common::game::LevelGenerator::kDefaultFieldSize,
                                       common::game::LevelGenerator::kDefaultFieldSize) {
    syncViewState();
}

LocalGameSession::LocalGameSession(common::game::UntangleEngine engine) : level_index_(0), engine_(std::move(engine)) {
    syncViewState();
}

void LocalGameSession::onNodeGrab(std::uint32_t node_id) {
    if (view_state_.is_read_only)
        return;

    if (engine_.trySelectNode(kLocalPlayerId, node_id)) {
        dragged_node_ = node_id;
    }
}

void LocalGameSession::onNodeDrag(std::uint32_t node_id, common::math::Point2D new_pos) {
    if (view_state_.is_read_only)
        return;
    if (!dragged_node_ || *dragged_node_ != node_id)
        return;
    if (engine_.moveNode(kLocalPlayerId, node_id, new_pos)) {
        syncViewState();
    }
}

void LocalGameSession::onNodeRelease(std::uint32_t node_id) {
    engine_.releaseNode(kLocalPlayerId, node_id);
    if (dragged_node_ && *dragged_node_ == node_id) {
        dragged_node_.reset();
    }
}
void LocalGameSession::update(double dt) {
    engine_.tick(dt);
    syncViewState();
}

const GameViewState& LocalGameSession::getViewState() const noexcept {
    return view_state_;
}

std::uint32_t LocalGameSession::getLevelIndex() const noexcept {
    return level_index_;
}

void LocalGameSession::syncViewState() {
    const auto& graph = engine_.getGraph();

    view_state_.nodes = graph.getNodes();
    view_state_.edges = graph.getEdges();

    view_state_.elapsed_seconds = engine_.getElapsedSeconds();
    view_state_.intersections_count = static_cast<std::uint32_t>(engine_.getIntersectionsCount());
    view_state_.is_solved = engine_.isSolved();
    view_state_.is_read_only = engine_.isSolved();
}
}  // namespace client::session
