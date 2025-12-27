#include "MenuState.hpp"
#include "GameState_Play.hpp" 
#include "StateManager.hpp"
#include <memory>

MenuState::MenuState(StateManager* manager, sf::RenderWindow* win)
    : GameState(manager), window(win)
{

    font.loadFromFile("resources/arial.ttf");

    title.setFont(font);
    title.setString("Virtual City\nPress ENTER to Start");
    title.setCharacterSize(40);
    title.setFillColor(sf::Color::White);
    title.setPosition(200, 200);
}

void MenuState::handleInput(sf::Event& event) {
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Enter) {
            // Switch to game state
            stateManager->push(std::make_unique<GameState_Play>(stateManager,window ));}
    }
}

void MenuState::update(float dt) {}

void MenuState::render(sf::RenderWindow& window) {
    window.draw(title);
}
