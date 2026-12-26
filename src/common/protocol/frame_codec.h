#pragma once
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

#include "common/protocol/packet_types.h"

namespace common::protocol {

/**
 * @brief Сетевой кадр.
 */
struct FrameView {
    PacketType type;
    std::span<const std::uint8_t> payload;
};

/**
 * @brief Потоковый фрейм-кодек с нулевым копированием при чтении
 */
class FrameCodec {
public:
    static constexpr std::size_t kHeaderSize = 5;
    // kMaxPayloadSize - максимальная длина поля length (type + payload).
    // Максимальный размер payload = kMaxPayloadSize - 1
    static constexpr std::size_t kMaxPayloadSize = 1048576;

    /**
     * @brief Сериализует данные для отправки
     * @param type тип данных
     * @param payload данные на отправку
     * @return буфер, содержащий заголовок и прикладные данные
     */
    [[nodiscard]] static std::vector<std::uint8_t> encode(PacketType type, std::span<const std::uint8_t> payload) {
        if (payload.size() + 1 > kMaxPayloadSize) {
            throw std::runtime_error("FrameCodec::encode: payload exceeds kMaxPayloadSize");
        }

        const auto type_packet = static_cast<std::uint8_t>(type);
        const std::uint32_t length = static_cast<std::uint32_t>(payload.size() + 1);
        const std::array<std::uint8_t, 4> length_bytes{static_cast<std::uint8_t>(length >> 24),
                                                       static_cast<std::uint8_t>(length >> 16),
                                                       static_cast<std::uint8_t>(length >> 8),
                                                       static_cast<std::uint8_t>(length)};

        std::vector<std::uint8_t> packet(kHeaderSize + payload.size());
        std::ranges::copy(length_bytes, packet.begin());
        packet[length_bytes.size()] = type_packet;
        std::ranges::copy(payload, packet.begin() + length_bytes.size() + 1);

        return packet;
    }

    /**
     * @brief Добавить новую порцию байт из потока во внутренний буфер чтения
     * @param raw_bytes указатель на поток байт
     */
    void feed(std::span<const std::uint8_t> raw_bytes) {
        compactIfNeeded();
        read_buffer_.insert(read_buffer_.end(), raw_bytes.begin(), raw_bytes.end());
    }

    /**
     * @brief Извлечь следующий  кадр из накопленного буфера.
     * @warning Возвращаемый FrameView::payload ссылается
     *          на внутренний буфер кодека и остаётся валидным строго до следующего
     *          вызова feed(), clear().
     * @return данные кадра, либо std::nullopt, если данных пока недостаточно.
     */
    [[nodiscard]] std::optional<FrameView> tryPopFrame() {
        const auto available = read_buffer_.size() - read_offset_;

        if (available < 4) {
            return std::nullopt;
        }
        const std::uint32_t length = (static_cast<std::uint32_t>(read_buffer_[read_offset_]) << 24 |
                                      static_cast<std::uint32_t>(read_buffer_[read_offset_ + 1]) << 16 |
                                      static_cast<std::uint32_t>(read_buffer_[read_offset_ + 2]) << 8) |
                                     static_cast<std::uint32_t>(read_buffer_[read_offset_ + 3]);

        if (length == 0 || length > kMaxPayloadSize) {
            throw std::runtime_error("FrameCodec::tryPopFrame: invalid frame length");
        }

        if (available < length + 4) {
            return std::nullopt;
        }
        const auto type = static_cast<PacketType>(read_buffer_[read_offset_ + 4]);
        std::span<const std::uint8_t> payload(read_buffer_.begin() + read_offset_ + kHeaderSize, length - 1);
        read_offset_ += length + 4;
        return FrameView{type, payload};
    }

    /**
     * @brief очищает внутренний буффер
     */
    void clear() noexcept {
        read_buffer_.clear();
        read_offset_ = 0;
    }

private:
    /**
     * @brief очищает внутренний буфер, удаляя уже прочитанные байты
     */
    void compactIfNeeded() {
        if (read_offset_ == 0) {
            return;
        }
        if (read_offset_ >= read_buffer_.size() - read_offset_) {
            read_buffer_.erase(read_buffer_.begin(), read_buffer_.begin() + read_offset_);
            read_offset_ = 0;
        }
    }

    size_t read_offset_ = 0;
    std::vector<std::uint8_t> read_buffer_;
};

}  // namespace common::protocol
