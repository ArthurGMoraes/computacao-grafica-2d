#include "clipping/CohenSutherland.hpp"

namespace {

// códigos
constexpr int kInside = 0;
constexpr int kLeft = 1;   // 0001
constexpr int kRight = 2;  // 0010
constexpr int kBottom = 4; // 0100
constexpr int kTop = 8;    // 1000

int computeOutCode(Point2 p, ClipWindow window) {
    int code = 0;
    if (p.x < window.min.x) {
        code++;
    }
    if (p.x > window.max.x) {
        code += 2;
    }
    if (p.y < window.min.y) {  // troca max por min por causa da tela ser top left
        code += 8;
    }
    if (p.y > window.max.y) {
        code += 4;
    }
    return code;
}

}

std::optional<Line> clipCohenSutherland(Line line, ClipWindow window) {
    Point2 p0 = line.a;
    Point2 p1 = line.b;
    int outcode0 = computeOutCode(p0, window);
    int outcode1 = computeOutCode(p1, window);

    while (true) {
        if ((outcode0 | outcode1) == 0) {
            // dois pontos dentro
            return Line{p0, p1};
        }

        if ((outcode0 & outcode1) != 0) {
            // reta 100% fora
            return std::nullopt;
        }

        // calcula a interseção
        const int outcodeOut = (outcode0 != kInside) ? outcode0 : outcode1;
        Point2 intersection{};

        //fazer o bit a bit é a mesma coisa de (bit(cfora, 0/1/...))
        if (outcodeOut & kTop) { //sup
            intersection.x = p0.x + (p1.x - p0.x) * (window.min.y - p0.y) / (p1.y - p0.y);
            intersection.y = window.min.y;
        } else if (outcodeOut & kBottom) { //inf
            intersection.x = p0.x + (p1.x - p0.x) * (window.max.y - p0.y) / (p1.y - p0.y);
            intersection.y = window.max.y;
        } else if (outcodeOut & kRight) { // dir
            intersection.y = p0.y + (p1.y - p0.y) * (window.max.x - p0.x) / (p1.x - p0.x);
            intersection.x = window.max.x;
        } else if (outcodeOut & kLeft){ // esq
            intersection.y = p0.y + (p1.y - p0.y) * (window.min.x - p0.x) / (p1.x - p0.x);
            intersection.x = window.min.x;
        }

        // Troca o ponto pela interseção e recalcula o código dele
        if (outcodeOut == outcode0) {
            p0 = intersection;
            outcode0 = computeOutCode(p0, window);
        } else {
            p1 = intersection;
            outcode1 = computeOutCode(p1, window);
        }
    }
}
