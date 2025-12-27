#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>

#include "GameState.hpp"
#include "TileMap.hpp"
#include "TextureManager.hpp"
#include "Camera.hpp"
#include "GUI.hpp"
#include "Button.hpp"
#include "Ville.hpp"
#include "Batiment.hpp"
#include "Maison.hpp"
#include "Usine.hpp"
#include "Parc.hpp"
#include "RandomEventManager.hpp"

enum class BuildMode { NONE, HOUSE, FACTORY, PARK };

class GameState_Play : public GameState {
private:
    sf::RenderWindow* window;

    TextureManager textureManager;
    TileMap tilemap;
    Camera camera;

    GUI gui;
    sf::Font font;

    // Logic Grid (raw pointers for tilemap)
    std::vector<std::vector<Batiment*>> logicGrid;

    // Ghost building preview
    sf::Sprite previewSprite;
    bool ghostValid;
    sf::Vector2i hoveredTile;

    // Simulation cycle
    float cycleTimer;
    static constexpr float CYCLE_DURATION = 300.f; // 5 minutes
    
    bool awaitingConfirmation;
    sf::Vector2i pendingTile;

    // Random events
    RandomEventManager eventManager;

    // City
    Ville ville;

    // HUD / Sidebar
    sf::Text hudText;
    float hudUpdateTimer;
    
    // Pause menu
    bool isPaused;
    Button pauseResumeButton;
    Button pauseQuitButton;
    
    // Building selection
    Batiment* selectedBuilding;
    Batiment* hoveredBuilding;  // For hover tooltip
    
    // Drag & drop mode
    bool isDragMode;
    Batiment* draggedBuilding;
    
    // Delete confirmation
    bool awaitingDeleteConfirm;
    Batiment* deleteConfirmBuilding;
    
    // Background (optional)
    sf::Texture backgroundTexture;
    sf::Sprite backgroundSprite;
    bool hasBackground;
    
    // Shop button texture (256x256px)
    sf::Texture shopButtonTexture;
    sf::Sprite shopButtonSprite;
    bool hasShopButtonTexture;
    
    // Sell button bounds for click detection
    sf::FloatRect storedSellBtnBounds;

public:
    BuildMode buildMode;
    
    GameState_Play(StateManager* sm, sf::RenderWindow* window);

    void loadTextures();
    void setupGUI();
    void setupHUD();
    void setupPauseMenu();
    void updateHUD();
    void generateRandomWorld();

    void handleTilePlacement(sf::Vector2i mouseTile);

    void handleInput(sf::Event& event) override;
    void update(float dt) override;
    void render(sf::RenderWindow& window) override;
};