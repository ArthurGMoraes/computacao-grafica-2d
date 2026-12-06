#include "ui/FillPanel.hpp"

#include "ui/FontLoader.hpp"
#include "ui/PanelLayout.hpp"

using namespace PanelLayout;

namespace {

constexpr float kSwatchSize = 24.f;
constexpr float kSwatchStep = 34.f; 

const sf::Color kIdleOutline(120, 120, 120);
const sf::Color kActiveOutline(120, 170, 230);

//cores de preenchimento
const sf::Color kPalette[5] = {
    sf::Color(60, 170, 80),   // verde
    sf::Color(150, 60, 190),  // roxo
    sf::Color(230, 200, 40),  // amarelo
    sf::Color(30, 160, 160),  // verde-azulado
    sf::Color(200, 60, 150),  // magenta
};

constexpr int kStatusLines = 3;

}

FillPanel::FillPanel(sf::Vector2f position, float width)
    : m_separator(makeSeparator(position, width)),
      m_font(loadSystemFont()),
      m_title(makeTitle(m_font, "Preenchimento", sf::Vector2f(position.x + kMargin, position.y + 6.f))),
      m_paletteCaption(m_font, "", 13),
      m_statusText(m_font, "", kStatusSize) {
    const float x = position.x + kMargin;
    const float inner = width - 2.f * kMargin;
    float y = position.y + 6.f + kTitleHeight;

    const auto cells = row(x, y, inner, {0.f, 0.f, 34.f, 34.f});
    m_buttons.emplace_back(cells[0], "Boundary fill", m_font);
    m_buttons.emplace_back(cells[1], "Flood fill", m_font);
    m_buttons.emplace_back(cells[2], "4", m_font);
    m_buttons.emplace_back(cells[3], "8", m_font);
    y += kRowPitch;

    // paleta de cores
    m_paletteCaption = makeCaption(m_font, "Cor:", sf::FloatRect(sf::Vector2f(x, y), sf::Vector2f(40.f, kRowHeight)));
    for (std::size_t i = 0; i < 5; ++i) {
        Swatch swatch;
        swatch.color = kPalette[i];
        swatch.shape.setSize(sf::Vector2f(kSwatchSize, kSwatchSize));
        swatch.shape.setPosition(sf::Vector2f(x + 40.f + static_cast<float>(i) * kSwatchStep, y + 1.f));
        swatch.shape.setFillColor(swatch.color);
        swatch.shape.setOutlineColor(kIdleOutline);
        swatch.shape.setOutlineThickness(1.f);
        m_swatches.push_back(swatch);
    }
    m_swatches[m_activeSwatch].shape.setOutlineColor(kActiveOutline);
    m_swatches[m_activeSwatch].shape.setOutlineThickness(3.f);
    y += kRowPitch;

    m_statusText.setFillColor(kStatusColor);
    m_statusText.setPosition(sf::Vector2f(x, y));
    m_statusWidth = inner;
    y += kStatusLines * kStatusLine;

    m_bar.setSize(sf::Vector2f(width, y + kPadding - position.y));
    m_bar.setPosition(position);
    m_bar.setFillColor(kBackground);

    setActiveMode(ToolMode::Point);
    setActiveConnectivity(Connectivity::Four);
}

void FillPanel::setActiveConnectivity(Connectivity connectivity) {
    m_buttons[2].setActive(connectivity == Connectivity::Four);
    m_buttons[3].setActive(connectivity == Connectivity::Eight);
}

void FillPanel::setBoundaryFillModeActive(bool active) {
    m_buttons[0].setActive(active);
}

void FillPanel::setFloodFillModeActive(bool active) {
    m_buttons[1].setActive(active);
}

void FillPanel::setActiveMode(ToolMode mode) {
    setBoundaryFillModeActive(mode == ToolMode::BoundaryFill);
    setFloodFillModeActive(mode == ToolMode::FloodFill);
}

sf::Color FillPanel::activeColor() const {
    return m_swatches[m_activeSwatch].color;
}

void FillPanel::setStatusMessage(const std::string& message) {
    setWrappedString(m_statusText, message, m_statusWidth);
}

std::optional<FillPanelAction> FillPanel::handleClick(sf::Vector2f windowPos) {
    if (m_buttons[0].contains(windowPos)) return FillPanelAction::BoundaryFillMode;
    if (m_buttons[1].contains(windowPos)) return FillPanelAction::FloodFillMode;
    if (m_buttons[2].contains(windowPos)) return FillPanelAction::SelectFour;
    if (m_buttons[3].contains(windowPos)) return FillPanelAction::SelectEight;

    for (std::size_t i = 0; i < m_swatches.size(); ++i) {
        if (m_swatches[i].shape.getGlobalBounds().contains(windowPos)) {
            m_swatches[m_activeSwatch].shape.setOutlineColor(kIdleOutline);
            m_swatches[m_activeSwatch].shape.setOutlineThickness(1.f);
            m_activeSwatch = i;
            m_swatches[m_activeSwatch].shape.setOutlineColor(kActiveOutline);
            m_swatches[m_activeSwatch].shape.setOutlineThickness(3.f);
            return FillPanelAction::SelectColor;
        }
    }

    return std::nullopt;
}

void FillPanel::draw(sf::RenderWindow& window) const {
    window.draw(m_bar);
    window.draw(m_separator);
    window.draw(m_title);
    for (const Button& button : m_buttons) {
        button.draw(window);
    }
    window.draw(m_paletteCaption);
    for (const Swatch& swatch : m_swatches) {
        window.draw(swatch.shape);
    }
    window.draw(m_statusText);
}
