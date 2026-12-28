#pragma once

#include <array>
#include <atomic>
#include <boost/asio.hpp>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <memory>
#include <mutex>
#include <queue>
#include <string>
#include <thread>
#include <vector>

#include "common/protocol/frame_codec.h"
#include "common/protocol/messages.h"
#include "common/protocol/serializer.h"
#include "network_client.h"

namespace client::network {

namespace net = boost::asio;
using tcp = net::ip::tcp;
namespace sys = boost::system;

/**
 * @brief Асинхронный TCP-транспорт клиента.
 * @note Сокет, кодек и очередь отправки принадлежат сетевому потоку.
 * Публичные методы ставят операции в очередь io_context, а pollPackets
 * защищает очередь приёма мьютексом.
 */
class TcpClient : public INetworkClient {
public:
    /// @param serializer Ненулевой сериализатор, используемый сетевым потоком.
    explicit TcpClient(std::shared_ptr<common::protocol::IPacketSerializer> serializer);

    /// @brief Отменяет сетевые операции и дожидается завершения сетевого потока.
    ~TcpClient() override;

    /// @brief Асинхронно устанавливает соединение, заменяя предыдущее.
    /// @note При ошибке подключения в очередь приёма добавляется ErrorNoticeMsg (503).
    void connect(const std::string& host, const std::uint16_t port) override;

    /// @brief Асинхронно закрывает соединение без уведомления об ошибке.
    /// @note Неполные кадры предыдущего соединения отбрасываются.
    void disconnect() override;

    /// @brief Потокобезопасная проверка состояния TCP-соединения.
    bool isConnected() const override;

    /// @brief Ставит копию пакета в очередь отправки сетевого потока.
    /// @note Если соединение отсутствует, пакет не отправляется.
    void sendPacket(const common::protocol::AnyPacket& packet) override;

    /**
     * @brief Забирает накопленные входящие пакеты в порядке их получения.
     * @return Пакеты, полученные с предыдущего вызова, включая локальные ошибки.
     * @note Потокобезопасен: под мьютексом выполняется только обмен очередей.
     * Преобразование очереди в вектор выполняется вне критической секции.
     */
    std::vector<common::protocol::AnyPacket> pollPackets() override;

private:
    static constexpr std::size_t kReadBufSize = 8 * 1024;

    // Объект отдельного соединения удерживается его асинхронными обработчиками.
    // Это сохраняет буферы до завершения отменённых операций при переподключении.
    struct Connection {
        explicit Connection(net::io_context& io) : resolver(io), socket(io) {}

        tcp::resolver resolver;
        tcp::socket socket;
        std::array<std::uint8_t, kReadBufSize> read_buf{};
        common::protocol::FrameCodec codec;
        std::deque<std::vector<std::uint8_t>> write_queue;
        bool writing = false;
    };

    using ConnectionPtr = std::shared_ptr<Connection>;

    /// @brief Запускает очередное чтение в буфер текущего соединения.
    void doRead(const ConnectionPtr& connection);

    /// @brief Отправляет следующий кадр, если отправка ещё не выполняется.
    void doWrite(const ConnectionPtr& connection);

    /// @brief Закрывает текущее соединение и сбрасывает состояние кодека.
    void doDisconnect();

    /// @brief Логирует ошибку, закрывает соединение и ставит уведомление 503 в очередь.
    void failConnection(const ConnectionPtr& connection, const char* message, const std::string& detail);

    void onResolve(const ConnectionPtr& connection,
                   const sys::error_code& ec,
                   tcp::resolver::results_type results);
    void onConnect(const ConnectionPtr& connection, const sys::error_code& ec);

    /// @brief Извлекает полные кадры и передаёт десериализованные пакеты приложению.
    /// @note Ошибки чтения, некорректные кадры и ошибки десериализации завершают соединение.
    void onRead(const ConnectionPtr& connection, const sys::error_code& ec, std::size_t nbytes);

    void onWrite(const ConnectionPtr& connection, const sys::error_code& ec);

    std::shared_ptr<common::protocol::IPacketSerializer> serializer_;
    std::atomic<bool> is_connected_ = false;
    std::mutex incoming_mutex_;
    std::queue<common::protocol::AnyPacket> incoming_packets_;

    net::io_context ioc_;
    ConnectionPtr connection_;  // Только сетевой поток.
    net::executor_work_guard<net::io_context::executor_type> work_guard_;
    std::jthread net_thread_;  // Уничтожается первым и дожидается завершения потока.
};

}  // namespace client::network
