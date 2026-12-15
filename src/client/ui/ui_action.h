#pragma once
#include <variant>
#include <cstdint>
#include <string>

namespace client::app_ui {
struct NoAction{

};
struct StartLocalAction{
    std::uint32_t level_index{0};
};
struct ConnectServerAction{
    std::uint32_t host;
    std::uint16_t port;
    std::string nickname;
};
struct RefreshLobbyAction{

};
struct CreateRoomAction{
    std::string room_name;
    std::uint8_t max_players;
    std::uint8_t difficulty;

};
struct JoinRoomAction{
    std::uint32_t room_id;
    bool as_spectator;
};
struct SendChatAction{
    std::string text;
};
struct ExitToMenuAction{

};

using UiAction = std::variant<NoAction, StartLocalAction, ConnectServerAction, RefreshLobbyAction, CreateRoomAction,
                              CreateRoomAction, JoinRoomAction, SendChatAction, ExitToMenuAction>;
}//client::app_ui

