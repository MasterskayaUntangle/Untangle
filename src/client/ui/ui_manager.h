#pragma once
#include <SFML/Graphics/RenderWindow.hpp>

#include <string>
#include <span>
#include <optional>
#include <cstdint>

#include "ui_action.h"

namespace client::config{
struct ClientConfig;
}
namespace common::protocol {
    struct RoomInfoDto;
}
namespace client::session {
class RemoteGameSession;
struct GameViewState;
}

namespace client::app_ui{
class UiManager{
public:

    /**
     * @brief Constructs the UI manager bound to an active SFML render window.
     * @param window Reference to the target SFML RenderWindow.
     */
    explicit UiManager(sf::RenderWindow& window);
    /**
     * @brief Initializes ImGui-SFML context, loads Cyrillic-compatible font glyphs, and updates the font texture.
     */

    void init();
    /**
     * @brief Releases ImGui-SFML resources and shuts down the UI context.
     */
    void shutdown();

    /**
     * @brief Forwards an SFML window event to the ImGui-SFML backend.
     * @param event SFML event polled from the render window.
     */
    void processEvent(const sf::Event& event);

    /**
     * @brief Schedules a modal error popup to be displayed on top of any active screen.
     * @param message UTF-8 encoded error description displayed in the modal dialog.
     */
    void showError(std::string message);

    /**
     * @brief Renders the main menu, server connection modal popup, or delegated local level selection screen.
     * @param config Mutable client configuration.
     * @return UiAction holding one of the following variants:
     *         - NoAction: No action taken or user navigated back from the level selection sub-screen.
     *         - StartLocalAction: Player selected an unlocked local level.
     *         - ConnectServerAction: Player confirmed connection settings (contains host, port, and nickname).
     */
    UiAction renderMainMenu(config::ClientConfig& config);

    /**
     * @brief Renders the local level selection screen.
     * @param max_level Maximum zero-based level index unlocked by the player.
     * @return UiAction holding one of the following variants:
     *         - NoAction: No button clicked in the current frame.
     *         - StartLocalAction: Player clicked an unlocked level button.
     *         - ExitToMenuAction: Player clicked the "Назад в меню" button.
     */
    UiAction renderLevelSelect(std::uint32_t max_level);
    UiAction renderLobby(std::span<const common::protocol::RoomInfoDto> /*rooms*/){
         return {};
    }
    UiAction renderGameHud(const session::GameViewState& /*state*/,
                           session::RemoteGameSession* /*remote = nullptr*/){
         return {};
    }
private:
    void renderErrorPopup();

private:
    bool show_connect_popup_{false};
    bool show_level_select_ {false};
    sf::RenderWindow& window_;
    std::optional<std::string> error_message_;
};
}
