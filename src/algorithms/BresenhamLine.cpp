#include "algorithms/BresenhamLine.hpp"

#include <cstdlib>

std::vector<PixelPoint> rasterizeBresenhamLine(PixelPoint start, PixelPoint end) {
    std::vector<PixelPoint> pixels;

    int dx = end.x - start.x;
    int dy = end.y - start.y;

    const int xIncr = (dx >= 0) ? 1 : -1;
    const int yIncr = (dy >= 0) ? 1 : -1;

    dx = std::abs(dx);
    dy = std::abs(dy);

    int x = start.x;
    int y = start.y;

    int c1, c2, p;
    pixels.push_back(PixelPoint{x, y});

    if (dx > dy) {
        p = 2 * dy - dx;
        c1 = 2 * dy;
        c2 = 2*(dy-dx);
        for (int i=0; i < dx; i++){
            x += xIncr;
            if (p < 0) p += c1;
            else {
                p += c2;
                y += yIncr;
            }
            pixels.push_back(PixelPoint{x, y});
        }
    } else {
        p = 2 * dx- dy;
        c1 = 2 * dx;
        c2 = 2*(dx-dy);
         for (int i=0; i < dy; i++){
            y += yIncr;
            if (p < 0) p += c1;
            else {
                p += c2;
                x += xIncr;
            }
            pixels.push_back(PixelPoint{x, y});
        }
    }

    return pixels;
}
