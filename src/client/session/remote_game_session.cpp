#include "remote_game_session.h"

#include <stdexcept>
#include <utility>

namespace client::session {

RemoteGameSession::RemoteGameSession(std::uint32_t room_id,
                                     bool is_spectator,
                                     std::shared_ptr<client::network::INetworkClient> net) :
    room_id_(room_id), net_client_(std::move(net)) {
    if (!net_client_) {
        throw std::invalid_argument("Network client cannot be null");
    }

    view_state_.is_read_only = is_spectator;
}

void RemoteGameSession::onNodeGrab(std::uint32_t node_id) {
    if (view_state_.is_read_only) {
        return;
    }

    common::protocol::SelectNodeMsg msg{node_id};
    net_client_->sendPacket(msg);
}

void RemoteGameSession::onNodeDrag(std::uint32_t node_id, common::math::Point2D new_pos) {
    if (view_state_.is_read_only) {
        return;
    }

    common::protocol::MoveNodeMsg msg{node_id, new_pos};
    net_client_->sendPacket(msg);
}

void RemoteGameSession::onNodeRelease(std::uint32_t node_id) {
    if (view_state_.is_read_only) {
        return;
    }

    common::protocol::ReleaseNodeMsg msg{node_id};
    net_client_->sendPacket(msg);
}

void RemoteGameSession::sendChatMessage(std::string text) {
    if (text.empty()) {
        return;
    }

    common::protocol::ChatMessageMsg msg{std::move(text)};
    net_client_->sendPacket(msg);
}

void RemoteGameSession::appendChatMessage(const common::protocol::ChatBroadcastMsg& msg) {
    online_state_.chat_history.push_back(msg);
}

void RemoteGameSession::applySnapshot(const common::protocol::GameStateSnapshotMsg& snapshot) {
    if (snapshot.room_id != room_id_) {
        return;
    }

    view_state_.nodes = snapshot.nodes;
    view_state_.edges = snapshot.edges;
    view_state_.elapsed_seconds = snapshot.elapsed_seconds;
    view_state_.intersections_count = snapshot.intersections_count;
    view_state_.is_solved = snapshot.is_solved;
    online_state_.cursors = snapshot.cursors;
    online_state_.players_count = snapshot.players_count;
    online_state_.spectators_count = snapshot.spectators_count;
}

}  // namespace client::session
