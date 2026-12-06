#include "ui/Button.hpp"

#include "ui/TextEncoding.hpp"

namespace {
const sf::Color kIdleColor(235, 235, 240);  
const sf::Color kActiveColor(120, 170, 230); 
const sf::Color kBorderColor(120, 120, 120);
const sf::Color kTextColor(0, 0, 0);
const sf::Color kDisabledText(150, 150, 150);
constexpr unsigned int kFontSize = 13;
}

Button::Button(sf::FloatRect bounds, const std::string& label, const sf::Font& font)
    : m_bounds(bounds), m_rect(bounds.size), m_label(font, toSfString(label), kFontSize) {
    m_rect.setPosition(bounds.position);
    m_rect.setOutlineColor(kBorderColor);
    m_rect.setOutlineThickness(1.f);
    m_rect.setFillColor(kIdleColor);

    m_label.setFillColor(kTextColor);
    const sf::FloatRect textBounds = m_label.getLocalBounds();
    m_label.setPosition(sf::Vector2f(
        bounds.position.x + (bounds.size.x - textBounds.size.x) / 2.f - textBounds.position.x,
        bounds.position.y + (bounds.size.y - textBounds.size.y) / 2.f - textBounds.position.y));
}

void Button::setActive(bool active) {
    m_rect.setFillColor(active ? kActiveColor : kIdleColor);
}

void Button::setEnabled(bool enabled) {
    m_label.setFillColor(enabled ? kTextColor : kDisabledText);
}

void Button::draw(sf::RenderWindow& window) const {
    window.draw(m_rect);
    window.draw(m_label);
}
