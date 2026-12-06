#include "interaction/MouseHandler.hpp"

std::optional<sf::Vector2f> MouseHandler::handleEvent(const sf::Event& event) const {
    if (const auto* pressed = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (pressed->button == sf::Mouse::Button::Left) {
            return sf::Vector2f(static_cast<float>(pressed->position.x),
                                 static_cast<float>(pressed->position.y));
        }
    }
    return std::nullopt;
}

std::optional<sf::Vector2f> MouseHandler::handleMove(const sf::Event& event) const {
    if (const auto* moved = event.getIf<sf::Event::MouseMoved>()) {
        return sf::Vector2f(static_cast<float>(moved->position.x), static_cast<float>(moved->position.y));
    }
    return std::nullopt;
}

std::optional<sf::Vector2f> MouseHandler::handleRightPress(const sf::Event& event) const {
    if (const auto* pressed = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (pressed->button == sf::Mouse::Button::Right) {
            return sf::Vector2f(static_cast<float>(pressed->position.x),
                                 static_cast<float>(pressed->position.y));
        }
    }
    return std::nullopt;
}

std::optional<sf::Vector2f> MouseHandler::handleRelease(const sf::Event& event) const {
    if (const auto* released = event.getIf<sf::Event::MouseButtonReleased>()) {
        if (released->button == sf::Mouse::Button::Left) {
            return sf::Vector2f(static_cast<float>(released->position.x),
                                 static_cast<float>(released->position.y));
        }
    }
    return std::nullopt;
}
