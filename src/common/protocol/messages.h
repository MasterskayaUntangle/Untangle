#pragma once

#include <cstdint>
#include <string>
#include <variant>
#include <vector>

#include "common/game/edge.h"
#include "common/game/node.h"
#include "common/math/point2d.h"
#include "common/protocol/packet_types.h"

namespace common::protocol {

// ==================== CLIENT -> SERVER (INTENTS) ====================

/**
 * @brief Handshake message sent by the client immediately after establishing a TCP connection.
 */
struct AuthHelloMsg {
    static constexpr PacketType kType = PacketType::AuthHello;

    std::string nickname;          ///< Desired player display name.
    uint32_t protocol_version{1};  ///< Client protocol version for compatibility checks.

    bool operator==(const AuthHelloMsg&) const = default;
};

/**
 * @brief Client request to retrieve the current list of active rooms in the lobby.
 */
struct RequestLobbyMsg {
    static constexpr PacketType kType = PacketType::RequestLobby;

    bool operator==(const RequestLobbyMsg&) const = default;
};

/**
 * @brief Client intent to create a new multiplayer game room.
 */
struct CreateRoomMsg {
    static constexpr PacketType kType = PacketType::CreateRoom;

    std::string room_name;    ///< Human-readable title of the room.
    uint32_t difficulty{1};   ///< Level difficulty index passed to LevelGenerator.
    uint32_t max_players{4};  ///< Maximum number of active players allowed in the room.

    bool operator==(const CreateRoomMsg&) const = default;
};

/**
 * @brief Client intent to enter an existing room as an active player or a spectator.
 */
struct JoinRoomMsg {
    static constexpr PacketType kType = PacketType::JoinRoom;

    uint32_t room_id{0};       ///< Target room identifier.
    bool as_spectator{false};  ///< True to join in read-only spectator mode, false to play.

    bool operator==(const JoinRoomMsg&) const = default;
};

/**
 * @brief Client intent to leave the current game room and return to the lobby.
 */
struct LeaveRoomMsg {
    static constexpr PacketType kType = PacketType::LeaveRoom;

    bool operator==(const LeaveRoomMsg&) const = default;
};

/**
 * @brief Client intent to lock and grab a specific graph vertex for dragging.
 */
struct SelectNodeMsg {
    static constexpr PacketType kType = PacketType::SelectNode;

    uint32_t node_id{0};  ///< Identifier of the vertex to lock.

    bool operator==(const SelectNodeMsg&) const = default;
};

/**
 * @brief Client intent to move a locked graph vertex to new world coordinates.
 */
struct MoveNodeMsg {
    static constexpr PacketType kType = PacketType::MoveNode;

    uint32_t node_id{0};              ///< Identifier of the dragged vertex.
    common::math::Point2D new_pos{};  ///< Target position in world space [0..10000].

    bool operator==(const MoveNodeMsg&) const = default;
};

/**
 * @brief Client intent to release the lock on a previously grabbed graph vertex.
 */
struct ReleaseNodeMsg {
    static constexpr PacketType kType = PacketType::ReleaseNode;

    uint32_t node_id{0};  ///< Identifier of the vertex to unlock.

    bool operator==(const ReleaseNodeMsg&) const = default;
};

/**
 * @brief Client intent to post a text message to the current room's chat.
 */
struct ChatMessageMsg {
    static constexpr PacketType kType = PacketType::ChatMessage;

    std::string text;  ///< UTF-8 message payload.

    bool operator==(const ChatMessageMsg&) const = default;
};

// ==================== SERVER -> CLIENT (EVENTS & SNAPSHOTS) ====================

/**
 * @brief Server confirmation sent in response to a valid AuthHelloMsg handshake.
 */
struct WelcomeMsg {
    static constexpr PacketType kType = PacketType::Welcome;

    uint32_t session_id{0};      ///< Unique session identifier assigned by the server.
    std::string server_message;  ///< Welcome banner or MOTD string.

    bool operator==(const WelcomeMsg&) const = default;
};

/**
 * @brief Summary metadata describing a single room in the lobby browser.
 */
struct RoomInfoDto {
    uint32_t room_id{0};           ///< Unique room identifier.
    std::string room_name;         ///< Display title of the room.
    uint32_t difficulty{1};        ///< Level difficulty index.
    uint32_t players_count{0};     ///< Current number of active players.
    uint32_t max_players{4};       ///< Maximum allowed active players.
    uint32_t spectators_count{0};  ///< Current number of connected spectators.
    bool is_solved{false};         ///< True if the puzzle in this room has already been solved.

