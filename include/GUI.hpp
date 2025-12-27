#pragma once
#include <vector>
#include <memory>
#include <SFML/Graphics.hpp>
#include "Button.hpp"

class GUI {
private:
    std::vector<std::unique_ptr<Button>> buttons;

public:
    // Accept owning unique_ptr so GUI owns the Button
    void add(std::unique_ptr<Button> btn);
    void handleEvent(sf::Event& event, sf::RenderWindow& win);
    void update(float dt);
    void draw(sf::RenderWindow& win);
    void clear() { buttons.clear(); };
    // Return a reference so callers can iterate or modify directly
    std::vector<std::unique_ptr<Button>>& getButtons(); // declaration only
};