#pragma once

#include <boost/asio/ip/tcp.hpp>
#include <cstdint>  // std::uint*_t
#include <deque>
#include <memory>  // std::shared_ptr
#include <string>
#include <utility>  // std::move
#include <vector>

#include "common/protocol/frame_codec.h"  // FrameCodec
#include "common/protocol/messages.h"     // AnyPacket
#include "common/protocol/serializer.h"   // IPacketSerializer

namespace net = boost::asio;
using tcp = net::ip::tcp;

class TcpServer;

class TcpSession : public std::enable_shared_from_this<TcpSession> {
public:
    TcpSession(tcp::socket socket, TcpServer& server) : socket_(std::move(socket)), server_(server) {}

    void start();
    void close();
    void sendPacket(const common::protocol::AnyPacket& /*packet*/);
    void sendRawFrame(std::shared_ptr<const std::vector<std::uint8_t>> /*raw_frame*/);

private:
    void doRead();
    void doWrite();
    void handlePacket(const common::protocol::AnyPacket& /*packet*/);

private:
    std::uint32_t session_id_{0};
    std::string nickname_;
    bool is_authenticated_{false};
    tcp::socket socket_;
    TcpServer& server_;
    common::protocol::FrameCodec codec_;
    std::shared_ptr<common::protocol::IPacketSerializer> serializer_;
    std::deque<std::shared_ptr<const std::vector<std::uint8_t>>> write_queue_;
};
