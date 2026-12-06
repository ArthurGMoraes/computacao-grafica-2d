#include "rendering/Canvas.hpp"

#include <algorithm>
#include <cmath>
#include <utility>
#include <type_traits>

#include "algorithms/BresenhamCircle.hpp"
#include "algorithms/BresenhamLine.hpp"
#include "algorithms/DDA.hpp"
#include "clipping/CohenSutherland.hpp"
#include "clipping/LiangBarsky.hpp"
#include "fill/BoundaryFill.hpp"
#include "fill/FloodFill.hpp"
#include "geometry/Shape.hpp"
#include "rendering/CoordinateMapper.hpp"

namespace {
const sf::Color kShapeColor(30, 30, 30);           // contorno normal
const sf::Color kSelectedColor(40, 110, 220);      // contorno selecionado
const sf::Color kPendingColor(200, 90, 40);        // pontos ainda não confirmados
const sf::Color kGridColor(220, 220, 225);         // linhas da grade no zoom
const sf::Color kDragFillColor(40, 110, 220, 40);  // retângulo de arraste (fundo)
const sf::Color kDragOutlineColor(40, 110, 220);   // retângulo de arraste (borda)
const sf::Color kClipWindowColor(200, 30, 30);     // janela de recorte
const Color kBackground{255, 255, 255};            // fundo branco

// Conversão da cor da SFML para a cor do projeto(Color)
Color toFillColor(sf::Color c) { return Color{c.r, c.g, c.b}; }

// Diz se o ponto está dentro de uma forma fechada (polígono ou círculo).
// Serve para decidir de qual forma é uma pintura nova: se houver formas
// sobrepostas, fica com a última desenhada. Pintura fora de forma fechada
// fica presa ao fundo.
bool containsInterior(const Shape& shape, Point2 point) {
    return std::visit([&](const auto& value) {
        using T = std::decay_t<decltype(value)>;
        if constexpr (std::is_same_v<T, Circle>) {
            const double dx = point.x - value.center.x, dy = point.y - value.center.y;
            return dx * dx + dy * dy < value.radius * value.radius;
        } else if constexpr (std::is_same_v<T, Polygon>) {
            // Teste do raio: conta quantas arestas uma semirreta horizontal
            // saindo do ponto cruza. Número ímpar = dentro.
            bool inside = false;
            const auto& vertices = value.vertices;
            if (vertices.size() < 3) return false;
            for (std::size_t i = 0, j = vertices.size() - 1; i < vertices.size(); j = i++) {
                const auto a = vertices[i], b = vertices[j];
                if ((a.y > point.y) != (b.y > point.y) &&
                    point.x < (b.x - a.x) * (point.y - a.y) / (b.y - a.y) + a.x) {
                    inside = !inside;
                }
            }
            return inside;
        } else {
            return false; // ponto e reta não têm interior
        }
    }, shape);
}
}

Canvas::Canvas(sf::Vector2f position, sf::Vector2f size)
    : m_bounds(position, size),
      m_background(size),
      m_pixels(static_cast<int>(size.x), static_cast<int>(size.y)) {
    m_background.setPosition(position);
    m_background.setFillColor(sf::Color::White);
    m_background.setOutlineColor(sf::Color(120, 120, 120));
    m_background.setOutlineThickness(1.f);
}

sf::Vector2f Canvas::visibleSize(float pixelScale) const {
    return sf::Vector2f(m_bounds.size.x / pixelScale, m_bounds.size.y / pixelScale);
}

void Canvas::setScroll(sf::Vector2f wanted, float pixelScale) {
    const sf::Vector2f visible = visibleSize(pixelScale);
    const float maxX = std::max(0.f, std::ceil(static_cast<float>(m_pixels.width()) - visible.x));
    const float maxY = std::max(0.f, std::ceil(static_cast<float>(m_pixels.height()) - visible.y));
    m_scroll = sf::Vector2i(static_cast<int>(std::lround(std::clamp(wanted.x, 0.f, maxX))),
                            static_cast<int>(std::lround(std::clamp(wanted.y, 0.f, maxY))));
}

