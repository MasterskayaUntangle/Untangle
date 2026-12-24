#include <imgui.h>

#include "ui_manager.h"
#include "../config/client_config.h"

namespace client::app_ui{
UiAction UiManager::renderMainMenu(config::ClientConfig& config){
    UiAction action = NoAction{};
    ImGui::Begin("Главное меню");
    if (ImGui::Button("Локальная игра")){
        action = StartLocalAction{};
    }
    if (ImGui::Button("Сетевая игра")){
        show_connect_popup_ = true;
    }
    if (show_connect_popup_ && !ImGui::IsPopupOpen("Подключение к серверу")) {
        ImGui::OpenPopup("Подключение к серверу");
        if (ImGui::BeginPopupModal("Подключение к серверу", &show_connect_popup_,
                                   ImGuiWindowFlags_AlwaysAutoResize))
        {
            char* buf = config.server_host.data();
            ImGui::InputText("Сервер", buf,config.server_host.size());
        }
        int port = static_cast<int>(config.server_port);
        if ( ImGui::InputInt("Порт",&port)){
            config.server_port = static_cast<uint16_t>
        }

    }
}
}
