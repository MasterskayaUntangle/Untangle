#pragma once

#include <cstdint>  // std::uint32_t
#include <optional>
#include <span>

#include "client/session/game_session.h"  // GameViewState
#include "common/math/point2d.h"          // Point2D
#include "common/protocol/messages.h"     // PlayerCursorDto

namespace client::app_ui {

class IRenderer {
public:
    virtual ~IRenderer() = default;

    virtual void beginFrame() = 0;
    virtual void renderGraph(const client::session::GameViewState& state, std::optional<std::uint32_t> hovered) = 0;
    virtual void renderRemoteCursors(std::span<const common::protocol::PlayerCursorDto> cursors) = 0;
    virtual void endFrame() = 0;
    virtual common::math::Point2D screenToWorld(int sx, int sy) = 0;
};

}  // namespace client::app_ui
