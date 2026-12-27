#include "ui_manager.h"

#include <imgui.h>
#include <imgui-SFML.h>
#include <SFML/Graphics.hpp>

#include <iostream>

namespace client::app_ui{

UiManager::UiManager(sf::RenderWindow &window) : window_(window){
}

void UiManager::init(){
    const bool result_init = ImGui::SFML::Init(window_, false);
    if ( !result_init ){
        return;
    }
    ImGuiIO& io = ImGui::GetIO();
    io.Fonts->Clear();

    const std::filesystem::path current_dir = std::filesystem::path(__FILE__).parent_path();
    const std::filesystem::path font_path = current_dir / "resourse" / "LiberationMono-Italic.ttf";
    if ( io.Fonts->AddFontFromFileTTF(font_path.string().c_str(),18.0f,nullptr,
                                     io.Fonts->GetGlyphRangesCyrillic())  == nullptr){
         std::cerr << "error load font!" << std::endl;
    }
    if (!ImGui::SFML::UpdateFontTexture()){
        std::cerr << "Error update fontTexture!" << std::endl;
    }
}

void UiManager::shutdown(){
    ImGui::SFML::Shutdown();
}

void UiManager::processEvent(const sf::Event &event){
    ImGui::SFML::ProcessEvent(window_, event);
}

void UiManager::showError(std::string message){
    error_message_ = std::move(message);
}

void UiManager::renderErrorPopup(){
    if (!error_message_.has_value()){
        return;
    }
    if (!ImGui::IsPopupOpen("Ошибка")) {
        ImGui::OpenPopup("Ошибка");
    }
    const ImVec2 center = ImGui::GetMainViewport()->GetCenter();
    ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(420.0f, 0.0f), ImGuiCond_Always);
    if ( ImGui::BeginPopupModal("Ошибка", nullptr, ImGuiWindowFlags_AlwaysAutoResize) ){
        ImGui::TextWrapped("%s", error_message_->c_str());
        if ( ImGui::Button("ОК") ){
            error_message_.reset();
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
    }

}
}
