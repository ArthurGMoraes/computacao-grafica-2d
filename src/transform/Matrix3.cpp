#include "transform/Matrix3.hpp"

#include <cmath>

Matrix3 Matrix3::identity() {
    return Matrix3{};
}

// | 1 0 tx |
// | 0 1 ty |
// | 0 0 1  |
Matrix3 Matrix3::translation(double tx, double ty) {
    Matrix3 result;
    result.m[0][2] = tx;
    result.m[1][2] = ty;
    return result;
}

// | cos -sen 0 |
// | sen  cos 0 |
// |  0    0  1 |
Matrix3 Matrix3::rotation(double angleDegrees) {
    const double radians = angleDegrees * 3.14159265358979323846 / 180.0;
    const double c = std::cos(radians);
    const double s = std::sin(radians);

    Matrix3 result;
    result.m[0][0] = c;
    result.m[0][1] = -s;
    result.m[1][0] = s;
    result.m[1][1] = c;
    return result;
}

// | sx 0  0 |
// | 0  sy 0 |
// | 0  0  1 |
Matrix3 Matrix3::scaling(double sx, double sy) {
    Matrix3 result;
    result.m[0][0] = sx;
    result.m[1][1] = sy;
    return result;
}

// Multiplicação de matrizes
Matrix3 Matrix3::operator*(const Matrix3& other) const {
    Matrix3 result;
    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 3; ++col) {
            double sum = 0.0;
            for (int k = 0; k < 3; ++k) {
                sum += m[row][k] * other.m[k][col];
            }
            result.m[row][col] = sum;
        }
    }
    return result;
}

Point2 Matrix3::apply(Point2 point) const {
    const double x = m[0][0] * point.x + m[0][1] * point.y + m[0][2];
    const double y = m[1][0] * point.x + m[1][1] * point.y + m[1][2];
    return Point2{x, y};
}

Matrix3 aboutCenter(const Matrix3& base, Point2 center) {
    return Matrix3::translation(center.x, center.y) * base *
           Matrix3::translation(-center.x, -center.y);
}
