#pragma once

#include <SFML/Graphics.hpp>
#include <optional>
#include <vector>

#include "clipping/ClipAlgorithm.hpp"
#include "clipping/ClipWindow.hpp"
#include "fill/Connectivity.hpp"
#include "fill/PaintLayer.hpp"
#include "geometry/Scene.hpp"
#include "interaction/DragRect.hpp"
#include "rendering/LineAlgorithm.hpp"

// Área de Desenho. Guarda três coisas separadas:
//  - uma cópia das formas (para redesenhar os contornos);
//  - as camadas de fill (PaintLayer), uma por preenchimento;
//  - a matriz de pixels final (m_pixels), que é o que aparece na tela.
// O recorte só muda o que é desenhado e até onde se pode pintar;
// ele nunca apaga as formas nem as fills guardadas.
class Canvas {
public:
    Canvas(sf::Vector2f position, sf::Vector2f size);
    const sf::FloatRect& bounds() const { return m_bounds; }
    const PixelGrid& pixels() const { return m_pixels; }

    // Refaz a matriz de pixels inteira a partir da cena
    // Com preserveFills = false as fills são apagadas "limpar tela"
    void rasterize(const Scene& scene, LineAlgorithm lineAlgorithm, const std::vector<std::size_t>& selectedIndices,
                   std::optional<ClipWindow> clipWindow, ClipAlgorithm clipAlgorithm, bool preserveFills = true);

    // Desenha uma forma nova sem refazer tudo
    void bakeNewShape(const Shape& shape, LineAlgorithm lineAlgorithm, std::optional<ClipWindow> clipWindow,
                      ClipAlgorithm clipAlgorithm);
    // Aplica nos fills
    void transformFills(std::size_t shapeIndex, const Matrix3& matrix);

    // Mostra a matriz de pixels na janela
    void draw(sf::RenderWindow& window, const std::vector<Point2>& pendingVertices, LineAlgorithm lineAlgorithm,
              float pixelScale, std::optional<DragRect> activeDrag, std::optional<ClipWindow> clipWindow) const;
    // Preenchimentos a partir de uma seed
    std::size_t boundaryFill(PixelPoint seed, sf::Color fillColor, Connectivity connectivity = Connectivity::Four);
    std::size_t floodFill(PixelPoint seed, sf::Color fillColor, Connectivity connectivity = Connectivity::Four);

    // guatda fills pra serem usados para restaurar o estado 
    const std::vector<PaintLayer>& paintLayers() const { return m_paint; }
    void setPaintLayers(std::vector<PaintLayer> layers) { m_paint = std::move(layers); }

    // remove os fills das figuras removidas
    void removeFills(const std::vector<std::size_t>& removedShapes);

    // Rolagem
    sf::Vector2i scroll() const { return m_scroll; }
    sf::Vector2f scrollOffset() const { return sf::Vector2f(m_scroll); }
    // Quantos pixels cabem na tela com esse zoom
    sf::Vector2f visibleSize(float pixelScale) const;
    void setScroll(sf::Vector2f wanted, float pixelScale);

private:
    void rebuildPixels();
    std::optional<std::size_t> fillOwner(PixelPoint seed) const;
    std::size_t applyFill(PixelPoint seed, sf::Color fillColor, bool boundary, Connectivity connectivity);
    void updateTexture() const;
    void drawRaster(sf::RenderWindow& window, float pixelScale) const;
    void drawGrid(sf::RenderWindow& window, float pixelScale) const;
    void drawPixels(sf::RenderWindow& window, const std::vector<PixelPoint>& pixels, sf::Color color,
                    float pixelScale) const;
    void drawEdge(sf::RenderWindow& window, Point2 a, Point2 b, LineAlgorithm lineAlgorithm,
                  sf::Color color, float pixelScale) const;
    void drawDragRect(sf::RenderWindow& window, DragRect drag, float pixelScale) const;
    void drawClipWindow(sf::RenderWindow& window, ClipWindow clipWindow, float pixelScale) const;
    void bakePixels(const std::vector<PixelPoint>& pixels, Color color);
    void bakeEdge(Point2 a, Point2 b, LineAlgorithm lineAlgorithm, Color color);
    void bakePolyline(const std::vector<Point2>& points, bool closed, LineAlgorithm lineAlgorithm, Color color);
    void bakeShape(const Shape& shape, bool isSelected, LineAlgorithm lineAlgorithm,
                   std::optional<ClipWindow> clipWindow, ClipAlgorithm clipAlgorithm);

    sf::FloatRect m_bounds;
    sf::RectangleShape m_background;
    PixelGrid m_pixels;
    std::vector<PaintLayer> m_paint;
    std::vector<Shape> m_shapes;
    std::vector<std::size_t> m_selectedIndices;
    LineAlgorithm m_lineAlgorithm = LineAlgorithm::DDA;
    ClipAlgorithm m_clipAlgorithm = ClipAlgorithm::CohenSutherland;
    std::optional<ClipWindow> m_clipWindow;
    std::optional<PixelRect> m_pixelClip;
    sf::Vector2i m_scroll{0, 0};

    // Textura usada só para mostrar a matriz na tela
    // É criada no primeiro desenho e atualizada apenas quando a matriz muda (m_dirty)
    // São mutable porque draw() é const
    mutable sf::Texture m_texture;
    mutable std::vector<std::uint8_t> m_rgba;
    mutable bool m_textureReady = false;
    mutable bool m_dirty = true;
};
