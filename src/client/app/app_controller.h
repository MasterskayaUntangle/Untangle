#pragma once

#include <SFML/Graphics/RenderWindow.hpp>
#include <cstdint>
#include <memory>
#include <optional>
#include <vector>

#include "client/config/client_config.h"    // ClientConfig, ClientConfigStorage
#include "client/input/input_controller.h"  // InputController
#include "client/network/network_client.h"  // INetworkClient
#include "client/session/game_session.h"    // IGameSession
#include "client/ui/renderer.h"             // IRenderer
#include "client/ui/ui_action.h"            // UiAction
#include "client/ui/ui_manager.h"           // UiManager
#include "common/protocol/messages.h"       // RoomInfoDto

namespace client::app_ui {

/**
 * @brief Состояния экранов приложения
 *
 * @details Текущее состояние хранится в app_controller и определяет, какой
 * экран отрисовывается. Смена состояния происходит при обработке UiAction (из ui_action.h)
 * в app_controller::handleUiAction
 *
 * Экраны
 * Menu - главное меню, подключение к серверу
 * Lobby - экран со списком комнат и возможностью создать свою комнату
 * LvlSelect - экран выбор уровня
 * Game - экран с игровым процессом
 *
 * Условия переходов
 * Menu - Lobby        действие ConnectServerAction
 * Lobby - LvlSelect   действие CreateRoomAction, JoinRoomAction
 * LvlSelect - Game    действие StartLocalAction
 * Lobby - Menu        действие ExitToMenuAction
 * Game - Menu         действие ExitToMenuAction
 *
 * Невозможные переходы
 * Menu - Game         в игру нельзя попасть не выбрав комнату/уровень
 */

enum class ScreenState {
    MainMenu = 0,
    LevelSelect,
    Lobby,
    InGame
};

class AppController {
public:
    static void run();

private:
    void handleUiAction(const UiAction& action);
    void processNetworkPackets();

private:
    sf::RenderWindow window_;
    //ScreenState current_screen_;
    client::config::ClientConfigStorage config_storage_;
    client::config::ClientConfig config_;
    std::optional<std::uint32_t> session_id_;
    std::unique_ptr<IRenderer> renderer_;
    std::unique_ptr<UiManager> ui_manager_;
    std::unique_ptr<InputController> input_;
    std::shared_ptr<client::network::INetworkClient> net_client_;
    std::unique_ptr<client::session::IGameSession> active_session_;
    std::vector<common::protocol::RoomInfoDto> cached_rooms_;
};

}  // namespace client::app_ui
