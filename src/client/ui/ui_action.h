#pragma once

#include <cstdint>
#include <string>
#include <variant>

namespace client::app_ui {

struct NoAction {};

struct StartLocalAction {
    std::uint32_t level_index{0};
};

struct ConnectServerAction {
    std::string host;
    std::uint16_t port{8080};
    std::string nickname;
};

struct RefreshLobbyAction {};

struct CreateRoomAction {
    std::string room_name;
    std::uint8_t difficulty{1};
    std::uint8_t max_players{4};
};

struct JoinRoomAction {
    std::uint32_t room_id{0};
    bool as_spectator{false};
};

struct SendChatAction {
    std::string text;
};

struct ExitToMenuAction {};

using UiAction = std::variant<NoAction,
                              StartLocalAction,
                              ConnectServerAction,
                              RefreshLobbyAction,
                              CreateRoomAction,
                              JoinRoomAction,
                              SendChatAction,
                              ExitToMenuAction>;

}  // namespace client::app_ui
