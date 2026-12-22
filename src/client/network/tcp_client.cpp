
#include "tcp_client.h"

#include <exception>
#include <span>

namespace client::network {

using common::protocol::AnyPacket;
using common::protocol::ErrorNoticeMsg;
using common::protocol::PacketType;

std::vector<AnyPacket> TcpClient::pollPackets() {
    std::queue<AnyPacket> queue;

    // Забираем накопленные пакеты под защитой мьютекса.
    {
        std::lock_guard<std::mutex> lock(incoming_mutex_);
        std::swap(queue, incoming_packets_);
    }

    // Формируем вектор вне критической секции.
    std::vector<AnyPacket> vec;
    vec.reserve(queue.size());

    while (!queue.empty()) {
        vec.push_back(std::move(queue.front()));
        queue.pop();
    }

    return vec;
}

void TcpClient::doRead() {
    socket_.async_read_some(asio::buffer(read_buffer_),
                            [this](const boost::system::error_code& ec, std::size_t bytes_transferred) {
                                // Обработка потери соединения.
                                auto handleError = [this](const char* message) {
                                    if (!is_connected_.exchange(false)) {
                                        return;
                                    }

                                    boost::system::error_code close_ec;
                                    socket_.close(close_ec);

                                    std::lock_guard<std::mutex> lock(incoming_mutex_);
                                    incoming_packets_.push(ErrorNoticeMsg{503, message});
                                };

                                // Штатная отмена чтения не считается сетевой ошибкой.
                                if (ec == asio::error::operation_aborted) {
                                    return;
                                }

                                if (ec) {
                                    handleError("Соединение с сервером потеряно");
                                    return;
                                }

                                if (!is_connected_.load()) {
                                    return;
                                }

                                try {
                                    // Передаём кодеку только прочитанные байты.
                                    codec_.feed(std::span<const std::uint8_t>(read_buffer_.data(), bytes_transferred));

                                    // Извлекаем все полностью полученные кадры.
                                    while (auto frame = codec_.tryPopFrame()) {
                                        auto packet = serializer_->deserialize(static_cast<PacketType>(frame->type),
                                                                               frame->payload);

                                        // Защищаем очередь от одновременного
                                        // доступа основного и сетевого потоков.
                                        std::lock_guard<std::mutex> lock(incoming_mutex_);
                                        incoming_packets_.push(std::move(packet));
                                    }
                                } catch (const std::exception&) {
                                    handleError("Ошибка обработки сетевого пакета");
                                    return;
                                }

                                // Продолжаем чтение, пока соединение активно.
                                if (is_connected_.load()) {
                                    doRead();
                                }
                            });
}

}  // namespace client::network
