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
    if ( io.Fonts->AddFontFromFileTTF("resource/LiberationMono-Italic.ttf",18.0f,nullptr,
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
