#pragma once

#include "../math/point2d.h"

#include "node.h"
#include "edge.h"

#include <vector>
#include <cstdint>
#include <optional>
#include <cstddef>
#include <unordered_map>
#include <unordered_set>

namespace common::game {
class Graph {
public:
    void addNode(Node node);
    void addEdge(Edge edge);

    Node* getNode(std::uint32_t node_id);
    bool moveNode(std::uint32_t node_id, common::math::Point2D new_pos);
    std::optional<std::uint32_t> findNodeAt(common::math::Point2D pos);

    /**
     * @brief - полностью пересчитывает пересечения рёбер графа;
     * @return - количество пересечений;
     */
    std::size_t recalculateAllIntersections() {
        return 0;
    }

    /**
     * @brief - обновляет пересечения, затронутые перемещением вершины;
     * @param moved_node_id - идентификатор перемещённой вершины;
     * @return - количество пересечений;
     */
    std::size_t recalculateForNode(std::uint32_t moved_node_id);
    bool isSolved() const {
        return false;
    }

    const std::vector<Node>& getNodes() const {
        return nodes_;
    }
    const std::vector<Edge>& getEdges() const {
        return edges_;
    }

private:
    using ID = std::uint32_t;
    std::vector<Node> nodes_;
    std::vector<Edge> edges_;

    std::unordered_map<ID,std::size_t> id_node_to_index_;
    std::unordered_map<ID, std::vector<std::size_t>> node_to_edges_;
    std::vector<size_t> edge_intersection_counts_; //number of intersections
    std::unordered_set<std::uint64_t> intersection_pairs_id_;

};
}  // namespace common::game
