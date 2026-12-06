#pragma once

#include <vector>

#include "algorithms/PixelPoint.hpp"

std::vector<PixelPoint> rasterizeDDA(PixelPoint start, PixelPoint end);
