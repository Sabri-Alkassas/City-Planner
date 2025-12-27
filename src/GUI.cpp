#include "GUI.hpp"
#include "Button.hpp"

void GUI::add(std::unique_ptr<Button> btn) {
    buttons.emplace_back(std::move(btn));
}

void GUI::handleEvent(sf::Event& event, sf::RenderWindow& win) {
    for (auto& b : buttons)
        b->handleEvent(event, win);
}

void GUI::update(float dt) {
    for (auto& b : buttons)
        b->update(dt);
}

void GUI::draw(sf::RenderWindow& win) {
    for (auto& b : buttons)
        b->draw(win);
}

std::vector<std::unique_ptr<Button>>& GUI::getButtons() {
    return buttons;
}