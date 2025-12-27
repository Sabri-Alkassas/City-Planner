#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include "GameState.hpp"
#include "Button.hpp"
#include "Ville.hpp"

// Forward declarations
class StateManager;
class GameState_Play;
enum class BuildMode;

class GameState_Shop : public GameState {
private:
    sf::RenderWindow* window;
    sf::Font font;
    std::vector<std::unique_ptr<Button>> buttons;
    std::unique_ptr<Button> closeButton;
    
    std::vector<sf::Text> descriptions;
    std::vector<sf::Text> buildingNames;
    std::vector<sf::Text> costTexts;
    std::vector<sf::Color> cardColors;
    std::vector<sf::Vector2f> cardPositions;
    
    Ville* ville;
    StateManager* sm;
    GameState_Play* playState;
    
    bool shouldClose;  // Flag to close shop after purchase
    
    sf::Text titleText;
    sf::Text budgetText;
    
    // Building textures
    sf::Texture houseTexture;
    sf::Texture factoryTexture;
    sf::Texture parkTexture;
    
    void updateBudgetText();

public:
    GameState_Shop(StateManager* stateManager, sf::RenderWindow* win, Ville* v, GameState_Play* play);

    void handleInput(sf::Event& event) override;
    void update(float dt) override;
    void render(sf::RenderWindow& win) override;
};