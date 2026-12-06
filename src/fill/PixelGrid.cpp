#include "fill/PixelGrid.hpp"

#include <algorithm>

PixelGrid::PixelGrid(int width, int height)
    : m_width(width), m_height(height), m_pixels(static_cast<std::size_t>(width) * static_cast<std::size_t>(height)) {}

bool PixelGrid::contains(PixelPoint p) const {
    return p.x >= 0 && p.x < m_width && p.y >= 0 && p.y < m_height;
}

Color PixelGrid::at(PixelPoint p) const {
    if (!contains(p)) {
        return Color{255, 255, 255};
    }
    return m_pixels[static_cast<std::size_t>(index(p))];
}

void PixelGrid::set(PixelPoint p, Color color) {
    if (!contains(p)) {
        return;
    }
    m_pixels[static_cast<std::size_t>(index(p))] = color;
}

void PixelGrid::clear(Color background) {
    std::fill(m_pixels.begin(), m_pixels.end(), background);
}
