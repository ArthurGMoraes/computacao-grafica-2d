#pragma once

// cor independente do sfml
struct Color {
    unsigned char r = 255;
    unsigned char g = 255;
    unsigned char b = 255;
};

inline bool operator==(const Color& lhs, const Color& rhs) {
    return lhs.r == rhs.r && lhs.g == rhs.g && lhs.b == rhs.b;
}

inline bool operator!=(const Color& lhs, const Color& rhs) {
    return !(lhs == rhs);
}
