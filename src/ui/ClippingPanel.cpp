#include "ui/ClippingPanel.hpp"

#include "ui/FontLoader.hpp"
#include "ui/PanelLayout.hpp"

using namespace PanelLayout;

namespace {
// Posição de cada botão em m_buttons
constexpr std::size_t kClipWindowIndex = 0;
constexpr std::size_t kCohenSutherlandIndex = 1;
constexpr std::size_t kLiangBarskyIndex = 2;
constexpr std::size_t kClearIndex = 3;
}

ClippingPanel::ClippingPanel(sf::Vector2f position, float width)
    : m_separator(makeSeparator(position, width)),
      m_font(loadSystemFont()),
      m_title(makeTitle(m_font, "Recorte", sf::Vector2f(position.x + kMargin, position.y + 6.f))),
      m_statusText(m_font, "", kStatusSize) {
    const float x = position.x + kMargin;
    const float inner = width - 2.f * kMargin;
    float y = position.y + 6.f + kTitleHeight;

    const auto top = row(x, y, inner, {0.f, 0.f});
    const auto bottom = row(x, y + kRowPitch, inner, {0.f, 0.f});
    m_buttons.emplace_back(top[0], "Janela de Recorte", m_font);
    m_buttons.emplace_back(bottom[0], "Cohen-Sutherland", m_font);
    m_buttons.emplace_back(bottom[1], "Liang-Barsky", m_font);
    m_buttons.emplace_back(top[1], "Limpar Recorte", m_font);
    y += 2.f * kRowPitch;

    m_statusText.setFillColor(kStatusColor);
    m_statusText.setPosition(sf::Vector2f(x, y));
    m_statusWidth = inner;
    y += kStatusLine;

    m_bar.setSize(sf::Vector2f(width, y + kPadding - position.y));
    m_bar.setPosition(position);
    m_bar.setFillColor(kBackground);

    setClipWindowModeActive(false);
    setActiveAlgorithm(ClipAlgorithm::CohenSutherland);
}

void ClippingPanel::setClipWindowModeActive(bool active) {
    m_buttons[kClipWindowIndex].setActive(active);
}

void ClippingPanel::setActiveAlgorithm(ClipAlgorithm algorithm) {
    m_buttons[kCohenSutherlandIndex].setActive(algorithm == ClipAlgorithm::CohenSutherland);
    m_buttons[kLiangBarskyIndex].setActive(algorithm == ClipAlgorithm::LiangBarsky);
}

void ClippingPanel::setStatusMessage(const std::string& message) {
    setWrappedString(m_statusText, message, m_statusWidth);
}

std::optional<ClippingPanelAction> ClippingPanel::handleClick(sf::Vector2f windowPos) {
    if (m_buttons[kClipWindowIndex].contains(windowPos)) return ClippingPanelAction::ClipWindowMode;
    if (m_buttons[kCohenSutherlandIndex].contains(windowPos)) return ClippingPanelAction::SelectCohenSutherland;
    if (m_buttons[kLiangBarskyIndex].contains(windowPos)) return ClippingPanelAction::SelectLiangBarsky;
    if (m_buttons[kClearIndex].contains(windowPos)) return ClippingPanelAction::ClearClipping;
    return std::nullopt;
}

void ClippingPanel::draw(sf::RenderWindow& window) const {
    window.draw(m_bar);
    window.draw(m_separator);
    window.draw(m_title);
    for (const Button& button : m_buttons) {
        button.draw(window);
    }
    window.draw(m_statusText);
}
