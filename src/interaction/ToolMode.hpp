#pragma once

enum class ToolMode {
    Point,        // criar ponto
    Line,         // criar reta
    Polygon,      // criar polígono
    Circle,       // criar círculo
    Select,       // selecionar por retângulo
    ClipWindow,   // definir a janela de recorte
    BoundaryFill, // preencher por boundary
    FloodFill,    // preencher por flood
};
