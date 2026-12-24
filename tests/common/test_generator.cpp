#include <algorithm>
#include <boost/graph/adjacency_list.hpp>
#include <boost/graph/boyer_myrvold_planar_test.hpp>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <gtest/gtest.h>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#include "common/game/level_generator.h"

namespace common::game {
constexpr std::uint32_t width = LevelGenerator::kDefaultFieldSize;
constexpr std::uint32_t height = LevelGenerator::kDefaultFieldSize;

TEST(LevelGenerator, GenerateNotEmptyGraph) {
    for (const auto level : {0U, 3U, 10U}) {
        auto graph = LevelGenerator::generateLevel(level);
        EXPECT_FALSE(graph.getNodes().empty());
    }
}

TEST(LevelGenerator, GenerateMoreNodeOnLevel) {
    const auto graph1 = LevelGenerator::generateLevel(0);
    const auto graph2 = LevelGenerator::generateLevel(3);
    const auto graph3 = LevelGenerator::generateLevel(10);

    const auto node_graph1 = graph1.getNodes().size();
    const auto node_graph2 = graph2.getNodes().size();
    const auto node_graph3 = graph3.getNodes().size();
    EXPECT_LT(node_graph1, node_graph2);
    EXPECT_LT(node_graph2, node_graph3);
}

TEST(LevelGenerator, NodesStayWithinFieldBounds) {
    for (const auto level : {0U, 3U, 10U}) {
        auto graph = LevelGenerator::generateLevel(level);
        const auto& nodes = graph.getNodes();
        for (const auto& node : nodes) {
            ASSERT_LE(node.radius, width);
            ASSERT_LE(node.radius, height);

            EXPECT_GE(node.position.x, node.radius);
            EXPECT_GE(node.position.y, node.radius);
            EXPECT_LE(node.position.x, width - node.radius);
            EXPECT_LE(node.position.y, height - node.radius);
        }
    }
}

TEST(LevelGenerator, GeneratedLevelHasInitialIntersections) {
    for (const auto level : {0U, 3U, 10U}) {
        auto graph = LevelGenerator::generateLevel(level);

        EXPECT_TRUE(std::ranges::any_of(graph.getEdges(), &Edge::is_intersecting));
        EXPECT_GT(graph.recalculateAllIntersections(), 0);
    }
}

TEST(LevelGenerator, EdgesHaveNoSelfLoops) {
    for (const auto level : {0U, 3U, 10U}) {
        const auto graph = LevelGenerator::generateLevel(level);
        const auto& edges = graph.getEdges();
        for (const auto& edge : edges) {
            EXPECT_NE(edge.from_node_id, edge.to_node_id);
        }
    }
}

struct PairHash {
    std::size_t operator()(const std::pair<std::uint32_t, std::uint32_t>& p) const {
        const std::size_t h1 = std::hash<std::uint32_t>{}(p.first);
        const std::size_t h2 = std::hash<std::uint32_t>{}(p.second);
        return h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));
    }
};

TEST(LevelGenerator, EdgesHaveNoDuplicates) {
    for (const auto level : {0U, 3U, 10U}) {
        auto graph = LevelGenerator::generateLevel(level);

        std::unordered_set<std::pair<std::uint32_t, std::uint32_t>, PairHash> edges;

        const auto& edges_vec = graph.getEdges();

        for (const auto& edge : edges_vec) {
            const auto first = std::min(edge.from_node_id, edge.to_node_id);
            const auto second = std::max(edge.from_node_id, edge.to_node_id);

            const auto result = edges.insert({first, second});

            EXPECT_TRUE(result.second);
        }
    }
}

TEST(LevelGenerator, NodesHaveUniquePositions) {
    for (const auto level : {0U, 3U, 10U}) {
        auto graph = LevelGenerator::generateLevel(level);

        std::unordered_set<std::pair<std::uint32_t, std::uint32_t>, PairHash> nodes;

        const auto& nodes_vec = graph.getNodes();

        for (const auto& node : nodes_vec) {
            const auto result = nodes.insert({node.position.x, node.position.y});
            EXPECT_TRUE(result.second);
        }
    }
}

