#include <SFML/Graphics.hpp>
#include <imgui-SFML.h>
#include <imgui.h>

#include "client/ui/ui_manager.h"
#include "common/protocol/messages.h"

int main() {
    // sf::RenderWindow window(sf::VideoMode({1280, 720}), "SFML works!");
    // window.setFramerateLimit(60);

    // if (!ImGui::SFML::Init(window)) {
    //     return 1;
    // }
    // sf::Clock deltaClock;

    // client::app_ui::UiManager ui(window);
    // const std::vector<common::protocol::RoomInfoDto> rooms{{1, "Room 1", 1, 2, 4, 0, false},
    //                                                        {2, "Room 2", 3, 4, 4, 2, false},
    //                                                        {3, "Room 3", 2, 1, 4, 1, false}};

    // while (window.isOpen()) {
    //     while (const auto event = window.pollEvent()) {
    //         ImGui::SFML::ProcessEvent(window, *event);

    //         if (event->is<sf::Event::Closed>()) {
    //             window.close();
    //         }
    //     }
    //     ImGui::SFML::Update(window, deltaClock.restart());
    //     ui.renderLobby({rooms});
    //     window.clear();
    //     ImGui::SFML::Render(window);
    //     window.display();
    // }

    // ImGui::SFML::Shutdown();
    return 0;
}
