#pragma once

// A origem fica no canto superior esquerdo da área
// X cresce para a direita e Y cresce para baixo
struct Point2 {
    double x = 0.0;
    double y = 0.0;
};

inline bool operator==(const Point2& lhs, const Point2& rhs) {
    return lhs.x == rhs.x && lhs.y == rhs.y;
}
