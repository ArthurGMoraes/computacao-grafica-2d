#pragma once

#include <SFML/Graphics.hpp>

// Carrega a fonte usada em todos os textos da interface. Tenta a Segoe UI
// e depois a Arial do Windows. Se nenhuma abrir, avisa no console e o
// programa continua, só que sem texto nos botões.
sf::Font loadSystemFont();
