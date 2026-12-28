#pragma once
#include <cstddef>  // std::size_t
#include <cstdint>  // uint32_t

#include "../math/point2d.h"
#include "graph.h"

namespace common::game {

/**
 * @brief Игровой движок головоломки Untangle.
 *
 * Управляет захватом и перемещением вершин, подсчётом
 * пересечений рёбер, временем партии и состоянием победы.
 *
 * @note Не зависит от графического интерфейса и сетевого слоя.
 * @invariant Каждая вершина может быть захвачена не более чем одним игроком.
 * @invariant Количество пересечений соответствует текущему состоянию графа.
 * @invariant Время партии не увеличивается, пока головоломка решена.
 */
class UntangleEngine {
public:
    /**
     * @brief Создаёт игровой движок с заданным графом и размерами поля.
     * @param initial_graph Исходный граф головоломки.
     * @param width Ширина игрового поля.
     * @param height Высота игрового поля.
     * @note Выполняет начальный подсчёт пересечений рёбер
     * и определяет состояние решения головоломки.
     */
    UntangleEngine(const Graph& initial_graph, uint32_t width, uint32_t height);

    /**
     * @brief Выполняет попытку захвата вершины игроком.
     * @param player_id Идентификатор игрока.
     * @param node_id Идентификатор вершины.
     * @return true, если вершина успешно захвачена или уже
     * принадлежит текущему игроку.
     * @return false, если вершина не существует или захвачена
     * другим игроком.
     */
    [[nodiscard]] bool trySelectNode(uint32_t player_id, uint32_t node_id);

    /**
     * @brief Выполняет попытку перемещения захваченной вершины.
     * @param player_id Идентификатор игрока.
     * @param node_id Идентификатор перемещаемой вершины.
     * @param new_pos Желаемые координаты вершины.
     * @return true при успешном перемещении.
     * @return false, если вершина не существует, не захвачена
     * текущим игроком или перемещение завершилось неудачей.
     * @note Координаты ограничиваются границами игрового поля
     * с учётом радиуса вершины.
     * @note После успешного перемещения обновляются количество
     * пересечений рёбер и состояние решения головоломки.
     */
    [[nodiscard]] bool moveNode(uint32_t player_id, uint32_t node_id, common::math::Point2D new_pos);

    /**
     * @brief Освобождает вершину, захваченную указанным игроком.
     * @param player_id Идентификатор игрока.
     * @param node_id Идентификатор освобождаемой вершины.
     * @note Если вершина не существует, свободна или захвачена
     * другим игроком, её состояние не изменяется.
     */
    void releaseNode(uint32_t player_id, uint32_t node_id);

    /**
     * @brief Освобождает все вершины, захваченные указанным игроком.
     * @param player_id Идентификатор игрока.
     * @note Вершины, захваченные другими игроками, остаются
     * без изменений.
     */
    void releaseAllByPlayer(uint32_t player_id);

    /**
     * @brief Обновляет время игровой партии.
     * @param dt Время в секундах, прошедшее с предыдущего обновления.
     * @note Неконечные и неположительные значения dt игнорируются.
     * @note Время увеличивается только до тех пор, пока
     * головоломка находится в нерешённом состоянии.
     */
    void tick(double dt) noexcept;

    /** @brief Возвращает текущее состояние графа для чтения. */
    [[nodiscard]] const Graph& getGraph() const noexcept {
        return graph_;
    }

    /** @brief Возвращает прошедшее время партии в секундах. */
    [[nodiscard]] double getElapsedSeconds() const noexcept {
        return elapsed_seconds_;
    }

    /** @brief Возвращает количество пересечений рёбер. */
    [[nodiscard]] std::size_t getIntersectionsCount() const noexcept {
        return intersections_count_;
    }

    /** @brief Возвращает true, если головоломка решена. */
    [[nodiscard]] bool isSolved() const noexcept {
        return is_solved_;
    }

private:
    Graph graph_;
    uint32_t field_width_ = 10000;
    uint32_t field_height_ = 10000;
    double elapsed_seconds_ = 0.0;
    std::size_t intersections_count_ = 0;
    bool is_solved_ = false;

    /**
     * @brief Ограничивает координаты вершины границами игрового поля.
     * @param pos Исходные координаты вершины.
     * @param margin Отступ от границ поля, равный радиусу вершины.
     * @return Скорректированные координаты вершины.
     * @note Если вершина не помещается по одной из осей, её центр
     * располагается посередине этой оси.
     */
    common::math::Point2D clampToField(common::math::Point2D pos, uint32_t margin) const noexcept;
};

}  // namespace common::game
