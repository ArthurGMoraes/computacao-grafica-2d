#pragma once

#include "geometry/Point2.hpp"
#include "geometry/Shape.hpp"
#include "transform/TransformKind.hpp"
#include "transform/Matrix3.hpp"

// Valores informados pelo usuário para a transformação
struct TransformParams {
    double tx = 0.0;
    double ty = 0.0;
    double angleDegrees = 0.0;
    double sx = 1.0;
    double sy = 1.0;
};

// Centro usado na rotação, na escala e nas reflexões
Point2 centroidOf(const Shape& shape);

// Monta a matriz da transformação para essa forma
Matrix3 transformationMatrix(const Shape& shape, TransformKind kind, const TransformParams& params);

// Aplica a matriz em todos os pontos da forma e devolve a forma nova
Shape applyTransform(const Shape& shape, TransformKind kind, const TransformParams& params);
