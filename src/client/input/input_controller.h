#pragma once
#include <cstdint>
#include <optional>

#include "../../client/session/game_session.h"  //IGameSession

namespace client::app_ui {
/**
 * @brief Controller for handling mouse interactions with game nodes.
 *
 * Encapsulates Drag-and-Drop logic and tracks active and hovered
 * nodes independently of SFML events.
 */
class InputController {
public:
    /**
     * @brief Handles mouse movement.
     * @param world_pos Cursor position.
     * @param session Game session used to interact with game nodes.
     */
    void handleMouseMove(common::math::Point2D world_pos, client::session::IGameSession& session);

    /**
     * @brief Handles mouse button press.
     * @param world_pos Cursor position.
     * @param session Game session used to interact with game nodes.
     */
    void handleMousePress(common::math::Point2D world_pos, client::session::IGameSession& session);

    /**
     * @brief Handles mouse button release.
     * @param session Game session used to interact with game nodes.
     */
    void handleMouseRelease(client::session::IGameSession& session);

    /**
     * @brief Returns the ID of the node currently hovered by the cursor.
     * @return ID of the hovered node, or std::nullopt if no node is hovered.
     */
    std::optional<std::uint32_t> getHoveredNode() const noexcept;

private:
    /// ID of the node currently being interacted with.
    std::optional<std::uint32_t> active_node_id_;

    /// ID of the node currently hovered by the mouse cursor.
    std::optional<std::uint32_t> hovered_node_id_;
};
}  // namespace client::app_ui
