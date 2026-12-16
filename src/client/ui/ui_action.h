#pragma once

#include <cstdint>
#include <string>
#include <variant>

namespace client::app_ui {

struct NoAction {};

struct StartLocalAction {
    static constexpr std::uint32_t NoLevelIndex = 0;

    std::uint32_t level_index{NoLevelIndex};
};

struct ConnectServerAction {
    static constexpr std::uint16_t DefaultPort = 8080;

    std::string host;
    std::uint16_t port{DefaultPort};

    std::string nickname;
};

struct RefreshLobbyAction {};

enum class Difficulty : std::uint8_t { Easy = 1, Medium = 2, Hard = 3 };
struct CreateRoomAction {
    static constexpr std::uint8_t DefaultMaxPlayers = 4;

    std::string room_name;
    Difficulty difficulty{Difficulty::Easy};
    std::uint8_t max_players{DefaultMaxPlayers};
};

struct JoinRoomAction {
    static constexpr std::uint32_t NoRoom = 0;

    std::uint32_t room_id{NoRoom};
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
