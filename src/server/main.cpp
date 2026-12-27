#include <boost/asio/signal_set.hpp>
#include <csignal>
#include <iostream>

#include "common/logging/logger.h"
#include "server/tcp_server.h"

int main() {
    using tcp = boost::asio::ip::tcp;

    try {
        common::logging::Logger::init("untangle_server",
                                      "logs/untangle-server.log",
                                      common::logging::LogLevel::Info,
                                      true,
                                      false);

        {
            boost::asio::io_context io_context;
            TcpServer server(io_context, tcp::endpoint(boost::asio::ip::address_v4::loopback(), 8080), {});

            boost::asio::signal_set signals(io_context, SIGINT, SIGTERM);
            signals.async_wait([&](const boost::system::error_code& error, int signal_number) {
                if (error) {
                    if (error != boost::asio::error::operation_aborted) {
                        LOG_ERROR("Failed to wait for shutdown signal: {}", error.message());
                    }
                    return;
                }

                LOG_INFO("Received signal {}; stopping server", signal_number);
                std::cout << "Stopping server after signal " << signal_number << std::endl;
                server.stop();
                io_context.stop();
            });

            server.start();
            LOG_INFO("TCP server listening on 127.0.0.1:8080");
            std::cout << "TCP server listening on 127.0.0.1:8080 (Ctrl+C to stop)" << std::endl;
            io_context.run();
        }

        common::logging::Logger::shutdown();
    } catch (const std::exception& error) {
        LOG_ERROR("Server startup or runtime failed: {}", error.what());
        std::cerr << "Server startup or runtime failed: " << error.what() << std::endl;
        common::logging::Logger::shutdown();
        return 1;
    }

    return 0;
}
