#pragma once
#include <SFML/Graphics.hpp>
#include <functional>

class Button {
private:
    sf::RectangleShape shape;
    sf::Text text;
    sf::Sprite sprite;
    sf::Texture texture;
    bool useSprite = false;

    std::function<void()> onClick;

public:

    Button() : onClick([](){}) {}

    Button(const std::string& texturePath, std::function<void()> callback);

    
    Button(const sf::Vector2f& size, const sf::Font& font,
           const std::string& label, std::function<void()> callback);

    void setPosition(float x, float y);
    bool contains(const sf::Vector2f& point) const {
        return shape.getGlobalBounds().contains(point);
    }

    void handleEvent(sf::Event& event, sf::RenderWindow& window);
    void update(float dt);
    void draw(sf::RenderWindow& window);
};