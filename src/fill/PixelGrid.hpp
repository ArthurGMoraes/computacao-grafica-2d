#pragma once

#include <vector>

#include "algorithms/PixelPoint.hpp"
#include "fill/Color.hpp"

// Matriz de pixels
// rasterização escreve e onde os preenchimentos leem e pintam.
class PixelGrid {
public:
    PixelGrid(int width, int height);

    int width() const { return m_width; }
    int height() const { return m_height; }

    bool contains(PixelPoint p) const;

    // Cor do pixel
    Color at(PixelPoint p) const;

    // Pinta o pixel
    void set(PixelPoint p, Color color);

    // Pinta a matriz inteira com branco
    void clear(Color background);

private:
    // Posição do pixel (x, y) dentro do vetor
    int index(PixelPoint p) const { return p.y * m_width + p.x; }

    int m_width;
    int m_height;
    std::vector<Color> m_pixels;
};
