#include <gtest/gtest.h>

#include "server/tcp_server.h"

using tcp = boost::asio::ip::tcp;

class ServerSuite : public ::testing::Test {
protected:
    boost::asio::io_context io;
    TcpServer server{io, tcp::endpoint{tcp::v4(), 0}, std::shared_ptr<common::protocol::IPacketSerializer>{}};
};

TEST_F(ServerSuite, ServerStopTest) {
    server.stop();
}

TEST_F(ServerSuite, ServerStartTest) {
    EXPECT_NO_THROW(server.start());
}

TEST_F(ServerSuite, ServerStopIsIdempotentTest) {
    server.stop();
    EXPECT_NO_THROW(server.stop());
}

TEST_F(ServerSuite, ServerRemoveSessionTest) {
    EXPECT_NO_THROW(server.removeSession(1));
}
