#include "server/tcp_session.h"

#include "common/logging/logger.h"

void TcpSession::close() {
    if (!socket_.is_open()) {
        return;
    }

    boost::system::error_code error;
    socket_.close(error);
    if (error) {
        LOG_ERROR("Failed to close TCP session socket: {}", error.message());
    } else {
        LOG_DEBUG("Closed TCP session socket");
    }
}
