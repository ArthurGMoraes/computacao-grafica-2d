#pragma once

#include <vector>

#include "geometry/Point2.hpp"
#include "geometry/Scene.hpp"

// Devolve os índices das formas que estão totalmente dentro do retângulo
// formado por corner1 e corner2 (os dois cantos do arraste do mouse, em
// qualquer direção).
//
// Regra para cada tipo:
//  - ponto: o ponto está dentro;
//  - reta: as duas pontas estão dentro (o retângulo é convexo, então basta);
//  - polígono: todos os vértices estão dentro (pelo mesmo motivo);
//  - círculo: o quadrado que envolve o círculo está dentro.
// Uma forma só parcialmente dentro não é selecionada.
std::vector<std::size_t> findShapesInRect(const Scene& scene, Point2 corner1, Point2 corner2);
