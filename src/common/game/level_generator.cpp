#include "level_generator.h"
#include <vector>
#include <cmath>
#include <algorithm>
#include <random>
#include <stdexcept>

namespace common::game {
    namespace {
        /**
         * @brief Calculates the number of nodes for a given level.
         * The initial number of nodes is 8, and each subsequent level
         * adds 3 nodes.
         * Formula: V = 8 + 3 * level_index.
         *
         * @param level_index Level index.
         * @return Number of nodes.
         * @complexity O(1).
         */
        std::uint32_t GetCountNodes(std::uint32_t level_index) {
            std::uint32_t start_count = 8;
            std::uint32_t d = 3;
            std::uint32_t nodes_count = start_count + d * level_index;
            return nodes_count;
        }

        /**
         * @brief Calculates the number of rows and columns required
         * to arrange all nodes in an approximately square grid.
         *
         * @param nodes_count Number of nodes.
         * @return Vector containing the number of columns and rows.
         * @complexity O(1).
         */
        std::vector<std::uint32_t> GetColAndRow(std::uint32_t nodes_count) {
            std::vector<std::uint32_t> result;
            std::uint32_t col = std::ceil(std::sqrt(nodes_count));
            std::uint32_t row = std::ceil(
                static_cast<double>(nodes_count) / col
            );

            result.push_back(col);
            result.push_back(row);
            return result;
        }

        /**
         * @brief Places graph nodes on a regular grid inside the safe field area.
         * The safe area is calculated considering the radius of each node.
         * Checks field dimensions and minimum distance between adjacent nodes.
         *
         * @param col Number of columns.
         * @param row Number of rows.
         * @param width Field width.
         * @param height Field height.
         * @param graph Graph to which nodes are added.
         * @param nodes_count Number of nodes to create.
         * @throws std::invalid_argument If the field is too small
         * or nodes would overlap.
         * @complexity O(V), where V is the number of nodes.
         */
        void SetCoordNodes(std::uint32_t col, std::uint32_t row, std::uint32_t width,
            std::uint32_t height, Graph& graph, std::uint32_t nodes_count) {
            const std::uint32_t radius = Node{}.radius;
            if (col < 2 || row < 2) {
                throw std::invalid_argument(
                    "Grid must contain at least 2 rows and 2 columns"
                );
            }

            if (width <= 2 * radius || height <= 2 * radius) {
                throw std::invalid_argument(
                    "Field size is too small for node radius"
                );
            }

            std::uint32_t W = width - 2 * radius;
            std::uint32_t H = height - 2 * radius;

            std::uint32_t step_x = W / (col - 1);
            std::uint32_t step_y = H / (row - 1);

            if (step_x < 2 * radius || step_y < 2 * radius) {
                throw std::invalid_argument(
                    "Nodes would overlap in the initial grid"
                );
            }

            std::uint32_t id = 0;

            for (std::uint32_t r = 0; r < row; r++) {
                for (std::uint32_t c = 0; c < col; c++) {
                    if (id >= nodes_count) {
                        return;
                    }
                    Node node;
                    node.id = id;
                    node.position.x = radius + c * step_x;
                    node.position.y = radius + r * step_y;
                    graph.addNode(node);
                    ++id;
                }
            }
        }


        /**
         * @brief Builds a triangulated grid graph by connecting each node
         * to its right, bottom and bottom-right diagonal neighbors.
         * Checks grid boundaries to prevent invalid edge connections.
         *
         * @param col Number of columns.
         * @param row Number of rows.
         * @param nodes_count Number of nodes.
         * @param graph Graph to which edges are added.
         * @complexity O(V + E), where V is the number of nodes
         * and E is the number of edges.
         */
        void SetEdges(std::uint32_t col, std::uint32_t row,
            std::uint32_t nodes_count, Graph& graph) {
            std::uint32_t edge_id = 0;
            for (std::uint32_t r = 0; r < row; r++) {
                for (std::uint32_t c = 0; c < col; c++) {

                    std::uint32_t id = r * col + c;
                    Edge edge;


                    if (id >= nodes_count) {
                        break;
                    }
                    if (c + 1 < col && id + 1 < nodes_count) {
                        edge.id = edge_id;
                        edge.from_node_id = id;
                        edge.to_node_id = id + 1;
                        graph.addEdge(edge);
                        edge_id++;
                    }

                    if (r + 1 < row && id + col < nodes_count) {
                        edge.id = edge_id;
                        edge.from_node_id = id;
                        edge.to_node_id = id + col;
                        graph.addEdge(edge);
                        edge_id++;
                    }

                    if (r + 1 < row && c + 1 < col && id + col + 1 < nodes_count) {
                        edge.id = edge_id;
                        edge.from_node_id = id;
                        edge.to_node_id = id + col + 1;
                        graph.addEdge(edge);
                        edge_id++;
                    }
                }
            }
        }

        /**
         * @brief Randomly shuffles node positions while preserving graph topology.
         * Node IDs and edge connections remain unchanged.
         *
         * @param nodes Nodes whose original positions are used for shuffling.
         * @param graph Graph whose node positions are updated.
         * @param gen Random number generator.
         * @throws std::runtime_error If a node cannot be moved.
         * @complexity O(V), where V is the number of nodes.
         */
        void SwitchCoordNodes(std::vector<Node>& nodes, Graph& graph, std::mt19937& gen) {
            std::vector<common::math::Point2D> positions;
            for (const auto& node : nodes) {
                positions.push_back(node.position);
            }
            std::shuffle(positions.begin(), positions.end(), gen);
            for (std::size_t i = 0; i < positions.size(); ++i) {
                if (!graph.moveNode(nodes[i].id, positions[i])) {
                    throw std::runtime_error("Failed to move node");
                }
            }
        }
    }

    Graph LevelGenerator::generateLevel(std::uint32_t level_index,
        std::uint32_t width,
        std::uint32_t height) {
        if (width == 0 || height == 0) {
            throw std::invalid_argument("Field dimensions must be positive");
        }
        Graph graph;
        std::uint32_t nodes_count = GetCountNodes(level_index);
        auto col_and_row = GetColAndRow(nodes_count);
        std::uint32_t col = col_and_row[0];
        std::uint32_t row = col_and_row[1];
        SetCoordNodes(col, row, width,
            height, graph, nodes_count);
        SetEdges(col, row,
            nodes_count, graph);

        auto nodes = graph.getNodes();
        std::uint32_t kMaxAttempts = 100;

        bool has_intersections = false;
        std::random_device rd;
        std::mt19937 gen(rd());
        for (std::uint32_t attempt = 0; attempt < kMaxAttempts; ++attempt) {
            SwitchCoordNodes(nodes, graph, gen);

            if (graph.recalculateAllIntersections() > 0) {
                has_intersections = true;
                break;
            }
        }

        if (!has_intersections) {
            throw std::runtime_error("Failed to generate level with intersections");
        }
        return graph;
    }


}

