#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "client/network/network_client.h"
#include "client/session/game_session.h"
#include "common/math/point2d.h"
#include "common/protocol/messages.h"

namespace client::session {

struct OnlineRoomState {
    std::vector<common::protocol::PlayerCursorDto> cursors;
    std::vector<common::protocol::ChatBroadcastMsg> chat_history;
    std::uint32_t players_count{0};
    std::uint32_t spectators_count{0};
};

class RemoteGameSession : public IGameSession {
public:
    RemoteGameSession(std::uint32_t room_id, bool is_spectator, std::shared_ptr<client::network::INetworkClient> net);

    void onNodeGrab(std::uint32_t node_id) override;
    void onNodeDrag(std::uint32_t node_id, common::math::Point2D new_pos) override;
    void onNodeRelease(std::uint32_t node_id) override;
    void update(double /*dt*/) override {}

    /**
     * @brief Отправляет сообщение в чат игровой комнаты.
     * @param text Текст отправляемого сообщения.
     * @note Зрителям также разрешено отправлять сообщения.
     */
    void sendChatMessage(std::string text);

    /**
     * @brief Обновляет игровое состояние и состояние комнаты на основе снапшота сервера.
     * @param snapshot Снапшот игровой комнаты, полученный от сервера.
     * @note Снапшоты других комнат игнорируются.
     *       История чата и статус зрителя сохраняются.
     */
    void applySnapshot(const common::protocol::GameStateSnapshotMsg& snapshot);

    /**
     * @brief Добавляет полученное от сервера сообщение в историю чата.
     * @param msg Сообщение, полученное от сервера.
     */
    void appendChatMessage(const common::protocol::ChatBroadcastMsg& msg);

    [[nodiscard]] const GameViewState& getViewState() const noexcept override {
        return view_state_;
    }

    [[nodiscard]] const OnlineRoomState& getOnlineState() const noexcept {
        return online_state_;
    }

private:
    std::uint32_t room_id_;
    std::shared_ptr<client::network::INetworkClient> net_client_;
    GameViewState view_state_;
    OnlineRoomState online_state_;
};
}  // namespace client::session
