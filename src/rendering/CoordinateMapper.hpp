#pragma once

#include <SFML/Graphics.hpp>
#include <cmath>

#include "algorithms/PixelPoint.hpp"
#include "geometry/Point2.hpp"

// Conversões entre três sistemas de coordenadas:
//  - janela: pixels da tela da SFML;
//  - geometria: coordenadas reais das formas (origem no canto da Área de
//    Desenho, X para a direita, Y para baixo);
//  - pixel lógico: inteiros usados pelos algoritmos de rasterização.
//
// Janela <-> geometria: desconta a posição da área, divide pelo
// zoom (scale = quantos pixels da tela cada pixel lógico ocupa) e soma o
// deslocamento da rolagem (offset = primeiro pixel lógico visível).
// A rasterização sempre acontece em pixels lógicos 1:1; o zoom e a rolagem
// só mudam o que aparece na tela.
namespace CoordinateMapper {

// Posição na janela -> coordenada da geometria.
inline Point2 toGeometry(sf::Vector2f windowPos, const sf::FloatRect& canvasBounds, float scale = 1.f,
                         sf::Vector2f offset = {0.f, 0.f}) {
    return Point2{
        static_cast<double>((windowPos.x - canvasBounds.position.x) / scale + offset.x),
        static_cast<double>((windowPos.y - canvasBounds.position.y) / scale + offset.y),
    };
}

// Coordenada da geometria -> posição na janela.
inline sf::Vector2f toScreen(Point2 point, const sf::FloatRect& canvasBounds, float scale = 1.f,
                             sf::Vector2f offset = {0.f, 0.f}) {
    return sf::Vector2f((static_cast<float>(point.x) - offset.x) * scale + canvasBounds.position.x,
                         (static_cast<float>(point.y) - offset.y) * scale + canvasBounds.position.y);
}

// Arredonda a coordenada 
inline PixelPoint toPixel(Point2 point) {
    return PixelPoint{static_cast<int>(std::lround(point.x)), static_cast<int>(std::lround(point.y))};
}

// Descobre em qual pixel o usuário clicou
inline PixelPoint toPixelCell(sf::Vector2f windowPos, const sf::FloatRect& canvasBounds, float scale = 1.f,
                              sf::Vector2f offset = {0.f, 0.f}) {
    const Point2 point = toGeometry(windowPos, canvasBounds, scale, offset);
    return PixelPoint{static_cast<int>(std::floor(point.x)), static_cast<int>(std::floor(point.y))};
}

// Canto superior esquerdo do quadrado que representa o pixel na tela
inline sf::Vector2f pixelToScreen(PixelPoint pixel, const sf::FloatRect& canvasBounds, float scale = 1.f,
                                  sf::Vector2f offset = {0.f, 0.f}) {
    return sf::Vector2f((static_cast<float>(pixel.x) - offset.x) * scale + canvasBounds.position.x,
                         (static_cast<float>(pixel.y) - offset.y) * scale + canvasBounds.position.y);
}

}
