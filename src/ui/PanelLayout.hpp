#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

#include "ui/TextEncoding.hpp"

// Medidas e funções usadas por todos os painéis da barra lateral
namespace PanelLayout {

constexpr float kWidth = 300.f;        // largura da barra lateral
constexpr float kMargin = 10.f;        // margem dos lados
constexpr float kGap = 4.f;            // espaço entre controles da mesma linha
constexpr float kRowHeight = 26.f;     // altura de um botão ou campo
constexpr float kRowPitch = 31.f;      // distância de uma linha para a próxima
constexpr float kTitleHeight = 24.f;   // espaço do título da seção
constexpr float kStatusLine = 15.f;    // altura de uma linha de status
constexpr float kPadding = 6.f;        // espaço no fim de cada painel
constexpr unsigned int kStatusSize = 12;

constexpr sf::Color kBackground(242, 244, 248);
constexpr sf::Color kSeparator(205, 210, 220);
constexpr sf::Color kTitleColor(30, 60, 110);
constexpr sf::Color kCaptionColor(40, 40, 40);
constexpr sf::Color kStatusColor(90, 40, 40);

inline std::vector<sf::FloatRect> row(float x, float y, float width, const std::vector<float>& widths) {
    float fixed = 0.f;
    int flexible = 0;
    for (float w : widths) {
        if (w > 0.f) {
            fixed += w;
        } else {
            ++flexible;
        }
    }
    const float gaps = kGap * static_cast<float>(widths.size() - 1);
    const float flexWidth = flexible > 0 ? (width - fixed - gaps) / static_cast<float>(flexible) : 0.f;

    std::vector<sf::FloatRect> rects;
    float cursor = x;
    for (float w : widths) {
        const float size = w > 0.f ? w : flexWidth;
        rects.emplace_back(sf::Vector2f(cursor, y), sf::Vector2f(size, kRowHeight));
        cursor += size + kGap;
    }
    return rects;
}

inline sf::Text makeTitle(const sf::Font& font, const std::string& text, sf::Vector2f position) {
    sf::Text title(font, toSfString(text), 15);
    title.setStyle(sf::Text::Bold);
    title.setFillColor(kTitleColor);
    title.setPosition(position);
    return title;
}

inline sf::Text makeCaption(const sf::Font& font, const std::string& text, sf::FloatRect cell) {
    sf::Text caption(font, toSfString(text), 13);
    caption.setFillColor(kCaptionColor);
    caption.setPosition(sf::Vector2f(cell.position.x, cell.position.y + 5.f));
    return caption;
}


inline void setWrappedString(sf::Text& text, const std::string& utf8, float maxWidth) {
    const sf::String all = toSfString(utf8);

    std::vector<sf::String> words;
    sf::String word;
    for (std::size_t i = 0; i < all.getSize(); ++i) {
        if (all[i] == U' ') {
            if (!word.isEmpty()) words.push_back(word);
            word.clear();
        } else {
            word += all[i];
        }
    }
    if (!word.isEmpty()) words.push_back(word);

    // Vai juntando palavras na linha enquanto couber.
    sf::String result;
    sf::String line;
    for (const sf::String& next : words) {
        if (line.isEmpty()) {
            line = next;
            continue;
        }
        const sf::String candidate = line + U" " + next;
        text.setString(candidate);
        if (text.getLocalBounds().size.x <= maxWidth) {
            line = candidate;
        } else {
            result += line + U"\n";
            line = next;
        }
    }
    result += line;
    text.setString(result);
}

inline sf::RectangleShape makeSeparator(sf::Vector2f position, float width) {
    sf::RectangleShape line(sf::Vector2f(width, 1.f));
    line.setPosition(position);
    line.setFillColor(kSeparator);
    return line;
}

}
