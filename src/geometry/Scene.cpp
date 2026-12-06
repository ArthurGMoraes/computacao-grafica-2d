#include "geometry/Scene.hpp"

#include <algorithm>

void Scene::addPoint(Point2 point) {
    m_shapes.emplace_back(point);
}

void Scene::addLine(Line line) {
    m_shapes.emplace_back(line);
}

void Scene::addPolygon(Polygon polygon) {
    m_shapes.emplace_back(std::move(polygon));
}

void Scene::addCircle(Circle circle) {
    m_shapes.emplace_back(circle);
}

void Scene::replaceShape(std::size_t index, Shape shape) {
    m_shapes[index] = std::move(shape);
}

void Scene::removeShapes(const std::vector<std::size_t>& indices) {
    // Remove do maior índice para o menor
    std::vector<std::size_t> sorted = indices;
    std::sort(sorted.begin(), sorted.end());
    sorted.erase(std::unique(sorted.begin(), sorted.end()), sorted.end());
    for (auto it = sorted.rbegin(); it != sorted.rend(); ++it) {
        if (*it < m_shapes.size()) {
            m_shapes.erase(m_shapes.begin() + static_cast<std::ptrdiff_t>(*it));
        }
    }
}

void Scene::clear() {
    m_shapes.clear();
}
