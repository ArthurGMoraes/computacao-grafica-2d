#pragma once

#include <SFML/Graphics.hpp>
#include <optional>
#include <string>
#include <vector>

#include "ui/Button.hpp"
#include "ui/TextField.hpp"

enum class TransformPanelAction {
    SelectMode,
    SelectAll,
    ApplyTranslate,
    ApplyRotate,
    ApplyScale,
    ApplyReflectX,
    ApplyReflectY,
    ApplyReflectXY,
};

class TransformPanel {
public:
    TransformPanel(sf::Vector2f position, float width);

    float height() const { return m_bar.getSize().y; }

    void setSelectModeActive(bool active);

    bool handleFieldClick(sf::Vector2f windowPos);
    void clearFocus();

    std::optional<TransformPanelAction> handleClick(sf::Vector2f windowPos);

    void handleTextEntered(char32_t unicode);
    void handleBackspace();

    void setStatusMessage(const std::string& message);

    // Valores atuais dos campos.
    double tx() const { return m_fields[kTx].value(); }
    double ty() const { return m_fields[kTy].value(); }
    double angleDegrees() const { return m_fields[kAngle].value(); }
    double sx() const { return m_fields[kSx].value(); }
    double sy() const { return m_fields[kSy].value(); }

    void draw(sf::RenderWindow& window) const;

private:
    static constexpr std::size_t kTx = 0;
    static constexpr std::size_t kTy = 1;
    static constexpr std::size_t kAngle = 2;
    static constexpr std::size_t kSx = 3;
    static constexpr std::size_t kSy = 4;

    void addButton(sf::FloatRect bounds, const std::string& label, TransformPanelAction action);

    sf::RectangleShape m_bar;
    sf::RectangleShape m_separator;
    sf::Font m_font;
    sf::Text m_title;
    std::vector<sf::Text> m_captions;
    std::vector<TextField> m_fields;
    std::vector<Button> m_buttons;
    std::vector<TransformPanelAction> m_actions; // m_actions[i] é a ação de m_buttons[i]
    sf::Text m_statusLabel;
    float m_statusWidth = 0.f;
};
