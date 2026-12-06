#pragma once

#include <SFML/Graphics.hpp>
#include <optional>
#include <string>
#include <vector>

#include "interaction/ToolMode.hpp"
#include "rendering/LineAlgorithm.hpp"
#include "ui/Button.hpp"

enum class DrawingPanelAction {
    SelectPoint,
    SelectLine,
    SelectPolygon,
    SelectCircle,
    FinishPolygon,
    CancelOperation,
    SelectDDA,
    SelectBresenham,
    ZoomOut,
    ZoomIn,
    Undo,
    DeleteSelected,
    ClearCanvas,
};

// Primeiro painel da barra lateral, com três seções:
//  - Desenho: Ponto, Linha, Polígono, Círculo, Terminar Polígono e Cancelar;
//  - Rasterização e Zoom: DDA, Bresenham, Zoom - e Zoom +;
//  - Edição: Desfazer, Excluir (selecionados) e Limpar Tela.
class DrawingPanel {
public:
    DrawingPanel(sf::Vector2f position, float width);

    float height() const { return m_bar.getSize().y; }

    void setActiveMode(ToolMode mode);

    void setActiveLineAlgorithm(LineAlgorithm algorithm);

    void setFinishPolygonReady(bool ready);

    void setUndoAvailable(bool available);
    void setDeleteAvailable(bool available);

    void setStatusMessage(const std::string& message);

    std::optional<DrawingPanelAction> hitTest(sf::Vector2f windowPos) const;

    void draw(sf::RenderWindow& window) const;

private:
    void addButton(sf::FloatRect bounds, const std::string& label, DrawingPanelAction action);
    Button& button(DrawingPanelAction action);

    sf::RectangleShape m_bar;
    sf::Font m_font;
    std::vector<sf::Text> m_titles;
    std::vector<Button> m_buttons;
    std::vector<DrawingPanelAction> m_actions; // m_actions[i] é a ação de m_buttons[i]
    sf::Text m_statusText;
    float m_statusWidth = 0.f;
};