void Canvas::updateTexture() const {
    // Só roda quando a matriz mudou, e não a cada quadro
    const auto width = static_cast<unsigned int>(m_pixels.width());
    const auto height = static_cast<unsigned int>(m_pixels.height());
    if (!m_textureReady) {
        if (!m_texture.resize(sf::Vector2u(width, height))) {
            return;
        }
        m_rgba.resize(static_cast<std::size_t>(width) * height * 4);
        m_textureReady = true;
    }
    std::size_t i = 0;
    for (int y = 0; y < m_pixels.height(); ++y) {
        for (int x = 0; x < m_pixels.width(); ++x) {
            const Color c = m_pixels.at({x, y});
            m_rgba[i++] = c.r;
            m_rgba[i++] = c.g;
            m_rgba[i++] = c.b;
            m_rgba[i++] = 255;
        }
    }
    m_texture.update(m_rgba.data());
    m_dirty = false;
}

void Canvas::drawRaster(sf::RenderWindow& window, float pixelScale) const {
    //  os pixels continuam sendo calculados pelos algoritmos
    if (m_dirty) {
        updateTexture();
    }
    if (!m_textureReady) {
        return;
    }
    const sf::Vector2f visible = visibleSize(pixelScale);
    const int width = std::min(m_pixels.width() - m_scroll.x, static_cast<int>(std::ceil(visible.x)));
    const int height = std::min(m_pixels.height() - m_scroll.y, static_cast<int>(std::ceil(visible.y)));

    sf::Sprite sprite(m_texture);
    sprite.setTextureRect(sf::IntRect(m_scroll, sf::Vector2i(width, height)));
    sprite.setPosition(m_bounds.position);
    sprite.setScale(sf::Vector2f(pixelScale, pixelScale));
    window.draw(sprite);
}

void Canvas::drawGrid(sf::RenderWindow& window, float pixelScale) const {
    // desenha as linhas do grid com zoom
    sf::VertexArray lines(sf::PrimitiveType::Lines);
    const float left = m_bounds.position.x;
    const float top = m_bounds.position.y;
    const float right = left + m_bounds.size.x;
    const float bottom = top + m_bounds.size.y;

    for (float x = left; x <= right; x += pixelScale) {
        lines.append(sf::Vertex{sf::Vector2f(x + 0.5f, top), kGridColor});
        lines.append(sf::Vertex{sf::Vector2f(x + 0.5f, bottom), kGridColor});
    }
    for (float y = top; y <= bottom; y += pixelScale) {
        lines.append(sf::Vertex{sf::Vector2f(left, y + 0.5f), kGridColor});
        lines.append(sf::Vertex{sf::Vector2f(right, y + 0.5f), kGridColor});
    }
    window.draw(lines);
}

void Canvas::drawPixels(sf::RenderWindow& window, const std::vector<PixelPoint>& pixels, sf::Color color,
                         float pixelScale) const {
    // Desenha direto na janela uma lista de pixels já calculados
    const float size = pixelScale > 3.f ? pixelScale - 1.f : pixelScale;
    sf::RectangleShape square(sf::Vector2f(size, size));
    square.setFillColor(color);

    for (const PixelPoint& pixel : pixels) {
        square.setPosition(CoordinateMapper::pixelToScreen(pixel, m_bounds, pixelScale, scrollOffset()));
        window.draw(square);
    }
}

void Canvas::drawEdge(sf::RenderWindow& window, Point2 a, Point2 b, LineAlgorithm lineAlgorithm,
                       sf::Color color, float pixelScale) const {
    // Rasteriza a aresta com o algoritmo escolhido e desenha na janela
    const PixelPoint pa = CoordinateMapper::toPixel(a);
    const PixelPoint pb = CoordinateMapper::toPixel(b);
    const std::vector<PixelPoint> pixels =
        (lineAlgorithm == LineAlgorithm::DDA) ? rasterizeDDA(pa, pb) : rasterizeBresenhamLine(pa, pb);
    drawPixels(window, pixels, color, pixelScale);
}

void Canvas::bakePixels(const std::vector<PixelPoint>& pixels, Color color) {
    // Grava os pixels na matriz 
    for (const PixelPoint& pixel : pixels) {
        m_pixels.set(pixel, color);
    }
}

