#include <imgui.h>

#include "client/ui/ui_manager.h"
#include "common/protocol/messages.h"

namespace client::app_ui {

/**
 * @brief Реализация экрана лобби. Список комнат и кнопки управления.
 * @param Список существующих комнат.
 * @return Действие пользователя.
 */
UiAction UiManager::renderLobby(std::span<const common::protocol::RoomInfoDto> rooms) {
    UiAction action = NoAction{};

    ImGui::SetNextWindowPos(ImVec2(0.0f, 0.0f));
    ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize);
    if (ImGui::Begin("Lobby",
                     nullptr,
                     ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse)) {
        if (ImGui::Button("New game")) {
            action = CreateRoomAction{"New room", 4, 1};
        }
        ImGui::SameLine();
        if (ImGui::Button("Refresh")) {
            action = RefreshLobbyAction{};
        }
        ImGui::SameLine();
        if (ImGui::Button("Menu")) {
            action = ExitToMenuAction{};
        }

        if (ImGui::BeginTable("RoomsTable", 4)) {
            ImGui::TableSetupColumn("Room name");
            ImGui::TableSetupColumn("Difficulty");
            ImGui::TableSetupColumn("Players");
            ImGui::TableSetupColumn("Spectators");

            for (const auto& room : rooms) {
                ImGui::TableNextRow();

                ImGui::TableSetColumnIndex(0);
                if (ImGui::Selectable(room.room_name.c_str(),
                                      selected_room_id_ == room.room_id,
                                      ImGuiSelectableFlags_SpanAllColumns)) {
                    selected_room_id_ = room.room_id;
                }

                ImGui::TableSetColumnIndex(1);
                ImGui::Text("%u", room.difficulty);

                ImGui::TableSetColumnIndex(2);
                ImGui::Text("%u/%u", room.players_count, room.max_players);

                ImGui::TableSetColumnIndex(3);
                ImGui::Text("%u", room.spectators_count);
            }

            ImGui::EndTable();
        }

        // Ищем выбранную комнату.
        const common::protocol::RoomInfoDto* selected_room = nullptr;
        for (const auto& room : rooms) {
            if (selected_room_id_ == room.room_id) {
                selected_room = &room;
                break;
            }
        }

        // Блокирует взаимодействие с виджетами, если комната не выбрана или полная.
        // Все виджеты между BeginDisabled() и EndDisabled() будут заблокированы.
        ImGui::BeginDisabled(selected_room == nullptr || selected_room->players_count >= selected_room->max_players);
        if (ImGui::Button("Play") && selected_room) {
            action = JoinRoomAction{selected_room->room_id, false};
        }
        ImGui::EndDisabled();

        ImGui::SameLine();
        ImGui::BeginDisabled(selected_room == nullptr);
        if (ImGui::Button("Watch") && selected_room) {
            action = JoinRoomAction{selected_room->room_id, true};
        }
        ImGui::EndDisabled();
    }

    ImGui::End();
    return action;
}

}  // namespace client::app_ui
