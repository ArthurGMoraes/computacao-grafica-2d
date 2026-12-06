#pragma once

#include <cstddef>
#include <vector>

#include "algorithms/PixelPoint.hpp"

enum class Connectivity { Four, Eight };

inline constexpr PixelPoint kNeighbors4[4] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

inline constexpr PixelPoint kNeighbors8[8] = {{1, 0},  {1, -1}, {0, -1}, {-1, -1},
                                              {-1, 0}, {-1, 1}, {0, 1},  {1, 1}};

inline void pushNeighbors(std::vector<PixelPoint>& stack, PixelPoint p, Connectivity connectivity) {
    const PixelPoint* neighbors = connectivity == Connectivity::Eight ? kNeighbors8 : kNeighbors4;
    const std::size_t count = connectivity == Connectivity::Eight ? 8 : 4;
    for (std::size_t i = count; i > 0; --i) {
        stack.push_back(PixelPoint{p.x + neighbors[i - 1].x, p.y + neighbors[i - 1].y});
    }
}
