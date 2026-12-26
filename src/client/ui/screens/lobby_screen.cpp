#include <imgui.h>

#include "client/ui/ui_manager.h"
#include "common/protocol/messages.h"

namespace client::app_ui {

/**
 * @brief Реализация экрана лобби. Список комнат и кнопки управления.
 * @param rooms Список существующих комнат.
 * @return Действие пользователя.
 */
UiAction UiManager::renderLobby(std::span<const common::protocol::RoomInfoDto> rooms) {
    UiAction action = NoAction{};

    // Окно лобби и его параметры. Позиция в левом верхнем углу, размер во весь экран.
    // Нельзя изменять размер, перемещать, сворачивать.
    ImGui::SetNextWindowPos(ImVec2(0.0f, 0.0f));
    ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize);
    if (ImGui::Begin("Lobby",
                     nullptr,
                     ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse)) {
        // Кнопка создания новой комнаты, возвращает CreateRoomAction
        if (ImGui::Button("New game")) {
            action = CreateRoomAction{"New room", 4, 1};
        }
        // Кнопка обновления списка комнат
        ImGui::SameLine();
        if (ImGui::Button("Refresh")) {
            action = RefreshLobbyAction{};
        }
        // Кнопка выхода в главное меню
        ImGui::SameLine();
        if (ImGui::Button("Menu")) {
            action = ExitToMenuAction{};
        }

        // Таблица комнат
        if (ImGui::BeginTable("RoomsTable", 4)) {
            // Задаём заголовки таблицы
            ImGui::TableSetupColumn("Room name");
            ImGui::TableSetupColumn("Difficulty");
            ImGui::TableSetupColumn("Players");
            ImGui::TableSetupColumn("Spectators");
            ImGui::TableHeadersRow();
            // Проходим по всем комнатам и заполняем строки таблицы
            for (const auto& room : rooms) {
                ImGui::TableNextRow();

                // Колонка 0 - Room Name
                // Selectable - кликабельная строка, SpanAllColumns - кликабельна
                // вся строка по всем колонкам. При клике запоминаем выбранную комнату
                ImGui::TableSetColumnIndex(0);
                if (ImGui::Selectable(room.room_name.c_str(),
                                      selected_room_id_ == room.room_id,
                                      ImGuiSelectableFlags_SpanAllColumns)) {
                    selected_room_id_ = room.room_id;
                }

                // Колонка 1 - Difficulty
                ImGui::TableSetColumnIndex(1);
                ImGui::Text("%u", room.difficulty);

                // Колонка 2 - Players
                ImGui::TableSetColumnIndex(2);
                ImGui::Text("%u/%u", room.players_count, room.max_players);

                // Колонка 3 - Spectators
                ImGui::TableSetColumnIndex(3);
                ImGui::Text("%u", room.spectators_count);
            }

            ImGui::EndTable();
        }

        // Ищем выбранную комнату по сохранённому id
        const common::protocol::RoomInfoDto* selected_room = nullptr;
        for (const auto& room : rooms) {
            if (selected_room_id_ == room.room_id) {
                selected_room = &room;
                break;
            }
        }
        // Если комната исчезнет, не будет висячей ссылки
        if (!selected_room) {
            selected_room_id_.reset();
        }

        // Блокирует взаимодействие с виджетами, если комната не выбрана или полная.
        // Все виджеты между BeginDisabled() и EndDisabled() будут заблокированы.
        ImGui::BeginDisabled(selected_room == nullptr || selected_room->players_count >= selected_room->max_players);
        // Кнопка входа в комнату как игрок, возвращает JoinRoomAction
        // с as_spectator = false. Недоступна, если комната не выбрана или полная
        if (ImGui::Button("Play") && selected_room) {
            action = JoinRoomAction{selected_room->room_id, false};
        }
        ImGui::EndDisabled();

        // Кнопка входа в комнату как зритель — возвращает JoinRoomAction
        // с as_spectator = true. Блокируется, если комната не выбрана
        ImGui::SameLine();
        ImGui::BeginDisabled(selected_room == nullptr);
        if (ImGui::Button("Watch") && selected_room) {
            action = JoinRoomAction{selected_room->room_id, true};
        }
        ImGui::EndDisabled();
    }

    // Завершаем окно лобби, End всегда парный к Begin
    ImGui::End();
    // Возвращаем действие или NoAction
    return action;
}

}  // namespace client::app_ui
