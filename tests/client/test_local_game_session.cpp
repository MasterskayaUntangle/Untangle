#include <algorithm>
#include <cstdint>
#include <gtest/gtest.h>

#include "client/session/local_game_session.h"
#include "common/game/level_generator.h"

namespace client::session {

namespace {

common::game::Graph CreateSolvableGraph() {
    common::game::Graph graph;

    graph.addNode({1, {2000, 4000}});
    graph.addNode({2, {8000, 4000}});
    graph.addNode({3, {5000, 2000}});
    graph.addNode({4, {5000, 6000}, 200});

    graph.addEdge({1, 1, 2});
    graph.addEdge({2, 3, 4});

    return graph;
}

constexpr std::uint32_t kLevel = 1;

class LocalGameSessionTest : public ::testing::Test {
protected:
    LocalGameSession session_{kLevel};
};

const common::game::Node* findNode(const GameViewState& vs, std::uint32_t id) {
    auto it = std::find_if(vs.nodes.begin(), vs.nodes.end(), [id](const auto& n) {
        return n.id == id;
    });
    return it == vs.nodes.end() ? nullptr : &*it;
}

}  // namespace

TEST_F(LocalGameSessionTest, LevelInitializedWithNodesAndEdges) {
    const auto& vs = session_.getViewState();

    EXPECT_FALSE(vs.nodes.empty());
    EXPECT_FALSE(vs.edges.empty());

    const auto field = common::game::LevelGenerator::kDefaultFieldSize;
    for (const auto& n : vs.nodes) {
        EXPECT_GE(n.position.x, n.radius);
        EXPECT_LE(n.position.x, field);
        EXPECT_GE(n.position.y, 0u);
        EXPECT_LE(n.position.y, field);
    }

    EXPECT_DOUBLE_EQ(vs.elapsed_seconds, 0.0);
    EXPECT_GT(vs.intersections_count, 0u);
    EXPECT_FALSE(vs.is_solved);
    EXPECT_FALSE(vs.is_read_only);
}

TEST_F(LocalGameSessionTest, LevelIndexPreserved) {
    EXPECT_EQ(session_.getLevelIndex(), kLevel);
}

TEST_F(LocalGameSessionTest, SecondLevelAlsoInitialized) {
    LocalGameSession other{2};
    EXPECT_FALSE(other.getViewState().nodes.empty());
}

TEST_F(LocalGameSessionTest, DragMovesNodeToNewPosition) {
    const auto& before = session_.getViewState();
    ASSERT_FALSE(before.nodes.empty());

    const std::uint32_t id = before.nodes.front().id;
    const auto field = common::game::LevelGenerator::kDefaultFieldSize;
    const common::math::Point2D target{field / 2, field / 2};

    session_.onNodeGrab(id);
    session_.onNodeDrag(id, target);
    session_.onNodeRelease(id);

    const auto* n = findNode(session_.getViewState(), id);
    ASSERT_NE(n, nullptr);
    EXPECT_EQ(n->position.x, target.x);
    EXPECT_EQ(n->position.y, target.y);
}

TEST_F(LocalGameSessionTest, DragWithoutGrabIsIgnored) {
    const auto& before = session_.getViewState();
    ASSERT_FALSE(before.nodes.empty());
    const std::uint32_t id = before.nodes.front().id;
    const auto original = before.nodes.front().position;

    session_.onNodeDrag(id, common::math::Point2D{9999u, 9999u});

    const auto* n = findNode(session_.getViewState(), id);
    ASSERT_NE(n, nullptr);
    EXPECT_EQ(n->position.x, original.x);
    EXPECT_EQ(n->position.y, original.y);
}

TEST_F(LocalGameSessionTest, DragOfWrongNodeIsIgnored) {
    const auto& vs = session_.getViewState();
    ASSERT_GE(vs.nodes.size(), 2u);

    const std::uint32_t id_a = vs.nodes[0].id;
    const std::uint32_t id_b = vs.nodes[1].id;
    const auto pos_a_before = vs.nodes[0].position;
    const auto pos_b_before = vs.nodes[1].position;

    session_.onNodeGrab(id_a);
    session_.onNodeDrag(id_b, common::math::Point2D{5000u, 5000u});

    const auto* a = findNode(session_.getViewState(), id_a);
    ASSERT_NE(a, nullptr);
    EXPECT_EQ(a->position.x, pos_a_before.x);
    EXPECT_EQ(a->position.y, pos_a_before.y);

    const auto* b = findNode(session_.getViewState(), id_b);
    ASSERT_NE(b, nullptr);
    EXPECT_EQ(b->position.x, pos_b_before.x);
    EXPECT_EQ(b->position.y, pos_b_before.y);
}

TEST_F(LocalGameSessionTest, ReleaseClearsDragState) {
    const auto& vs = session_.getViewState();
    ASSERT_FALSE(vs.nodes.empty());
    const std::uint32_t id = vs.nodes.front().id;
    const auto original = vs.nodes.front().position;

    session_.onNodeGrab(id);
    session_.onNodeRelease(id);
    session_.onNodeDrag(id, common::math::Point2D{3000u, 3000u});

    const auto* n = findNode(session_.getViewState(), id);
    ASSERT_NE(n, nullptr);
    EXPECT_EQ(n->position.x, original.x);
    EXPECT_EQ(n->position.y, original.y);
}

TEST_F(LocalGameSessionTest, TickAdvancesElapsedSeconds) {
    EXPECT_DOUBLE_EQ(session_.getViewState().elapsed_seconds, 0.0);

    session_.update(0.5);
    EXPECT_NEAR(session_.getViewState().elapsed_seconds, 0.5, 1e-9);

    session_.update(0.25);
    EXPECT_NEAR(session_.getViewState().elapsed_seconds, 0.75, 1e-9);
}

TEST_F(LocalGameSessionTest, TimerAccumulatesOverManyTicks) {
    for (int i = 0; i < 100; ++i) {
        session_.update(0.1);
    }
    EXPECT_NEAR(session_.getViewState().elapsed_seconds, 10.0, 1e-6);
}

TEST_F(LocalGameSessionTest, NonPositiveTickDoesNotAdvanceTimer) {
    session_.update(0.0);
    session_.update(-1.0);
    EXPECT_DOUBLE_EQ(session_.getViewState().elapsed_seconds, 0.0);
}

TEST_F(LocalGameSessionTest, InputIgnoredWhenSolved) {
    common::game::UntangleEngine engine{CreateSolvableGraph(), 10000, 10000};

    ASSERT_FALSE(engine.isSolved());
    ASSERT_EQ(engine.getIntersectionsCount(), 1u);

    ASSERT_TRUE(engine.trySelectNode(1, 4));
    ASSERT_TRUE(engine.moveNode(1, 4, {7000, 2000}));
    ASSERT_EQ(engine.getIntersectionsCount(), 0u);
    ASSERT_TRUE(engine.isSolved());

    LocalGameSession session{std::move(engine)};

    const auto& solved = session.getViewState();
    ASSERT_TRUE(solved.is_solved);
    ASSERT_TRUE(solved.is_read_only);

    const auto nodes_before = solved.nodes;
    const auto elapsed_before = solved.elapsed_seconds;
    ASSERT_FALSE(nodes_before.empty());

    const std::uint32_t id = nodes_before.front().id;
    const auto pos_before = nodes_before.front().position;

    session.onNodeGrab(id);
    session.onNodeDrag(id, common::math::Point2D{pos_before.x + 100u, pos_before.y + 100u});

    const auto& after = session.getViewState();

    EXPECT_TRUE(after.is_solved);
    EXPECT_TRUE(after.is_read_only);

    ASSERT_EQ(after.nodes.size(), nodes_before.size());
    for (std::size_t i = 0; i < after.nodes.size(); ++i) {
        EXPECT_EQ(after.nodes[i].id, nodes_before[i].id);
        EXPECT_EQ(after.nodes[i].position.x, nodes_before[i].position.x);
        EXPECT_EQ(after.nodes[i].position.y, nodes_before[i].position.y);
    }
    EXPECT_DOUBLE_EQ(after.elapsed_seconds, elapsed_before);
}

TEST_F(LocalGameSessionTest, GrabIgnoredWhenSolved) {
    common::game::UntangleEngine engine{CreateSolvableGraph(), 10000, 10000};
    ASSERT_TRUE(engine.trySelectNode(1, 4));
    ASSERT_TRUE(engine.moveNode(1, 4, {7000, 2000}));
    ASSERT_TRUE(engine.isSolved());

    LocalGameSession session{std::move(engine)};
    ASSERT_TRUE(session.getViewState().is_read_only);

    const auto pos_before = findNode(session.getViewState(), 4)->position;

    session.onNodeGrab(4);
    session.onNodeDrag(4, common::math::Point2D{100, 100});

    const auto* n = findNode(session.getViewState(), 4);
    ASSERT_NE(n, nullptr);
    EXPECT_EQ(n->position.x, pos_before.x);
    EXPECT_EQ(n->position.y, pos_before.y);
}

}  // namespace client::session
