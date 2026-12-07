#pragma once

#include <cstdint>
#include <span>
#include <stdexcept>
#include <string>
#include <vector>

#include "packet_types.h"
#include "messages.h"

namespace common::protocol {

class SerializationError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class IPacketSerializer {
public:
    virtual ~IPacketSerializer() = default;

    virtual std::vector<std::uint8_t> serialize(const AnyPacket& packet) = 0;
    virtual AnyPacket deserialize(PacketType type, std::span<const std::uint8_t> payload) = 0;
};

class CborSerializer : public IPacketSerializer {
public:
    std::vector<std::uint8_t> serialize(const AnyPacket& packet) override;
    AnyPacket deserialize(PacketType type, std::span<const std::uint8_t> payload) override;

    std::string toDebugJsonString(PacketType type, std::span<const std::uint8_t> payload);
};

}  // namespace common::protocol
