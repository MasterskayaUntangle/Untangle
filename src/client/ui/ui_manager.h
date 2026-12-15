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
    explicit UiManager(sf::RenderWindow& window) : window_(window){}
    void init(){
    }
    void shutdown(){
    }
    void processEvent(const sf::Event& /*event*/){
    }
    void showError(std::string /*message*/){
    }
    UiAction renderMainMenu(config::ClientConfig& /*config*/){
        return {};
    }
    UiAction renderLevelSelect(std::uint32_t /*max_level*/){
         return {};
    }
    UiAction renderLobby(std::span<const common::protocol::RoomInfoDto> /*rooms*/){
         return {};
    }
    UiAction renderGameHud(const session::GameViewState& /*state*/,
                           session::RemoteGameSession* remote = nullptr){
         return {};
    }
private:
    bool show_connect_popup_{false};
    sf::RenderWindow& window_;
    std::optional<std::string> error_message_;
};
}
