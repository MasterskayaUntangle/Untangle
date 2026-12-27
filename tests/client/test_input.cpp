#include "client/input/input_controller.h"

#include <gtest/gtest.h>

#include <cstdint>
#include <optional>
#include <vector>

namespace {

using client::app_ui::InputController;
using client::session::GameViewState;
using common::math::Point2D;

class RecordingSession final : public client::session::IGameSession {
public:
    RecordingSession() {
        auto& first = state.nodes.emplace_back();
        first.id = 0;
        first.position = {10, 10};
        first.radius = 5;

        auto& second = state.nodes.emplace_back();
        second.id = 42;
        second.position = {40, 40};
        second.radius = 5;
    }

    void onNodeGrab(std::uint32_t id) override { grabs.push_back(id); }

    void onNodeDrag(std::uint32_t id, Point2D position) override {
        drags.push_back(id);
        positions.push_back(position);
    }

    void onNodeRelease(std::uint32_t id) override { releases.push_back(id); }

    void update(double) override {}

    const GameViewState& getViewState() const noexcept override { return state; }

    GameViewState state;
    std::vector<std::uint32_t> grabs;
    std::vector<std::uint32_t> drags;
    std::vector<Point2D> positions;
    std::vector<std::uint32_t> releases;
};

TEST(test_input, HoverIncludesBoundaryAndClearsOutside) {
    RecordingSession session;
    InputController input;
    EXPECT_FALSE(input.getHoveredNode().has_value());
    input.handleMouseMove({13, 14}, session);
    EXPECT_EQ(input.getHoveredNode(), std::optional<std::uint32_t>{0});
    input.handleMouseMove({40, 40}, session);
    EXPECT_EQ(input.getHoveredNode(), std::optional<std::uint32_t>{42});
    input.handleMouseMove({44, 44}, session);
    EXPECT_FALSE(input.getHoveredNode().has_value());
    EXPECT_TRUE(session.grabs.empty());
    EXPECT_TRUE(session.drags.empty());
}

TEST(test_input, PressUsesCurrentPositionInsteadOfOldHover) {
    RecordingSession session;
    InputController input;
    input.handleMouseMove({10, 10}, session);
    input.handleMousePress({40, 40}, session);
    EXPECT_EQ(session.grabs, std::vector<std::uint32_t>{42});
}

TEST(test_input, PressOutsideDoesNotStartDrag) {
    RecordingSession session;
    InputController input;
    input.handleMouseMove({10, 10}, session);
    input.handleMousePress({80, 80}, session);
    input.handleMouseMove({40, 40}, session);
    input.handleMouseRelease(session);
    EXPECT_TRUE(session.grabs.empty());
    EXPECT_TRUE(session.drags.empty());
    EXPECT_TRUE(session.releases.empty());
}

TEST(test_input, DragKeepsOriginalIdAndForwardsEveryPosition) {
    RecordingSession session;
    InputController input;
    input.handleMousePress({10, 10}, session);
    input.handleMouseMove({40, 40}, session);
    input.handleMouseMove({81, 93}, session);
    EXPECT_EQ(session.grabs, std::vector<std::uint32_t>{0});
    EXPECT_EQ(session.drags, (std::vector<std::uint32_t>{0, 0}));
    EXPECT_EQ(session.positions, (std::vector<Point2D>{{40, 40}, {81, 93}}));
}

TEST(test_input, ReleaseEndsDragExactlyOnce) {
    RecordingSession session;
    InputController input;
    input.handleMousePress({40, 40}, session);
    input.handleMouseRelease(session);
    input.handleMouseRelease(session);
    input.handleMouseMove({10, 10}, session);
    EXPECT_EQ(session.releases, std::vector<std::uint32_t>{42});
    EXPECT_TRUE(session.drags.empty());
    EXPECT_EQ(input.getHoveredNode(), std::optional<std::uint32_t>{0});
}

TEST(test_input, RepeatedPressDoesNotReplaceActiveNode) {
    RecordingSession session;
    InputController input;
    input.handleMousePress({40, 40}, session);
    input.handleMousePress({10, 10}, session);
    input.handleMouseRelease(session);
    EXPECT_EQ(session.grabs, std::vector<std::uint32_t>{42});
    EXPECT_EQ(session.releases, std::vector<std::uint32_t>{42});
}

TEST(test_input, ReadOnlyAllowsHoverButNoEditing) {
    RecordingSession session;
    InputController input;
    session.state.is_read_only = true;
    input.handleMouseMove({10, 10}, session);
    EXPECT_EQ(input.getHoveredNode(), std::optional<std::uint32_t>{0});
    input.handleMousePress({10, 10}, session);
    input.handleMouseMove({40, 40}, session);
    input.handleMouseRelease(session);
    EXPECT_TRUE(session.grabs.empty());
    EXPECT_TRUE(session.drags.empty());
    EXPECT_TRUE(session.releases.empty());
}

TEST(test_input, ReadOnlyDuringDragCancelsCapture) {
    RecordingSession session;
    InputController input;
    input.handleMousePress({10, 10}, session);
    session.state.is_read_only = true;
    input.handleMouseMove({40, 40}, session);
    session.state.is_read_only = false;
    input.handleMouseMove({41, 41}, session);
    input.handleMouseRelease(session);
    EXPECT_EQ(session.grabs, std::vector<std::uint32_t>{0});
    EXPECT_TRUE(session.drags.empty());
    EXPECT_TRUE(session.releases.empty());
}

TEST(test_input, ReadOnlyAtReleaseSuppressesCallback) {
    RecordingSession session;
    InputController input;
    input.handleMousePress({40, 40}, session);
    session.state.is_read_only = true;
    input.handleMouseRelease(session);
    session.state.is_read_only = false;
    input.handleMouseRelease(session);
    EXPECT_TRUE(session.releases.empty());
}

}
