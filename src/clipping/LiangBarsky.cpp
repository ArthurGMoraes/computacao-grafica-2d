#include "clipping/LiangBarsky.hpp"

namespace {
bool clipBoundary(double p, double q, double *c1, double *c2) {
    bool result = true;
    const double r = q / p;
    
    if (p < 0) {
        if (r > *c2) {
            result = false;
        } else if (r > *c1) {
            *c1 = r;
        }
    } else if (p > 0) {
        if (r < *c1) {
            result = false;
        } else if (r < *c2) {
            *c2 = r;
        }
    } else if (q < 0) {
        result = false;
    }
    return result;
}

}

std::optional<Line> clipLiangBarsky(Line line, ClipWindow window) {
    // Equação paramétrica da reta: P(t) = P0 + t * (P1 - P0), com t entre 0 e 1
    const double dx = line.b.x - line.a.x;
    const double dy = line.b.y - line.a.y;

    double c1 = 0.0;
    double c2 = 1.0;

    Line line2;
    line2.a.x = line.a.x;
    line2.b.x = line.b.x;
    line2.a.y = line.a.y;
    line2.b.y = line.b.y;

    // testes
    if (clipBoundary(-dx, line.a.x - window.min.x, &c1, &c2))
        if(clipBoundary(dx, window.max.x - line.a.x, &c1, &c2))
            if(clipBoundary(-dy, line.a.y - window.min.y, &c1, &c2))
                if(clipBoundary(dy, window.max.y - line.a.y, &c1, &c2)){
                    if (c2 < 1){
                        line2.b.x = line.a.x + (dx*c2);
                        line2.b.y = line.a.y + (dy*c2);
                    }
                    if (c1 > 0){
                        line2.a.x = line.a.x + (dx*c1);
                        line2.a.y = line.a.y + (dy*c1);
                    }
                    return line2;
                }


        return std::nullopt;
}
