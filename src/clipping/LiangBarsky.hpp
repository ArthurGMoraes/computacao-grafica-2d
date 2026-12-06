#pragma once

#include <optional>

#include "clipping/ClipWindow.hpp"
#include "geometry/Line.hpp"

// retrona nullopt se ela estiver toda fora ou os novos 2 pontos
std::optional<Line> clipLiangBarsky(Line line, ClipWindow window);
