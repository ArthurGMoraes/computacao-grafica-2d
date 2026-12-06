#include "algorithms/BresenhamCircle.hpp"

namespace {

void plotSymmetricPoints(std::vector<PixelPoint>& pixels, PixelPoint center, int x, int y) {
    pixels.push_back(PixelPoint{center.x + x, center.y + y});
    pixels.push_back(PixelPoint{center.x - x, center.y + y});
    pixels.push_back(PixelPoint{center.x + x, center.y - y});
    pixels.push_back(PixelPoint{center.x - x, center.y - y});
    pixels.push_back(PixelPoint{center.x + y, center.y + x});
    pixels.push_back(PixelPoint{center.x - y, center.y + x});
    pixels.push_back(PixelPoint{center.x + y, center.y - x});
    pixels.push_back(PixelPoint{center.x - y, center.y - x});
}

}

std::vector<PixelPoint> rasterizeBresenhamCircle(PixelPoint center, int r) {
    std::vector<PixelPoint> pixels;

    if (r == 0) {
        // Raio zero
        pixels.push_back(center);
        return pixels;
    }

    int x = 0;
    int y = r;
    int p = 3 - 2*r; 

    plotSymmetricPoints(pixels, center, x, y);

    while (x < y) {
        if (p < 0) {
            p += 4 * x + 6;
        } else {
            p += 4*(x - y)+10;
            y--;
        }
        x++;
        plotSymmetricPoints(pixels, center, x, y);
    }

    return pixels;
}
