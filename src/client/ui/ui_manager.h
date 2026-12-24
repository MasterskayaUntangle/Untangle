#pragma once

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Event.hpp>
#include <cstdint>
#include <optional>
#include <span>
#include <string>

#include "client/ui/ui_action.h"

namespace client::config {

struct ClientConfig;
}

namespace common::protocol {

struct RoomInfoDto;
}

namespace client::session {
class RemoteGameSession;
struct GameViewState;
}  // namespace client::session

namespace client::app_ui {

class UiManager {
public:
    explicit UiManager(sf::RenderWindow& window) : window_(window) {}

    void init() {}
    void shutdown() {}
    void processEvent(const sf::Event& /*event*/) {}
    void showError(std::string /*message*/) {}

    [[nodiscard]] UiAction renderMainMenu(config::ClientConfig& config);
    [[nodiscard]] UiAction renderLevelSelect(std::uint32_t max_level);
    [[nodiscard]] UiAction renderLobby(std::span<const common::protocol::RoomInfoDto> rooms);
    [[nodiscard]] UiAction renderGameHud(const session::GameViewState& state,
                                         session::RemoteGameSession* remote = nullptr);

private:
    bool show_connect_popup_{false};
    sf::RenderWindow& window_;
    std::optional<std::string> error_message_;
    std::optional<std::uint32_t> selected_room_id_;  //< выбранная комната
    char chat_input_[256]{};
};

}  // namespace client::app_ui

