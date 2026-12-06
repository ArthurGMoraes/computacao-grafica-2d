#pragma once

#include <SFML/Graphics.hpp>
#include <string>

class TextField {
public:
    TextField(sf::Vector2f position, sf::Vector2f size, const std::string& caption,
              const std::string& initialText, double fallbackValue, const sf::Font& font);

    bool contains(sf::Vector2f point) const { return m_box.getGlobalBounds().contains(point); }

    void setFocused(bool focused);
    bool isFocused() const { return m_focused; }

    void handleTextEntered(char32_t unicode);
    void handleBackspace();

    double value() const;

    void draw(sf::RenderWindow& window) const;

private:
    void refreshVisual();

    sf::RectangleShape m_box;
    sf::Text m_captionText;
    sf::Text m_valueText;
    std::string m_buffer;
    double m_fallbackValue;
    bool m_focused = false;
};
