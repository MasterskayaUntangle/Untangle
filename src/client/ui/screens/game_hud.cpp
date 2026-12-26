#include <imgui.h>

#include "client/session/game_session.h"
#include "client/session/remote_game_session.h"
#include "client/ui/ui_manager.h"

namespace client::app_ui {

/**
 * @brief Renders the game HUD and multiplayer chat.
 * @param state Current game state.
 * @param remote Remote game session or nullptr if game is local.
 * @return User action.
 */
UiAction UiManager::renderGameHud(const session::GameViewState& state, session::RemoteGameSession* remote) {
    UiAction action = NoAction{};

    // Окно верхней панели HUD: позиция в левом верхнем углу,
    // флаги: нельзя перемещать, высота окна подстроиться под содержимое, нельзя свернуть.
    // окно создаётся с Begin и завершается End
    ImGui::SetNextWindowPos(ImVec2(0.0f, 0.0f));
    ImGui::SetNextWindowSize(ImVec2(ImGui::GetIO().DisplaySize.x, 0.0f));
    if (ImGui::Begin("Game",
                     nullptr,
                     ImGuiWindowFlags_NoMove | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoCollapse)) {
        const auto total_seconds = static_cast<unsigned int>(state.elapsed_seconds);
        ImGui::Text("Time: %02u:%02u", total_seconds / 60, total_seconds % 60);

        // SameLine - говорит рисуем в той же строке
        ImGui::SameLine();
        ImGui::Text("Edges: %zu", state.edges.size());

        // Если мы в мультиплеерной игре выставляем Players и Spectators
        if (remote != nullptr) {
            const auto& online = remote->getOnlineState();

            ImGui::SameLine();
            ImGui::Text("Players: %u", online.players_count);

            ImGui::SameLine();
            ImGui::Text("Spectators: %u", online.spectators_count);
        }

        // Кнопка выхода в меню, возвращает ExitToMenuAction.
        ImGui::SameLine();
        if (ImGui::Button("Exit")) {
            action = ExitToMenuAction{};
        }

        // Если задача решена открываем всплывающее окно Win
        if (state.is_solved) {
            ImGui::OpenPopup("Win");
        }
        // BeginPopupModal - всплывающее окно, которое блокирует взаимодействие с другими окнами.
        if (ImGui::BeginPopupModal("Win", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
            ImGui::Text("Puzzle solved!");

            if (ImGui::Button("Back to menu")) {
                action = ExitToMenuAction{};
                ImGui::CloseCurrentPopup();
            }
            ImGui::EndPopup();
        }
    }

    ImGui::End();

    // Часть чата, 1/5 окна
    if (remote != nullptr) {
        const auto& online = remote->getOnlineState();
        const auto display_size = ImGui::GetIO().DisplaySize;

        const float chat_width = display_size.x / 5.0f;

        ImGui::SetNextWindowPos(ImVec2(display_size.x - chat_width, 0));
        ImGui::SetNextWindowSize(ImVec2(chat_width, display_size.y));
        if (ImGui::Begin("Chat",
                         nullptr,
                         ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse)) {
            // TextWrapped - для переноса текста
            for (const auto& message : online.chat_history) {
                ImGui::TextWrapped("%s: %s", message.sender_nickname.c_str(), message.text.c_str());
            }

            const float button_width = 60.0f;  // фиксированная ширина кнопки
            const float spacing = ImGui::GetStyle().ItemSpacing.x;
            ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x - button_width - spacing);
            ImGui::InputText("##message", chat_input_, sizeof(chat_input_));
            ImGui::SameLine();
            if (ImGui::Button("Send", ImVec2(button_width, 0.0f)) && chat_input_[0] != '\0') {
                action = SendChatAction{chat_input_};
                chat_input_[0] = '\0';
            }
        }
        ImGui::End();
    }

    return action;
}

}  // namespace client::app_ui
