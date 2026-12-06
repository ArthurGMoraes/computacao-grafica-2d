#include "ui/DrawingPanel.hpp"

#include "ui/FontLoader.hpp"
#include "ui/PanelLayout.hpp"

using namespace PanelLayout;

DrawingPanel::DrawingPanel(sf::Vector2f position, float width)
    : m_font(loadSystemFont()), m_statusText(m_font, "", kStatusSize) {
    const float x = position.x + kMargin;
    const float inner = width - 2.f * kMargin;
    float y = position.y + 6.f;

    //Desenho
    m_titles.push_back(makeTitle(m_font, "Desenho", sf::Vector2f(x, y)));
    y += kTitleHeight;
    auto cells = row(x, y, inner, {0.f, 0.f, 0.f, 0.f});
    addButton(cells[0], "Ponto", DrawingPanelAction::SelectPoint);
    addButton(cells[1], "Linha", DrawingPanelAction::SelectLine);
    addButton(cells[2], "Polígono", DrawingPanelAction::SelectPolygon);
    addButton(cells[3], "Círculo", DrawingPanelAction::SelectCircle);
    y += kRowPitch;
    cells = row(x, y, inner, {0.f, 100.f});
    addButton(cells[0], "Terminar Polígono", DrawingPanelAction::FinishPolygon);
    addButton(cells[1], "Cancelar", DrawingPanelAction::CancelOperation);
    y += kRowPitch;

    m_statusText.setFillColor(kStatusColor);
    m_statusText.setPosition(sf::Vector2f(x, y));
    m_statusWidth = inner;
    y += 2.f * kStatusLine + 4.f;

    // Rasterização e Zoom
    m_titles.push_back(makeTitle(m_font, "Rasterização e Zoom", sf::Vector2f(x, y)));
    y += kTitleHeight;
    cells = row(x, y, inner, {52.f, 0.f, 62.f, 62.f});
    addButton(cells[0], "DDA", DrawingPanelAction::SelectDDA);
    addButton(cells[1], "Bresenham", DrawingPanelAction::SelectBresenham);
    addButton(cells[2], "Zoom -", DrawingPanelAction::ZoomOut);
    addButton(cells[3], "Zoom +", DrawingPanelAction::ZoomIn);
    y += kRowPitch + 4.f;

    // Edição
    m_titles.push_back(makeTitle(m_font, "Edição", sf::Vector2f(x, y)));
    y += kTitleHeight;
    cells = row(x, y, inner, {62.f, 0.f, 74.f});
    addButton(cells[0], "Desfazer", DrawingPanelAction::Undo);
    addButton(cells[1], "Excluir Selecionados", DrawingPanelAction::DeleteSelected);
    addButton(cells[2], "Limpar Tela", DrawingPanelAction::ClearCanvas);
    y += kRowPitch;

    // fundo
    m_bar.setSize(sf::Vector2f(width, y + kPadding - position.y));
    m_bar.setPosition(position);
    m_bar.setFillColor(kBackground);

    setActiveMode(ToolMode::Point);
    setActiveLineAlgorithm(LineAlgorithm::DDA);
    setUndoAvailable(false);
    setDeleteAvailable(false);
}

void DrawingPanel::addButton(sf::FloatRect bounds, const std::string& label, DrawingPanelAction action) {
    m_buttons.emplace_back(bounds, label, m_font);
    m_actions.push_back(action);
}

Button& DrawingPanel::button(DrawingPanelAction action) {
    for (std::size_t i = 0; i < m_actions.size(); ++i) {
        if (m_actions[i] == action) return m_buttons[i];
    }
    return m_buttons.front(); 
}

void DrawingPanel::setActiveMode(ToolMode mode) {
    button(DrawingPanelAction::SelectPoint).setActive(mode == ToolMode::Point);
    button(DrawingPanelAction::SelectLine).setActive(mode == ToolMode::Line);
    button(DrawingPanelAction::SelectPolygon).setActive(mode == ToolMode::Polygon);
    button(DrawingPanelAction::SelectCircle).setActive(mode == ToolMode::Circle);
}

void DrawingPanel::setActiveLineAlgorithm(LineAlgorithm algorithm) {
    button(DrawingPanelAction::SelectDDA).setActive(algorithm == LineAlgorithm::DDA);
    button(DrawingPanelAction::SelectBresenham).setActive(algorithm == LineAlgorithm::Bresenham);
}

void DrawingPanel::setFinishPolygonReady(bool ready) {
    button(DrawingPanelAction::FinishPolygon).setActive(ready);
}

void DrawingPanel::setUndoAvailable(bool available) {
    button(DrawingPanelAction::Undo).setEnabled(available);
}

void DrawingPanel::setDeleteAvailable(bool available) {
    button(DrawingPanelAction::DeleteSelected).setEnabled(available);
}

void DrawingPanel::setStatusMessage(const std::string& message) {
    setWrappedString(m_statusText, message, m_statusWidth);
}

std::optional<DrawingPanelAction> DrawingPanel::hitTest(sf::Vector2f windowPos) const {
    for (std::size_t i = 0; i < m_buttons.size(); ++i) {
        if (m_buttons[i].contains(windowPos)) return m_actions[i];
    }
    return std::nullopt;
}

void DrawingPanel::draw(sf::RenderWindow& window) const {
    window.draw(m_bar);
    for (const sf::Text& title : m_titles) {
        window.draw(title);
    }
    for (const Button& b : m_buttons) {
        b.draw(window);
    }
    window.draw(m_statusText);
}
