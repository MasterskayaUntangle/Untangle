#pragma once

#include <cstdint>
#include <optional>
#include <utility>

#include "common/game/level_generator.h"
#include "common/game/untangle_engine.h"  // UntangleEngine
#include "game_session.h"                 // GameViewState

namespace client::session {

/**
 * @brief Локальная игровая сессия.
 *
 * Управляет одной игровой сессией на стороне клиента: хранит движок
 * уровня, транслирует ввод игрока в вызовы движка и поддерживает актуальное представление
 * состояния для отрисовки.
 *
 * Сессия не владеет логикой игры — вся игровая логика находится
 * в common::game::UntangleEngine. Сессия лишь делегирует ввод и
 * синхронизирует GameViewState.
 *
 * Ввод игнорируется, когда уровень решён (is_read_only == true):
 * после решения узлы двигать нельзя.
 */
class LocalGameSession : public IGameSession {
public:
    /**
     * @brief Создаёт сессию для уровня с указанным индексом.
     *
     * Генерирует граф уровня через LevelGenerator::generateLevel и
     * инициализирует движок полем kDefaultFieldSize * kDefaultFieldSize.
     * После создания view_state_ уже содержит актуальное состояние графа.
     *
     * @param level_index Индекс уровня, передаваемый в LevelGenerator.
     */
    explicit LocalGameSession(std::uint32_t level_index);

    /**
     * @brief Создаёт сессию поверх готового движка.
     *
     * Полезно для тестов и кастомных уровней: движок можно подготовить
     * (решить уровень, выставить таймер, залочить узлы) до создания сессии.
     * После создания view_state_ синхронизируется с состоянием движка.
     *
     * @param engine Готовый движок. Сессия забирает его по значению.
     */
    explicit LocalGameSession(common::game::UntangleEngine engine);

    /**
     * @brief Обрабатывает захват узла игроком.
     *
     * Пытается выбрать узел через UntangleEngine::trySelectNode.
     * При успехе запоминает узел как перетаскиваемый. Если уровень
     * решён (is_read_only == true), вызов игнорируется.
     *
     * @param node_id Идентификатор узла, который игрок пытается захватить.
     */
    void onNodeGrab(std::uint32_t node_id) override;

    /**
     * @brief Обрабатывает перетаскивание узла в новую позицию.
     *
     * Перемещает узел, только если он был предварительно захвачен
     * и идентификатор совпадает с сохранённым
     * dragged_node_. Позиция передаётся в UntangleEngine::moveNode,
     * который выполняет клампинг к полю с учётом радиуса узла.
     * После перемещения view_state_ синхронизируется с движком.
     *
     * Если уровень решён, вызов игнорируется.
     *
     * @param node_id Идентификатор перетаскиваемого узла.
     * @param new_pos Желаемая позиция узла в координатах поля.
     */
    void onNodeDrag(std::uint32_t node_id, common::math::Point2D new_pos) override;

    /**
     * @brief Обрабатывает отпускание узла игроком.
     *
     * Освобождает узел в движке через UntangleEngine::releaseNode
     * и сбрасывает сохранённое состояние перетаскивания. Безопасен
     * для несуществующих узлов и узлов, не захваченных этим игроком.
     *
     * @param node_id Идентификатор отпускаемого узла.
     */
    void onNodeRelease(std::uint32_t node_id) override;

    /**
     * @brief Продвигает сессию на заданный шаг времени.
     *
     * Передаёт dt в UntangleEngine::tick и синхронизирует
     * view_state_ с движком.
     *
     * @param dt Шаг времени в секундах. Значения <= 0, а также
     *           бесконечности и NaN игнорируются движком.
     */
    void update(double dt) override;

    /**
     * @brief Возвращает актуальное представление состояния сессии.
     *
     * Ссылка действительна до следующего вызова любого метода,
     * изменяющего состояние.
     *
     * @return Константная ссылка на GameViewState с текущими узлами,
     *         рёбрами, таймером, числом пересечений и флагами
     *         is_solved / is_read_only.
     */
    [[nodiscard]] const GameViewState& getViewState() const noexcept override;

    /**
     * @brief Возвращает индекс уровня, с которым создана сессия.
     *
     * @return Индекс уровня, переданный в конструктор.
     */
    [[nodiscard]] std::uint32_t getLevelIndex() const noexcept;

private:
    /// Идентификатор локального игрока.
    static constexpr std::uint32_t kLocalPlayerId = 0;

    /**
     * @brief Синхронизирует view_state_ с текущим состоянием движка.
     *
     * Копирует узлы и рёбра графа, таймер, число пересечений и флаги
     * is_solved / is_read_only. Вызывается после каждого изменения
     * состояния.
     * @note Приватный метод, вызывается только из конструктора,
     *  onNodeDrag и update.
     */
    void syncViewState();

    std::uint32_t level_index_;
    common::game::UntangleEngine engine_;
    GameViewState view_state_;
    std::optional<std::uint32_t> dragged_node_;
};

}  // namespace client::session