void Canvas::bakeEdge(Point2 a, Point2 b, LineAlgorithm lineAlgorithm, Color color) {
    // Arredonda as pontas para pixels e rasteriza com DDA ou Bresenham
    const PixelPoint pa = CoordinateMapper::toPixel(a);
    const PixelPoint pb = CoordinateMapper::toPixel(b);
    const std::vector<PixelPoint> pixels =
        (lineAlgorithm == LineAlgorithm::DDA) ? rasterizeDDA(pa, pb) : rasterizeBresenhamLine(pa, pb);
    bakePixels(pixels, color);
}

void Canvas::bakePolyline(const std::vector<Point2>& points, bool closed, LineAlgorithm lineAlgorithm, Color color) {
    // Rasteriza aresta por aresta. Se closed liga o último ponto ao primeiro
    const std::size_t n = points.size();
    if (n < 2) {
        return;
    }
    const std::size_t segments = closed ? n : n - 1;
    for (std::size_t i = 0; i < segments; ++i) {
        bakeEdge(points[i], points[(i + 1) % n], lineAlgorithm, color);
    }
}

void Canvas::drawDragRect(sf::RenderWindow& window, DragRect drag, float pixelScale) const {
    // Desenha o retângulo de seleção
    const sf::Vector2f a = CoordinateMapper::toScreen(drag.start, m_bounds, pixelScale, scrollOffset());
    const sf::Vector2f b = CoordinateMapper::toScreen(drag.current, m_bounds, pixelScale, scrollOffset());

    const sf::Vector2f topLeft(std::min(a.x, b.x), std::min(a.y, b.y));
    const sf::Vector2f size(std::abs(b.x - a.x), std::abs(b.y - a.y));

    sf::RectangleShape rect(size);
    rect.setPosition(topLeft);
    rect.setFillColor(kDragFillColor);
    rect.setOutlineColor(kDragOutlineColor);
    rect.setOutlineThickness(1.f);
    window.draw(rect);
}

void Canvas::drawClipWindow(sf::RenderWindow& window, ClipWindow clipWindow, float pixelScale) const {
    // Desenha a borda vermelha da janela de recorte 
    const sf::Vector2f topLeft = CoordinateMapper::toScreen(clipWindow.min, m_bounds, pixelScale, scrollOffset());
    const sf::Vector2f bottomRight = CoordinateMapper::toScreen(clipWindow.max, m_bounds, pixelScale, scrollOffset());

    sf::RectangleShape rect(sf::Vector2f(bottomRight.x - topLeft.x, bottomRight.y - topLeft.y));
    rect.setPosition(topLeft);
    rect.setFillColor(sf::Color::Transparent);
    rect.setOutlineColor(kClipWindowColor);
    rect.setOutlineThickness(2.f);
    window.draw(rect);
}

void Canvas::bakeShape(const Shape& shape, bool isSelected, LineAlgorithm lineAlgorithm,
                        std::optional<ClipWindow> clipWindow, ClipAlgorithm clipAlgorithm) {
    // Recorta e rasteriza 
    const Color color = toFillColor(isSelected ? kSelectedColor : kShapeColor);
    std::visit(
        [&](const auto& value) {
            using T = std::decay_t<decltype(value)>;
            if constexpr (std::is_same_v<T, Point2>) {
                if (clipWindow) {
                    const std::optional<Line> clipped =
                        (clipAlgorithm == ClipAlgorithm::CohenSutherland)
                            ? clipCohenSutherland(Line{value, value}, *clipWindow)
                            : clipLiangBarsky(Line{value, value}, *clipWindow);
                    if (!clipped) {
                        return;
                    }
                }
                bakePixels({CoordinateMapper::toPixel(value)}, color);
            } else if constexpr (std::is_same_v<T, Line>) {
                // Reta: recorta primeiro e rasteriza só o pedaço visível.
                if (clipWindow) {
                    const std::optional<Line> clipped = (clipAlgorithm == ClipAlgorithm::CohenSutherland)
                                                              ? clipCohenSutherland(value, *clipWindow)
                                                              : clipLiangBarsky(value, *clipWindow);
                    if (!clipped) {
                        return;
                    }
                    bakeEdge(clipped->a, clipped->b, lineAlgorithm, color);
                } else {
                    bakeEdge(value.a, value.b, lineAlgorithm, color);
                }
            } else if constexpr (std::is_same_v<T, Polygon>) {
                if (clipWindow) {
                    // Polígono: cada aresta é recortada como uma reta
                    const std::size_t n = value.vertices.size();
                    for (std::size_t i = 0; i < n; ++i) {
                        const Line edge{value.vertices[i], value.vertices[(i + 1) % n]};
                        const std::optional<Line> clipped =
                            (clipAlgorithm == ClipAlgorithm::CohenSutherland)
                                ? clipCohenSutherland(edge, *clipWindow)
                                : clipLiangBarsky(edge, *clipWindow);
                        if (clipped) {
                            bakeEdge(clipped->a, clipped->b, lineAlgorithm, color);
                        }
                    }
                } else {
                    bakePolyline(value.vertices, true, lineAlgorithm, color);
                }
            } else if constexpr (std::is_same_v<T, Circle>) {
                // O círculo não é recortado
                const PixelPoint center = CoordinateMapper::toPixel(value.center);
                const int radius = static_cast<int>(std::lround(value.radius));
                bakePixels(rasterizeBresenhamCircle(center, radius), color);
            }
        },
        shape);
}

