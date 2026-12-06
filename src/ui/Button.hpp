#pragma once

#include <SFML/Graphics.hpp>
#include <string>

class Button {
public:
    Button(sf::FloatRect bounds, const std::string& label, const sf::Font& font);

    // confere o clique
    bool contains(sf::Vector2f point) const { return m_bounds.contains(point); }

    void setActive(bool active);

    void setEnabled(bool enabled);

    void draw(sf::RenderWindow& window) const;

private:
    sf::FloatRect m_bounds;
    sf::RectangleShape m_rect;
    sf::Text m_label;
};
