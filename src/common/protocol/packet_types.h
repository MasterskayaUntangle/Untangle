#pragma once

#include <cstdint>

namespace common::protocol {

/**
 * @brief Wire-level packet type identifiers transmitted in the 5-byte frame header.
 *
 * Identifier ranges:
 * - [1..99]: Client-to-server intent packets.
 * - [100..199]: Server-to-client event and state snapshot packets.
 */
enum class PacketType : uint8_t {
    // Client -> Server (Intents)
    AuthHello = 1,
    RequestLobby = 2,
    CreateRoom = 3,
    JoinRoom = 4,
    LeaveRoom = 5,
    SelectNode = 6,
    MoveNode = 7,
    ReleaseNode = 8,
    ChatMessage = 9,

    // Server -> Client (Events & Snapshots)
    Welcome = 100,
    LobbySnapshot = 101,
    RoomJoined = 102,
    GameStateSnapshot = 103,
    ChatBroadcast = 104,
    ErrorNotice = 105
};

/**
 * @brief Checks whether a packet type is a valid client-to-server intent.
 * @param type Packet type identifier read from the network frame.
 * @return True if the packet belongs to the client intent range [1..99].
 */
[[nodiscard]] constexpr bool isClientPacket(PacketType type) noexcept {
    const auto raw = static_cast<uint8_t>(type);
    return raw >= 1 && raw < 100;
}

/**
 * @brief Checks whether a packet type is a valid server-to-client event or snapshot.
 * @param type Packet type identifier read from the network frame.
 * @return True if the packet belongs to the server event range [100..199].
 */
[[nodiscard]] constexpr bool isServerPacket(PacketType type) noexcept {
    const auto raw = static_cast<uint8_t>(type);
    return raw >= 100 && raw < 200;
}

}  // namespace common::protocol
