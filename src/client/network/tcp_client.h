#pragma once

#include <array>
#include <atomic>
#include <boost/asio/executor_work_guard.hpp>  // net::executor_work_guard
#include <boost/asio/io_context.hpp>           // net::io_context
#include <boost/asio/ip/tcp.hpp>               // tcp::socket
#include <boost/system.hpp>                    // sys::error_code
#include <boost/system/detail/error_code.hpp>
#include <cstddef>  // std::size_t
#include <cstdint>  // std::uint*_t
#include <deque>
#include <memory>  // std::shared_ptr
#include <mutex>
#include <queue>
#include <string>
#include <thread>  // std::jthread
#include <vector>

#include "common/protocol/frame_codec.h"  // common::protocol::FrameCodec
#include "common/protocol/messages.h"     // common::protocol::AnyPacket
#include "common/protocol/serializer.h"   // common::protocol::IPacketSerializer
#include "network_client.h"               // client::network::INetworkClient

namespace client::network {

namespace net = boost::asio;
using tcp = net::ip::tcp;
namespace sys = boost::system;

class TcpClient : public INetworkClient {
    static constexpr std::size_t kKiB = 1024;
    static constexpr std::size_t kReadBufSize = 8 * kKiB;  // arbitrary

public:
    explicit TcpClient(std::shared_ptr<common::protocol::IPacketSerializer> serializer);

    ~TcpClient() override;

    /// @name Public API
    /// @{
    void connect(const std::string& host, const std::uint16_t port) override;
    void disconnect() override;
    bool isConnected() const override;
    void sendPacket(const common::protocol::AnyPacket& packet) override;
    std::vector<common::protocol::AnyPacket> pollPackets() override;
    /// @}

private:
    /// @name Internal Helpers
    /// @{
    void doRead();
    void doWrite();
    void doDisconnect();
    void resetState();
    /// @}

    /// @name Asio completion handlers
    /// @{
    void onResolve(const sys::error_code& ec, tcp::resolver::results_type results);
    void onConnect(const sys::error_code& ec, const tcp::endpoint& endpoint);
    void onRead(const sys::error_code& ec, std::size_t nbytes);
    void onWrite(const sys::error_code& ec, std::size_t nbytes);
    /// @}

private:
    /// @name Data members
    /// @{
    std::shared_ptr<common::protocol::IPacketSerializer> serializer_;
    std::atomic<bool> is_connected_ = false;
    std::array<std::uint8_t, kReadBufSize> read_buf_;
    common::protocol::FrameCodec codec_;
    std::mutex incoming_mutex_;
    std::queue<common::protocol::AnyPacket> incoming_packets_;
    bool writing_ = false;  // io_context thread only
    std::deque<std::vector<std::uint8_t>> write_queue_;
    // --- order matters: destroyed first (reverse order)
    net::io_context ioc_;
    tcp::socket socket_;
    net::executor_work_guard<net::io_context::executor_type> work_guard_;
    std::jthread net_thread_;  // ~jthread() implicitly joins net_thread_
    // ---
    /// @}
};

}  // namespace client::network
