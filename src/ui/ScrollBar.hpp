#pragma once

#include <SFML/Graphics.hpp>


class ScrollBar {
public:
    enum class Orientation { Horizontal, Vertical };

    ScrollBar(sf::FloatRect track, Orientation orientation);

   
    void setRange(float content, float visible, float value);
    float value() const { return m_value; }

    bool enabled() const { return m_content > m_visible + 0.5f; }

    bool handlePress(sf::Vector2f pos);
    void handleMove(sf::Vector2f pos);
    void handleRelease() { m_dragging = false; }
    bool dragging() const { return m_dragging; }

    void draw(sf::RenderWindow& window) const;

private:
    float along(sf::Vector2f pos) const;
    float trackStart() const;
    float trackLength() const;
    float thumbLength() const;
    float thumbStart() const;
    float maxValue() const { return m_content > m_visible ? m_content - m_visible : 0.f; }
    void setValue(float value);

    sf::FloatRect m_track;
    Orientation m_orientation;
    float m_content = 1.f;
    float m_visible = 1.f;
    float m_value = 0.f;
    bool m_dragging = false;
    float m_grabOffset = 0.f; 
};
