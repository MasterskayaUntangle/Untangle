#include "tcp_client.h"

#include <exception>
#include <span>
#include <stdexcept>
#include <utility>

#include "common/logging/logger.h"

namespace client::network {

using common::protocol::AnyPacket;
using common::protocol::ErrorNoticeMsg;

TcpClient::TcpClient(std::shared_ptr<common::protocol::IPacketSerializer> serializer) :
    serializer_(std::move(serializer)),
    work_guard_(net::make_work_guard(ioc_)),
    net_thread_([this] {
        try {
            ioc_.run();
        } catch (const std::exception& e) {
            is_connected_ = false;
            LOG_ERROR("TCP worker: {}", e.what());
        }
    }) {
    if (!serializer_) {
        work_guard_.reset();
        throw std::invalid_argument("TcpClient requires a serializer");
    }
}

TcpClient::~TcpClient() {
    disconnect();
    work_guard_.reset();
}

void TcpClient::connect(const std::string& host, const std::uint16_t port) {
    net::post(ioc_, [this, host, port] {
        doDisconnect();
        auto connection = std::make_shared<Connection>(ioc_);
        connection_ = connection;
        connection->codec.clear();
        connection->resolver.async_resolve(
            host,
            std::to_string(port),
            [this, connection](const sys::error_code& ec, tcp::resolver::results_type results) {
                onResolve(connection, ec, std::move(results));
            });
    });
}

void TcpClient::disconnect() {
    is_connected_ = false;
    net::post(ioc_, [this] {
        doDisconnect();
    });
}

bool TcpClient::isConnected() const {
    return is_connected_.load();
}

void TcpClient::sendPacket(const AnyPacket& packet) {
    net::post(ioc_, [this, packet] {
        auto connection = connection_;
        if (!connection || !isConnected()) {
            LOG_WARN("sendPacket: not connected");
            return;
        }
        try {
            auto payload = serializer_->serialize(packet);
            auto frame = connection->codec.encode(common::protocol::getPacketType(packet), payload);
            connection->write_queue.push_back(std::move(frame));
            doWrite(connection);
        } catch (const std::exception& e) {
            failConnection(connection, "Ошибка отправки сетевого пакета", e.what());
        }
    });
}

std::vector<AnyPacket> TcpClient::pollPackets() {
    std::queue<AnyPacket> queue;
    {
        std::lock_guard lock{incoming_mutex_};
        std::swap(queue, incoming_packets_);
    }

    std::vector<AnyPacket> packets;
    packets.reserve(queue.size());
    while (!queue.empty()) {
        packets.push_back(std::move(queue.front()));
        queue.pop();
    }
    return packets;
}

void TcpClient::onResolve(const ConnectionPtr& connection,
                          const sys::error_code& ec,
                          tcp::resolver::results_type results) {
    // Обработчики отменённых операций не должны затрагивать новое соединение.
    if (connection != connection_) {
        return;
    }
    if (ec) {
        failConnection(connection, "Не удалось подключиться к серверу", ec.message());
        return;
    }
    auto handler = [this, connection](const sys::error_code& error, const tcp::endpoint&) {
        onConnect(connection, error);
    };
    net::async_connect(connection->socket, results, std::move(handler));
}

void TcpClient::onConnect(const ConnectionPtr& connection, const sys::error_code& ec) {
    if (connection != connection_) {
        return;
    }
    if (ec) {
        failConnection(connection, "Не удалось подключиться к серверу", ec.message());
        return;
    }
    is_connected_ = true;
    doRead(connection);
}

void TcpClient::doRead(const ConnectionPtr& connection) {
    auto handler = [this, connection](const sys::error_code& ec, std::size_t nbytes) {
        onRead(connection, ec, nbytes);
    };
    connection->socket.async_read_some(net::buffer(connection->read_buf), std::move(handler));
}

void TcpClient::onRead(const ConnectionPtr& connection, const sys::error_code& ec, std::size_t nbytes) {
    if (connection != connection_ || !isConnected()) {
        return;
    }
    if (ec || nbytes == 0) {
        failConnection(connection, "Соединение с сервером потеряно", ec ? ec.message() : "zero bytes received");
        return;
    }

    try {
        connection->codec.feed(std::span<const std::uint8_t>(connection->read_buf).first(nbytes));
        // FrameView::payload используется до следующего feed() или clear().
        while (auto frame = connection->codec.tryPopFrame()) {
            auto packet = serializer_->deserialize(frame->type, frame->payload);
            std::lock_guard lock{incoming_mutex_};
            incoming_packets_.push(std::move(packet));
        }
    } catch (const std::exception& e) {
        failConnection(connection, "Ошибка обработки сетевого пакета", e.what());
        return;
    }

    if (connection == connection_ && isConnected()) {
        doRead(connection);
    }
}

void TcpClient::doWrite(const ConnectionPtr& connection) {
    if (connection != connection_ || !isConnected() || connection->writing || connection->write_queue.empty()) {
        return;
    }
    connection->writing = true;
    auto handler = [this, connection](const sys::error_code& ec, std::size_t) {
        onWrite(connection, ec);
    };
    net::async_write(connection->socket, net::buffer(connection->write_queue.front()), std::move(handler));
}

void TcpClient::onWrite(const ConnectionPtr& connection, const sys::error_code& ec) {
    connection->writing = false;
    if (connection != connection_ || !isConnected()) {
        return;
    }
    if (ec) {
        failConnection(connection, "Соединение с сервером потеряно", ec.message());
        return;
    }
    connection->write_queue.pop_front();
    doWrite(connection);
}

void TcpClient::doDisconnect() {
    is_connected_ = false;
    auto connection = std::exchange(connection_, {});
    if (!connection) {
        return;
    }

    // Сбросить недочитанный кадр. Буферы незавершённых async_write остаются
    // живы благодаря shared_ptr в обработчиках до их завершения.
    connection->codec.clear();
    connection->resolver.cancel();
    sys::error_code ec;
    connection->socket.close(ec);
    if (ec) {
        LOG_WARN("TCP close failed: {}", ec.message());
    }
}

void TcpClient::failConnection(const ConnectionPtr& connection, const char* message, const std::string& detail) {
    if (connection != connection_) {
        return;
    }
    LOG_ERROR("{}: {}", message, detail);
    doDisconnect();
    std::lock_guard lock{incoming_mutex_};
    incoming_packets_.push(ErrorNoticeMsg{503, message});
}

}  // namespace client::network
