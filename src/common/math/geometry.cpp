#include "geometry.h"



namespace common::math {

    bool Geometry::isPointInCircle(Point2D point, Point2D center, std::uint32_t radius) {
        
        if (point.x > 10000 || point.y > 10000 ||
            center.x > 10000 || center.y > 10000 ||
            radius > 10000) {
            // либо вернуть false, либо бросить, либо залогировать и вернуть false
            // Так как у нас нет нигде такой проверки, пока просто оставлю это здесь, чтобы не забыть. 
            // В будущем можно будет добавить логирование.
            
            return false;
        }
        
        /**
         * @brief Разности координат берутся по модулю, чтобы избежать переполнения
         * при беззнаковом вычитании.
         */
        const auto dx = point.x >= center.x 
            ? static_cast<uint64_t>(point.x - center.x)
            : static_cast<uint64_t>(center.x - point.x);
        const auto dy = point.y >= center.y
            ? static_cast<uint64_t>(point.y - center.y)
            : static_cast<uint64_t>(center.y - point.y);
        const auto radius_as_u64 = static_cast<uint64_t>(radius);

        /**
         * @brief По теореме Пифагора точка внутри круга или на границе, если
         * dx² + dy² <= r².
         * @details При координатах и радиусе в диапазоне [0, 10000] сумма квадратов
         * не превышает 2 * 10000², а квадрат радиуса — 10000²; оба значения
         * помещаются в int64_t без переполнения.
         */
        return (dx * dx + dy * dy) <= (radius_as_u64 * radius_as_u64);

    }

} // namespace common::math