TEST(LevelGenerator, NodesDoNotOverlap) {
    for (const auto level : {0U, 3U, 10U}) {
        auto graph = LevelGenerator::generateLevel(level);
        const auto& nodes = graph.getNodes();

        for (std::size_t i = 0; i < nodes.size(); ++i) {
            for (std::size_t j = i + 1; j < nodes.size(); ++j) {
                EXPECT_TRUE(nodes[i].position != nodes[j].position);

                const auto dx =
                    static_cast<std::int64_t>(nodes[i].position.x) - static_cast<std::int64_t>(nodes[j].position.x);

                const auto dy =
                    static_cast<std::int64_t>(nodes[i].position.y) - static_cast<std::int64_t>(nodes[j].position.y);

                const auto distance_squared = dx * dx + dy * dy;

                const auto radii_sum =
                    static_cast<std::int64_t>(nodes[i].radius) + static_cast<std::int64_t>(nodes[j].radius);

                EXPECT_TRUE(distance_squared > radii_sum * radii_sum);
            }
        }
    }
}

TEST(LevelGenerator, EdgeReferToRightNode) {
    for (const auto level : {0U, 3U, 10U}) {
        auto graph = LevelGenerator::generateLevel(level);
        std::unordered_set<std::uint32_t> node_ids;
        for (const auto& node : graph.getNodes()) {
            EXPECT_TRUE(node_ids.insert(node.id).second) << "Duplicate node id: " << node.id;
        }
        std::unordered_set<std::uint32_t> edge_ids;
        for (const auto& edge : graph.getEdges()) {
            EXPECT_TRUE(edge_ids.insert(edge.id).second) << "Duplicate edge id: " << edge.id;
            EXPECT_TRUE(node_ids.find(edge.from_node_id) != node_ids.end());
            EXPECT_TRUE(node_ids.find(edge.to_node_id) != node_ids.end());
        }
    }
}

TEST(LevelGenerator, CustomFieldSize) {
    constexpr std::uint32_t custom_width = 4000;
    constexpr std::uint32_t custom_height = 3000;
    for (const auto level : {0U, 3U, 10U}) {
        auto graph = LevelGenerator::generateLevel(level, custom_width, custom_height);

        for (const auto& node : graph.getNodes()) {
            ASSERT_LE(node.radius, custom_width);
            ASSERT_LE(node.radius, custom_height);

            EXPECT_GE(node.position.x, node.radius);
            EXPECT_GE(node.position.y, node.radius);

            EXPECT_LE(node.position.x, custom_width - node.radius);
            EXPECT_LE(node.position.y, custom_height - node.radius);
        }
    }
}
bool isPlanar(const Graph& graph) {
    const auto& nodes = graph.getNodes();
    const auto& edges = graph.getEdges();
    std::unordered_map<std::uint32_t, std::size_t> vertex_indices;
    boost::adjacency_list<boost::vecS, boost::vecS, boost::undirectedS> boost_graph(nodes.size());

    for (std::size_t i = 0; i < nodes.size(); ++i) {
        vertex_indices[nodes[i].id] = i;
    }
    for (const auto& edge : edges) {
        const auto from = vertex_indices.find(edge.from_node_id);
        const auto to = vertex_indices.find(edge.to_node_id);

        if (from == vertex_indices.end() || to == vertex_indices.end()) {
            return false;
        }

        boost::add_edge(from->second, to->second, boost_graph);
    }

    return boost::boyer_myrvold_planarity_test(boost_graph);
}
TEST(LevelGenerator, GraphIsPlanar) {
    for (const auto level : {0U, 3U, 10U}) {
        auto graph = LevelGenerator::generateLevel(level);
        EXPECT_TRUE(isPlanar(graph));
    }
}
}  // namespace common::game
