#pragma once

#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/VertexArray.hpp>

#include "renderer.h"

namespace client::app_ui {

class SfmlRenderer : public IRenderer {
public:
    SfmlRenderer(sf::RenderWindow& window) : window_(window) {}

    void beginFrame() override {
        window_.clear(sf::Color::Black);
    }
    void renderGraph(const client::session::GameViewState& /*state*/,
                     std::optional<std::uint32_t> /*hovered*/) override {}
    void renderRemoteCursors(std::span<const common::protocol::PlayerCursorDto> /*cursors*/) override {}
    void endFrame() override {}
    common::math::Point2D screenToWorld(int /*sx*/, int /*sy*/) override {
        return {};
    }

private:
    sf::RenderWindow& window_;
    sf::Font font_;
    sf::VertexArray edge_vertices_;
    sf::CircleShape node_shape_;
};

}  // namespace client::app_ui
