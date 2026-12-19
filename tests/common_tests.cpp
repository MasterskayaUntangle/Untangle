#include <gtest/gtest.h>

#include "common/math/vec2.h"
#include "common/math/geometry.h"
#include "common/game/graph.h"

TEST(CommonSuite, Vec2Contract) {
    static_assert(sizeof(common::math::Vec2) == 2 * sizeof(std::int32_t));

    constexpr common::math::Vec2 a{3, 4};
    constexpr common::math::Vec2 b{1, 2};
    EXPECT_EQ(a + b, (common::math::Vec2{4, 6}));
    EXPECT_EQ(a - b, (common::math::Vec2{2, 2}));
    EXPECT_EQ(a * 2, (common::math::Vec2{6, 8}));
    EXPECT_EQ(a.dot(b), 11);
    EXPECT_EQ(a.cross(b), 2);
    EXPECT_EQ(a.lengthSquared(), 25);
}

TEST(TestGeometry, test_segments_intersect){
    using namespace common::math;
    constexpr std::uint32_t MAX = std::numeric_limits<std::int32_t>::max();
    EXPECT_EQ(common::math::Geometry::segmentsIntersect({1,4},{1,6},{2,4},{2,6}), false);
    EXPECT_EQ(Geometry::segmentsIntersect({4,1},{6,1},{4,2},{6,2}), false);
    EXPECT_EQ(Geometry::segmentsIntersect({6,6},{4,4},{4,4},{5,3}), false);
    EXPECT_EQ(Geometry::segmentsIntersect({6,6},{4,4},{3,6},{6,4}), true);
    EXPECT_EQ(Geometry::segmentsIntersect({0, 0}, {10, 10}, {0, 10}, {10, 0}), true);
    EXPECT_EQ(Geometry::segmentsIntersect({0, 0}, {10, 10}, {0, 0}, {10, 0}), false);
    EXPECT_EQ(Geometry::segmentsIntersect({0, 0}, {5, 5}, {5, 5}, {10, 10}), false);
    EXPECT_EQ(Geometry::segmentsIntersect({0, 5}, {10, 5}, {5, 0}, {5, 5}), true);
    EXPECT_EQ(Geometry::segmentsIntersect({2, 2}, {8, 8}, {8, 8}, {2, 2}), true);
    EXPECT_EQ(Geometry::segmentsIntersect({0, 0}, {10, 0}, {3, 0}, {7, 0}),true);
    EXPECT_EQ(Geometry::segmentsIntersect({0, 0}, {6, 0}, {4, 0}, {10, 0}), true);
    EXPECT_EQ(Geometry::segmentsIntersect({0, 0}, {4, 4}, {6, 6}, {10, 10}), false);
    EXPECT_EQ(Geometry::segmentsIntersect({0, 0}, {10, 10}, {8, 0}, {10, 2}), false);
    EXPECT_EQ(Geometry::segmentsIntersect({0, 0}, {MAX, MAX}, {0, MAX}, {MAX, 0}), true);
    EXPECT_EQ(Geometry::segmentsIntersect({0, 0}, {MAX, MAX - 1}, {0, 1}, {MAX - 1, MAX}), false);
}
namespace{
common::game::Node makeNode(std::uint32_t id, std::uint32_t posX, std::uint32_t posY){
    common::game::Node n;
    n.id = id;
    n.position = {posX, posY};
    return n;
}
common::game::Edge makeEdge(std::uint32_t id, std::uint32_t from, std::uint32_t to){
    common::game::Edge e;
    e.id = id;
    e.from_node_id = from;
    e.to_node_id = to;
    e.is_intersecting = false;
    return e;
}
}

TEST(GraphTest, AddAndGetNodes) {
    using namespace common::game;
    Graph g;
    g.addNode(makeNode(1, 0, 0));
    g.addNode(makeNode(2, 10, 20));
    g.addNode(makeNode(1, 99, 99));

    ASSERT_EQ(g.getNodes().size(), 2);

    Node* n1 = g.getNode(1);
    ASSERT_NE(n1, nullptr);
    EXPECT_FLOAT_EQ(n1->position.x, 0);
    EXPECT_FLOAT_EQ(n1->position.y, 0);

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

// 3. Поиск вершины по координатам клика
TEST(GraphTest, FindNodeAt) {
    using namespace common::game;
    Graph g;
    g.addNode(makeNode(1, 100, 100));
    g.addNode(makeNode(2, 200, 200));

    EXPECT_EQ(g.findNodeAt({105, 105}), 1);
    EXPECT_EQ(g.findNodeAt({200, 209}), 2);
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
    g.addNode(makeNode(5, 50, -50));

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
        EXPECT_EQ(incremental_flags[i], g.getEdges()[i].is_intersecting)
        << "Mismatch at edge index " << i;
    }
}

TEST(GraphTest, MoveNonExistentNodeReturnsFalse) {
    using namespace common::game;
    Graph g;
    EXPECT_FALSE(g.moveNode(42, {10, 10}));
}




