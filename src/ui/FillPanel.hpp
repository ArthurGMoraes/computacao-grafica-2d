#pragma once

#include <SFML/Graphics.hpp>
#include <optional>
#include <string>
#include <vector>

#include "fill/Connectivity.hpp"
#include "interaction/ToolMode.hpp"
#include "ui/Button.hpp"

enum class FillPanelAction {
    BoundaryFillMode,
    FloodFillMode,
    SelectColor,
    SelectFour,
    SelectEight,
};

class FillPanel {
public:
    FillPanel(sf::Vector2f position, float width);

    float height() const { return m_bar.getSize().y; }

    void setBoundaryFillModeActive(bool active);
    void setFloodFillModeActive(bool active);

    void setActiveMode(ToolMode mode);
    void setActiveConnectivity(Connectivity connectivity);

    sf::Color activeColor() const;

    void setStatusMessage(const std::string& message);

    std::optional<FillPanelAction> handleClick(sf::Vector2f windowPos);

    void draw(sf::RenderWindow& window) const;

private:
    // Um quadradinho da paleta
    struct Swatch {
        sf::RectangleShape shape;
        sf::Color color;
    };

    sf::RectangleShape m_bar;
    sf::RectangleShape m_separator;
    sf::Font m_font;
    sf::Text m_title;

    std::vector<Button> m_buttons; // [0] = boundary, [1] = flood
    sf::Text m_paletteCaption;
    std::vector<Swatch> m_swatches;
    std::size_t m_activeSwatch = 0;
    sf::Text m_statusText;
    float m_statusWidth = 0.f;
};
