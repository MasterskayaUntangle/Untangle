#include "server/tcp_server.h"

#include <iostream>
#include <utility>

#include "common/logging/logger.h"
#include "server/tcp_session.h"

namespace net = boost::asio;

TcpServer::TcpServer(net::io_context& io_context,
                     tcp::endpoint endpoint,
                     std::shared_ptr<common::protocol::IPacketSerializer> serializer) :
    io_context_(io_context), acceptor_(io_context, endpoint), serializer_(std::move(serializer)) {
    const auto bound_endpoint = acceptor_.local_endpoint();
    LOG_INFO("TCP server initialized on {}:{}", bound_endpoint.address().to_string(), bound_endpoint.port());
}

TcpServer::~TcpServer() {
    stop();
}

void TcpServer::start() {
    LOG_INFO("Starting TCP server");
    doAccept();
}

void TcpServer::doAccept() {
    acceptor_.async_accept([this](const boost::system::error_code& error, tcp::socket socket) {
        if (error) {
            if (error == net::error::operation_aborted || !acceptor_.is_open()) {
                LOG_DEBUG("TCP accept operation cancelled");
                return;
            }

            LOG_ERROR("Failed to accept TCP connection: {}", error.message());
            std::cerr << "Failed to accept TCP connection: " << error.message() << std::endl;
            doAccept();
            return;
        }

        const auto session_id = next_session_id_.fetch_add(1, std::memory_order_relaxed) + 1;
        auto session = std::make_shared<TcpSession>(std::move(socket), *this);
        bool inserted = false;
        {
            std::lock_guard<std::mutex> lock(sessions_mutex_);
            inserted = sessions_.emplace(session_id, session).second;
        }

        if (inserted) {
            LOG_INFO("Accepted TCP session {}", session_id);
            std::cout << "Accepted TCP session " << session_id << std::endl;
        } else {
            LOG_ERROR("Failed to register TCP session {}: duplicate session ID", session_id);
            std::cerr << "Failed to register TCP session " << session_id << ": duplicate session ID" << std::endl;
        }
        doAccept();
    });
}

void TcpServer::stop() {
    std::lock_guard<std::mutex> lock(sessions_mutex_);
    LOG_INFO("Stopping TCP server; closing {} active sessions", sessions_.size());
    for (auto& [session_id, session] : sessions_) {
        LOG_DEBUG("Closing TCP session {}", session_id);
        session->close();
    }
    sessions_.clear();
    if (acceptor_.is_open()) {
        boost::system::error_code error;
        acceptor_.close(error);
        if (error) {
            LOG_ERROR("Failed to close TCP acceptor: {}", error.message());
        } else {
            LOG_INFO("TCP server stopped");
        }
    } else {
        LOG_DEBUG("TCP acceptor is already closed");
    }
}

void TcpServer::removeSession(std::uint32_t session_id) {
    std::lock_guard<std::mutex> lock(sessions_mutex_);
    if (sessions_.erase(session_id) == 0) {
        LOG_WARN("Cannot remove unknown TCP session {}", session_id);
    } else {
        LOG_INFO("Removed TCP session {}", session_id);
    }
}
