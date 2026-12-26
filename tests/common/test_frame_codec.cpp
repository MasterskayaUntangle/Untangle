#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <gtest/gtest.h>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

#include "common/protocol/frame_codec.h"
#include "common/protocol/packet_types.h"

namespace {

using common::protocol::FrameCodec;
using common::protocol::PacketType;
using Bytes = std::vector<std::uint8_t>;

// Вспомогательные функции

// Формирует кадр вручную, без использования FrameCodec::encode()
// Нужен для тестирования декодирования без использования кодирования.
// [Length: 4 байта | Type: 1 байт | Payload: N байтов]
Bytes makeRawFrame(PacketType type, const Bytes& payload) {
    constexpr std::size_t kLengthSize = sizeof(std::uint32_t);
    constexpr std::size_t kTypeSize = sizeof(std::uint8_t);
    const std::uint32_t length = static_cast<std::uint32_t>(payload.size() + kTypeSize);
    Bytes frame;
    frame.reserve(kLengthSize + kTypeSize + payload.size());

    frame.push_back(static_cast<std::uint8_t>(length >> 24));
    frame.push_back(static_cast<std::uint8_t>(length >> 16));
    frame.push_back(static_cast<std::uint8_t>(length >> 8));
    frame.push_back(static_cast<std::uint8_t>(length));
    frame.push_back(static_cast<std::uint8_t>(type));
    frame.insert(frame.end(), payload.begin(), payload.end());
    return frame;
}

// Функция для объединения нескольких векторов
// Используется для имитации ситуации, когда несколько кадров
// приходят по TCP в одном блоке данных
Bytes join(std::span<const Bytes> parts) {
    std::size_t size =
        std::accumulate(parts.begin(), parts.end(), std::size_t{0}, [](std::size_t acc, const Bytes& part) {
            return acc + part.size();
        });

    Bytes out;
    out.reserve(size);

    for (const auto& part : parts) {
        out.insert(out.end(), part.begin(), part.end());
    }

    return out;
}

// Извлекает один кадр из кодека и проверяет его содержимое
// Проверяет:
// 1. Наличие полного кадра.
// 2. Соответствие типа пакета ожидаемому типу.
// 3. Соответствие payload ожидаемым байтам.
void expectFrame(FrameCodec& codec, PacketType type, const Bytes& payload) {
    auto fv = codec.tryPopFrame();
    ASSERT_TRUE(fv.has_value());
    EXPECT_EQ(fv->type, type);
    EXPECT_EQ(Bytes(fv->payload.begin(), fv->payload.end()), payload);
}

// Тестирование

// Тестирование кодирования одиночного пакета
TEST(FrameCodecTest, EncodeSingleFrame) {
    auto type = PacketType::AuthHello;
    Bytes payload{1, 2};
    auto actual = FrameCodec::encode(type, payload);

    Bytes expected = {0, 0, 0, 3, 1, 1, 2};
    EXPECT_EQ(actual, expected);
}

// Тестирование декодирования, тест без encode()
TEST(FrameCodecTest, DecodeSingleFrame) {
    FrameCodec codec;
    auto type = PacketType::AuthHello;
    Bytes frame{0, 0, 0, 3, 1, 1, 2};
    Bytes payload{1, 2};
    codec.feed(frame);
    expectFrame(codec, type, payload);
    EXPECT_FALSE(codec.tryPopFrame().has_value());
}

// Тестирование склейки 3-ёх пакетов в один feed, тест без encode()
TEST(FrameCodecTest, MultipleFrames) {
    FrameCodec codec;
    auto type1 = PacketType::AuthHello;
    Bytes payload1{1, 2};
    auto frame1 = makeRawFrame(type1, payload1);

    auto type2 = PacketType::CreateRoom;
    Bytes payload2{3, 4, 5};
    auto frame2 = makeRawFrame(type2, payload2);

    auto type3 = PacketType::JoinRoom;
    Bytes payload3{6};
    auto frame3 = makeRawFrame(type3, payload3);

    std::vector parts{std::move(frame1), std::move(frame2), std::move(frame3)};
    Bytes vec = join(parts);

    codec.feed(vec);

    expectFrame(codec, type1, payload1);
    expectFrame(codec, type2, payload2);
    expectFrame(codec, type3, payload3);

    EXPECT_FALSE(codec.tryPopFrame().has_value());
}

// Тестирование побайтоого ввода
TEST(FrameCodecTest, ByteByByte) {
    FrameCodec codec;
    auto type = PacketType::AuthHello;
    Bytes payload{1, 2};
    auto frame = makeRawFrame(type, payload);

    ASSERT_FALSE(frame.empty());
    std::span<const std::uint8_t> all{frame};
    for (std::size_t i = 0; i < frame.size(); ++i) {
        auto byte = all.subspan(i, 1);
        codec.feed(byte);
        if (i == frame.size() - 1) {
            expectFrame(codec, type, payload);
        } else {
            EXPECT_FALSE(codec.tryPopFrame().has_value());
        }
    }
}

// Тестирование декодирования пустого кадра
TEST(FrameCodecTest, EmptyPayload) {
    FrameCodec codec;
    auto type = PacketType::AuthHello;
    Bytes payload{};
    auto frame = makeRawFrame(type, payload);

    codec.feed(frame);
    expectFrame(codec, type, payload);
    EXPECT_FALSE(codec.tryPopFrame().has_value());
}

// Тестирование на защиту от превышения лимита длины на 1 байт при отправке
TEST(FrameCodecTest, PayloadTooLarge) {
    auto type = PacketType::AuthHello;
    Bytes payload(FrameCodec::kMaxPayloadSize, 0);

    std::vector<std::uint8_t> encoded;
    EXPECT_THROW(encoded = FrameCodec::encode(type, payload), std::runtime_error);
}

// Тестирование максимально допустимой длины при отправке
TEST(FrameCodecTest, MaxSizePayload) {
    auto type = PacketType::AuthHello;
    Bytes payload(FrameCodec::kMaxPayloadSize - 1, 0);

    std::vector<std::uint8_t> encoded;
    EXPECT_NO_THROW(encoded = FrameCodec::encode(type, payload));
}

// тест на защиту от превышения лимита длины при получении
TEST(FrameCodecTest, ReceivedPayloadTooLarge) {
    FrameCodec codec;
    Bytes frame{255, 255, 255, 255, 1};
    codec.feed(frame);
    std::optional<common::protocol::FrameView> fv;
    EXPECT_THROW(fv = codec.tryPopFrame(), std::runtime_error);
}

TEST(FrameCodecTest, ZeroLengthFrame) {
    FrameCodec codec;
    Bytes frame{0, 0, 0, 0};
    codec.feed(frame);
    std::optional<common::protocol::FrameView> fv;
    EXPECT_THROW(fv = codec.tryPopFrame(), std::runtime_error);
}

// Тестирование кодирования и декодирования вместе
TEST(FrameCodecTest, RoundTrip) {
    FrameCodec codec;
    auto type = PacketType::AuthHello;
    Bytes payload{1, 2};
    auto actual = FrameCodec::encode(type, payload);

    codec.feed(actual);
    expectFrame(codec, type, payload);
    EXPECT_FALSE(codec.tryPopFrame().has_value());
}

// Тестирование очистки буфера
TEST(FrameCodecTest, ClearBuffer) {
    FrameCodec codec;
    auto type = PacketType::AuthHello;
    Bytes payload{1, 2};
    auto frame = makeRawFrame(type, payload);
    std::span<const std::uint8_t> part_frame(frame.data(), 3);

    codec.feed(part_frame);
    EXPECT_EQ(codec.tryPopFrame(), std::nullopt);
    codec.clear();

    codec.feed(frame);
    expectFrame(codec, type, payload);
}

TEST(FrameCodecTest, RepeatFrames) {
    FrameCodec codec;
    auto type = PacketType::AuthHello;
    Bytes payload(100, 1);
    auto frame = makeRawFrame(type, payload);

    for (std::size_t i = 0; i < 1000; ++i) {
        codec.feed(frame);
        expectFrame(codec, type, payload);
    }

    EXPECT_FALSE(codec.tryPopFrame().has_value());
}

// Тестирование получения неполного заголовка
TEST(FrameCodecTest, PartHeader) {
    FrameCodec codec;
    auto type = PacketType::AuthHello;
    Bytes payload{1, 2};
    auto frame = makeRawFrame(type, payload);
    std::span<const std::uint8_t> part_frame(frame.data(), 2);

    codec.feed(part_frame);
    EXPECT_EQ(codec.tryPopFrame(), std::nullopt);

    std::span<const std::uint8_t> part2_frame(frame.data() + 2, frame.size() - 2);
    codec.feed(part2_frame);
    expectFrame(codec, type, payload);
}

}  // namespace
