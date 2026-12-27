#include "ui_manager.h"
#include "../config/client_config.h"

#include <imgui.h>
#include <algorithm>
#include <array>
#include <cstdint>

namespace{
struct LocalLevelInfo {
    std::uint32_t index;
    client::app_ui::Difficulty difficulty;
};

constexpr std::array<LocalLevelInfo, 3> kLocalLevels{{
                                                      {0, client::app_ui::Difficulty::Easy},
                                                      {1, client::app_ui::Difficulty::Medium},
                                                      {2, client::app_ui::Difficulty::Hard},
                                                      }};

const char* difficultyToString(client::app_ui::Difficulty difficulty) {
    switch (difficulty) {
        case client::app_ui::Difficulty::Easy:
            return "Лёгкий";
        case client::app_ui::Difficulty::Medium:
            return "Средний";
        case client::app_ui::Difficulty::Hard:
            return "Сложный";
    }
    return "Неизвестно";
}

ImGuiWindowFlags getWindowFlags(){
    ImGuiWindowFlags window_flags =
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoCollapse |
        ImGuiWindowFlags_NoMove;
    return window_flags;
}

void centerNextWindow(ImVec2 size = ImVec2(0.0f, 0.0f), ImGuiCond cond = ImGuiCond_Appearing) {
    const ImVec2 center = ImGui::GetMainViewport()->GetCenter();
    ImGui::SetNextWindowPos(center, cond, ImVec2(0.5f, 0.5f));
    if (size.x > 0.0f || size.y > 0.0f) {
        ImGui::SetNextWindowSize(size, cond);
    }
}

bool renderStringInput(const char* label,
                       std::string& target,
                       const char* hint = nullptr,
                       ImGuiInputTextFlags flags = 0,
                       ImGuiInputTextCallback callback = nullptr) {
    std::array<char, 256> buffer{};
    const std::size_t len = std::min(target.size(), buffer.size() - 1);
    std::copy_n(target.begin(), len, buffer.begin());

    const bool changed = hint
                             ? ImGui::InputTextWithHint(label, hint, buffer.data(), buffer.size(), flags, callback)
                             : ImGui::InputText(label, buffer.data(), buffer.size(), flags, callback);

    if (changed) {
        target = buffer.data();
    }
    return changed;
}

int ipCharFilter(ImGuiInputTextCallbackData* data) {
    const ImWchar ch = data->EventChar;
    return ((ch >= '0' && ch <= '9') || ch == '.') ? 0 : 1;
}

std::optional<client::app_ui::ConnectServerAction>
renderConnectPopup( client::config::ClientConfig& config, bool& is_open){
    if (is_open) {
        ImGui::OpenPopup("Подключение к серверу");
    }

    centerNextWindow();
    if (!ImGui::BeginPopupModal("Подключение к серверу", &is_open, ImGuiWindowFlags_AlwaysAutoResize)) {
        return std::nullopt;
    }

    std::optional<client::app_ui::ConnectServerAction> result;

    renderStringInput("Имя игрока", config.last_nickname);
    renderStringInput("Сервер", config.server_host, "127.0.0.1",
                      ImGuiInputTextFlags_CallbackCharFilter, ipCharFilter);

    int port = static_cast<int>(config.server_port);
    if (ImGui::InputInt("Порт", &port)) {
        config.server_port = static_cast<std::uint16_t>(std::clamp(port, 1, 65535));
    }

    ImGui::Spacing();
    const bool is_invalid = config.server_host.empty() || config.last_nickname.empty();
    ImGui::BeginDisabled(is_invalid);
    if (ImGui::Button("Подключиться", ImVec2(-1.0f, 30.0f))) {
        result = client::app_ui::ConnectServerAction{
            config.server_host,
            config.server_port,
            config.last_nickname
        };
        is_open = false;
        ImGui::CloseCurrentPopup();
    }
    ImGui::EndDisabled();

    if (ImGui::Button("Назад в меню", ImVec2(-1.0f, 30.0f))) {
        is_open = false;
        ImGui::CloseCurrentPopup();
    }

    ImGui::EndPopup();
    return result;
}

}//namespace

namespace client::app_ui{
UiAction UiManager::renderMainMenu(config::ClientConfig& config){
    if (show_level_select_) {
        UiAction level_action = renderLevelSelect(config.max_unlocked_level);
        if (std::holds_alternative<ExitToMenuAction>(level_action)) {
            show_level_select_ = false;
            return NoAction{};
        }
        if (std::holds_alternative<StartLocalAction>(level_action)) {
            show_level_select_ = false;
        }
        return level_action;
    }

    UiAction action = NoAction{};
    centerNextWindow(ImVec2(480.0f, 260.0f), ImGuiCond_Always);

    if (ImGui::Begin("Главное меню", nullptr, getWindowFlags())) {
        if (ImGui::Button("Локальная игра", ImVec2(-1.0f, 45.0f))) {
            show_level_select_ = true;
        }
        ImGui::Spacing();
        if (ImGui::Button("Сетевая игра", ImVec2(-1.0f, 45.0f))) {
            show_connect_popup_ = true;
        }
    }
    ImGui::End();

    if (auto connect_action = renderConnectPopup(config, show_connect_popup_)) {
        action = std::move(*connect_action);
    }

    renderErrorPopup();
    return action;
}

UiAction UiManager::renderLevelSelect(std::uint32_t max_level){
    UiAction action = NoAction{};
    centerNextWindow(ImVec2(480.0f, 260.0f), ImGuiCond_Always);
    if (ImGui::Begin("Выбор уровня", nullptr, getWindowFlags())) {
        ImGui::Text("Выберите сложность:");
        ImGui::Separator();
        ImGui::Spacing();

        for (std::size_t i = 0; i < kLocalLevels.size(); ++i) {
            const auto& level = kLocalLevels[i];
            const bool is_locked = (level.index > max_level);

            ImGui::BeginDisabled(is_locked);

            std::string label = "Уровень " + std::to_string(level.index + 1) +
                                "\n(" + difficultyToString(level.difficulty) + ")";
            label += "##level_" + std::to_string(level.index);

            if (ImGui::Button(label.c_str(), ImVec2(130.0f, 70.0f))) {
                action = StartLocalAction{level.index};
            }
            ImGui::EndDisabled();
            if (i + 1 < kLocalLevels.size()) {
                ImGui::SameLine();
            }
        }
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();

        if (ImGui::Button("Назад в меню", ImVec2(-1.0f, 30.0f))) {
            action = ExitToMenuAction{};
        }
    }
    ImGui::End();
    renderErrorPopup();
    return action;
}
}
