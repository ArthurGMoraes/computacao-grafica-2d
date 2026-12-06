#pragma once

#include <cstddef>
#include <vector>
#include <optional>

#include "algorithms/PixelPoint.hpp"
#include "fill/Color.hpp"
#include "fill/Connectivity.hpp"
#include "fill/PixelGrid.hpp"
#include "fill/PixelRect.hpp"

// Boundary Fill
// conectividade 4
// iterativo
//
// boundaryColors é uma lista porque a mesma forma pode aparecer em duas cores (normal ou selecionada)
//
// bounds é a area de recorte
//
// Retorna quantos pixels foram pintados. Retorna 0 se a semente estiver fora da tela, em cima do contorno ou se já tiver a cor de preenchimento
std::size_t boundaryFill(PixelGrid& grid, PixelPoint seed, Color fillColor, const std::vector<Color>& boundaryColors, std::optional<PixelRect> bounds = std::nullopt, Connectivity connectivity = Connectivity::Four);