    bool operator==(const RoomInfoDto&) const = default;
};

/**
 * @brief Server snapshot containing all currently available rooms in the lobby.
 */
struct LobbySnapshotMsg {
    static constexpr PacketType kType = PacketType::LobbySnapshot;

    std::vector<RoomInfoDto> rooms;  ///< List of active rooms.

    bool operator==(const LobbySnapshotMsg&) const = default;
};

/**
 * @brief Server confirmation sent when the client successfully joins a game room.
 */
struct RoomJoinedMsg {
    static constexpr PacketType kType = PacketType::RoomJoined;

    uint32_t room_id{0};                       ///< Joined room identifier.
    uint32_t assigned_color_rgba{0xFFFFFFFF};  ///< RGBA color assigned to the player's cursor and locks.
    bool is_spectator{false};                  ///< True if joined in read-only spectator mode.

    bool operator==(const RoomJoinedMsg&) const = default;
};

/**
 * @brief Real-time cursor position and visual metadata of a room participant.
 */
struct PlayerCursorDto {
    uint32_t session_id{0};            ///< Participant session identifier.
    std::string nickname;              ///< Participant display name.
    common::math::Point2D position{};  ///< Current cursor position in world space [0..10000].
    uint32_t color_rgba{0xFFFFFFFF};   ///< RGBA cursor color.

    bool operator==(const PlayerCursorDto&) const = default;
};

/**
 * @brief Authoritative state snapshot of a game room broadcast at 30 FPS.
 */
struct GameStateSnapshotMsg {
    static constexpr PacketType kType = PacketType::GameStateSnapshot;

    uint32_t room_id{0};                    ///< Source room identifier.
    std::vector<common::game::Node> nodes;  ///< Current positions and lock states of all vertices.
    std::vector<common::game::Edge> edges;  ///< Current edges and their intersection flags.
    std::vector<PlayerCursorDto> cursors;   ///< Active cursors of players in the room.
    double elapsed_seconds{0.0};            ///< Elapsed match duration in seconds.
    uint32_t intersections_count{0};        ///< Total number of currently intersecting edge pairs.
    uint32_t players_count{0};              ///< Number of active players in the room.
    uint32_t spectators_count{0};           ///< Number of spectators in the room.
    bool is_solved{false};                  ///< True once intersections_count reaches zero.

    bool operator==(const GameStateSnapshotMsg&) const = default;
};

/**
 * @brief Server broadcast delivering a chat message to all participants in a room.
 */
struct ChatBroadcastMsg {
    static constexpr PacketType kType = PacketType::ChatBroadcast;

    uint32_t sender_session_id{0};  ///< Session ID of the message author.
    std::string sender_nickname;    ///< Display name of the message author.
    std::string text;               ///< UTF-8 message content.

    bool operator==(const ChatBroadcastMsg&) const = default;
};

/**
 * @brief Server or local transport error notification (e.g., 501 Not Implemented, 503 Service Unavailable).
 */
struct ErrorNoticeMsg {
    static constexpr PacketType kType = PacketType::ErrorNotice;

    uint32_t error_code{0};  ///< Numeric status/error code (e.g., 403, 409, 501, 503).
    std::string message;     ///< Human-readable error description.

    bool operator==(const ErrorNoticeMsg&) const = default;
};

// ==================== VARIANT UNION & TYPE MAPPING ====================

/**
 * @brief Strictly valid type-safe variant holding any protocol message.
 *        Use std::optional<AnyPacket> where the absence of a packet is possible.
 */
using AnyPacket = std::variant<AuthHelloMsg,
                               RequestLobbyMsg,
                               CreateRoomMsg,
                               JoinRoomMsg,
                               LeaveRoomMsg,
                               SelectNodeMsg,
                               MoveNodeMsg,
                               ReleaseNodeMsg,
                               ChatMessageMsg,
                               WelcomeMsg,
                               LobbySnapshotMsg,
                               RoomJoinedMsg,
                               GameStateSnapshotMsg,
                               ChatBroadcastMsg,
                               ErrorNoticeMsg>;

/**
 * @brief Resolves the corresponding PacketType wire identifier for a given AnyPacket instance.
 * @param packet Variant holding a concrete protocol message.
 * @return Matching PacketType enum value.
 */
[[nodiscard]] constexpr PacketType getPacketType(const AnyPacket& packet) noexcept {
    return std::visit(
        [](const auto& msg) constexpr noexcept -> PacketType {
            return msg.kType;
        },
        packet);
}

}  // namespace common::protocol
