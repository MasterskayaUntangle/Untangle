#include <gtest/gtest.h>

#include <cstdint>
#include <limits>

#include "common/game/untangle_engine.h"

namespace {

using common::game::Graph;
using common::game::Node;
using common::game::UntangleEngine;
using common::math::Point2D;

class EngineTest : public ::testing::Test {
protected:
    static Graph createGraph() {
        Graph graph;

        graph.addNode({1, {2000, 4000}});
        graph.addNode({2, {8000, 4000}});
        graph.addNode({3, {5000, 2000}});
        graph.addNode({4, {5000, 6000}, 200});

        graph.addEdge({1, 1, 2});
        graph.addEdge({2, 3, 4});

        return graph;
    }

    UntangleEngine engine{createGraph(), 10000, 10000};

    const Node* findNode(std::uint32_t node_id) const {
        for (const auto& node : engine.getGraph().getNodes()) {
            if (node.id == node_id) {
                return &node;
            }
        }
        return nullptr;
    }
};

TEST_F(EngineTest, ConcurrentNodeSelection) {
    ASSERT_TRUE(engine.trySelectNode(1, 1));

    EXPECT_FALSE(engine.trySelectNode(2, 1));
    EXPECT_TRUE(engine.trySelectNode(1, 1));

    const Node* node = findNode(1);

    ASSERT_NE(node, nullptr);
    ASSERT_TRUE(node->locked_by.has_value());
    EXPECT_EQ(node->locked_by.value(), 1u);
}

TEST_F(EngineTest, CannotMoveForeignOrUnlockedNode) {
    EXPECT_FALSE(engine.moveNode(1, 1, {3000, 3000}));

    ASSERT_TRUE(engine.trySelectNode(1, 1));

    EXPECT_FALSE(engine.moveNode(2, 1, {3000, 3000}));

    const Node* node = findNode(1);

    ASSERT_NE(node, nullptr);
    EXPECT_EQ(node->position, (Point2D{2000, 4000}));
}

TEST_F(EngineTest, ClampNodeToField) {
    ASSERT_TRUE(engine.trySelectNode(1, 4));

    ASSERT_TRUE(engine.moveNode(1, 4, {0, 20000}));

    const Node* node = findNode(4);

    ASSERT_NE(node, nullptr);
    EXPECT_EQ(node->position, (Point2D{200, 9800}));

    ASSERT_TRUE(engine.moveNode(1, 4, {20000, 0}));

    node = findNode(4);

    ASSERT_NE(node, nullptr);
    EXPECT_EQ(node->position, (Point2D{9800, 200}));
}

TEST_F(EngineTest, ReleaseNode) {
    EXPECT_NO_THROW(engine.releaseNode(1, 1));

    ASSERT_TRUE(engine.trySelectNode(1, 1));

    engine.releaseNode(2, 1);
    EXPECT_FALSE(engine.trySelectNode(2, 1));

    engine.releaseNode(1, 1);
    EXPECT_TRUE(engine.trySelectNode(2, 1));
}

TEST_F(EngineTest, ReleaseAllByPlayer) {
    ASSERT_TRUE(engine.trySelectNode(1, 1));
    ASSERT_TRUE(engine.trySelectNode(1, 2));
    ASSERT_TRUE(engine.trySelectNode(2, 3));

    engine.releaseAllByPlayer(1);

    EXPECT_TRUE(engine.trySelectNode(2, 1));
    EXPECT_TRUE(engine.trySelectNode(2, 2));
    EXPECT_FALSE(engine.trySelectNode(1, 3));
}

TEST_F(EngineTest, NonexistentNode) {
    EXPECT_FALSE(engine.trySelectNode(1, 999));
    EXPECT_FALSE(engine.moveNode(1, 999, {3000, 3000}));
    EXPECT_NO_THROW(engine.releaseNode(1, 999));
}

TEST_F(EngineTest, TimerStopsAfterSolving) {
    ASSERT_FALSE(engine.isSolved());
    ASSERT_EQ(engine.getIntersectionsCount(), 1u);

    EXPECT_DOUBLE_EQ(engine.getElapsedSeconds(), 0.0);

    engine.tick(1.5);
    engine.tick(2.5);

    EXPECT_DOUBLE_EQ(engine.getElapsedSeconds(), 4.0);

    ASSERT_TRUE(engine.trySelectNode(1, 4));
    ASSERT_TRUE(engine.moveNode(1, 4, {7000, 2000}));

    EXPECT_EQ(engine.getIntersectionsCount(), 0u);
    ASSERT_TRUE(engine.isSolved());

    engine.tick(10.0);

    EXPECT_DOUBLE_EQ(engine.getElapsedSeconds(), 4.0);
}

TEST_F(EngineTest, ClampNodeWhenRadiusExceedsHalfField) {
    Graph graph;
    graph.addNode({1, {50, 50}, 80});
    UntangleEngine small_engine{graph, 100, 300};

    ASSERT_TRUE(small_engine.trySelectNode(1, 1));
    ASSERT_TRUE(small_engine.moveNode(1, 1, {0, 1000}));

    const auto& nodes = small_engine.getGraph().getNodes();
    ASSERT_EQ(nodes.size(), 1u);
    EXPECT_EQ(nodes.front().position, (Point2D{50, 220}));
}

TEST_F(EngineTest, ClampNodeWhenRadiusExceedsField) {
    Graph graph;
    graph.addNode({1, {0, 0}, std::numeric_limits<std::uint32_t>::max()});
    UntangleEngine small_engine{graph, 101, 0};

    ASSERT_TRUE(small_engine.trySelectNode(1, 1));
    ASSERT_TRUE(small_engine.moveNode(1, 1, {1000, 1000}));

    const auto& nodes = small_engine.getGraph().getNodes();
    ASSERT_EQ(nodes.size(), 1u);
    EXPECT_EQ(nodes.front().position, (Point2D{50, 0}));
}

TEST_F(EngineTest, TimerIgnoresInvalidDelta) {
    ASSERT_FALSE(engine.isSolved());

    engine.tick(1.0);
    engine.tick(0.0);
    engine.tick(-1.0);
    engine.tick(std::numeric_limits<double>::infinity());
    engine.tick(std::numeric_limits<double>::quiet_NaN());

    EXPECT_DOUBLE_EQ(engine.getElapsedSeconds(), 1.0);
}

}  // namespace
