#include "client/network/tcp_client.h"

#include <boost/asio/buffer.hpp>               // net::buffer
#include <boost/asio/connect.hpp>              // net::async_connect
#include <boost/asio/post.hpp>                 // net::post
#include <boost/asio/write.hpp>                // net::async_write
#include <boost/system/detail/error_code.hpp>  // sys::error_code
#include <cassert>
#include <cstddef>    // std::size_t
#include <exception>  // std::exception
#include <memory>     // std::make_shared
#include <mutex>      // std::lock_guard
#include <span>
#include <string>   // std::to_string
#include <utility>  // std::move
#include <vector>

#include "common/logging/logger.h"     // LOG_*
#include "common/protocol/messages.h"  // common::protocol::AnyPacket,
                                       // common::protocol::getPacketType

namespace client::network {

TcpClient::TcpClient(std::shared_ptr<common::protocol::IPacketSerializer> serializer) :
    serializer_(std::move(serializer)), ioc_(), socket_(ioc_), work_guard_(net::make_work_guard(ioc_)),
    net_thread_([this] {
        try {
            ioc_.run();
        } catch (const std::exception& e) {
            LOG_ERROR("ioc_.run: {}", e.what());
        }
    }) {}

TcpClient::~TcpClient() {
    disconnect();
    work_guard_.reset();
}

// Public API
void TcpClient::connect(const std::string& host, const std::uint16_t port) {
    auto r = std::make_shared<tcp::resolver>(ioc_);
    auto handler = [this, r](const sys::error_code& ec, tcp::resolver::results_type results) {
        onResolve(ec, std::move(results));
    };
    r->async_resolve(host, std::to_string(port), std::move(handler));
}

void TcpClient::disconnect() {
    is_connected_ = false;  // blocks new sends until doDisconnect() runs on worker
    net::post(ioc_, [this] {
        doDisconnect();
    });
}

bool TcpClient::isConnected() const {
    return is_connected_;
}

void TcpClient::sendPacket(const common::protocol::AnyPacket& packet) {
    net::post(ioc_, [this, packet]() {
        if (!isConnected()) {
            LOG_WARN("sendPacket: not connected");
            return;
        }
        auto payload = serializer_->serialize(packet);
        auto frame = codec_.encode(common::protocol::getPacketType(packet), payload);
        write_queue_.push_back(std::move(frame));
        doWrite();
    });
}

std::vector<common::protocol::AnyPacket> TcpClient::pollPackets() {
    std::vector<common::protocol::AnyPacket> v;
    {
        std::lock_guard lock{incoming_mutex_};
        v.reserve(incoming_packets_.size());
        while (!incoming_packets_.empty()) {
            v.push_back(std::move(incoming_packets_.front()));
            incoming_packets_.pop();
        }
        assert(incoming_packets_.size() == 0);
    }
    return v;
}

// Asio completion handlers (run on the io_context thread)
void TcpClient::onResolve(const sys::error_code& ec, tcp::resolver::results_type results) {
    if (ec) {
        LOG_ERROR("resolve failed: {}", ec.message());
        {
            std::lock_guard lock{incoming_mutex_};
            incoming_packets_.emplace(common::protocol::ErrorNoticeMsg{503, "Failed to connect server"});
        }
        return;
    }
    auto handler = [this](const sys::error_code& ec, const tcp::endpoint& endpoint) {
        onConnect(ec, endpoint);
    };
    net::async_connect(socket_, std::move(results), std::move(handler));
}

void TcpClient::onConnect(const sys::error_code& ec, const tcp::endpoint&) {
    if (ec) {
        LOG_ERROR("connect failed: {}", ec.message());
        {
            std::lock_guard lock{incoming_mutex_};
            incoming_packets_.emplace(common::protocol::ErrorNoticeMsg{503, "Failed to connect server"});
        }
        disconnect();
        return;
    }
    is_connected_ = true;
    doRead();
}

void TcpClient::onRead(const sys::error_code& ec, std::size_t nbytes) {
    if (ec) {
        if (ec == net::error::eof ||                // peer closed
            ec == net::error::operation_aborted) {  // local disconnect/close
            LOG_INFO("read closed: {}", ec.message());
        } else {
            LOG_ERROR("read failed: {}", ec.message());
        }
        disconnect();
        resetState();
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

void TcpClient::onWrite(const sys::error_code& ec, std::size_t) {
    writing_ = false;

    if (ec) {
        if (ec == net::error::operation_aborted) {
            LOG_INFO("write closed: {}", ec.message());
        } else {
            LOG_ERROR("write failed: {}", ec.message());
        }
        disconnect();
        resetState();
        return;
    }

    write_queue_.pop_front();
    doWrite();
}

// Internal Helpers
void TcpClient::doRead() {
    auto handler = [this](const sys::error_code& ec, std::size_t nbytes) {
        onRead(ec, nbytes);
    };
    socket_.async_read_some(net::buffer(read_buf_), std::move(handler));
}

void TcpClient::doWrite() {
    if (write_queue_.empty()) {  // may be empty after onWrite
        return;
    }
    if (writing_) {  // onWrite will continue with queue
        return;
    }

    writing_ = true;
    auto handler = [this](const sys::error_code& ec, std::size_t nbytes) {
        onWrite(ec, nbytes);
    };
    net::async_write(socket_, net::buffer(write_queue_.front()), std::move(handler));
}

void TcpClient::doDisconnect() {
    sys::error_code ec;

    if (socket_.is_open()) {
        socket_.shutdown(tcp::socket::shutdown_both, ec);
        if (ec) {
            LOG_WARN("shutdown failed: {}", ec.message());
        }
        socket_.close(ec);  // sends FIN
        if (ec) {
            LOG_WARN("close failed: {}", ec.message());
        }
    }
}

void TcpClient::resetState() {
    codec_.clear();
    writing_ = false;
    write_queue_.clear();
}

}  // namespace client::network
