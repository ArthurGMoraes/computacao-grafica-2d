#include "app/Application.hpp"

#include <algorithm>
#include <cmath>
#include <string>

#include "interaction/Selection.hpp"
#include "rendering/CoordinateMapper.hpp"
#include "transform/Transform2D.hpp"
#include "ui/PanelLayout.hpp"
#include "ui/TextEncoding.hpp"

namespace {
constexpr unsigned int kWindowWidth = 1280;
constexpr unsigned int kWindowHeight = 720;
constexpr float kSidebarWidth = PanelLayout::kWidth;
constexpr float kScrollBarSize = 14.f;
constexpr int kMaxPixelScale = 8;          // zoom máximo
constexpr std::size_t kMaxHistory = 50;    // quantas ações o desfazer lembra

constexpr float kCanvasWidth = static_cast<float>(kWindowWidth) - kSidebarWidth - kScrollBarSize;
constexpr float kCanvasHeight = static_cast<float>(kWindowHeight) - kScrollBarSize;
}

// Barra lateral 
// A área de desnho ocupa o resto da janela
// usando sfml
Application::Application()
    : m_window(sf::VideoMode({kWindowWidth, kWindowHeight}), toSfString("CG_TP1 - Arthur Gonçalves de Moraes"),
               sf::Style::Titlebar | sf::Style::Close),
      m_sidebar(sf::Vector2f(kSidebarWidth, static_cast<float>(kWindowHeight))),
      m_drawingPanel(sf::Vector2f(0.f, 0.f), kSidebarWidth),
      m_transformPanel(sf::Vector2f(0.f, m_drawingPanel.height()), kSidebarWidth),
      m_clippingPanel(sf::Vector2f(0.f, m_drawingPanel.height() + m_transformPanel.height()), kSidebarWidth),
      m_fillPanel(sf::Vector2f(0.f, m_drawingPanel.height() + m_transformPanel.height() + m_clippingPanel.height()),
                  kSidebarWidth),
      m_canvas(sf::Vector2f(kSidebarWidth, 0.f), sf::Vector2f(kCanvasWidth, kCanvasHeight)),
      m_horizontalScroll(sf::FloatRect(sf::Vector2f(kSidebarWidth, kCanvasHeight),
                                       sf::Vector2f(kCanvasWidth, kScrollBarSize)),
                         ScrollBar::Orientation::Horizontal),
      m_verticalScroll(sf::FloatRect(sf::Vector2f(kSidebarWidth + kCanvasWidth, 0.f),
                                     sf::Vector2f(kScrollBarSize, kCanvasHeight)),
                       ScrollBar::Orientation::Vertical) {
    m_window.setFramerateLimit(60);
    m_sidebar.setFillColor(PanelLayout::kBackground);
    updateWindowTitle();
    syncScrollBars();
    redraw();
}

void Application::run() {
    while (m_window.isOpen()) {
        processEvents();
        render();
    }
}

void Application::updateWindowTitle() {
    const std::string algorithmName = (m_lineAlgorithm == LineAlgorithm::DDA) ? "DDA" : "Bresenham";
    m_window.setTitle(toSfString("CG_TP1 - Arthur Gonçalves de Moraes  |  Linha: " + algorithmName +
                                  "  |  Zoom: " + std::to_string(m_pixelScale) + "x"));
}

void Application::syncModeHighlights() {
    const ToolMode mode = m_toolController.mode();
    m_drawingPanel.setActiveMode(mode);
    m_transformPanel.setSelectModeActive(mode == ToolMode::Select);
    m_clippingPanel.setClipWindowModeActive(mode == ToolMode::ClipWindow);
    m_fillPanel.setActiveMode(mode);
    if (mode != ToolMode::BoundaryFill && mode != ToolMode::FloodFill) {
        m_fillNotice.reset();
    }
}

sf::Vector2f Application::clampToCanvas(sf::Vector2f pos) const {
    const sf::FloatRect& bounds = m_canvas.bounds();
    return sf::Vector2f(std::clamp(pos.x, bounds.position.x, bounds.position.x + bounds.size.x),
                         std::clamp(pos.y, bounds.position.y, bounds.position.y + bounds.size.y));
}

Point2 Application::toGeometry(sf::Vector2f windowPos) const {
    return CoordinateMapper::toGeometry(windowPos, m_canvas.bounds(), static_cast<float>(m_pixelScale),
                                        m_canvas.scrollOffset());
}

PixelPoint Application::toPixelCell(sf::Vector2f windowPos) const {
    return CoordinateMapper::toPixelCell(windowPos, m_canvas.bounds(), static_cast<float>(m_pixelScale),
                                         m_canvas.scrollOffset());
}

