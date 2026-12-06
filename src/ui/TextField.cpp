#include "ui/TextField.hpp"

#include <cctype>
#include <cstdlib>

#include "ui/TextEncoding.hpp"

namespace {
const sf::Color kIdleColor(255, 255, 255);
const sf::Color kIdleBorder(120, 120, 120);
const sf::Color kFocusedBorder(40, 110, 220);
constexpr float kCaptionWidth = 24.f;
constexpr float kGap = 4.f;
}

TextField::TextField(sf::Vector2f position, sf::Vector2f size, const std::string& caption,
                      const std::string& initialText, double fallbackValue, const sf::Font& font)
    : m_box(sf::Vector2f(size.x - kCaptionWidth - kGap, size.y)),
      m_captionText(font, toSfString(caption), 13),
      m_valueText(font, "", 14),
      m_buffer(initialText),
      m_fallbackValue(fallbackValue) {
    m_box.setPosition(sf::Vector2f(position.x + kCaptionWidth + kGap, position.y));
    m_box.setFillColor(kIdleColor);
    m_box.setOutlineColor(kIdleBorder);
    m_box.setOutlineThickness(1.f);

    m_captionText.setFillColor(sf::Color(70, 70, 70));
    m_captionText.setPosition(sf::Vector2f(position.x, position.y + size.y / 2.f - 8.f));

    m_valueText.setFillColor(sf::Color::Black);

    refreshVisual();
}

void TextField::setFocused(bool focused) {
    if (focused && !m_focused) {
        m_buffer.clear();
        refreshVisual();
    }
    m_focused = focused;
    m_box.setOutlineColor(focused ? kFocusedBorder : kIdleBorder);
    m_box.setOutlineThickness(focused ? 2.f : 1.f);
}

void TextField::handleTextEntered(char32_t unicode) {
    if (!m_focused) return;

    if (unicode >= U'0' && unicode <= U'9') {
        m_buffer.push_back(static_cast<char>(unicode));
    } else if (unicode == U'-' && m_buffer.empty()) {
        m_buffer.push_back('-');
    } else if (unicode == U'.' && m_buffer.find('.') == std::string::npos && !m_buffer.empty()) {
        m_buffer.push_back('.');
    } else {
        return;
    }
    refreshVisual();
}

void TextField::handleBackspace() {
    if (!m_focused || m_buffer.empty()) return;
    m_buffer.pop_back();
    refreshVisual();
}

double TextField::value() const {
    if (m_buffer.empty() || m_buffer == "-" || m_buffer == ".") {
        return m_fallbackValue;
    }
    char* end = nullptr;
    const double parsed = std::strtod(m_buffer.c_str(), &end);
    if (end == m_buffer.c_str()) {
        return m_fallbackValue;
    }
    return parsed;
}

void TextField::refreshVisual() {
    m_valueText.setString(m_buffer);
    const sf::FloatRect bounds = m_box.getGlobalBounds();
    m_valueText.setPosition(sf::Vector2f(bounds.position.x + 4.f, bounds.position.y + bounds.size.y / 2.f - 9.f));
}

void TextField::draw(sf::RenderWindow& window) const {
    window.draw(m_captionText);
    window.draw(m_box);
    window.draw(m_valueText);
}
