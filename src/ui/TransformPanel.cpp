#include "ui/TransformPanel.hpp"

#include "ui/FontLoader.hpp"
#include "ui/PanelLayout.hpp"

using namespace PanelLayout;

namespace {
constexpr float kCaptionWidth = 72.f; 
constexpr float kApplyWidth = 58.f;  
}

TransformPanel::TransformPanel(sf::Vector2f position, float width)
    : m_separator(makeSeparator(position, width)),
      m_font(loadSystemFont()),
      m_title(makeTitle(m_font, "Seleção e Transformações", sf::Vector2f(position.x + kMargin, position.y + 6.f))),
      m_statusLabel(m_font, "", kStatusSize) {
    const float x = position.x + kMargin;
    const float inner = width - 2.f * kMargin;
    float y = position.y + 6.f + kTitleHeight;

    // Selecionar / Selecionar Tudo
    auto cells = row(x, y, inner, {0.f, 0.f});
    addButton(cells[0], "Selecionar", TransformPanelAction::SelectMode);
    addButton(cells[1], "Selecionar Tudo", TransformPanelAction::SelectAll);
    y += kRowPitch;

    // Translação: Tx, Ty e Aplicar
    cells = row(x, y, inner, {kCaptionWidth, 0.f, 0.f, kApplyWidth});
    m_captions.push_back(makeCaption(m_font, "Translação", cells[0]));
    m_fields.emplace_back(cells[1].position, cells[1].size, "Tx", "0", 0.0, m_font);
    m_fields.emplace_back(cells[2].position, cells[2].size, "Ty", "0", 0.0, m_font);
    addButton(cells[3], "Aplicar", TransformPanelAction::ApplyTranslate);
    y += kRowPitch;

    // Rotação: ângulo em graus e Aplicar
    cells = row(x, y, inner, {kCaptionWidth, 0.f, kApplyWidth});
    m_captions.push_back(makeCaption(m_font, "Rotação", cells[0]));
    m_fields.emplace_back(cells[1].position, cells[1].size, "Ang", "0", 0.0, m_font);
    addButton(cells[2], "Aplicar", TransformPanelAction::ApplyRotate);
    y += kRowPitch;

    // Escala: Sx, Sy e Aplicar
    cells = row(x, y, inner, {kCaptionWidth, 0.f, 0.f, kApplyWidth});
    m_captions.push_back(makeCaption(m_font, "Escala", cells[0]));
    m_fields.emplace_back(cells[1].position, cells[1].size, "Sx", "1", 1.0, m_font);
    m_fields.emplace_back(cells[2].position, cells[2].size, "Sy", "1", 1.0, m_font);
    addButton(cells[3], "Aplicar", TransformPanelAction::ApplyScale);
    y += kRowPitch;

    // Reflexões
    cells = row(x, y, inner, {0.f, 0.f, 0.f});
    addButton(cells[0], "Refletir X", TransformPanelAction::ApplyReflectX);
    addButton(cells[1], "Refletir Y", TransformPanelAction::ApplyReflectY);
    addButton(cells[2], "Refletir XY", TransformPanelAction::ApplyReflectXY);
    y += kRowPitch;

    m_statusLabel.setFillColor(kStatusColor);
    m_statusLabel.setPosition(sf::Vector2f(x, y));
    m_statusWidth = inner;
    y += kStatusLine;

    m_bar.setSize(sf::Vector2f(width, y + kPadding - position.y));
    m_bar.setPosition(position);
    m_bar.setFillColor(kBackground);

    setSelectModeActive(false);
}

void TransformPanel::addButton(sf::FloatRect bounds, const std::string& label, TransformPanelAction action) {
    m_buttons.emplace_back(bounds, label, m_font);
    m_actions.push_back(action);
}

void TransformPanel::setSelectModeActive(bool active) {
    m_buttons[0].setActive(active); 
}

bool TransformPanel::handleFieldClick(sf::Vector2f windowPos) {
    for (TextField& field : m_fields) {
        if (field.contains(windowPos)) {
            for (TextField& other : m_fields) {
                other.setFocused(&other == &field);
            }
            return true;
        }
    }
    return false;
}

void TransformPanel::clearFocus() {
    for (TextField& field : m_fields) {
        field.setFocused(false);
    }
}

std::optional<TransformPanelAction> TransformPanel::handleClick(sf::Vector2f windowPos) {
    for (std::size_t i = 0; i < m_buttons.size(); ++i) {
        if (m_buttons[i].contains(windowPos)) return m_actions[i];
    }
    return std::nullopt;
}

void TransformPanel::handleTextEntered(char32_t unicode) {
    for (TextField& field : m_fields) {
        field.handleTextEntered(unicode);
    }
}

void TransformPanel::handleBackspace() {
    for (TextField& field : m_fields) {
        field.handleBackspace();
    }
}

void TransformPanel::setStatusMessage(const std::string& message) {
    setWrappedString(m_statusLabel, message, m_statusWidth);
}

void TransformPanel::draw(sf::RenderWindow& window) const {
    window.draw(m_bar);
    window.draw(m_separator);
    window.draw(m_title);
    for (const sf::Text& caption : m_captions) {
        window.draw(caption);
    }
    for (const TextField& field : m_fields) {
        field.draw(window);
    }
    for (const Button& button : m_buttons) {
        button.draw(window);
    }
    window.draw(m_statusLabel);
}
