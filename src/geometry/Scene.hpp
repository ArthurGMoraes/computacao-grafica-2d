#pragma once

#include <vector>

#include "geometry/Circle.hpp"
#include "geometry/Line.hpp"
#include "geometry/Point2.hpp"
#include "geometry/Polygon.hpp"
#include "geometry/Shape.hpp"

// Guarda todos os itens na scene
class Scene {
public:
    void addPoint(Point2 point);
    void addLine(Line line);
    void addPolygon(Polygon polygon);
    void addCircle(Circle circle);

    // Troca a forma da posição index pela nova (transformações)
    void replaceShape(std::size_t index, Shape shape);

    // Remove as formas selecionadas dessas posições
    void removeShapes(const std::vector<std::size_t>& indices);

    // Remove tudo
    void clear();

    const std::vector<Shape>& shapes() const { return m_shapes; }

private:
    std::vector<Shape> m_shapes;
};
