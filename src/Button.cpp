#include "Button.hpp"

Button::Button(const sf::Vector2f& size, const sf::Font& font,
               const std::string& label, std::function<void()> callback)
    : onClick(callback)
{
    shape.setSize(size);
    shape.setFillColor(sf::Color::White);

    text.setFont(font);
    text.setString(label);
    text.setCharacterSize(20);
    text.setFillColor(sf::Color::Black);
}

Button::Button(const std::string& texturePath, std::function<void()> callback)
    : onClick(callback), useSprite(true)
{
    texture.loadFromFile(texturePath);
    sprite.setTexture(texture);
}


void Button::setPosition(float x, float y) {
    shape.setPosition(x, y);
    text.setPosition(x + 10, y + 5);
}

void Button::handleEvent(sf::Event& event, sf::RenderWindow& window) {
    if (event.type == sf::Event::MouseButtonPressed &&
        event.mouseButton.button == sf::Mouse::Left)
    {
        sf::Vector2f mousePos = window.mapPixelToCoords(
            sf::Mouse::getPosition(window)
        );

        if (shape.getGlobalBounds().contains(mousePos))
            onClick();
    }
}

void Button::update(float dt) {}

void Button::draw(sf::RenderWindow& window) {
    if (useSprite) {
        window.draw(sprite);

        sf::Vector2f mouse = window.mapPixelToCoords(
            sf::Mouse::getPosition(window)
        );

        if (sprite.getGlobalBounds().contains(mouse)) {
            sf::RectangleShape outline;
            outline.setPosition(sprite.getPosition());
            outline.setSize({sprite.getGlobalBounds().width,
                              sprite.getGlobalBounds().height});
            outline.setFillColor(sf::Color::Transparent);
            outline.setOutlineThickness(3);
            outline.setOutlineColor(sf::Color::White);
            window.draw(outline);
        }
    } else {
        window.draw(shape);
        window.draw(text);
    }
}
