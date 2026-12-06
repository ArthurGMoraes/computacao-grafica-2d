#pragma once

#include <vector>

#include "algorithms/PixelPoint.hpp"

std::vector<PixelPoint> rasterizeBresenhamLine(PixelPoint start, PixelPoint end);
