#include <algorithm>
#include <cstdint>
#include <gtest/gtest.h>

#include "client/session/local_game_session.h"
#include "common/game/level_generator.h"

namespace client::session {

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

TEST_F(LocalGameSessionTest, LevelInitializedWithNodesAndEdges) {
    const auto& vs = session_.getViewState();

    EXPECT_FALSE(vs.nodes.empty());
    EXPECT_FALSE(vs.edges.empty());

    const auto field = common::game::LevelGenerator::kDefaultFieldSize;
    for (const auto& n : vs.nodes) {
        EXPECT_GE(n.position.x, 0u);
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
    EXPECT_EQ(session_.GetLevelIndex(), kLevel);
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

}  // namespace client::session
