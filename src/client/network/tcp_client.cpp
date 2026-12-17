#include "client/network/tcp_client.h"

#include <boost/asio/buffer.hpp>
#include <boost/asio/connect.hpp>  // net::async_connect
#include <boost/asio/read.hpp>     // net::async_read
#include <boost/system/detail/error_code.hpp>
#include <cstddef>
#include <mutex>  // std::lock_guard
#include <span>
#include <string>  // std::to_string
#include <tuple>
#include <utility>  // std::ignore, std::move

#include "common/logging/logger.h"

namespace client::network {

TcpClient::TcpClient(std::shared_ptr<common::protocol::IPacketSerializer> serializer) :
    serializer_(std::move(serializer)), ioc_(), socket_(ioc_), net_thread_([this] {
        this->ioc_.run();
    }),
    work_guard_(net::make_work_guard(ioc_)) {}

TcpClient::~TcpClient() {
    if (isConnected()) {
        disconnect();
    }
    work_guard_.reset();
    sys::error_code ec;
    std::ignore = socket_.close(ec);
    ioc_.stop();
}

// Public API
void TcpClient::connect(const std::string& host, const std::uint16_t port) {
    tcp::resolver r{ioc_};
    auto handler = [this](const sys::error_code& ec, tcp::resolver::results_type results) {
        onResolve(ec, std::move(results));
    };
    r.async_resolve(host, std::to_string(port), std::move(handler));
}
void TcpClient::disconnect() {
    sys::error_code ec;

    if (socket_.is_open()) {
        socket_.shutdown(tcp::socket::shutdown_both, ec);
        if (ec) {
            LOG_WARN("shutdown failed: {}", ec.message());
        }
        socket_.close(ec);
        if (ec) {
            LOG_WARN("close failed: {}", ec.message());
        }
    }
    is_connected_ = false;
}
bool TcpClient::isConnected() const {
    return is_connected_;
}
void TcpClient::sendPacket(const common::protocol::AnyPacket& /*packet*/) {}
std::vector<common::protocol::AnyPacket> TcpClient::pollPackets() {
    return {};
}

// Internal Helpers
void TcpClient::onResolve(const sys::error_code& ec, tcp::resolver::results_type results) {
    if (ec) {
        incoming_packets_.emplace(common::protocol::ErrorNoticeMsg{503, "Failed to connect server"});
        return;
    }
    auto handler = [this](const sys::error_code& ec, const tcp::endpoint& endpoint) {
        onConnect(ec, endpoint);
    };
    net::async_connect(socket_, std::move(results), std::move(handler));
}

void TcpClient::onConnect(const sys::error_code& ec, const tcp::endpoint&) {
    if (ec) {
        incoming_packets_.emplace(common::protocol::ErrorNoticeMsg{503, "Failed to connect server"});
        return;
    }
    is_connected_ = true;
    doRead();
}

void TcpClient::doRead() {
    auto handler = [this](const sys::error_code& ec, std::size_t nbytes) {
        onRead(ec, nbytes);
    };
    socket_.async_read_some(net::buffer(read_buf_), std::move(handler));
}
void TcpClient::onRead(const sys::error_code& ec, std::size_t nbytes) {
    if (ec || nbytes == 0) {
        is_connected_ = false;
        return;
    }
    codec_.feed(std::span<const std::uint8_t>(read_buf_).first(nbytes));
    while (auto frame = codec_.tryPopFrame()) {
        auto packet = serializer_->deserialize(frame->type, frame->payload);
        {
            std::lock_guard lock{incoming_mutex_};  // CTAD, C++17
            incoming_packets_.emplace(std::move(packet));
        }
    }
    doRead();
}

void TcpClient::doWrite() {}

}  // namespace client::network
