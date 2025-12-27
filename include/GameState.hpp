#pragma once
#include <SFML/Graphics.hpp>

class StateManager;

class GameState {
protected:
    StateManager* stateManager;

public:
    GameState(StateManager* manager) : stateManager(manager) {}
    virtual ~GameState() = default;

    virtual void handleInput(sf::Event& event) = 0;
    virtual void update(float dt) = 0;
    virtual void render(sf::RenderWindow& window) = 0;
};
