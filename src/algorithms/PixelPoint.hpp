#pragma once

// diferente de point2 pq os algoritmos so usam inteiros
struct PixelPoint {
    int x = 0;
    int y = 0;
};

inline bool operator==(const PixelPoint& lhs, const PixelPoint& rhs) {
    return lhs.x == rhs.x && lhs.y == rhs.y;
}
