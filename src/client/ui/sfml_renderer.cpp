#include "client/ui/sfml_renderer.h"

#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Vertex.hpp>
#include <algorithm>
#include <cmath>

#include "common/game/level_generator.h"

namespace client::app_ui {

WorldViewport::WorldViewport(std::uint32_t width, std::uint32_t height) :
    scale_(static_cast<double>(std::min(width, height)) /
           static_cast<double>(common::game::LevelGenerator::kDefaultFieldSize)),
    offset_x_(
        (static_cast<double>(width) - static_cast<double>(common::game::LevelGenerator::kDefaultFieldSize) * scale_) /
        2.0),
    offset_y_(
        (static_cast<double>(height) - static_cast<double>(common::game::LevelGenerator::kDefaultFieldSize) * scale_) /
        2.0) {}

double WorldViewport::scale() const {
    if (!(scale_ > 0.0) || !std::isfinite(scale_)) {
        return {};
    }
    return scale_;
}

/// @brief Переводит точку из мирового пространства в экранное.
///
/// Оси мирового и экранного пространств направлены одинаково:
/// начало находится в левом верхнем углу, координата Y растёт вниз.
/// Равномерный масштаб сохраняет пропорции квадрата поля.
/// Смещённая по осям позиция центрирует поле с учётом отступов.
std::array<double, 2> WorldViewport::worldToScreen(common::math::Point2D point) const {
    return {
        offset_x_ + point.x * scale_,
        offset_y_ + point.y * scale_,
    };
}

/// @brief Переводит точку экрана в мировое пространство.
///
/// Пиксели в центральном или боковых отступах ограничиваются
/// ближайшей допустимой границей мирового квадрата.
common::math::Point2D WorldViewport::screenToWorld(int sx, int sy) const {
    if (scale_ == 0.0) {
        return {};
    }

    const auto world_size = static_cast<double>(common::game::LevelGenerator::kDefaultFieldSize);
    const auto x = std::clamp((static_cast<double>(sx) - offset_x_) / scale_, 0.0, world_size);
    const auto y = std::clamp((static_cast<double>(sy) - offset_y_) / scale_, 0.0, world_size);

    return {
        static_cast<std::uint32_t>(std::lround(x)),
        static_cast<std::uint32_t>(std::lround(y)),
    };
}

SfmlRenderer::SfmlRenderer(sf::RenderWindow& window) :
    window_(window), remote_cursor_shape_(5.0F), viewport_(window.getSize().x, window.getSize().y),
    viewport_width_(window.getSize().x), viewport_height_(window.getSize().y) {
    edge_vertices_.setPrimitiveType(sf::PrimitiveType::Lines);
    remote_cursor_shape_.setOrigin({5.0F, 5.0F});
}

void SfmlRenderer::beginFrame() {
    updateViewport();
    window_.clear(sf::Color::Black);
}

void SfmlRenderer::renderGraph(const client::session::GameViewState& state, std::optional<std::uint32_t> hovered) {
    const auto viewport = currentViewport();
    node_positions_.clear();
    node_positions_.reserve(state.nodes.size());
    for (const auto& node : state.nodes) {
        node_positions_.emplace(node.id, node.position);
    }

    edge_vertices_.clear();
    for (const auto& edge : state.edges) {
        const auto from = node_positions_.find(edge.from_node_id);
        const auto to = node_positions_.find(edge.to_node_id);
        if (from == node_positions_.end() || to == node_positions_.end()) {
            continue;
        }

        const auto from_screen = viewport.worldToScreen(from->second);
        const auto to_screen = viewport.worldToScreen(to->second);
        const auto color = edge.is_intersecting ? sf::Color::Red : sf::Color::Green;

        edge_vertices_.append(sf::Vertex(toScreenPosition(from_screen), color));
        edge_vertices_.append(sf::Vertex(toScreenPosition(to_screen), color));
    }
    window_.draw(edge_vertices_);

    for (const auto& node : state.nodes) {
        const auto screen_position = viewport.worldToScreen(node.position);
        const auto radius = static_cast<float>(node.radius * viewport.scale());
        const auto is_hovered = hovered == node.id;
        const auto is_locked = node.locked_by.has_value();

        node_shape_.setRadius(radius);
        node_shape_.setOrigin({radius, radius});
        node_shape_.setPosition(toScreenPosition(screen_position));

        if (is_hovered) {
            node_shape_.setFillColor(sf::Color(255, 220, 0));
            node_shape_.setOutlineColor(sf::Color::White);
            node_shape_.setOutlineThickness(2.0F);
        } else if (is_locked) {
            node_shape_.setFillColor(sf::Color(80, 170, 255));
            node_shape_.setOutlineColor(sf::Color(200, 230, 255));
            node_shape_.setOutlineThickness(2.0F);
        } else {
            node_shape_.setFillColor(sf::Color(220, 225, 235));
            node_shape_.setOutlineThickness(0.0F);
        }

        window_.draw(node_shape_);
    }
}

void SfmlRenderer::renderRemoteCursors(std::span<const common::protocol::PlayerCursorDto> cursors) {
    const auto viewport = currentViewport();
    for (const auto& cursor : cursors) {
        const auto screen_position = viewport.worldToScreen(cursor.position);
        remote_cursor_shape_.setPosition(toScreenPosition(screen_position));
        remote_cursor_shape_.setFillColor(colorFromRgba(cursor.color_rgba));
        remote_cursor_shape_.setOutlineColor(sf::Color::White);
        remote_cursor_shape_.setOutlineThickness(1.0F);
        window_.draw(remote_cursor_shape_);
    }
}

void SfmlRenderer::endFrame() {
    window_.display();
}

common::math::Point2D SfmlRenderer::screenToWorld(int sx, int sy) {
    return currentViewport().screenToWorld(sx, sy);
}

void SfmlRenderer::updateViewport() {
    const auto size = window_.getSize();
    if (size.x != viewport_width_ || size.y != viewport_height_) {
        viewport_ = WorldViewport(size.x, size.y);
        viewport_width_ = size.x;
        viewport_height_ = size.y;
    }
}

const WorldViewport& SfmlRenderer::currentViewport() {
    updateViewport();
    return viewport_;
}

sf::Vector2f SfmlRenderer::toScreenPosition(const std::array<double, 2>& position) {
    return {static_cast<float>(position[0]), static_cast<float>(position[1])};
}

sf::Color SfmlRenderer::colorFromRgba(std::uint32_t rgba) {
    return {
        static_cast<std::uint8_t>((rgba >> 24U) & 0xFFU),
        static_cast<std::uint8_t>((rgba >> 16U) & 0xFFU),
        static_cast<std::uint8_t>((rgba >> 8U) & 0xFFU),
        static_cast<std::uint8_t>(rgba & 0xFFU),
    };
}

}  // namespace client::app_ui
