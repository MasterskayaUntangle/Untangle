#include <gtest/gtest.h>

#include "common/game/graph.h"

namespace {
common::game::Node makeNode(std::uint32_t id, std::uint32_t posX, std::uint32_t posY) {
    common::game::Node n;
    n.id = id;
    n.position = {posX, posY};
    return n;
}
common::game::Edge makeEdge(std::uint32_t id, std::uint32_t from, std::uint32_t to) {
    common::game::Edge e;
    e.id = id;
    e.from_node_id = from;
    e.to_node_id = to;
    e.is_intersecting = false;
    return e;
}
}  // namespace

TEST(GraphTest, AddAndGetNodes) {
    using namespace common::game;
    Graph g;
    g.addNode(makeNode(1, 0, 0));
    g.addNode(makeNode(2, 10, 20));
    g.addNode(makeNode(1, 99, 99));

    ASSERT_EQ(g.getNodes().size(), 2);

    const Node* n1 = g.getNode(1);
    ASSERT_NE(n1, nullptr);
    EXPECT_EQ(n1->position.x, 0);
    EXPECT_EQ(n1->position.y, 0);

    EXPECT_EQ(g.getNode(999), nullptr);
}

TEST(GraphTest, AddEdgeValidation) {
    using namespace common::game;
    Graph g;
    g.addNode(makeNode(1, 0, 0));
    g.addNode(makeNode(2, 10, 10));

    g.addEdge(makeEdge(1, 1, 999));
    g.addEdge(makeEdge(2, 999, 1));
    g.addEdge(makeEdge(3, 1, 1));
    EXPECT_TRUE(g.getEdges().empty());

    g.addEdge(makeEdge(4, 1, 2));
    EXPECT_EQ(g.getEdges().size(), 1);
}

TEST(GraphTest, FindNodeAt) {
    using namespace common::game;
    Graph g;
    g.addNode(makeNode(1, 100, 100));
    g.addNode(makeNode(2, 400, 400));

    EXPECT_EQ(g.findNodeAt({103, 103}), 1);
    EXPECT_EQ(g.findNodeAt({350, 350}), 2);
    EXPECT_EQ(g.findNodeAt({0, 0}), std::nullopt);
}
TEST(GraphTest, AdjacentEdgesDoNotIntersect) {
    using namespace common::game;
    Graph g;
    g.addNode(makeNode(1, 0, 0));
    g.addNode(makeNode(2, 100, 0));
    g.addNode(makeNode(3, 50, 100));

    g.addEdge(makeEdge(1, 1, 2));
    g.addEdge(makeEdge(2, 2, 3));
    g.addEdge(makeEdge(3, 3, 1));

    EXPECT_TRUE(g.isSolved());
    EXPECT_EQ(g.recalculateAllIntersections(), 0);
    for (const auto& edge : g.getEdges()) {
        EXPECT_FALSE(edge.is_intersecting);
    }
}

TEST(GraphTest, CrossIntersectionAndSolveByMoving) {
    using namespace common::game;
    Graph g;
    g.addNode(makeNode(1, 0, 0));
    g.addNode(makeNode(2, 100, 0));
    g.addNode(makeNode(3, 100, 100));
    g.addNode(makeNode(4, 0, 100));

    g.addEdge(makeEdge(1, 1, 3));
    g.addEdge(makeEdge(2, 2, 4));

    EXPECT_FALSE(g.isSolved());
    EXPECT_TRUE(g.getEdges()[0].is_intersecting);
    EXPECT_TRUE(g.getEdges()[1].is_intersecting);

    ASSERT_TRUE(g.moveNode(4, {200, 100}));

    EXPECT_TRUE(g.isSolved());
    EXPECT_FALSE(g.getEdges()[0].is_intersecting);
    EXPECT_FALSE(g.getEdges()[1].is_intersecting);
}

TEST(GraphTest, MultipleIntersectionsPartialResolve) {
    using namespace common::game;
    Graph g;
    g.addNode(makeNode(1, 0, 50));
    g.addNode(makeNode(2, 100, 50));

    g.addNode(makeNode(3, 30, 0));
    g.addNode(makeNode(4, 30, 100));

    g.addNode(makeNode(5, 70, 0));
    g.addNode(makeNode(6, 70, 100));

    g.addEdge(makeEdge(1, 1, 2));
    g.addEdge(makeEdge(2, 3, 4));
    g.addEdge(makeEdge(3, 5, 6));

    EXPECT_FALSE(g.isSolved());
    EXPECT_EQ(g.recalculateAllIntersections(), 2);

    g.moveNode(4, {30, 20});

    EXPECT_FALSE(g.isSolved());
    EXPECT_TRUE(g.getEdges()[0].is_intersecting);
    EXPECT_FALSE(g.getEdges()[1].is_intersecting);
    EXPECT_TRUE(g.getEdges()[2].is_intersecting);

    g.moveNode(6, {70, 20});

    EXPECT_TRUE(g.isSolved());
    EXPECT_FALSE(g.getEdges()[0].is_intersecting);
    EXPECT_FALSE(g.getEdges()[2].is_intersecting);
}

TEST(GraphTest, IncrementalMatchesFullRecalculation) {
    using namespace common::game;
    Graph g;
    g.addNode(makeNode(1, 0, 0));
    g.addNode(makeNode(2, 100, 100));
    g.addNode(makeNode(3, 0, 100));
    g.addNode(makeNode(4, 100, 0));
    g.addNode(makeNode(5, 50, 50));

    g.addEdge(makeEdge(1, 1, 2));
    g.addEdge(makeEdge(2, 3, 4));
    g.addEdge(makeEdge(3, 5, 2));
    g.addEdge(makeEdge(4, 5, 3));

    g.moveNode(5, {50, 150});
    g.moveNode(5, {50, 50});
    g.moveNode(5, {50, 150});
    g.moveNode(1, {20, 80});

    std::vector<bool> incremental_flags;
    for (const auto& e : g.getEdges()) {
        incremental_flags.push_back(e.is_intersecting);
    }
    const bool incremental_solved = g.isSolved();
    const std::size_t full_count = g.recalculateAllIntersections();
    EXPECT_EQ(incremental_solved, full_count == 0);

    for (std::size_t i = 0; i < g.getEdges().size(); ++i) {
        EXPECT_EQ(incremental_flags[i], g.getEdges()[i].is_intersecting) << "Mismatch at edge index " << i;
    }
}

TEST(GraphTest, MoveNonExistentNodeReturnsFalse) {
    using namespace common::game;
    Graph g;
    EXPECT_FALSE(g.moveNode(42, {10, 10}));
}
