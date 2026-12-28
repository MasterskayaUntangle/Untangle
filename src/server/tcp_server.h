#pragma once

#include <atomic>
#include <boost/asio.hpp>
#include <cstdint>
#include <memory>
#include <mutex>
#include <unordered_map>

#include "common/protocol/serializer.h"  // IPacketSerializer

namespace net = boost::asio;
using tcp = net::ip::tcp;

class TcpSession;

/**
 * @brief Асинхронный TCP-сервер, принимающий подключения и хранящий их сессии.
 */
class TcpServer {
public:
    /**
     * @brief Создаёт сервер и привязывает acceptor к заданной конечной точке.
     * @param io_context Контекст выполнения асинхронных операций.
     * @param endpoint Локальный адрес и порт для прослушивания.
     * @param serializer Сериализатор сетевых пакетов.
     * @throws boost::system::system_error Если не удалось открыть или привязать acceptor.
     */
    TcpServer(net::io_context& io_context,
              tcp::endpoint endpoint,
              std::shared_ptr<common::protocol::IPacketSerializer> serializer);

    /**
     * @brief Останавливает сервер и закрывает активные сессии при уничтожении объекта.
     */
    ~TcpServer();

    TcpServer(const TcpServer&) = delete;
    TcpServer& operator=(const TcpServer&) = delete;
    TcpServer(TcpServer&&) = delete;
    TcpServer& operator=(TcpServer&&) = delete;

    /**
     * @brief Начинает асинхронный приём TCP-подключений.
     * @note Для обработки подключений необходимо запустить io_context::run().
     */
    void start();

    /**
     * @brief Прекращает приём подключений и закрывает все сохранённые сессии.
     *
     * Повторный вызов безопасен.
     */
    void stop();

    /**
     * @brief Удаляет сессию из списка активных сессий.
     * @param session_id Идентификатор удаляемой сессии.
     */
    void removeSession(std::uint32_t session_id);

private:
    /**
     * @brief Ставит асинхронную операцию приёма подключения и повторяет её после успеха.
     */
    void doAccept();

private:
    net::io_context& io_context_;
    tcp::acceptor acceptor_;
    std::atomic<std::uint32_t> next_session_id_{0};
    std::shared_ptr<common::protocol::IPacketSerializer> serializer_;
    std::mutex sessions_mutex_;
    std::unordered_map<std::uint32_t, std::shared_ptr<TcpSession>> sessions_;
};
