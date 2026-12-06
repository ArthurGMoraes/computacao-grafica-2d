#include "fill/BoundaryFill.hpp"

#include <algorithm>

namespace {

// confere se é contorno
bool isBoundaryColor(Color c, const std::vector<Color>& boundaryColors) {
    return std::find(boundaryColors.begin(), boundaryColors.end(), c) != boundaryColors.end();
}

}

std::size_t boundaryFill(PixelGrid& grid, PixelPoint seed, Color fillColor, const std::vector<Color>& boundaryColors,
                         std::optional<PixelRect> bounds, Connectivity connectivity) {
    if (!grid.contains(seed) || (bounds && !bounds->contains(seed))) {
        return 0;
    }

    // iterativo pra não estourar mem
    std::size_t filled = 0;
    std::vector<PixelPoint> stack{seed};

    while (!stack.empty()) {
        const PixelPoint p = stack.back();
        stack.pop_back();

        // Ignora pixels fora da tela ou fora da área de recorte
        if (!grid.contains(p) || (bounds && !bounds->contains(p))) {
            continue;
        }

        const Color current = grid.at(p);
        // condição de parada borda ou já pintado
        if (isBoundaryColor(current, boundaryColors) || current == fillColor) {
            continue;
        }

        grid.set(p, fillColor);
        ++filled;

        // conectividade 4
        pushNeighbors(stack, p, connectivity);
    }

    return filled;
}
