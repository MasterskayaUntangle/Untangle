#pragma once
#include <cstddef>  // std::size_t
#include <cstdint>  // uint32_t

#include "graph.h"
#include "point2d.h"

namespace common::game {

/**
 * @brief Класс игрового движка
 */
class UntangleEngine {
private:
    Graph graph_;
    uint32_t field_width_ = 10000;
    uint32_t field_height_ = 10000;
    double elapsed_seconds_ = 0.0;
    std::size_t intersections_count_ = 0;
    bool is_solved_ = false;

    common::math::Point2D clampToField(common::math::Point2D pos, uint32_t margin) {
        common::math::Point2D point;
        return point;
    }

public:
    UntangleEngine(const Graph& initial_graph, uint32_t width, uint32_t height) :
        graph_(initial_graph), field_width_(width), field_height_(height) {}

    [[nodiscard]] bool trySelectNode(uint32_t player_id, uint32_t node_id) {
        return false;
    }

    [[nodiscard]] bool moveNode(uint32_t player_id, uint32_t node_id, common::math::Point2D new_pos) {
        return false;
    }

    void releaseNode(uint32_t player_id, uint32_t node_id) {}

    void releaseAllByPlayer(uint32_t player_id) {}

    void tick(double dt) {}

    [[nodiscard]] const Graph& getGraph() const {
        return graph_;
    }

    [[nodiscard]] double getElapsedSeconds() const {
        return elapsed_seconds_;
    }

    [[nodiscard]] std::size_t getIntersectionsCount() const {
        return intersections_count_;
    }

    [[nodiscard]] bool isSolved() const {
        return is_solved_;
    }
};

}  // namespace common::game
