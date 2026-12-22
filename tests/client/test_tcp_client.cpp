
#include <boost/asio.hpp>
#include <chrono>
#include <gtest/gtest.h>
#include <memory>
#include <optional>
#include <thread>
#include <utility>
#include <variant>

#include "client/network/tcp_client.h"
#include "common/protocol/frame_codec.h"
#include "common/protocol/serializer.h"

namespace {

namespace asio = boost::asio;
using tcp = asio::ip::tcp;

using client::network::TcpClient;
using common::protocol::CborSerializer;
using common::protocol::ErrorNoticeMsg;
using common::protocol::FrameCodec;
using common::protocol::FrameView;
using common::protocol::WelcomeMsg;

using namespace std::chrono_literals;

// Ожидание пакета с ограничением по времени.
template <typename Message>
std::optional<Message> waitForPacket(TcpClient& client) {
    const auto deadline = std::chrono::steady_clock::now() + 5s;

    while (std::chrono::steady_clock::now() < deadline) {
        auto packets = client.pollPackets();

        for (auto& packet : packets) {
            if (auto* message = std::get_if<Message>(&packet)) {
                return std::move(*message);
            }
        }

        std::this_thread::sleep_for(5ms);
    }

    return std::nullopt;
}

// Ожидание подключения без бесконечной блокировки.
bool acceptConnection(tcp::acceptor& acceptor, tcp::socket& socket) {
    acceptor.non_blocking(true);

    const auto deadline = std::chrono::steady_clock::now() + 5s;

    while (std::chrono::steady_clock::now() < deadline) {
        boost::system::error_code ec;
        acceptor.accept(socket, ec);

        if (!ec) {
            return true;
        }

        if (ec != asio::error::would_block && ec != asio::error::try_again) {
            return false;
        }

        std::this_thread::sleep_for(5ms);
    }

    return false;
}

// Проверяем подключение к порту, который не принимает соединения.
TEST(TcpClientTest, ConnectionRefused) {
    asio::io_context io;

    // Резервируем свободный порт, не вызывая listen().
    tcp::acceptor acceptor(io);
    acceptor.open(tcp::v4());
    acceptor.bind(tcp::endpoint(asio::ip::address_v4::loopback(), 0));

    const auto port = acceptor.local_endpoint().port();

    TcpClient client(std::make_shared<CborSerializer>());

    client.connect("127.0.0.1", port);

    const auto error = waitForPacket<ErrorNoticeMsg>(client);

    ASSERT_TRUE(error.has_value());
    EXPECT_EQ(error->error_code, 503u);
    EXPECT_FALSE(client.isConnected());
}

// Проверяем приём пакета и последующий обрыв соединения.
TEST(TcpClientTest, ReceivePacketAndDisconnect) {
    asio::io_context io;

    tcp::acceptor acceptor(io, tcp::endpoint(asio::ip::address_v4::loopback(), 0));

    tcp::socket server_socket(io);

    const auto port = acceptor.local_endpoint().port();

    TcpClient client(std::make_shared<CborSerializer>());

    client.connect("127.0.0.1", port);

    ASSERT_TRUE(acceptConnection(acceptor, server_socket));

    const WelcomeMsg expected{42, "Welcome"};

    CborSerializer serializer;
    FrameCodec codec;

    const auto payload = serializer.serialize(expected);

    // Учитываем текущий тип перечисления FrameCodec.
    using WireType = decltype(FrameView::type);

    const auto frame = codec.encode(static_cast<WireType>(WelcomeMsg::kType), payload);

    ASSERT_FALSE(frame.empty());

    asio::write(server_socket, asio::buffer(frame));

    const auto received = waitForPacket<WelcomeMsg>(client);

    ASSERT_TRUE(received.has_value());
    EXPECT_EQ(*received, expected);
    EXPECT_TRUE(client.isConnected());
    EXPECT_TRUE(client.pollPackets().empty());

    // Имитируем отключение сервера.
    server_socket.close();

    const auto error = waitForPacket<ErrorNoticeMsg>(client);

    ASSERT_TRUE(error.has_value());
    EXPECT_EQ(error->error_code, 503u);
    EXPECT_FALSE(client.isConnected());
}

}  // namespace
