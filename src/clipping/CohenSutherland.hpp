#pragma once

#include <optional>

#include "clipping/ClipWindow.hpp"
#include "geometry/Line.hpp"

// Recorte de reta por Cohen-Sutherland - retorna nullopt se tiver 100% fora ou os novos 2 pontos
std::optional<Line> clipCohenSutherland(Line line, ClipWindow window);
