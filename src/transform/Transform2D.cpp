#include "transform/Transform2D.hpp"

#include <cmath>
#include <type_traits>

#include "transform/Matrix3.hpp"

Point2 centroidOf(const Shape& shape) {
    return std::visit(
        [](const auto& value) -> Point2 {
            using T = std::decay_t<decltype(value)>;
            if constexpr (std::is_same_v<T, Point2>) {
                return value;
            } else if constexpr (std::is_same_v<T, Line>) {
                return Point2{(value.a.x + value.b.x) / 2.0, (value.a.y + value.b.y) / 2.0};
            } else if constexpr (std::is_same_v<T, Polygon>) {
                Point2 sum{0.0, 0.0};
                for (const Point2& vertex : value.vertices) {
                    sum.x += vertex.x;
                    sum.y += vertex.y;
                }
                const double n = static_cast<double>(value.vertices.size());
                return n > 0.0 ? Point2{sum.x / n, sum.y / n} : Point2{0.0, 0.0};
            } else { // círculo
                return value.center;
            }
        },
        shape);
}

Matrix3 transformationMatrix(const Shape& shape, TransformKind kind, const TransformParams& params) {
    const Point2 center = centroidOf(shape);

    Matrix3 matrix;
    switch (kind) {
        case TransformKind::Translate:
            matrix = Matrix3::translation(params.tx, params.ty);
            break;
        case TransformKind::Rotate:
            matrix = aboutCenter(Matrix3::rotation(params.angleDegrees), center);
            break;
        case TransformKind::Scale:
            if (std::holds_alternative<Circle>(shape)) {
                // Para o círculo usamos o mesmo fator nos dois eixos para ele continuar sendo círculo
                const double scale = std::sqrt(std::abs(params.sx * params.sy));
                matrix = aboutCenter(Matrix3::scaling(std::copysign(scale, params.sx),
                                                      std::copysign(scale, params.sy)), center);
            } else {
                matrix = aboutCenter(Matrix3::scaling(params.sx, params.sy), center);
            }
            break;
        case TransformKind::ReflectX:
            matrix = aboutCenter(Matrix3::scaling(1.0, -1.0), center);
            break;
        case TransformKind::ReflectY:
            matrix = aboutCenter(Matrix3::scaling(-1.0, 1.0), center);
            break;
        case TransformKind::ReflectXY:
            matrix = aboutCenter(Matrix3::scaling(-1.0, -1.0), center);
            break;
    }

    return matrix;
}

Shape applyTransform(const Shape& shape, TransformKind kind, const TransformParams& params) {
    const Matrix3 matrix = transformationMatrix(shape, kind, params);
    return std::visit(
        [&](const auto& value) -> Shape {
            using T = std::decay_t<decltype(value)>;
            if constexpr (std::is_same_v<T, Point2>) {
                return matrix.apply(value);
            } else if constexpr (std::is_same_v<T, Line>) {
                return Line{matrix.apply(value.a), matrix.apply(value.b)};
            } else if constexpr (std::is_same_v<T, Polygon>) {
                Polygon transformed;
                transformed.vertices.reserve(value.vertices.size());
                for (const Point2& vertex : value.vertices) {
                    transformed.vertices.push_back(matrix.apply(vertex));
                }
                return transformed;
            } else { // círculo
                Circle transformed;
                transformed.center = matrix.apply(value.center);
                transformed.radius = value.radius;
                if (kind == TransformKind::Scale) {
                    transformed.radius *= std::sqrt(std::abs(params.sx * params.sy));
                }
                return transformed;
            }
        },
        shape);
}
