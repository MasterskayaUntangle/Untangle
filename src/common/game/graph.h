#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "../math/point2d.h"
#include "edge.h"
#include "node.h"

namespace common::game {

/**
 * @brief Manager graph
 */
class Graph {
public:
    /**
     * @brief Adds a new node to the graph
     *  Does nothing if a node with the same ID already exists
     * @param node instance to add
     */
    void addNode(Node node);

    /**
     * @brief Adds a new edge between two existing nodes and updates intersection states
     * @param edge instance to add
     */
    void addEdge(Edge edge);

    /**
     * @brief Retrieves a read-only pointer to a node
     * @param node_id Unique identifier of the target node
     * @return Pointer to the node if found, or nullptr otherwise
     */
    [[nodiscard]] const Node* getNode(std::uint32_t node_id) const;

    /**
     * @brief Attempts to lock an existing node for a player.
     * @return true if the node is free or already locked by that player.
     */
    [[nodiscard]] bool tryLockNode(std::uint32_t node_id, std::uint32_t player_id);

    /**
     * @brief Releases a node only if it is locked by the specified player.
     */
    void unlockNode(std::uint32_t node_id, std::uint32_t player_id);

    /**
     * @brief Moves a node to a new 2D position and incrementally updates affected intersections
     * @param node_id Unique identifier of the node to move
     * @param new_pos New 2D coordinates for the node
     * !!! recalculateForNode is called from this method !!!
     * @return true if the node exists and was moved, false otherwise
     */
    bool moveNode(std::uint32_t node_id, math::Point2D new_pos);

    /**
     * @brief Finds a node whose circular hit area contains the given 2D point
     * @param pos pos 2D coordinates to test
     * @return ID of the matching node if found, or std::nullopt otherwise
     */
    std::optional<std::uint32_t> findNodeAt(math::Point2D pos) const;

    /**
     * @brief - Fully recalculates all edge intersections in the graph from scratch
     * @return - Total number of intersecting edge pairs.
     */
    std::size_t recalculateAllIntersections();

    /**
     * @brief Incrementally updates intersections for edges incident to a moved node.
     * @param moved_node_id Unique identifier of the moved node.
     * @return Updated total number of intersecting edge pairs in the graph.
     */
    std::size_t recalculateForNode(std::uint32_t moved_node_id);

    /**
     * @brief Checks whether the puzzle is solved (i.e., no edges intersect).
     * @return true if there are zero edge intersections, false otherwise.
     */
    bool isSolved() const;

    /**
     * @brief Returns a read-only reference to all nodes in the graph.
     * @return Constant reference to the internal nodes vector.
     */
    [[nodiscard]] const std::vector<Node>& getNodes() const {
        return nodes_;
    }
    /**
     * @brief Returns a read-only reference to all edges in the graph.
     * @return Constant reference to the internal edges vector.
     */
    [[nodiscard]] const std::vector<Edge>& getEdges() const {
        return edges_;
    }

private:
    /**
     * @brief Checks whether two edges geometrically intersect.
     * @param lhs First edge.
     * @param rhs Second edge.
     * @return true if the edges intersect, false otherwise.
     */
    bool edgesIntersection(const Edge& lhs, const Edge& rhs) const;

    /**
     * @brief Registers an intersection between two edges and updates their flags and counters.
     *
     * @param lhs_idx index of the first edge in edges_.
     * @param rhs_idx index of the second edge in edges_.
     */
    void setIntersection(std::size_t lhs_idx, std::size_t rhs_idx);

    /**
     * @brief Removes a previously registered intersection between two edges and updates their states.
     *
     * @param lhs_idx index of the first edge in edges_.
     * @param rhs_idx index of the second edge in edges_.
     */
    void resetIntersection(std::size_t lhs_idx, std::size_t rhs_idx);

    using ID = std::uint32_t;
    std::vector<Node> nodes_;
    std::vector<Edge> edges_;

    std::unordered_map<ID, std::size_t> id_node_to_index_;  ///< Maps node IDs to their indices in nodes_
    std::unordered_map<ID, std::vector<std::size_t>>
        node_to_edges_;  ///< Adjacency list mapping node IDs to incident edge indices.
    std::vector<std::size_t>
        edge_intersection_counts_;  ///< Number of active intersections per edge (parallel to edges_)
    std::unordered_set<std::uint64_t>
        intersecting_edge_pairs_;  ///< Set of packed edge index pairs representing active intersections.
};
}  // namespace common::game
