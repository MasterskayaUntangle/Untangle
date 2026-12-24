#pragma once

#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/VertexArray.hpp>
#include <SFML/System/Vector2.hpp>
#include <array>
#include <cstdint>
#include <optional>
#include <unordered_map>

#include "renderer.h"

namespace client::app_ui {

/**
 * @brief Преобразует координаты между мировым квадратом и экраном окна.
 *
 * Мировое поле имеет размер, заданный LevelGenerator::kDefaultFieldSize.
 * Масштабирование равномерное: меньшая сторона окна задаёт размер поля,
 * а отступы центрируют его по другой оси.
 */
class WorldViewport {
public:
    /**
     * @brief Создаёт область просмотра для размеров окна.
     * @param width Ширина окна в пикселях.
     * @param height Высота окна в пикселях.
     */
    WorldViewport(std::uint32_t width, std::uint32_t height);

    /// @brief Возвращает масштаб из мировых координат в экранные пиксели.
    [[nodiscard]] double scale() const;

    /**
     * @brief Преобразует мировую точку в экранные координаты.
     * @param point Точка в мировом пространстве.
     * @return Пара координат `[x, y]` в пикселях экрана.
     */
    [[nodiscard]] std::array<double, 2> worldToScreen(common::math::Point2D point) const;

    /**
     * @brief Преобразует экранную точку в мировые координаты.
     *
     * Координаты в отступах ограничиваются границами мирового поля.
     * @param sx Горизонтальная координата экрана.
     * @param sy Вертикальная координата экрана.
     * @return Ближайшая допустимая точка в мировом пространстве.
     */
    [[nodiscard]] common::math::Point2D screenToWorld(int sx, int sy) const;

private:
    double scale_;
    double offset_x_;
    double offset_y_;
};

class SfmlRenderer : public IRenderer {
public:
    /// @brief Создаёт рендерер для существующего SFML-окна.
    explicit SfmlRenderer(sf::RenderWindow& window);

    /// @brief Начинает кадр и очищает окно чёрным цветом.
    void beginFrame() override;

    /**
     * @brief Отрисовывает нити и вершины игрового графа.
     * @param state Текущее состояние графа для отображения.
     * @param hovered Идентификатор вершины под курсором, если он есть.
     */
    void renderGraph(const client::session::GameViewState& state, std::optional<std::uint32_t> hovered) override;

    /// @brief Отрисовывает курсоры удалённых игроков.
    void renderRemoteCursors(std::span<const common::protocol::PlayerCursorDto> cursors) override;

    /// @brief Завершает кадр и выводит его в окно.
    void endFrame() override;

    /**
     * @brief Преобразует экранные координаты в мировые.
     * @param sx Горизонтальная координата экрана.
     * @param sy Вертикальная координата экрана.
     */
    common::math::Point2D screenToWorld(int sx, int sy) override;

private:
    void updateViewport();
    [[nodiscard]] const WorldViewport& currentViewport();
    [[nodiscard]] static sf::Vector2f toScreenPosition(const std::array<double, 2>& position);
    /// @brief Преобразует формат protocol RGBA (`0xRRGGBBAA`) в sf::Color.
    [[nodiscard]] static sf::Color colorFromRgba(std::uint32_t rgba);

private:
    sf::RenderWindow& window_;
    sf::VertexArray edge_vertices_;
    sf::CircleShape node_shape_;
    sf::CircleShape remote_cursor_shape_;
    WorldViewport viewport_;
    std::unordered_map<std::uint32_t, common::math::Point2D> node_positions_;
    std::uint32_t viewport_width_;
    std::uint32_t viewport_height_;
};

}  // namespace client::app_ui