void Application::redraw(bool preserveFills) {
    m_canvas.rasterize(m_scene, m_lineAlgorithm, m_selectedIndices, m_clipWindow, m_clipAlgorithm, preserveFills);
}

// Rolagem e zoom 
void Application::syncScrollBars() {
    const sf::Vector2f visible = m_canvas.visibleSize(static_cast<float>(m_pixelScale));
    const sf::Vector2f offset = m_canvas.scrollOffset();
    m_horizontalScroll.setRange(static_cast<float>(m_canvas.pixels().width()), visible.x, offset.x);
    m_verticalScroll.setRange(static_cast<float>(m_canvas.pixels().height()), visible.y, offset.y);
}

void Application::scrollTo(sf::Vector2f wanted) {
    m_canvas.setScroll(wanted, static_cast<float>(m_pixelScale));
    syncScrollBars();
}

void Application::setZoom(int newScale) {
    const sf::Vector2f oldVisible = m_canvas.visibleSize(static_cast<float>(m_pixelScale));
    const sf::Vector2f center = m_canvas.scrollOffset() + oldVisible / 2.f;
    m_pixelScale = newScale;
    const sf::Vector2f newVisible = m_canvas.visibleSize(static_cast<float>(m_pixelScale));
    scrollTo(center - newVisible / 2.f);
    updateWindowTitle();
}

// Desfazer 
Application::Snapshot Application::captureState() const {
    return Snapshot{m_scene, m_canvas.paintLayers(), m_clipWindow};
}

void Application::pushHistory(Snapshot snapshot) {
    m_history.push_back(std::move(snapshot));
    if (m_history.size() > kMaxHistory) {
        m_history.erase(m_history.begin()); // esquece a ação mais antiga
    }
}

void Application::undo() {
    if (m_history.empty()) {
        return;
    }
    // Volta a cena pra ultima snapshot
    Snapshot last = std::move(m_history.back());
    m_history.pop_back();
    m_scene = std::move(last.scene);
    m_canvas.setPaintLayers(std::move(last.paint));
    m_clipWindow = last.clipWindow;
    m_selectedIndices.clear();
    m_toolController.cancelPending();
    m_transformNotice.reset();
    m_fillNotice.reset();
    redraw();
}

// ações
void Application::finishPolygon() {
    if (m_toolController.mode() != ToolMode::Polygon) {
        return;
    }
    if (m_toolController.pendingVertices().size() < 3) {
        return;
    }
    // Desenha só o polígono novo
    Snapshot before = captureState();
    m_toolController.finishPolygon(m_scene);
    pushHistory(std::move(before));
    m_canvas.bakeNewShape(m_scene.shapes().back(), m_lineAlgorithm, m_clipWindow, m_clipAlgorithm);
}

void Application::deleteSelected() {
    if (m_selectedIndices.empty()) {
        return;
    }
    pushHistory(captureState());
    m_canvas.removeFills(m_selectedIndices);
    m_scene.removeShapes(m_selectedIndices);
    m_drawNotice = std::to_string(m_selectedIndices.size()) + " objeto(s) excluído(s).";
    m_selectedIndices.clear();
    redraw();
}

void Application::transformSelection(TransformKind kind, const TransformParams& params) {
    if (m_selectedIndices.empty()) {
        return;
    }
    pushHistory(captureState());
    for (std::size_t index : m_selectedIndices) {
        const Shape& shape = m_scene.shapes()[index];
        const Matrix3 matrix = transformationMatrix(shape, kind, params);
        m_canvas.transformFills(index, matrix);
        m_scene.replaceShape(index, applyTransform(shape, kind, params));
    }
}

