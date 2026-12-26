#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <vector>

#include "../math/point2d.h"
#include "edge.h"
#include "node.h"

namespace common::game {
class Graph {
public:
    void addNode(Node /*node*/) {}
    void addEdge(Edge /*edge*/) {}

    Node* getNode(std::uint32_t /*node_id*/) {
        return nullptr;
    }

    bool moveNode(std::uint32_t /*node_id*/, common::math::Point2D /*new_pos*/) {
        return false;
    }

    std::optional<std::uint32_t> findNodeAt(common::math::Point2D /*pos*/) {
        return std::nullopt;
    }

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
    std::size_t recalculateForNode(std::uint32_t /*moved_node_id*/) {
        return 0;
    }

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
    std::vector<Node> nodes_;
    std::vector<Edge> edges_;
};
}  // namespace common::game
