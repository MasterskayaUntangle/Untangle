#pragma once

#include <array>
#include <atomic>
#include <boost/asio.hpp>
#include <cstdint>
#include <deque>
#include <memory>
#include <mutex>
#include <queue>
#include <string>
#include <thread>
#include <utility>
#include <vector>

#include "common/protocol/frame_codec.h"
#include "common/protocol/serializer.h"
#include "network_client.h"

namespace client::network {

namespace asio = boost::asio;
using tcp = asio::ip::tcp;
class TcpClient : public INetworkClient {
public:
    explicit TcpClient(std::shared_ptr<IPacketSerializer> serializer) : serializer_(std::move(serializer)) {}
    ~TcpClient() override;

    void connect(const std::string& host, const std::uint16_t port) override;
    void disconnect() override;
    bool isConnected() const override;
    void sendPacket(const AnyPacket& packet) override;

    /// @brief Отправляет пакеты к основному потоку приложений
    /// @return Возвращает вектор пакетов
    std::vector<AnyPacket> pollPackets() override;

private:
    std::shared_ptr<IPacketSerializer> serializer_;
    asio::io_context io_context_;
    asio::executor_work_guard<asio::io_context::executor_type> work_guard_{io_context_.get_executor()};
    std::jthread net_thread_;
    tcp::socket socket_{io_context_};
    std::atomic<bool> is_connected_ = false;
    FrameCodec codec_;  // Кодирование сетевых кадров
    std::mutex incoming_mutex_;
    std::queue<AnyPacket> incoming_packets_;             // Хранение полученных пакетов
    std::deque<std::vector<std::uint8_t>> write_queue_;  // Хранение байтов для отправки
    std::array<std::uint8_t, 4096> read_buffer_{};

    void doRead();
    void doWrite();
};

}  // namespace client::network
