#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace client::network {

class INetworkClient {
public:
    virtual ~INetworkClient() = default;

    virtual void connect(const std::string& host, const std::uint16_t port) = 0;
    virtual void disconnect() = 0;
    virtual bool isConnected() const = 0;
    virtual void sendPacket(const AnyPacket& packet) = 0;
    virtual std::vector<AnyPacket> pollPackets() = 0;
};

}  // namespace client::network
