#pragma once

#include "algorithms/PixelPoint.hpp"

// Retângulo do recorte
struct PixelRect {
    PixelPoint min;
    PixelPoint max;

    bool contains(PixelPoint p) const {
        return p.x >= min.x && p.x <= max.x && p.y >= min.y && p.y <= max.y;
    }
};
