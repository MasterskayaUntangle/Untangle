#include <cstdint>
#include <gtest/gtest.h>
#include <limits>
#include <nlohmann/json.hpp>
#include <optional>
#include <string_view>
#include <variant>
#include <vector>

#include "common/protocol/serializer.h"

namespace common::protocol { namespace {

using Json = nlohmann::json;

GameStateSnapshotMsg makeSnapshot() {
    GameStateSnapshotMsg snapshot{};
    snapshot.room_id = 42;
    snapshot.nodes = {{1, {100, 200}, 140, std::nullopt}, {2, {300, 400}, 125, 5}};
    snapshot.edges = {{1, 1, 2, true}};
    snapshot.cursors = {{5, "Lena", {50, 80}, 0xFF00FFFFu}};
    snapshot.elapsed_seconds = 12.5;
    snapshot.intersections_count = 1;
    snapshot.players_count = 1;
    snapshot.spectators_count = 2;
    snapshot.is_solved = false;
    return snapshot;
}

void checkRoundTrip(const AnyPacket& original) {
    CborSerializer serializer;
    const auto bytes = serializer.serialize(original);
    const auto body = Json::from_cbor(bytes);
    ASSERT_TRUE(body.is_object());
    EXPECT_FALSE(body.contains("type"));
    EXPECT_EQ(serializer.deserialize(getPacketType(original), bytes), original);
}

static_assert(std::variant_size_v<AnyPacket> == 15, "Update round-trip tests when adding packet types");

TEST(SerializerTest, RoundTripAuthHello) {
    checkRoundTrip(AuthHelloMsg{"PlayerOne", 2});
}

TEST(SerializerTest, RoundTripRequestLobby) {
    checkRoundTrip(RequestLobbyMsg{});
}

TEST(SerializerTest, RoundTripCreateRoom) {
    checkRoundTrip(CreateRoomMsg{"Room A", 3, 6});
}

TEST(SerializerTest, RoundTripJoinRoom) {
    checkRoundTrip(JoinRoomMsg{42, true});
}

TEST(SerializerTest, RoundTripLeaveRoom) {
    checkRoundTrip(LeaveRoomMsg{});
}

TEST(SerializerTest, RoundTripSelectNode) {
    checkRoundTrip(SelectNodeMsg{7});
}

TEST(SerializerTest, RoundTripMoveNode) {
    checkRoundTrip(MoveNodeMsg{7, {500, 300}});
}

TEST(SerializerTest, RoundTripReleaseNode) {
    checkRoundTrip(ReleaseNodeMsg{7});
}

TEST(SerializerTest, RoundTripChatMessage) {
    checkRoundTrip(ChatMessageMsg{"Hello!"});
}

TEST(SerializerTest, RoundTripWelcome) {
    checkRoundTrip(WelcomeMsg{5, "Ready"});
}

TEST(SerializerTest, RoundTripLobbySnapshot) {
    checkRoundTrip(LobbySnapshotMsg{{RoomInfoDto{42, "Room A", 3, 2, 6, 1, true}}});
}

TEST(SerializerTest, RoundTripRoomJoined) {
    checkRoundTrip(RoomJoinedMsg{42, 0xFF00FFFFu, true});
}

TEST(SerializerTest, RoundTripGameStateSnapshot) {
    checkRoundTrip(makeSnapshot());
}

TEST(SerializerTest, RoundTripChatBroadcast) {
    checkRoundTrip(ChatBroadcastMsg{5, "Lena", "Hi!"});
}

TEST(SerializerTest, RoundTripErrorNotice) {
    checkRoundTrip(ErrorNoticeMsg{409, "Room is full"});
}

TEST(SerializerTest, EncodesCompactArrays) {
    CborSerializer serializer;
    const auto body = Json::from_cbor(serializer.serialize(makeSnapshot()));
    EXPECT_EQ(body.at("nodes").at(0), Json::array({1, 100, 200, 140, nullptr}));
    EXPECT_EQ(body.at("nodes").at(1), Json::array({2, 300, 400, 125, 5}));
    EXPECT_EQ(body.at("edges").at(0), Json::array({1, 1, 2, true}));
    EXPECT_EQ(body.at("cursors").at(0).at("position"), Json::array({50, 80}));
}

TEST(SerializerTest, RejectsIncompatiblePacketType) {
    CborSerializer serializer;
    const auto hello = serializer.serialize(AuthHelloMsg{"Lena", 1});
    EXPECT_THROW(serializer.deserialize(PacketType::JoinRoom, hello), SerializationError);
    const auto move = serializer.serialize(MoveNodeMsg{7, {1, 2}});
    EXPECT_THROW(serializer.deserialize(PacketType::SelectNode, move), SerializationError);
}

TEST(SerializerTest, RejectsUnknownPacketType) {
    CborSerializer serializer;
    const auto bytes = serializer.serialize(RequestLobbyMsg{});
    EXPECT_THROW(serializer.deserialize(static_cast<PacketType>(255), bytes), SerializationError);
}

TEST(SerializerTest, EmptyMessagesRequireEmptyMaps) {
    CborSerializer serializer;
    const auto bytes = serializer.serialize(ChatMessageMsg{"unexpected"});
    const auto array = Json::to_cbor(Json::array());
    for (const auto type : {PacketType::RequestLobby, PacketType::LeaveRoom}) {
        EXPECT_THROW(serializer.deserialize(type, bytes), SerializationError);
        EXPECT_THROW(serializer.deserialize(type, array), SerializationError);
    }
}

TEST(SerializerTest, RejectsMalformedArrays) {
    CborSerializer serializer;
    const auto original = Json::from_cbor(serializer.serialize(makeSnapshot()));
    for (const auto& invalid : {Json::object(), Json::array({1}), Json::array({1, 2, 3, 4, 5, 6})}) {
        auto body = original;
        body.at("nodes").at(0) = invalid;
        EXPECT_THROW(serializer.deserialize(PacketType::GameStateSnapshot, Json::to_cbor(body)), SerializationError);
        body = original;
        body.at("edges").at(0) = invalid;
        EXPECT_THROW(serializer.deserialize(PacketType::GameStateSnapshot, Json::to_cbor(body)), SerializationError);
        body = original;
        body.at("cursors").at(0).at("position") = invalid;
        EXPECT_THROW(serializer.deserialize(PacketType::GameStateSnapshot, Json::to_cbor(body)), SerializationError);
    }
}

TEST(SerializerTest, RejectsInvalidLockOwner) {
    CborSerializer serializer;
    auto body = Json::from_cbor(serializer.serialize(makeSnapshot()));
    for (const auto& owner : {Json(-1), Json(1.5), Json(4294967296ULL), Json("5")}) {
        body.at("nodes").at(0).at(4) = owner;
        EXPECT_THROW(serializer.deserialize(PacketType::GameStateSnapshot, Json::to_cbor(body)), SerializationError);
    }
}

TEST(SerializerTest, Uint32Boundary) {
    constexpr auto kMaxValid = std::numeric_limits<std::uint32_t>::max();
    constexpr auto kOverflow = static_cast<std::uint64_t>(kMaxValid) + 1;
    CborSerializer serializer;

    Json body = {{"node_id", kMaxValid}};
    const auto bytes = Json::to_cbor(body);
    const auto packet = serializer.deserialize(PacketType::SelectNode, bytes);
    ASSERT_TRUE(std::holds_alternative<SelectNodeMsg>(packet));
    EXPECT_EQ(std::get<SelectNodeMsg>(packet).node_id, kMaxValid);

    body["node_id"] = kOverflow;
    const auto invalid = Json::to_cbor(body);
    EXPECT_THROW((void)serializer.deserialize(PacketType::SelectNode, invalid), SerializationError);
}

TEST(SerializerTest, RejectsNarrowingInDtoFields) {
    CborSerializer serializer;
    auto body = Json::from_cbor(serializer.serialize(makeSnapshot()));
    body.at("cursors").at(0).at("session_id") = 1.5;
    EXPECT_THROW(serializer.deserialize(PacketType::GameStateSnapshot, Json::to_cbor(body)), SerializationError);
}

TEST(SerializerTest, RejectsDamagedCbor) {
    CborSerializer serializer;
    const std::vector<std::uint8_t> garbage{0xFF};
    EXPECT_THROW(serializer.deserialize(PacketType::AuthHello, garbage), SerializationError);
    EXPECT_THROW(serializer.deserialize(PacketType::AuthHello, {}), SerializationError);
    auto bytes = serializer.serialize(AuthHelloMsg{"Lena", 1});
    bytes.push_back(0x00);
    EXPECT_THROW(serializer.deserialize(PacketType::AuthHello, bytes), SerializationError);
    bytes.resize(bytes.size() - 2);
    EXPECT_THROW(serializer.deserialize(PacketType::AuthHello, bytes), SerializationError);
}

TEST(SerializerTest, DebugJsonShowsFieldsOrReportsInvalidData) {
    CborSerializer serializer;
    const auto bytes = serializer.serialize(AuthHelloMsg{"Lena", 2});
    const auto body = Json::parse(serializer.toDebugJsonString(PacketType::AuthHello, bytes));
    EXPECT_EQ(body.at("nickname"), "Lena");
    EXPECT_EQ(body.at("protocol_version"), 2);
    EXPECT_FALSE(body.contains("type"));
    const std::vector<std::uint8_t> garbage{0xFF};
    constexpr std::string_view prefix = "Invalid CBOR data: ";
    const auto damaged = serializer.toDebugJsonString(PacketType::AuthHello, garbage);
    const auto mismatch = serializer.toDebugJsonString(PacketType::JoinRoom, bytes);
    EXPECT_TRUE(damaged.starts_with(prefix));
    EXPECT_GT(damaged.size(), prefix.size());
    EXPECT_TRUE(mismatch.starts_with(prefix));
    EXPECT_GT(mismatch.size(), prefix.size());
}

}}  // namespace common::protocol