// status
void Application::refreshStatusLabels() {
    const ToolMode mode = m_toolController.mode();
    const std::size_t pendingCount = m_toolController.pendingVertices().size();

    std::string drawStatus;
    if (m_drawNotice) {
        drawStatus = *m_drawNotice;
    } else if (mode == ToolMode::Line) {
        drawStatus = std::to_string(pendingCount) + "/2 pontos da linha";
    } else if (mode == ToolMode::Polygon) {
        drawStatus = std::to_string(pendingCount) +
                     "Clique direito ou \"Terminar Polígono\" para fechar";
    } else if (mode == ToolMode::Circle) {
        drawStatus = pendingCount >= 1 ? "Centro definido. Clique num ponto do contorno." : "Clique no centro.";
    }
    m_drawingPanel.setStatusMessage(drawStatus);
    m_drawingPanel.setFinishPolygonReady(mode == ToolMode::Polygon && pendingCount >= 3);
    m_drawingPanel.setUndoAvailable(!m_history.empty());
    m_drawingPanel.setDeleteAvailable(!m_selectedIndices.empty());

    // Transformações: aviso, ou quantos objetos estão selecionados.
    if (m_transformNotice) {
        m_transformPanel.setStatusMessage(*m_transformNotice);
    } else {
        m_transformPanel.setStatusMessage(std::to_string(m_selectedIndices.size()) + " selecionados");
    }

    // Recorte: ativo ou não.
    if (m_clipWindow) {
        m_clippingPanel.setStatusMessage("Recorte ativo.");
    } else if (mode == ToolMode::ClipWindow) {
        m_clippingPanel.setStatusMessage("Arraste na tela para definir a janela.");
    } else {
        m_clippingPanel.setStatusMessage("Recorte inativo.");
    }

    // Preenchimento: resultado do último clique ou uma dica de uso.
    const std::string neighborhood = m_fillConnectivity == Connectivity::Four ? " (vizinhança 4)" : " (vizinhança 8)";
    if (m_fillNotice) {
        m_fillPanel.setStatusMessage(*m_fillNotice + neighborhood);
    } else if (mode == ToolMode::BoundaryFill) {
        m_fillPanel.setStatusMessage("Clique dentro de uma forma para preencher (Preenchimento por Contorno)." +
                                     neighborhood);
    } else if (mode == ToolMode::FloodFill) {
        m_fillPanel.setStatusMessage("Clique para preencher a região conectada (Preenchimento por Inundação)." +
                                     neighborhood);
    } else {
        m_fillPanel.setStatusMessage("");
    }
}

