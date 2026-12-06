#pragma once

#include <cstddef>
#include <optional>

#include "algorithms/PixelPoint.hpp"
#include "fill/Color.hpp"
#include "fill/Connectivity.hpp"
#include "fill/PixelGrid.hpp"
#include "fill/PixelRect.hpp"

// Flood Fill
// conecta 4
// iterativo
//
// Retorna quantos pixels foram pintados. Retorna 0 se a semente estiver fora da tela ou se ela já tiver a cor de preenchimento 
std::size_t floodFill(PixelGrid& grid, PixelPoint seed, Color fillColor, std::optional<PixelRect> bounds = std::nullopt,
                      Connectivity connectivity = Connectivity::Four);
