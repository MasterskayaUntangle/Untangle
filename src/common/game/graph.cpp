#include "graph.h"

#include <algorithm>

#include "common/math/geometry.h"

using std::size_t;
using std::uint32_t;
using std::uint64_t;

namespace {
uint64_t makeIntersectionPair(size_t first_edge_index, size_t second_edge_index) {
    std::uint64_t min_index = std::min(first_edge_index, second_edge_index);
    std::uint64_t max_index = std::max(first_edge_index, second_edge_index);
    return (min_index << 32) | max_index;
}

}  // namespace
namespace common::game {

void Graph::addNode(Node node) {
    if (id_node_to_index_.contains(node.id)) {
        return;
    }
    id_node_to_index_.insert(std::make_pair(node.id, nodes_.size()));
    nodes_.push_back(node);
}

void Graph::addEdge(Edge edge) {
    if (!id_node_to_index_.contains(edge.from_node_id) || !id_node_to_index_.contains(edge.to_node_id)) {
        return;
    } else if (edge.from_node_id == edge.to_node_id) {
        return;
    }
    node_to_edges_[edge.from_node_id].push_back(edges_.size());
    node_to_edges_[edge.to_node_id].push_back(edges_.size());
    edges_.push_back(edge);
    const size_t count_intersection = 0;
    edge_intersection_counts_.push_back(count_intersection);

    const size_t new_edge_idx = edges_.size() - 1;
    for (size_t i = 0; i < new_edge_idx; ++i) {
        if (edgesIntersection(edges_[i], edges_[new_edge_idx])) {
            setIntersection(i, new_edge_idx);
        }
    }
}

const Node* Graph::getNode(uint32_t node_id) const {
    if (id_node_to_index_.contains(node_id)) {
        const size_t index = id_node_to_index_.at(node_id);
        return &nodes_[index];
    } else {
        return nullptr;
    }
}

bool Graph::tryLockNode(std::uint32_t node_id, std::uint32_t player_id) {
    const auto it = id_node_to_index_.find(node_id);
    if (it == id_node_to_index_.end()) {
        return false;
    }
    auto& owner = nodes_[it->second].locked_by;
    if (owner.has_value() && owner.value() != player_id) {
        return false;
    }
    owner = player_id;
    return true;
}

void Graph::unlockNode(std::uint32_t node_id, std::uint32_t player_id) {
    const auto it = id_node_to_index_.find(node_id);
    if (it == id_node_to_index_.end()) {
        return;
    }
    auto& owner = nodes_[it->second].locked_by;
    if (owner.has_value() && owner.value() == player_id) {
        owner.reset();
    }
}

bool Graph::moveNode(uint32_t node_id, math::Point2D new_pos) {
    if (!id_node_to_index_.contains(node_id)) {
        return false;
    } else {
        const size_t index = id_node_to_index_[node_id];
        nodes_[index].position = new_pos;
        recalculateForNode(node_id);
        return true;
    }
}

std::optional<std::uint32_t> Graph::findNodeAt(math::Point2D pos) const {
    auto it = std::find_if(nodes_.rbegin(), nodes_.rend(), [pos](const Node& node) {
        return math::Geometry::isPointInCircle(pos, node.position, node.radius);
    });
    if (it != nodes_.rend()) {
        return it->id;
    } else {
        return std::nullopt;
    }
}

std::size_t Graph::recalculateAllIntersections() {
    constexpr size_t MIN_EDGES_FOR_INTERSECTION = 2;
    if (edges_.size() < MIN_EDGES_FOR_INTERSECTION) {
        return 0;
    }
    for (size_t i = 0; i < edges_.size(); i++) {
        edges_[i].is_intersecting = false;
        edge_intersection_counts_[i] = 0;
    }
    intersecting_edge_pairs_.clear();

    for (size_t i = 0; i < edges_.size(); i++) {
        for (size_t j = i + 1; j < edges_.size(); j++) {
            if (edgesIntersection(edges_[i], edges_[j])) {
                setIntersection(i, j);
            }
        }
    }
    return intersecting_edge_pairs_.size();
}

std::size_t Graph::recalculateForNode(std::uint32_t moved_node_id) {
    if (!node_to_edges_.contains(moved_node_id)) {
        return intersecting_edge_pairs_.size();
    }
    const auto& vec_edges = node_to_edges_[moved_node_id];
    for (size_t i = 0; i < edges_.size(); i++) {
        for (size_t j = 0; j < vec_edges.size(); j++) {
            if (i == vec_edges[j]) {
                continue;
            }
            const bool intersection = edgesIntersection(edges_[i], edges_[vec_edges[j]]);
            if (intersection) {
                setIntersection(i, vec_edges[j]);
            } else {
                resetIntersection(i, vec_edges[j]);
            }
        }
    }
    return intersecting_edge_pairs_.size();
}

bool Graph::isSolved() const {
    return intersecting_edge_pairs_.empty();
}

bool Graph::edgesIntersection(const Edge& lhs, const Edge& rhs) const {
    size_t node_index = id_node_to_index_.at(lhs.from_node_id);
    auto a1 = nodes_[node_index].position;
    node_index = id_node_to_index_.at(lhs.to_node_id);
    auto a2 = nodes_[node_index].position;
    node_index = id_node_to_index_.at(rhs.from_node_id);
    auto b1 = nodes_[node_index].position;
    node_index = id_node_to_index_.at(rhs.to_node_id);
    auto b2 = nodes_[node_index].position;
    return math::Geometry::segmentsIntersect(a1, a2, b1, b2);
}

void Graph::setIntersection(std::size_t lhs_idx, std::size_t rhs_idx) {
    Edge& lhs = edges_[lhs_idx];
    Edge& rhs = edges_[rhs_idx];
    if (!intersecting_edge_pairs_.insert(makeIntersectionPair(lhs_idx, rhs_idx)).second) {
        return;
    }
    lhs.is_intersecting = true;
    rhs.is_intersecting = true;
    edge_intersection_counts_[lhs_idx]++;
    edge_intersection_counts_[rhs_idx]++;
}

void Graph::resetIntersection(size_t lhs_idx, std::size_t rhs_idx) {
    if (intersecting_edge_pairs_.erase(makeIntersectionPair(lhs_idx, rhs_idx)) == 0) {
        return;
    }
    if (edge_intersection_counts_[lhs_idx] != 0) {
        edge_intersection_counts_[lhs_idx]--;
    }
    if (edge_intersection_counts_[rhs_idx] != 0) {
        edge_intersection_counts_[rhs_idx]--;
    }
    Edge& lhs = edges_[lhs_idx];
    Edge& rhs = edges_[rhs_idx];
    if (edge_intersection_counts_[lhs_idx] == 0) {
        lhs.is_intersecting = false;
    }
    if (edge_intersection_counts_[rhs_idx] == 0) {
        rhs.is_intersecting = false;
    }
}

}  // namespace common::game
