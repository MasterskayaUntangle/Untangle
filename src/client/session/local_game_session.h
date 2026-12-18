#pragma once

#include <cstdint>
#include <optional>

#include "common/game/level_generator.h"
#include "common/game/untangle_engine.h"  // UntangleEngine
#include "game_session.h"                 // GameViewState

namespace client::session {

class LocalGameSession : public IGameSession {
public:
    LocalGameSession(std::uint32_t level_index) : level_index_(level_index) {}

    void onNodeGrab(std::uint32_t /*node_id*/) override {}
    void onNodeDrag(std::uint32_t /*node_id*/, common::math::Point2D /*new_pos*/) override {}
    void onNodeRelease(std::uint32_t /*node_id*/) override {}
    void update(double dt) override {
        engine_.tick(dt);
    }
    const GameViewState& getViewState() const noexcept override {
        return view_state_;
    }

    std::uint32_t GetLevelIndex() const noexcept {
        return level_index_;
    }

private:
    std::uint32_t level_index_;
    common::game::UntangleEngine engine_;
    GameViewState view_state_;
    std::optional<std::uint32_t> dragged_node_;
};

}  // namespace client::session
