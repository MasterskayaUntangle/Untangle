#include "untangle_engine.h"

#include <algorithm>
#include <cmath>

namespace common::game {

UntangleEngine::UntangleEngine(const Graph& initial_graph, uint32_t width, uint32_t height) :
    graph_(initial_graph), field_width_(width), field_height_(height) {
    intersections_count_ = graph_.recalculateAllIntersections();
    is_solved_ = graph_.isSolved();
}

common::math::Point2D UntangleEngine::clampToField(common::math::Point2D pos, uint32_t margin) const noexcept {
    const auto clampAxis = [margin](uint32_t coordinate, uint32_t extent) noexcept {
        if (margin > extent / 2) {
            return extent / 2;
        }
        return std::clamp(coordinate, margin, extent - margin);
    };

    return {clampAxis(pos.x, field_width_), clampAxis(pos.y, field_height_)};
}

bool UntangleEngine::trySelectNode(uint32_t player_id, uint32_t node_id) {
    Node* node = graph_.getNode(node_id);
    if (node == nullptr) {
        return false;
    }
    if (node->locked_by.has_value() && node->locked_by.value() != player_id) {
        return false;
    }
    node->locked_by.emplace(player_id);
    return true;
}

bool UntangleEngine::moveNode(uint32_t player_id, uint32_t node_id, common::math::Point2D new_pos) {
    Node* node = graph_.getNode(node_id);
    if (node == nullptr) {
        return false;
    }
    if (node->locked_by.has_value() && node->locked_by.value() == player_id) {
        new_pos = clampToField(new_pos, node->radius);
        if (graph_.moveNode(node_id, new_pos)) {
            intersections_count_ = graph_.recalculateForNode(node_id);
            is_solved_ = graph_.isSolved();
            return true;
        }
    }
    return false;
}

void UntangleEngine::releaseNode(uint32_t player_id, uint32_t node_id) {
    Node* node = graph_.getNode(node_id);
    if (node == nullptr) {
        return;
    }
    if (node->locked_by.has_value() && node->locked_by.value() == player_id) {
        node->locked_by.reset();
    }
}

void UntangleEngine::releaseAllByPlayer(uint32_t player_id) {
    const auto& nodes = graph_.getNodes();
    for (const auto& node : nodes) {
        releaseNode(player_id, node.id);
    }
}

void UntangleEngine::tick(double dt) noexcept {
    if (!is_solved_ && dt > 0.0 && std::isfinite(dt)) {
        elapsed_seconds_ += dt;
    }
}

}  // namespace common::game
