#include "interaction/ToolController.hpp"

#include <cmath>

void ToolController::setMode(ToolMode mode) {
    if (mode != m_mode) {
        m_mode = mode;
        m_pending.clear();
    }
}

void ToolController::handleCanvasClick(Point2 point, Scene& scene) {
    if (!m_pending.empty() && m_pending.back() == point) {
        // Ignora dois cliques seguidos no mesmo lugar, que gerariam uma aresta de tamanho zero
        return;
    }

    switch (m_mode) {
        case ToolMode::Point:
            // Ponto 1 clique
            scene.addPoint(point);
            break;

        case ToolMode::Line:
            // Reta 2 cliques
            m_pending.push_back(point);
            if (m_pending.size() == 2) {
                scene.addLine(Line{m_pending[0], m_pending[1]});
                m_pending.clear();
            }
            break;

        case ToolMode::Polygon:
            // Polígono -> cada clique é um vértice e fecha no botão "Terminar Polígono" ou botão direito
            m_pending.push_back(point);
            break;

        case ToolMode::Circle:
            // Círculo -> primeiro clique é o centro, o segundo é um ponto da circunferência
            m_pending.push_back(point);
            if (m_pending.size() == 2) {
                const double dx = m_pending[1].x - m_pending[0].x;
                const double dy = m_pending[1].y - m_pending[0].y;
                const double radius = std::sqrt(dx * dx + dy * dy);
                scene.addCircle(Circle{m_pending[0], radius});
                m_pending.clear();
            }
            break;

        case ToolMode::Select:
        case ToolMode::ClipWindow:
        case ToolMode::BoundaryFill:
        case ToolMode::FloodFill:
            // Esses modos não criam pontos
            break;
    }
}

void ToolController::finishPolygon(Scene& scene) {
    if (m_mode != ToolMode::Polygon || m_pending.size() < 3) {
        return;
    }
    scene.addPolygon(Polygon{m_pending});
    m_pending.clear();
}

void ToolController::cancelPending() {
    m_pending.clear();
}
