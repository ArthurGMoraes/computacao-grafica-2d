#include "fill/PaintLayer.hpp"

#include <algorithm>
#include <cmath>
#include <utility>

PaintLayer::PaintLayer(const PixelGrid& before, const PixelGrid& after, Color color,
                       std::optional<std::size_t> owner)
    : m_color(color), m_owner(owner) {
    // 1º passo: acha o menor retângulo que contém os pixels que mudaram.
    PixelPoint min{before.width(), before.height()}, max{-1, -1};
    for (int y = 0; y < before.height(); ++y) {
        for (int x = 0; x < before.width(); ++x) {
            if (before.at({x, y}) != after.at({x, y})) {
                min.x = std::min(min.x, x); min.y = std::min(min.y, y);
                max.x = std::max(max.x, x); max.y = std::max(max.y, y);
            }
        }
    }
    if (max.x < min.x) return; // nada mudou

    // 2º passo: guarda só esse retângulo, marcando com 1 os pixels pintados.
    m_origin = min;
    m_width = max.x - min.x + 1;
    m_height = max.y - min.y + 1;
    std::vector<unsigned char> mask(static_cast<std::size_t>(m_width) * m_height);
    for (int y = 0; y < m_height; ++y) {
        for (int x = 0; x < m_width; ++x) {
            const PixelPoint p{x + min.x, y + min.y};
            mask[static_cast<std::size_t>(y) * m_width + x] = before.at(p) != after.at(p);
        }
    }
    m_mask = std::make_shared<const std::vector<unsigned char>>(std::move(mask));
}

void PaintLayer::composite(PixelGrid& target, std::optional<PixelRect> clip) const {
    if (empty()) return;
    const auto& m = m_transform.m;

    const double determinant = m[0][0] * m[1][1] - m[0][1] * m[1][0];
    if (!std::isfinite(determinant) || determinant == 0.0) return;

    int left = 0, top = 0, right = target.width() - 1, bottom = target.height() - 1;
    if (clip) {
        left = std::max(left, clip->min.x); top = std::max(top, clip->min.y);
        right = std::min(right, clip->max.x); bottom = std::min(bottom, clip->max.y);
    }
    for (int y = top; y <= bottom; ++y) {
        for (int x = left; x <= right; ++x) {
            // Aplica a inversa da matriz em (x, y) e converte para a posição dentro da máscara
            const double dx = x - m[0][2], dy = y - m[1][2];
            const double sx = (m[1][1] * dx - m[0][1] * dy) / determinant - m_origin.x;
            const double sy = (-m[1][0] * dx + m[0][0] * dy) / determinant - m_origin.y;
            if (!(sx >= -0.5 && sx < m_width - 0.5 && sy >= -0.5 && sy < m_height - 0.5)) continue;
            const int ix = static_cast<int>(std::floor(sx + 0.5));
            const int iy = static_cast<int>(std::floor(sy + 0.5));
            if ((*m_mask)[static_cast<std::size_t>(iy) * m_width + ix]) target.set({x, y}, m_color);
        }
    }
}
