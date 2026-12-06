#include "ui/ScrollBar.hpp"

#include <algorithm>

namespace {
const sf::Color kTrackColor(228, 230, 235);
const sf::Color kThumbColor(165, 170, 180);
const sf::Color kThumbDragColor(120, 125, 135);
constexpr float kMinThumb = 24.f; 
}

ScrollBar::ScrollBar(sf::FloatRect track, Orientation orientation)
    : m_track(track), m_orientation(orientation) {}

void ScrollBar::setRange(float content, float visible, float value) {
    m_content = std::max(content, 1.f);
    m_visible = std::max(visible, 1.f);
    setValue(value);
}

void ScrollBar::setValue(float value) {
    m_value = std::clamp(value, 0.f, maxValue());
}

float ScrollBar::along(sf::Vector2f pos) const {
    return m_orientation == Orientation::Horizontal ? pos.x : pos.y;
}

float ScrollBar::trackStart() const {
    return along(m_track.position);
}

float ScrollBar::trackLength() const {
    return along(m_track.size);
}

float ScrollBar::thumbLength() const {
    const float length = trackLength() * std::min(1.f, m_visible / m_content);
    return std::max(kMinThumb, length);
}

float ScrollBar::thumbStart() const {
    const float free = trackLength() - thumbLength();
    const float ratio = maxValue() > 0.f ? m_value / maxValue() : 0.f;
    return trackStart() + free * ratio;
}

bool ScrollBar::handlePress(sf::Vector2f pos) {
    if (!m_track.contains(pos)) {
        return false;
    }
    if (!enabled()) {
        return true; 
    }

    const float p = along(pos);
    if (p >= thumbStart() && p <= thumbStart() + thumbLength()) {
        m_dragging = true;
        m_grabOffset = p - thumbStart();
    } else {
        setValue(m_value + (p < thumbStart() ? -m_visible : m_visible));
    }
    return true;
}

void ScrollBar::handleMove(sf::Vector2f pos) {
    if (!m_dragging) {
        return;
    }
    const float free = trackLength() - thumbLength();
    if (free <= 0.f) {
        return;
    }
    const float start = along(pos) - m_grabOffset - trackStart();
    setValue(start / free * maxValue());
}

void ScrollBar::draw(sf::RenderWindow& window) const {
    sf::RectangleShape track(m_track.size);
    track.setPosition(m_track.position);
    track.setFillColor(kTrackColor);
    window.draw(track);

    if (!enabled()) {
        return; 
    }

    sf::RectangleShape thumb;
    if (m_orientation == Orientation::Horizontal) {
        thumb.setSize(sf::Vector2f(thumbLength(), m_track.size.y - 4.f));
        thumb.setPosition(sf::Vector2f(thumbStart(), m_track.position.y + 2.f));
    } else {
        thumb.setSize(sf::Vector2f(m_track.size.x - 4.f, thumbLength()));
        thumb.setPosition(sf::Vector2f(m_track.position.x + 2.f, thumbStart()));
    }
    thumb.setFillColor(m_dragging ? kThumbDragColor : kThumbColor);
    window.draw(thumb);
}
