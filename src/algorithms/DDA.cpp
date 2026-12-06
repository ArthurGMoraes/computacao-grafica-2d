#include "algorithms/DDA.hpp"

#include <algorithm>
#include <cmath>
#include <cstdlib>

std::vector<PixelPoint> rasterizeDDA(PixelPoint start, PixelPoint end) {
    std::vector<PixelPoint> pixels;

    const int dx = end.x - start.x;
    const int dy = end.y - start.y;
    double x = start.x;
    double y = start.y;

    const int steps = std::max(std::abs(dx), std::abs(dy));

    if (steps == 0) {
        // Início e fim no mesmo pixel
        pixels.push_back(start);
        return pixels;
    }

    const double xIncr = static_cast<double>(dx) / steps;
    const double yIncr = static_cast<double>(dy) / steps;

    pixels.reserve(static_cast<std::size_t>(steps) + 1);
    for (int step = 0; step <= steps; ++step) {
        pixels.push_back(PixelPoint{static_cast<int>(std::lround(x)), static_cast<int>(std::lround(y))});
        x += xIncr;
        y += yIncr;
    }

    return pixels;
}
