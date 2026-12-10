#pragma once

#include <atomic>
// #include <boost/asio.hpp>
#include <cstdint>
#include <memory>
#include <mutex>
#include <unordered_map>

#include "common/protocol/serializer.h"  // IPacketSerializer

// namespace net = boost::asio;

class TcpSession;  // fwd decl

class TcpServer {
public:
    void start();
    void stop();
    void removeSession(std::uint32_t /*session_id*/);

private:
    void doAccept();

private:
    // net::io_context& io_context_;
    // net::tcp::acceptor acceptor_;
    std::atomic<std::uint32_t> next_session_id_{0};
    std::shared_ptr<common::protocol::IPacketSerializer> serializer_;
    std::mutex sessions_mutex_;
    std::unordered_map<std::uint32_t, std::shared_ptr<TcpSession>> sessions_;
};
