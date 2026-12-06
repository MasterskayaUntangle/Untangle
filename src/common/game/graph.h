#pragma once

#include "../math/point2d.h"

#include "node.h"
#include "edge.h"

#include <vector>
#include <cstdint>
#include <optional>
#include <cstddef>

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
    std::size_t recalculateAllIntersections();

    /**
     * @brief - обновляет пересечения, затронутые перемещением вершины;
     * @param moved_node_id - идентификатор перемещённой вершины;
     * @return - количество пересечений;
     */
    std::size_t recalculateForNode(std::uint32_t moved_node_id);

    bool isSolved() const;

    const std::vector<Node>& getNodes() const;
    const std::vector<Edge>& getEdges() const;

private:
    std::vector<Node> nodes_;
    std::vector<Edge> edges_;
};
}  // namespace common::game
