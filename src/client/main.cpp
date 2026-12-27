#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/Window/Event.hpp>
#include <imgui-SFML.h>
#include <imgui.h>

#include <iostream>
#include <variant>

#include "ui/ui_manager.h"
#include "ui/ui_action.h"

#include "config/client_config.h"

int main() {
    client::config::ClientConfig config;
    sf::RenderWindow window(
        sf::VideoMode({config.window_width, config.window_height}),
        "UI Test - ImGui-SFML 3.0"
        );
    window.setFramerateLimit(60);

    client::app_ui::UiManager ui_manager(window);
    ui_manager.init();

    sf::Clock delta_clock;
    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            ui_manager.processEvent(*event);

            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }
        ImGui::SFML::Update(window, delta_clock.restart());
        auto action = ui_manager.renderMainMenu(config);
        if (const auto* connect_act = std::get_if<client::app_ui::ConnectServerAction>(&action)) {
            ui_manager.showError(
                "Ошибка 503 (Service Unavailable): Не удалось подключиться к " +
                connect_act->host + ":" + std::to_string(connect_act->port)
                );
        }
        window.clear(sf::Color(30, 30, 35));
        ImGui::SFML::Render(window);
        window.display();
    }

    ui_manager.shutdown();
    return 0;
}