void Application::processEvents() {
    while (const std::optional event = m_window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            m_window.close();
        }

        // Teclado
        if (const auto* text = event->getIf<sf::Event::TextEntered>()) {
            m_transformPanel.handleTextEntered(text->unicode);
            continue;
        }
        if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            if (key->code == sf::Keyboard::Key::Backspace) {
                m_transformPanel.handleBackspace();
            }
            continue;
        }

        // scroll
        if (const auto* wheel = event->getIf<sf::Event::MouseWheelScrolled>()) {
            const sf::Vector2f pos(wheel->position);
            if (m_canvas.bounds().contains(pos)) {
                const sf::Vector2f visible = m_canvas.visibleSize(static_cast<float>(m_pixelScale));
                const bool sideways = wheel->wheel == sf::Mouse::Wheel::Horizontal ||
                                      sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift) ||
                                      sf::Keyboard::isKeyPressed(sf::Keyboard::Key::RShift);
                sf::Vector2f wanted = m_canvas.scrollOffset();
                if (sideways) {
                    wanted.x -= wheel->delta * visible.x / 8.f;
                } else {
                    wanted.y -= wheel->delta * visible.y / 8.f;
                }
                scrollTo(wanted);
            }
            continue;
        }

        // Clique direito 
        if (const auto rightPos = m_mouseHandler.handleRightPress(*event)) {
            if (m_canvas.bounds().contains(*rightPos) && m_toolController.mode() == ToolMode::Polygon) {
                m_drawNotice.reset();
                finishPolygon();
            }
            continue;
        }

        // Clique esquerdo
        if (const auto pressPos = m_mouseHandler.handleEvent(*event)) {
            if (m_horizontalScroll.handlePress(*pressPos) || m_verticalScroll.handlePress(*pressPos)) {
                scrollTo(sf::Vector2f(m_horizontalScroll.value(), m_verticalScroll.value()));
                continue;
            }

            if (m_transformPanel.handleFieldClick(*pressPos)) {
                continue;
            }
            m_transformPanel.clearFocus();

            // Paineis
            if (const auto action = m_drawingPanel.hitTest(*pressPos)) {
                m_drawNotice.reset();
                switch (*action) {
                    case DrawingPanelAction::SelectPoint:
                        m_toolController.setMode(ToolMode::Point);
                        break;
                    case DrawingPanelAction::SelectLine:
                        m_toolController.setMode(ToolMode::Line);
                        break;
                    case DrawingPanelAction::SelectPolygon:
                        m_toolController.setMode(ToolMode::Polygon);
                        break;
                    case DrawingPanelAction::SelectCircle:
                        m_toolController.setMode(ToolMode::Circle);
                        break;
                    case DrawingPanelAction::FinishPolygon:
                        finishPolygon();
                        break;
                    case DrawingPanelAction::CancelOperation:
                        m_toolController.cancelPending();
                        break;
                    case DrawingPanelAction::SelectDDA:
                        m_lineAlgorithm = LineAlgorithm::DDA;
                        m_drawingPanel.setActiveLineAlgorithm(m_lineAlgorithm);
                        updateWindowTitle();
                        // Redesenha TODAS as retas que estão na cena
                        redraw();
                        break;
                    case DrawingPanelAction::SelectBresenham:
                        m_lineAlgorithm = LineAlgorithm::Bresenham;
                        m_drawingPanel.setActiveLineAlgorithm(m_lineAlgorithm);
                        updateWindowTitle();
                        redraw();
                        break;
                    case DrawingPanelAction::ZoomIn:
                        setZoom(std::min(m_pixelScale * 2, kMaxPixelScale));
                        break;
                    case DrawingPanelAction::ZoomOut:
                        setZoom(std::max(m_pixelScale / 2, 1));
                        break;
                    case DrawingPanelAction::Undo:
                        undo();
                        break;
                    case DrawingPanelAction::DeleteSelected:
                        deleteSelected();
                        break;
                    case DrawingPanelAction::ClearCanvas:
                        if (!m_scene.shapes().empty() || !m_canvas.paintLayers().empty()) {
                            pushHistory(captureState());
                        }
                        m_scene.clear();
                        m_selectedIndices.clear();
                        m_toolController.cancelPending();
                        m_transformNotice.reset();
                        m_fillNotice.reset();
                        redraw(false);
                        break;
                }
                syncModeHighlights();
                continue;
            }

            if (const auto action = m_transformPanel.handleClick(*pressPos)) {
                m_transformNotice.reset();
                switch (*action) {
                    case TransformPanelAction::SelectMode:
                        m_toolController.setMode(ToolMode::Select);
                        break;
                    case TransformPanelAction::SelectAll: {
                        m_selectedIndices.clear();
                        m_selectedIndices.reserve(m_scene.shapes().size());
                        for (std::size_t i = 0; i < m_scene.shapes().size(); ++i) {
                            m_selectedIndices.push_back(i);
                        }
                        break;
                    }
                    case TransformPanelAction::ApplyTranslate: {
                        TransformParams params;
                        params.tx = m_transformPanel.tx();
                        params.ty = m_transformPanel.ty();
                        transformSelection(TransformKind::Translate, params);
                        break;
                    }
                    case TransformPanelAction::ApplyRotate: {
                        TransformParams params;
                        params.angleDegrees = m_transformPanel.angleDegrees();
                        transformSelection(TransformKind::Rotate, params);
                        break;
                    }
                    case TransformPanelAction::ApplyScale: {
                        TransformParams params;
                        params.sx = m_transformPanel.sx();
                        params.sy = m_transformPanel.sy();
                        // recusa escalas muito pequenas
                        constexpr double kMinScale = 0.0001;
                        if (std::fabs(params.sx) < kMinScale || std::fabs(params.sy) < kMinScale) {
                            m_transformNotice = "Escala muito próxima de zero";
                        } else {
                            transformSelection(TransformKind::Scale, params);
                        }
                        break;
                    }
                    case TransformPanelAction::ApplyReflectX:
                        transformSelection(TransformKind::ReflectX, TransformParams{});
                        break;
                    case TransformPanelAction::ApplyReflectY:
                        transformSelection(TransformKind::ReflectY, TransformParams{});
                        break;
                    case TransformPanelAction::ApplyReflectXY:
                        transformSelection(TransformKind::ReflectXY, TransformParams{});
                        break;
                }
                if (*action != TransformPanelAction::SelectMode) {
                    redraw();
                }
                syncModeHighlights();
                continue;
            }

            if (const auto action = m_clippingPanel.handleClick(*pressPos)) {
                switch (*action) {
                    case ClippingPanelAction::ClipWindowMode:
                        m_toolController.setMode(ToolMode::ClipWindow);
                        break;
                    case ClippingPanelAction::SelectCohenSutherland:
                        m_clipAlgorithm = ClipAlgorithm::CohenSutherland;
                        break;
                    case ClippingPanelAction::SelectLiangBarsky:
                        m_clipAlgorithm = ClipAlgorithm::LiangBarsky;
                        break;
                    case ClippingPanelAction::ClearClipping:
                        // o recorte não altera os valores reais
                        if (m_clipWindow) {
                            pushHistory(captureState());
                        }
                        m_clipWindow.reset();
                        break;
                }
                if (*action != ClippingPanelAction::ClipWindowMode) {
                    redraw();
                }
                m_clippingPanel.setActiveAlgorithm(m_clipAlgorithm);
                syncModeHighlights();
                continue;
            }

            if (const auto action = m_fillPanel.handleClick(*pressPos)) {
                switch (*action) {
                    case FillPanelAction::BoundaryFillMode:
                        m_toolController.setMode(ToolMode::BoundaryFill);
                        break;
                    case FillPanelAction::FloodFillMode:
                        m_toolController.setMode(ToolMode::FloodFill);
                        break;
                    case FillPanelAction::SelectColor:
                        break;
                    case FillPanelAction::SelectFour:
                        m_fillConnectivity = Connectivity::Four;
                        m_fillPanel.setActiveConnectivity(m_fillConnectivity);
                        break;
                    case FillPanelAction::SelectEight:
                        m_fillConnectivity = Connectivity::Eight;
                        m_fillPanel.setActiveConnectivity(m_fillConnectivity);
                        break;
                }
                syncModeHighlights();
                continue;
            }

            // desenho
            if (m_canvas.bounds().contains(*pressPos)) {
                const Point2 geometryPoint = toGeometry(*pressPos);

                const ToolMode mode = m_toolController.mode();
                if (mode == ToolMode::Select || mode == ToolMode::ClipWindow) {
                    m_activeDrag = DragRect{geometryPoint, geometryPoint};
                } else if (mode == ToolMode::BoundaryFill || mode == ToolMode::FloodFill) {
                    Snapshot before = captureState();
                    const PixelPoint seed = toPixelCell(*pressPos);
                    const sf::Color fillColor = m_fillPanel.activeColor();
                    const std::size_t filled = (mode == ToolMode::BoundaryFill)
                                                    ? m_canvas.boundaryFill(seed, fillColor, m_fillConnectivity)
                                                    : m_canvas.floodFill(seed, fillColor, m_fillConnectivity);
                    if (filled > 0) {
                        pushHistory(std::move(before));
                    }
                    m_fillNotice = filled > 0
                                        ? ("Preenchido")
                                        : "Nada para preencher";
                } else {
                    m_drawNotice.reset();
                    Snapshot before = captureState();
                    const std::size_t count = m_scene.shapes().size();
                    m_toolController.handleCanvasClick(geometryPoint, m_scene);
                    if (m_scene.shapes().size() > count) {
                        pushHistory(std::move(before));
                        m_canvas.bakeNewShape(m_scene.shapes().back(), m_lineAlgorithm, m_clipWindow,
                                               m_clipAlgorithm);
                    }
                }
            }
            continue;
        }

        if (const auto movePos = m_mouseHandler.handleMove(*event)) {
            if (m_horizontalScroll.dragging() || m_verticalScroll.dragging()) {
                m_horizontalScroll.handleMove(*movePos);
                m_verticalScroll.handleMove(*movePos);
                scrollTo(sf::Vector2f(m_horizontalScroll.value(), m_verticalScroll.value()));
            } else if (m_activeDrag) {
                m_activeDrag->current = toGeometry(clampToCanvas(*movePos));
            }
            continue;
        }

        if (const auto releasePos = m_mouseHandler.handleRelease(*event)) {
            m_horizontalScroll.handleRelease();
            m_verticalScroll.handleRelease();
            if (!m_activeDrag) {
                continue;
            }
            m_activeDrag->current = toGeometry(clampToCanvas(*releasePos));

            if (m_toolController.mode() == ToolMode::ClipWindow) {
                const Point2 start = m_activeDrag->start;
                const Point2 current = m_activeDrag->current;
                const double width = std::abs(current.x - start.x);
                const double height = std::abs(current.y - start.y);
               
                if (!(width <= 0.0 && height <= 0.0)) {
                    pushHistory(captureState());
                    m_clipWindow = ClipWindow{
                        Point2{std::min(start.x, current.x), std::min(start.y, current.y)},
                        Point2{std::max(start.x, current.x), std::max(start.y, current.y)},
                    };
                }
                redraw();
            } else {
                m_selectedIndices = findShapesInRect(m_scene, m_activeDrag->start, m_activeDrag->current);
                redraw();
            }
            m_activeDrag.reset();
        }
    }
}

void Application::render() {
    refreshStatusLabels();
    m_window.clear(sf::Color(245, 245, 245));
    m_canvas.draw(m_window, m_toolController.pendingVertices(), m_lineAlgorithm, static_cast<float>(m_pixelScale),
                   m_activeDrag, m_clipWindow);
    m_horizontalScroll.draw(m_window);
    m_verticalScroll.draw(m_window);
    m_window.draw(m_sidebar);
    m_drawingPanel.draw(m_window);
    m_transformPanel.draw(m_window);
    m_clippingPanel.draw(m_window);
    m_fillPanel.draw(m_window);
    m_window.display();
}
