#pragma once
#include <SFML/Graphics/RenderWindow.hpp>
#include <string>
#include <span>
#include <optional>

#include "ui_action.h"

namespace config{
class ClientConfig;
}
namespace session {
class RoomInfoDto;
class IGameSession;
struct GameViewState;
}
namespace client::app_ui{
class UiManager{
public:
    explicit UiManager(sf::RenderWindow& /*window*/){}
    void init(){
    }
    void shutdown(){
    }
    void processEvent(const sf::Event& /*event*/){
    }
    void showError(std::string /*message*/){
    }
    UiAction renderMainMenu(config::ClientConfig& /*config*/){
    }
    UiAction renderLevelSelect(std::uint32_t /*max_level*/){
    }
    UiAction renderLobby(std::span<const session::RoomInfoDto> /*rooms*/){
    }
    UiAction renderGameHud(const session::GameViewState& /*state*/,
                           session::IGameSession* /*remote*/){}
private:
    sf::RenderWindow& window_;
    std::optional<std::string> error_message_;
};
}
