#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "common/protocol/messages.h"  // AnyPacket

namespace client::network {

class INetworkClient {
public:
    virtual ~INetworkClient() = default;

    virtual void connect(const std::string& host, const std::uint16_t port) = 0;
    virtual void disconnect() = 0;
    virtual bool isConnected() const = 0;
    virtual void sendPacket(const common::protocol::AnyPacket& packet) = 0;
    virtual std::vector<common::protocol::AnyPacket> pollPackets() = 0;
};

}  // namespace client::network