void Canvas::rasterize(const Scene& scene, LineAlgorithm lineAlgorithm,
                       const std::vector<std::size_t>& selectedIndices, std::optional<ClipWindow> clipWindow,
                       ClipAlgorithm clipAlgorithm, bool preserveFills) {
    // limpar tela limpa TUDO
    if (!preserveFills) m_paint.clear();
    // Guarda uma cópia do estado atual para poder redesenhar depois
    m_shapes = scene.shapes();
    m_selectedIndices = selectedIndices;
    m_lineAlgorithm = lineAlgorithm;
    m_clipAlgorithm = clipAlgorithm;
    m_clipWindow = clipWindow;
    m_pixelClip.reset();
    if (clipWindow) {
        // Pixels inteiros que ficam dentro da janela de recorte
        m_pixelClip = PixelRect{
            {static_cast<int>(std::ceil(clipWindow->min.x)), static_cast<int>(std::ceil(clipWindow->min.y))},
            {static_cast<int>(std::floor(clipWindow->max.x)), static_cast<int>(std::floor(clipWindow->max.y))}};
    }
    rebuildPixels();
}

void Canvas::rebuildPixels() {
    // Ordem: fundo, filla e contornos
    m_pixels.clear(kBackground);
    for (const auto& layer : m_paint) layer.composite(m_pixels, m_pixelClip);
    for (std::size_t index = 0; index < m_shapes.size(); ++index) {
        const bool selected = std::find(m_selectedIndices.begin(), m_selectedIndices.end(), index)
                              != m_selectedIndices.end();
        bakeShape(m_shapes[index], selected, m_lineAlgorithm, m_clipWindow, m_clipAlgorithm);
    }
    if (m_clipWindow) {
        // Desenha a borda da janela como uma "parede" pro poligono não ficar aberto
        const auto min = m_clipWindow->min, max = m_clipWindow->max;
        const Color wall = toFillColor(kShapeColor);
        bakeEdge(min, {max.x, min.y}, m_lineAlgorithm, wall);
        bakeEdge({max.x, min.y}, max, m_lineAlgorithm, wall);
        bakeEdge(max, {min.x, max.y}, m_lineAlgorithm, wall);
        bakeEdge({min.x, max.y}, min, m_lineAlgorithm, wall);
    }
    m_dirty = true; // a textura precisa ser atualizada
}

void Canvas::bakeNewShape(const Shape& shape, LineAlgorithm lineAlgorithm, std::optional<ClipWindow> clipWindow,
                          ClipAlgorithm clipAlgorithm) {
    m_shapes.push_back(shape);
    bakeShape(shape, false, lineAlgorithm, clipWindow, clipAlgorithm);
    m_dirty = true;
}

void Canvas::transformFills(std::size_t shapeIndex, const Matrix3& matrix) {
    //o fill da forma anda com ela.
    for (auto& layer : m_paint) {
        if (layer.owner() == shapeIndex) layer.transform(matrix);
    }
}

std::optional<std::size_t> Canvas::fillOwner(PixelPoint seed) const {
    // pro fill de poligonos sobrepostos ele escolhe o mais novo
    for (std::size_t i = m_shapes.size(); i > 0; --i) {
        if (containsInterior(m_shapes[i - 1], Point2{static_cast<double>(seed.x), static_cast<double>(seed.y)})) {
            return i - 1;
        }
    }
    return std::nullopt;
}

