#pragma once

#include <cstdint>
#include <limits>
#include <nlohmann/json.hpp>
#include <optional>
#include <stdexcept>

#include "common/protocol/messages.h"

namespace common::protocol::detail {

/// Reject negative, fractional and overflowing values before conversion to uint32_t.
inline std::uint32_t readUint32(const nlohmann::json& value) {
    if (!value.is_number_unsigned() || value.get<std::uint64_t>() > std::numeric_limits<std::uint32_t>::max()) {
        throw std::invalid_argument("Expected a CBOR unsigned 32-bit integer");
    }
    return value.get<std::uint32_t>();
}

}  // namespace common::protocol::detail

namespace common::math {

/// Encode a point as [x, y].
inline void to_json(nlohmann::json& j, const Point2D& point) {
    j = nlohmann::json::array({point.x, point.y});
}

/// Decode exactly two unsigned coordinates.
inline void from_json(const nlohmann::json& j, Point2D& point) {
    if (!j.is_array() || j.size() != 2) {
        throw std::invalid_argument("Point2D must be [x, y]");
    }
    point = {protocol::detail::readUint32(j.at(0)), protocol::detail::readUint32(j.at(1))};
}

}  // namespace common::math

namespace common::game {

/// Encode a node as [id, x, y, radius, locked_by]. A free node has a null owner.
inline void to_json(nlohmann::json& j, const Node& node) {
    j = nlohmann::json::array({node.id, node.position.x, node.position.y, node.radius, nullptr});
    if (node.locked_by.has_value()) {
        j.at(4) = *node.locked_by;
    }
}

/// Decode a node, preserving the difference between a null owner and owner ID zero.
inline void from_json(const nlohmann::json& j, Node& node) {
    using protocol::detail::readUint32;
    if (!j.is_array() || j.size() != 5) {
        throw std::invalid_argument("Node must be [id, x, y, radius, locked_by]");
    }
    Node decoded{readUint32(j.at(0)), {readUint32(j.at(1)), readUint32(j.at(2))}, readUint32(j.at(3)), std::nullopt};
    if (!j.at(4).is_null()) {
        decoded.locked_by = readUint32(j.at(4));
    }
    node = decoded;
}

/// Encode an edge as [id, from_node_id, to_node_id, is_intersecting].
inline void to_json(nlohmann::json& j, const Edge& edge) {
    j = nlohmann::json::array({edge.id, edge.from_node_id, edge.to_node_id, edge.is_intersecting});
}

/// Decode exactly three unsigned IDs and a boolean intersection flag.
inline void from_json(const nlohmann::json& j, Edge& edge) {
    using protocol::detail::readUint32;
    if (!j.is_array() || j.size() != 4) {
        throw std::invalid_argument("Edge must be [id, from_node_id, to_node_id, is_intersecting]");
    }
    edge = {readUint32(j.at(0)), readUint32(j.at(1)), readUint32(j.at(2)), j.at(3).get<bool>()};
}

}  // namespace common::game

namespace common::protocol {

/// @name Named CBOR fields of nested DTOs and packet bodies.
/// The frame header carries the packet type. Each listed field is required.
/// @{
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(RoomInfoDto,
                                   room_id,
                                   room_name,
                                   difficulty,
                                   players_count,
                                   max_players,
                                   spectators_count,
                                   is_solved)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(PlayerCursorDto, session_id, nickname, position, color_rgba)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(AuthHelloMsg, nickname, protocol_version)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(CreateRoomMsg, room_name, difficulty, max_players)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(JoinRoomMsg, room_id, as_spectator)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(SelectNodeMsg, node_id)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(MoveNodeMsg, node_id, new_pos)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ReleaseNodeMsg, node_id)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ChatMessageMsg, text)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(WelcomeMsg, session_id, server_message)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(LobbySnapshotMsg, rooms)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(RoomJoinedMsg, room_id, assigned_color_rgba, is_spectator)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(GameStateSnapshotMsg,
                                   room_id,
                                   nodes,
                                   edges,
                                   cursors,
                                   elapsed_seconds,
                                   intersections_count,
                                   players_count,
                                   spectators_count,
                                   is_solved)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ChatBroadcastMsg, sender_session_id, sender_nickname, text)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(ErrorNoticeMsg, error_code, message)
/// @}

/// Encode a lobby request as an empty map.
inline void to_json(nlohmann::json& j, const RequestLobbyMsg&) {
    j = nlohmann::json::object();
}

/// Reject unrelated payloads for a lobby request.
inline void from_json(const nlohmann::json& j, RequestLobbyMsg&) {
    if (!j.is_object() || !j.empty()) {
        throw std::invalid_argument("RequestLobby requires an empty map");
    }
}

/// Encode a leave-room request as an empty map.
inline void to_json(nlohmann::json& j, const LeaveRoomMsg&) {
    j = nlohmann::json::object();
}

/// Reject unrelated payloads for a leave-room request.
inline void from_json(const nlohmann::json& j, LeaveRoomMsg&) {
    if (!j.is_object() || !j.empty()) {
        throw std::invalid_argument("LeaveRoom requires an empty map");
    }
}

}  // namespace common::protocol
