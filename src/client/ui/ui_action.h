#pragma once
#include <variant>

namespace client::app_ui {
struct NoAction{

};
struct StartLocalAction{

};
struct ConnectServerAction{

};
struct RefreshLobbyAction{

};
struct CreateRoomAction{

};
struct JoinRoomAction{

};
struct SendChatAction{

};
struct ExitToMenuAction{

};

using UiAction = std::variant<NoAction, StartLocalAction, ConnectServerAction, RefreshLobbyAction, CreateRoomAction,
                              CreateRoomAction, JoinRoomAction, SendChatAction, ExitToMenuAction>;
}//client::app_ui

