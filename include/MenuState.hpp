#pragma once
#include "GameState.hpp"

class MenuState : public GameState {
private:
    sf::RenderWindow* window;
    sf::Font font;
    sf::Text title;

public:
    MenuState(StateManager* manager, sf::RenderWindow* win);

    void handleInput(sf::Event& event) override;
    void update(float dt) override;
    void render(sf::RenderWindow& window) override;
};
