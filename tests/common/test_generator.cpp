#include <gtest/gtest.h>
#include "common/game/level_generator.h"
#include <algorithm>
#include <cstdint>
#include <functional>
#include <unordered_set>
#include <utility>
#include <vector>

constexpr std::uint32_t width = common::game::LevelGenerator::kDefaultFieldSize;
constexpr std::uint32_t height = common::game::LevelGenerator::kDefaultFieldSize;

TEST(LevelGenerator, GenerateNotEmptyGraph) {
	for (const auto level : { 0, 3, 10 }) {
		auto graph = common::game::LevelGenerator::generateLevel(level);
		EXPECT_FALSE(graph.getNodes().empty());
	}
}

TEST(LevelGenerator, GenerateMoreNodeOnLevel) {
	const auto graph1 = common::game::LevelGenerator::generateLevel(0);
	const auto graph2 = common::game::LevelGenerator::generateLevel(3);
	const auto graph3 = common::game::LevelGenerator::generateLevel(10);

	const auto node_graph1 = graph1.getNodes().size();
	const auto node_graph2 = graph2.getNodes().size();
	const auto node_graph3 = graph3.getNodes().size();
	EXPECT_LT(node_graph1, node_graph2);
	EXPECT_LT(node_graph2, node_graph3);
}

TEST(LevelGenerator, NodeOnTheFill) {
	for (const auto level : { 0, 3, 10 }) {
		auto graph = common::game::LevelGenerator::generateLevel(level);
		const auto& nodes = graph.getNodes();
		for (const auto& node : nodes) {
			EXPECT_LE(node.radius, width);
			EXPECT_LE(node.radius, height);

			EXPECT_GE(node.position.x, node.radius);
			EXPECT_GE(node.position.y, node.radius);
			EXPECT_LE(node.position.x, width - node.radius);
			EXPECT_LE(node.position.y, height - node.radius);
		}
	}
}

TEST(LevelGenerator, EdgeBiggerNull) {
	for (const auto level : { 0, 3, 10 }) {
		auto graph = common::game::LevelGenerator::generateLevel(level);
		EXPECT_GT(graph.recalculateAllIntersections(), 0);
	}
}

TEST(LevelGenerator, EdgeWithOutLoop) {
	for (const auto level : { 0, 3, 10 }) {
		const auto graph = common::game::LevelGenerator::generateLevel(level);
		const auto& edges = graph.getEdges();
		for (const auto& edge : edges) {
			EXPECT_NE(edge.from_node_id, edge.to_node_id);
		}
	}
}

struct PairHash {
	std::size_t operator()(const std::pair<std::uint32_t, std::uint32_t>& p) const {
		return std::hash<std::uint32_t>{}(p.first) ^
			(std::hash<std::uint32_t>{}(p.second) << 1);
	}
};

TEST(LevelGenerator, EdgeWithOutDuplicate) {
	for (const auto level : { 0, 3, 10 }) {
		auto graph = common::game::LevelGenerator::generateLevel(level);

		std::unordered_set<std::pair<std::uint32_t, std::uint32_t>, PairHash> edges;

		const auto& edges_vec = graph.getEdges();

		for (const auto& edge : edges_vec) {
			const auto first = std::min(edge.from_node_id, edge.to_node_id);
			const auto second = std::max(edge.from_node_id, edge.to_node_id);

			const auto result = edges.insert({ first, second });

			EXPECT_TRUE(result.second);
		}
	}
}


TEST(LevelGenerator, NodeWithOutDuplicate) {
	for (const auto level : { 0, 3, 10 }) {
		auto graph = common::game::LevelGenerator::generateLevel(level);

		std::unordered_set<std::pair<std::uint32_t, std::uint32_t>, PairHash> nodes;

		const auto& nodes_vec = graph.getNodes();

		for (const auto& node : nodes_vec) {
			const auto result = nodes.insert({ node.position.x, node.position.y });
			EXPECT_TRUE(result.second);
		}
	}
}

TEST(LevelGenerator, NodeWithOutOverlay) {
	for (const auto level : { 0, 3, 10 }) {
		auto graph = common::game::LevelGenerator::generateLevel(level);
		const auto& nodes = graph.getNodes();

		for (std::size_t i = 0; i < nodes.size(); ++i) {
			for (std::size_t j = i + 1; j < nodes.size(); ++j) {
				EXPECT_TRUE(nodes[i].position != nodes[j].position);

				const auto dx = static_cast<std::int64_t>(nodes[i].position.x) -
					static_cast<std::int64_t>(nodes[j].position.x);

				const auto dy = static_cast<std::int64_t>(nodes[i].position.y) -
					static_cast<std::int64_t>(nodes[j].position.y);

				const auto distance_squared = dx * dx + dy * dy;

				const auto radii_sum =
					static_cast<std::int64_t>(nodes[i].radius) +
					static_cast<std::int64_t>(nodes[j].radius);

				EXPECT_TRUE(distance_squared > radii_sum * radii_sum);
			}
		}
	}
}

TEST(LevelGenerator, EdgeReferToRightNode) {
	for (const auto level : { 0, 3, 10 }) {
		auto graph = common::game::LevelGenerator::generateLevel(level);
		std::unordered_set<std::uint32_t> nodes;
		for (const auto& node : graph.getNodes()) {
			nodes.insert(node.id);
		}
		
		for (const auto& edge : graph.getEdges()) {
			EXPECT_TRUE(nodes.find(edge.from_node_id) != nodes.end());
			EXPECT_TRUE(nodes.find(edge.to_node_id) != nodes.end());
		}
	}
}

