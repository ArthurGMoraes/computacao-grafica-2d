#pragma once

#include <SFML/System/String.hpp>
#include <string>

// Os arquivos do código estão em UTF-8, então letras com acento (á, ç, í...)
// ocupam mais de um byte. Se passarmos a std::string direto para a SFML, ela
// lê byte por byte e aparece "Ã§" no lugar de "ç". Por isso todo texto com
// acento passa por esta função antes de ir para a tela.
inline sf::String toSfString(const std::string& utf8) {
    return sf::String::fromUtf8(utf8.begin(), utf8.end());
}
