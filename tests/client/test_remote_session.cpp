#include <gtest/gtest.h>
#include <memory>
#include <stdexcept>
#include <variant>
#include <vector>

#include "client/session/remote_game_session.h"

class MockNetworkClient : public client::network::INetworkClient {
public:
    void connect(const std::string& /*host*/, std::uint16_t /*port*/) override {}
    void disconnect() override {}
    bool isConnected() const override {
        return true;
    }
    void sendPacket(const common::protocol::AnyPacket& packet) override {
        sent_packets.push_back(packet);
    }

    std::vector<common::protocol::AnyPacket> pollPackets() override {
        return {};
    }

    std::vector<common::protocol::AnyPacket> sent_packets;
};

TEST(RemoteGameSessionTests, ThrowsWhenNetworkClientIsNull) {
    EXPECT_THROW(client::session::RemoteGameSession(1, false, nullptr), std::invalid_argument);
}

TEST(RemoteGameSessionTests, PlayerSendsNodeActions) {
    auto net = std::make_shared<MockNetworkClient>();
    client::session::RemoteGameSession session(1, false, net);
    session.onNodeGrab(5);
    session.onNodeDrag(5, {100, 200});
    session.onNodeRelease(5);
    ASSERT_EQ(net->sent_packets.size(), 3u);

    const auto* grab = std::get_if<common::protocol::SelectNodeMsg>(&net->sent_packets[0]);
    ASSERT_NE(grab, nullptr);
    EXPECT_EQ(grab->node_id, 5u);

    const auto* drag = std::get_if<common::protocol::MoveNodeMsg>(&net->sent_packets[1]);
    ASSERT_NE(drag, nullptr);
    EXPECT_EQ(drag->node_id, 5u);
    EXPECT_EQ(drag->new_pos, (common::math::Point2D{100, 200}));

    const auto* release = std::get_if<common::protocol::ReleaseNodeMsg>(&net->sent_packets[2]);
    ASSERT_NE(release, nullptr);
    EXPECT_EQ(release->node_id, 5u);
}

TEST(RemoteGameSessionTests, SpectatorCannotSendNodeActions) {
    auto net = std::make_shared<MockNetworkClient>();
    client::session::RemoteGameSession session(1, true, net);
    session.onNodeGrab(5);
    session.onNodeDrag(5, {100, 200});
    session.onNodeRelease(5);
    EXPECT_TRUE(net->sent_packets.empty());
}

TEST(RemoteGameSessionTests, SpectatorCanSendChatMessage) {
    auto net = std::make_shared<MockNetworkClient>();
    client::session::RemoteGameSession session(1, true, net);
    session.sendChatMessage("Hello world!");
    ASSERT_EQ(net->sent_packets.size(), 1u);
    const auto* chat_msg = std::get_if<common::protocol::ChatMessageMsg>(&net->sent_packets[0]);
    ASSERT_NE(chat_msg, nullptr);
    EXPECT_EQ(chat_msg->text, "Hello world!");
}

TEST(RemoteGameSessionTests, EmptyChatMessageIsNotSent) {
    auto net = std::make_shared<MockNetworkClient>();
    client::session::RemoteGameSession session(1, false, net);

    session.sendChatMessage("");

    EXPECT_TRUE(net->sent_packets.empty());
}

TEST(RemoteGameSessionTests, ApplySnapshotUpdatesState) {
    auto net = std::make_shared<MockNetworkClient>();
    client::session::RemoteGameSession session(42, false, net);

    common::protocol::GameStateSnapshotMsg snapshot;
    snapshot.room_id = 42;
    snapshot.elapsed_seconds = 123.45;
    snapshot.intersections_count = 0;
    snapshot.spectators_count = 4;
    snapshot.players_count = 2;
    snapshot.is_solved = true;
    snapshot.nodes.push_back({1, {100, 200}});
    snapshot.nodes.push_back({2, {300, 400}});

    snapshot.edges.push_back({1, 1, 2});

    snapshot.cursors.push_back({1, "Player", {150, 250}, 0xFFFFFFFF});
    session.applySnapshot(snapshot);

    const auto& view = session.getViewState();
    const auto& online = session.getOnlineState();

    EXPECT_DOUBLE_EQ(view.elapsed_seconds, 123.45);
    EXPECT_EQ(view.intersections_count, 0u);
    EXPECT_TRUE(view.is_solved);
    EXPECT_FALSE(view.is_read_only);

    ASSERT_EQ(view.nodes.size(), 2u);
    EXPECT_EQ(view.nodes[0].id, 1u);
    EXPECT_EQ(view.nodes[1].id, 2u);

    ASSERT_EQ(view.edges.size(), 1u);
    EXPECT_EQ(view.edges[0].from_node_id, 1u);
    EXPECT_EQ(view.edges[0].to_node_id, 2u);

    EXPECT_EQ(online.players_count, 2u);
    EXPECT_EQ(online.spectators_count, 4u);
    ASSERT_EQ(online.cursors.size(), 1u);
    EXPECT_EQ(online.cursors[0].nickname, "Player");
    EXPECT_EQ(online.cursors[0].position.x, 150u);
    EXPECT_EQ(online.cursors[0].position.y, 250u);
}

TEST(RemoteGameSessionTests, AppendChatMessageUpdatesHistory) {
    auto net = std::make_shared<MockNetworkClient>();
    client::session::RemoteGameSession session(42, false, net);
    common::protocol::ChatBroadcastMsg msg;
    msg.sender_session_id = 1;
    msg.sender_nickname = "Egor";
    msg.text = "Hello everyone!";

    session.appendChatMessage(msg);

    const auto& state = session.getOnlineState();
    ASSERT_EQ(state.chat_history.size(), 1u);
    EXPECT_EQ(state.chat_history[0].sender_session_id, 1u);
    EXPECT_EQ(state.chat_history[0].sender_nickname, "Egor");
    EXPECT_EQ(state.chat_history[0].text, "Hello everyone!");
}
