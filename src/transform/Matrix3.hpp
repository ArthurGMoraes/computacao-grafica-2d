#pragma once

#include "geometry/Point2.hpp"

// Matriz 3x3 em coordenadas homogêneas
struct Matrix3 {
    double m[3][3] = {
        {1, 0, 0},
        {0, 1, 0},
        {0, 0, 1},
    };

    static Matrix3 identity();
    static Matrix3 translation(double tx, double ty);
    static Matrix3 rotation(double angleDegrees);
    static Matrix3 scaling(double sx, double sy);

    Matrix3 operator*(const Matrix3& other) const;

    // Multiplica a matriz pelo ponto 
    Point2 apply(Point2 point) const;
};

// transformações na origem
Matrix3 aboutCenter(const Matrix3& base, Point2 center);
