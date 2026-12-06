#include "interaction/Selection.hpp"

#include <algorithm>
#include <type_traits>

#include "geometry/Shape.hpp"

namespace {

// Ponto dentro do retângulo
bool pointInRect(Point2 p, Point2 min, Point2 max) {
    return p.x >= min.x && p.x <= max.x && p.y >= min.y && p.y <= max.y;
}

// confere se a forma esta 100% dentro
bool shapeFullyInRect(const Shape& shape, Point2 min, Point2 max) {
    return std::visit(
        [&](const auto& value) -> bool {
            using T = std::decay_t<decltype(value)>;
            if constexpr (std::is_same_v<T, Point2>) {
                return pointInRect(value, min, max);
            } else if constexpr (std::is_same_v<T, Line>) {
                return pointInRect(value.a, min, max) && pointInRect(value.b, min, max);
            } else if constexpr (std::is_same_v<T, Polygon>) {
                for (const Point2& vertex : value.vertices) {
                    if (!pointInRect(vertex, min, max)) {
                        return false;
                    }
                }
                return !value.vertices.empty();
            } else { // círculo
                const Point2 topLeft{value.center.x - value.radius, value.center.y - value.radius};
                const Point2 bottomRight{value.center.x + value.radius, value.center.y + value.radius};
                return pointInRect(topLeft, min, max) && pointInRect(bottomRight, min, max);
            }
        },
        shape);
}

}

std::vector<std::size_t> findShapesInRect(const Scene& scene, Point2 corner1, Point2 corner2) {
    // Ordena os cantos para funcionar em qualquer direção de arraste
    const Point2 min{std::min(corner1.x, corner2.x), std::min(corner1.y, corner2.y)};
    const Point2 max{std::max(corner1.x, corner2.x), std::max(corner1.y, corner2.y)};

    std::vector<std::size_t> selected;
    const std::vector<Shape>& shapes = scene.shapes();
    for (std::size_t i = 0; i < shapes.size(); ++i) {
        if (shapeFullyInRect(shapes[i], min, max)) {
            selected.push_back(i);
        }
    }
    return selected;
}
