#pragma once

#include <vector>

#include "geometry/Point2.hpp"
#include "geometry/Scene.hpp"
#include "interaction/ToolMode.hpp"

// Guarda a ferramenta atual e os pontos "pendentes"- > quando termina coloca na Scene
class ToolController {
public:
    void setMode(ToolMode mode);
    ToolMode mode() const { return m_mode; }

    void handleCanvasClick(Point2 point, Scene& scene);

    void finishPolygon(Scene& scene);

    void cancelPending();

    const std::vector<Point2>& pendingVertices() const { return m_pending; }

private:
    ToolMode m_mode = ToolMode::Point;
    std::vector<Point2> m_pending;
};
