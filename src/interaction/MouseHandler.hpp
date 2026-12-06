#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Window/Event.hpp>
#include <optional>

// Traduz os eventos de mouse da SFML
class MouseHandler {
public:
    // Botão esquerdo 
    std::optional<sf::Vector2f> handleEvent(const sf::Event& event) const;

    // Mouse move
    std::optional<sf::Vector2f> handleMove(const sf::Event& event) const;

    // Botão esquerdo solto 
    std::optional<sf::Vector2f> handleRelease(const sf::Event& event) const;

    // Botão direito
    std::optional<sf::Vector2f> handleRightPress(const sf::Event& event) const;
};
