#pragma once
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

#include "packet_types.h"

namespace common::protocol {

/**
 * @brief Сетевой кадр.
 */
struct FrameView {
    PacketType type;
    std::span<const uint8_t> payload;
};

/**
 * @brief Потоковый фрейм-кодек с нулевым копированием при чтении
 */
class FrameCodec {
public:
    static constexpr std::size_t kHeaderSize = 5;
    static constexpr std::size_t kMaxPayloadSize = 1048576;

public:
    /**
     * @brief Сериализует данные для отправки
     * @param type тип данных
     * @param payload данные на отправку
     * @return буфер, содержащий заголовок и прикладные данные
     */

    std::vector<uint8_t> encode(PacketType /*type*/, std::span<const uint8_t> /*payload*/) {
        return std::vector<uint8_t>();
    }

    /**
     * @brief Добавить новую порцию байт из потока во внутренний буфер чтения
     * @param raw_bytes указатель на поток байт
     */
    void feed(std::span<const uint8_t> /*raw_bytes*/) {}
    /**
     * @brief Извлечь следующий  кадр из накопленного буфера.
     * @warning Возвращаемый FrameView::payload ссылается
     *          на внутренний буфер кодека и остаётся валидным строго до следующего
     *          вызова feed(), clear().
     * @return даныне кадра, либо std::nullopt, если данных пока недостаточно.
     */
    [[nodiscard]] std::optional<FrameView> tryPopFrame() {
        return std::nullopt;
    }
    /**
     * @brief очищает внутренний буффер
     */
    void clear() noexcept {}

private:
    void compactIfNeeded() {}

private:
    size_t read_offset_ = 0;
    std::vector<uint8_t> read_buffer_;
};

}  // namespace common::protocol
