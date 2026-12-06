#pragma once

#include <variant>

#include "geometry/Circle.hpp"
#include "geometry/Line.hpp"
#include "geometry/Point2.hpp"
#include "geometry/Polygon.hpp"

// Uma forma pode ser ponto, reta, polígono ou círculo
using Shape = std::variant<Point2, Line, Polygon, Circle>;