std::size_t Canvas::applyFill(PixelPoint seed, sf::Color fillColor, bool boundary, Connectivity connectivity) {
    // Semente fora da tela ou fora da janela de recorte: não pinta nada
    if (!m_pixels.contains(seed) || (m_pixelClip && !m_pixelClip->contains(seed))) return 0;
    const Color shapeColor = toFillColor(kShapeColor), selectedColor = toFillColor(kSelectedColor);
    // Clicar em um contorno não faz nada
    if (m_pixels.at(seed) == shapeColor || m_pixels.at(seed) == selectedColor) return 0;
    // Guarda como estava antes para a PaintLayer saber o que foi pintado
    const PixelGrid before = m_pixels;
    const Color color = toFillColor(fillColor);
    const std::size_t changed = boundary
        ? ::boundaryFill(m_pixels, seed, color, {shapeColor, selectedColor}, m_pixelClip, connectivity)
        : ::floodFill(m_pixels, seed, color, m_pixelClip, connectivity);
    if (changed > 0) {
        // Salva a pintura como uma camada ligada à forma onde foi feita pra andar junto nas transformações
        m_paint.emplace_back(before, m_pixels, color, fillOwner(seed));
        m_dirty = true;
    }
    return changed;
}

void Canvas::removeFills(const std::vector<std::size_t>& removedShapes) {
    // Apaga as pinturas das formas removidas
    std::vector<PaintLayer> kept;
    for (PaintLayer& layer : m_paint) {
        const std::optional<std::size_t> owner = layer.owner();
        if (!owner) {
            kept.push_back(std::move(layer)); // pintura do fundo: fica
            continue;
        }
        if (std::find(removedShapes.begin(), removedShapes.end(), *owner) != removedShapes.end()) {
            continue; // a forma "dona" foi removida
        }
        const auto before = std::count_if(removedShapes.begin(), removedShapes.end(),
                                          [&](std::size_t removed) { return removed < *owner; });
        layer.setOwner(*owner - static_cast<std::size_t>(before));
        kept.push_back(std::move(layer));
    }
    m_paint = std::move(kept);
}

void Canvas::draw(sf::RenderWindow& window, const std::vector<Point2>& pendingVertices, LineAlgorithm lineAlgorithm,
                   float pixelScale, std::optional<DragRect> activeDrag, std::optional<ClipWindow> clipWindow) const {
    // Fundo branco com a borda cinza em volta da área
    window.draw(m_background);

    const sf::View previousView = window.getView();
    const sf::Vector2f windowSize(window.getSize());
    sf::View canvasView(m_bounds);
    canvasView.setViewport(sf::FloatRect(
        sf::Vector2f(m_bounds.position.x / windowSize.x, m_bounds.position.y / windowSize.y),
        sf::Vector2f(m_bounds.size.x / windowSize.x, m_bounds.size.y / windowSize.y)));
    window.setView(canvasView);

    drawRaster(window, pixelScale);

    if (pixelScale > 1.f) {
        drawGrid(window, pixelScale);
    }

    // Pontos pendentes (laranja)
    for (std::size_t i = 0; i < pendingVertices.size(); ++i) {
        drawPixels(window, {CoordinateMapper::toPixel(pendingVertices[i])}, kPendingColor, pixelScale);
        if (i + 1 < pendingVertices.size()) {
            drawEdge(window, pendingVertices[i], pendingVertices[i + 1], lineAlgorithm, kPendingColor,
                     pixelScale);
        }
    }

    if (clipWindow) {
        drawClipWindow(window, *clipWindow, pixelScale);
    }

    if (activeDrag) {
        drawDragRect(window, *activeDrag, pixelScale);
    }

    window.setView(previousView);
}

std::size_t Canvas::boundaryFill(PixelPoint seed, sf::Color fillColor, Connectivity connectivity) {
    return applyFill(seed, fillColor, true, connectivity);
}

std::size_t Canvas::floodFill(PixelPoint seed, sf::Color fillColor, Connectivity connectivity) {
    return applyFill(seed, fillColor, false, connectivity);
}
