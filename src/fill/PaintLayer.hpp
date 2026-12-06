#pragma once

#include <memory>
#include <optional>
#include <vector>

#include "fill/PixelGrid.hpp"
#include "fill/PixelRect.hpp"
#include "transform/Matrix3.hpp"

/*Guarda o resultado de um preenchimento como uma "camada" pra seguir as formas e nao sumir quando faz recorte*/
class PaintLayer {
public:
    // Compara a matriz antes e depois do preenchimento para saber quais pixels foram pintados owner é o índice da forma dona da pintura
    PaintLayer(const PixelGrid& before, const PixelGrid& after, Color color,
               std::optional<std::size_t> owner);

    bool empty() const { return !m_mask || m_mask->empty(); }
    std::optional<std::size_t> owner() const { return m_owner; }
    void setOwner(std::size_t owner) { m_owner = owner; }
    void transform(const Matrix3& matrix) { m_transform = matrix * m_transform; }
    // Desenha
    void composite(PixelGrid& target, std::optional<PixelRect> clip) const;

private:
    PixelPoint m_origin{};              // canto superior esquerdo da máscara
    int m_width = 0;
    int m_height = 0;
    // 1 = pixel pintado
    std::shared_ptr<const std::vector<unsigned char>> m_mask;
    Color m_color;
    std::optional<std::size_t> m_owner;
    Matrix3 m_transform;                // transformações acumuladas
};
