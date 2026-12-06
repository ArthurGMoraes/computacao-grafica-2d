#include "ui/FontLoader.hpp"

#include <iostream>

sf::Font loadSystemFont() {
    sf::Font font;
    if (!font.openFromFile("C:/Windows/Fonts/segoeui.ttf") && !font.openFromFile("C:/Windows/Fonts/arial.ttf")) {
        std::cerr << "loadSystemFont: não foi possível carregar uma fonte do sistema; os botões ficarão sem texto.\n";
    }
    return font;
}
