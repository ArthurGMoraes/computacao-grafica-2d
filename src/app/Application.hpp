#pragma once

#include <SFML/Graphics.hpp>
#include <optional>
#include <string>
#include <vector>

#include "clipping/ClipAlgorithm.hpp"
#include "clipping/ClipWindow.hpp"
#include "fill/PaintLayer.hpp"
#include "geometry/Scene.hpp"
#include "interaction/DragRect.hpp"
#include "interaction/MouseHandler.hpp"
#include "interaction/ToolController.hpp"
#include "rendering/Canvas.hpp"
#include "rendering/LineAlgorithm.hpp"
#include "transform/Transform2D.hpp"
#include "ui/ClippingPanel.hpp"
#include "ui/DrawingPanel.hpp"
#include "ui/FillPanel.hpp"
#include "ui/ScrollBar.hpp"
#include "ui/TransformPanel.hpp"

// cria a janela e roda 
class Application {
public:
    Application();

    void run();

private:
    // guarda o estado
    struct Snapshot {
        Scene scene;
        std::vector<PaintLayer> paint;
        std::optional<ClipWindow> clipWindow;
    };

    void processEvents();
    void render();
    void transformSelection(TransformKind kind, const TransformParams& params);
    void finishPolygon();
    void deleteSelected();
    void undo();
    void redraw(bool preserveFills = true);

    // Desfazer
    Snapshot captureState() const;
    void pushHistory(Snapshot snapshot);

    // Rolagem
    void scrollTo(sf::Vector2f wanted);
    void syncScrollBars();
    // zoom
    void setZoom(int newScale);

    // ui
    Point2 toGeometry(sf::Vector2f windowPos) const;
    PixelPoint toPixelCell(sf::Vector2f windowPos) const;
    void updateWindowTitle();
    void syncModeHighlights();
    void refreshStatusLabels();

    // Prende o mouse dentro da janela
    sf::Vector2f clampToCanvas(sf::Vector2f pos) const;

    sf::RenderWindow m_window;
    sf::RectangleShape m_sidebar; 
    DrawingPanel m_drawingPanel;
    TransformPanel m_transformPanel;
    ClippingPanel m_clippingPanel;
    FillPanel m_fillPanel;
    Canvas m_canvas;
    ScrollBar m_horizontalScroll;
    ScrollBar m_verticalScroll;
    MouseHandler m_mouseHandler;
    ToolController m_toolController;
    Scene m_scene;
    LineAlgorithm m_lineAlgorithm = LineAlgorithm::DDA;
    int m_pixelScale = 1;                          // zoom: 1, 2, 4 ou 8
    std::vector<std::size_t> m_selectedIndices;    // índices das formas selecionadas
    std::optional<DragRect> m_activeDrag;          // retângulo sendo arrastado
    std::optional<ClipWindow> m_clipWindow;        // janela de recorte 
    ClipAlgorithm m_clipAlgorithm = ClipAlgorithm::CohenSutherland;
    Connectivity m_fillConnectivity = Connectivity::Four;
    std::vector<Snapshot> m_history;               // pilha do Desfazer

    // Aviso da seção Desenho/Edição (ex.: polígono com menos de 3 vértices)
    std::optional<std::string> m_drawNotice;

    // Aviso do painel de transformações (ex.: escala zero recusada).
    std::optional<std::string> m_transformNotice;

    // Resultado do último preenchimento (quantos pixels foram pintados).
    std::optional<std::string> m_fillNotice;
};
