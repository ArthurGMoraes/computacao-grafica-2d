#include "fill/FloodFill.hpp"

#include <vector>

std::size_t floodFill(PixelGrid& grid, PixelPoint seed, Color fillColor, std::optional<PixelRect> bounds,
                      Connectivity connectivity) {
    if (!grid.contains(seed) || (bounds && !bounds->contains(seed))) {
        return 0;
    }

    const Color targetColor = grid.at(seed);
    if (targetColor == fillColor) {
        return 0;
    }

    // iterativo
    std::size_t filled = 0;
    std::vector<PixelPoint> stack{seed};

    while (!stack.empty()) {
        const PixelPoint p = stack.back();
        stack.pop_back();

        // Ignora pixels fora da tela ou fora do recorte
        if (!grid.contains(p) || (bounds && !bounds->contains(p))) {
            continue;
        }

        // Só pinta se for da cor original
        if (grid.at(p) != targetColor) {
            continue;
        }

        grid.set(p, fillColor);
        ++filled;

        // conecta 4
        pushNeighbors(stack, p, connectivity);
    }

    return filled;
}
