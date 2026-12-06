#pragma once

#include <SFML/Graphics.hpp>
#include <optional>
#include <string>
#include <vector>

#include "clipping/ClipAlgorithm.hpp"
#include "ui/Button.hpp"

enum class ClippingPanelAction {
    ClipWindowMode,
    SelectCohenSutherland,
    SelectLiangBarsky,
    ClearClipping,
};

class ClippingPanel {
public:
    ClippingPanel(sf::Vector2f position, float width);

    float height() const { return m_bar.getSize().y; }

    void setClipWindowModeActive(bool active);
    void setActiveAlgorithm(ClipAlgorithm algorithm);

    void setStatusMessage(const std::string& message);

    std::optional<ClippingPanelAction> handleClick(sf::Vector2f windowPos);

    void draw(sf::RenderWindow& window) const;

private:
    sf::RectangleShape m_bar;
    sf::RectangleShape m_separator;
    sf::Font m_font;
    sf::Text m_title;

    std::vector<Button> m_buttons;
    sf::Text m_statusText;
    float m_statusWidth = 0.f;
};
