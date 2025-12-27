// #include "GameState_Play.hpp"
// #include "GameState_Shop.hpp"
// #include "StateManager.hpp"
// #include <iostream>
// #include <sstream>
// #include <SFML/Window/Mouse.hpp>
// #include <memory>
// #include <cmath>
// #include <cstdlib>
// #include <ctime>

// #include "Maison.hpp"
// #include "Usine.hpp"
// #include "Parc.hpp"
// #include "RandomEventManager.hpp"   

// //---------------------------------------------------------
// // Custom toString helper
// //---------------------------------------------------------
// template<typename T>
// std::string toString(T value) {
//     std::ostringstream oss;
//     oss << value;
//     return oss.str();
// }

// //---------------------------------------------------------
// // Constructor
// //---------------------------------------------------------
// GameState_Play::GameState_Play(StateManager* sm, sf::RenderWindow* win)
//     : GameState(sm),
//       window(win),
//       tilemap(50, 50),
//       camera(1920, 1080),
//       ville(),
//       buildMode(BuildMode::NONE),
//       cycleTimer(CYCLE_DURATION),
//       eventManager(10.f),
//       ghostValid(false),
//       selectedBuilding(nullptr),
//       hoveredBuilding(nullptr),
//       isPaused(false),
//       isDragMode(false),
//       draggedBuilding(nullptr),
//       awaitingDeleteConfirm(false),
//       deleteConfirmBuilding(nullptr)
// {
//     // Load font FIRST
//     if (!font.loadFromFile("resources/arial.ttf")) {
//         std::cerr << "ERROR: Missing font at resources/arial.ttf\n";
//     }
//     awaitingConfirmation = false;

//     loadTextures();
//     tilemap.load(textureManager);

//     // Logic grid for buildings (50x50)
//     logicGrid.resize(50, std::vector<Batiment*>(50, nullptr));

//     setupGUI();
//     setupHUD();
//     setupPauseMenu();
    
//     // Generate random world
//     generateRandomWorld();

//     // Ghost preview sprite
//     previewSprite.setColor(sf::Color(255, 255, 255, 150));
    
//     // Try to load background (optional)
//     if (backgroundTexture.loadFromFile("resources/background.png")) {
//         backgroundSprite.setTexture(backgroundTexture);
//         hasBackground = true;
//     } else {
//         hasBackground = false;
//     }
    
//     // Load shop button texture (256x256px)
//     if (shopButtonTexture.loadFromFile("resources/shop_button.png")) {
//         shopButtonSprite.setTexture(shopButtonTexture);
//         hasShopButtonTexture = true;
//     } else {
//         hasShopButtonTexture = false;
//     }
// }

// //---------------------------------------------------------
// // Generate Random World
// //---------------------------------------------------------
// void GameState_Play::generateRandomWorld() {
//     // Random seed for different world each time
//     srand((unsigned)time(nullptr));
    
//     // Pick center point (middle of map)
//     int centerX = 25;
//     int centerY = 25;
    
//     int buildingId = 1;
    
//     // Create 2 houses
//     for (int i = 0; i < 2; ++i) {
//         int offsetX = (rand() % 4) - 2;  // -2 to +1
//         int offsetY = (rand() % 4) - 2;
//         int x = centerX + offsetX;
//         int y = centerY + offsetY;
        
//         // Make sure position is valid
//         if (x >= 0 && x < 50 && y >= 0 && y < 50 && logicGrid[y][x] == nullptr) {
//             std::unique_ptr<Batiment> house(
//                 new Maison(buildingId, "Maison" + std::to_string(buildingId),
//                           100, 20, 5.0, 5.0, 2.0));
//             house->setPosition(x, y);
//             logicGrid[y][x] = house.get();
//             ville.ajouterBatiment(std::move(house));
//             buildingId++;
//         }
//     }
    
//     // Create 1 park
//     {
//         int offsetX = (rand() % 4) - 2;
//         int offsetY = (rand() % 4) - 2;
//         int x = centerX + offsetX;
//         int y = centerY + offsetY;
        
//         if (x >= 0 && x < 50 && y >= 0 && y < 50 && logicGrid[y][x] == nullptr) {
//             std::unique_ptr<Batiment> park(
//                 new Parc(buildingId, "Parc" + std::to_string(buildingId),
//                         1000.0, 10.0, 2.0, 2.0));
//             park->setPosition(x, y);
//             logicGrid[y][x] = park.get();
//             ville.ajouterBatiment(std::move(park));
//             buildingId++;
//         }
//     }
    
//     // Create 1 factory
//     {
//         int offsetX = (rand() % 4) - 2;
//         int offsetY = (rand() % 4) - 2;
//         int x = centerX + offsetX;
//         int y = centerY + offsetY;
        
//         if (x >= 0 && x < 50 && y >= 0 && y < 50 && logicGrid[y][x] == nullptr) {
//             std::unique_ptr<Batiment> factory(
//                 new Usine(buildingId, "Usine" + std::to_string(buildingId),
//                          50.0, 10.0, 10.0, 20.0, -5.0));
//             factory->setPosition(x, y);
//             logicGrid[y][x] = factory.get();
//             ville.ajouterBatiment(std::move(factory));
//             buildingId++;
//         }
//     }
    
//     // Update HUD immediately to show generated buildings
//     ville.calculerSatisfaction();
//     updateHUD();
// }
// void GameState_Play::loadTextures() {
//     textureManager.load("tiles", "resources/tiles.png");
//     textureManager.load("house", "resources/house.png");
//     textureManager.load("factory", "resources/factory.png");
//     textureManager.load("park",  "resources/park.png");
// }

// //---------------------------------------------------------
// // GUI Setup
// //---------------------------------------------------------
// void GameState_Play::setupGUI() {
//     // Shop button - bottom right corner
//     float shopX = 1920.f - 120.f - 20.f;
//     float shopY = 1080.f - 120.f - 20.f;
    
//     gui.add(std::make_unique<Button>(
//         sf::Vector2f(120.f, 120.f), font, "SHOP",
//         [this]() {
//             stateManager->push(
//                 std::make_unique<GameState_Shop>(stateManager, window, &ville, this)
//             );
//         }
//     ));
//     gui.getButtons()[0]->setPosition(shopX, shopY);
    
//     // Drag/Move mode button - top right (before pause)
//     float dragX = 1920.f - 200.f - 20.f;
//     float dragY = 20.f;
    
//     gui.add(std::make_unique<Button>(
//         sf::Vector2f(80.f, 40.f), font, "MOVE",
//         [this]() {
//             isDragMode = !isDragMode;
//             draggedBuilding = nullptr;
//             selectedBuilding = nullptr;
//         }
//     ));
//     gui.getButtons()[1]->setPosition(dragX, dragY);
    
//     // Pause button - top right corner
//     float pauseX = 1920.f - 100.f - 20.f;
//     float pauseY = 20.f;
    
//     gui.add(std::make_unique<Button>(
//         sf::Vector2f(80.f, 40.f), font, "PAUSE",
//         [this]() {
//             isPaused = !isPaused;
//         }
//     ));
//     gui.getButtons()[2]->setPosition(pauseX, pauseY);
// }

// //---------------------------------------------------------
// // Pause Menu Setup
// //---------------------------------------------------------
// void GameState_Play::setupPauseMenu() {
//     // Resume button
//     pauseResumeButton = Button({200.f, 60.f}, font, "RESUME", [this]() {
//         isPaused = false;
//     });
//     pauseResumeButton.setPosition(860.f, 400.f);
    
//     // Quit button
//     pauseQuitButton = Button({200.f, 60.f}, font, "QUIT", [this]() {
//         window->close();
//     });
//     pauseQuitButton.setPosition(860.f, 480.f);
// }

// //---------------------------------------------------------
// // HUD Setup
// //---------------------------------------------------------
// void GameState_Play::setupHUD() {
//     hudText.setFont(font);
//     hudText.setCharacterSize(18);
//     hudText.setFillColor(sf::Color::White);
//     hudText.setPosition(20, 20);  // Left side instead of right
// }

// //---------------------------------------------------------
// void GameState_Play::updateHUD() {
//     int cycleSeconds = (int)cycleTimer;
//     std::string statusText = 
//         "CITY STATUS\n" +
//         std::string(20, '-') + "\n" +
//         "Budget: $" + toString(ville.getBudget()) + "\n" +
//         "Pop: " + toString(ville.getPopulation()) + "\n" +
//         "Water: " + toString(ville.getEau()) + "%\n" +
//         "Power: " + toString(ville.getElectricite()) + "%\n" +
//         "Pollution: " + toString(ville.getPollution()) + "%\n" +
//         "Happy: " + toString(ville.getSatisfaction()) + "%\n\n" +
//         "Cycle: " + toString(cycleSeconds) + "s\n" +
//         "ENTER to skip";
    
//     hudText.setString(statusText);
// }

// //---------------------------------------------------------
// // Generate next building ID
// //---------------------------------------------------------
// static int computeNextId(const Ville& v) {
//     int maxId = 0;
//     for (auto& b : v.getBatiments()) {
//         if (b && b->getId() > maxId) maxId = b->getId();
//     }
//     return maxId + 1;
// }

// //---------------------------------------------------------
// // Helper: isometric projection
// //---------------------------------------------------------
// static sf::Vector2f isoMainToScreen(int x, int y) {
//     return { (x - y) * 64.f, (x + y) * 32.f };
// }

// static std::pair<float,float> isoScreenToMainFrac(float sx, float sy) {
//     // Proper inverse isometric transformation
//     // For isometric: screen_x = (main_x - main_y) * 64
//     //               screen_y = (main_x + main_y) * 32
//     // Solving for main_x and main_y:
//     float main_x = (sx / 64.0f + sy / 32.0f) * 0.5f;
//     float main_y = (sy / 32.0f - sx / 64.0f) * 0.5f;
//     return { main_x, main_y };
// }

// static sf::Vector2i isoScreenToMainTile(float sx, float sy) {
//     auto f = isoScreenToMainFrac(sx, sy);
//     int tx = (int)std::floor(f.first + 0.5f);
//     int ty = (int)std::floor(f.second + 0.5f);
//     return { tx, ty };
// }

// //---------------------------------------------------------
// // Handle building placement
// //---------------------------------------------------------
// void GameState_Play::handleTilePlacement(sf::Vector2i tile) {
//     int x = tile.x;
//     int y = tile.y;

//     if (x < 0 || y < 0 || x >= 50 || y >= 50) return;
//     if (logicGrid[y][x] != nullptr) return;
//     if (buildMode == BuildMode::NONE) return;

//     int cost = 0;
//     switch (buildMode) {
//         case BuildMode::HOUSE:   cost = 200; break;
//         case BuildMode::FACTORY: cost = 500; break;
//         case BuildMode::PARK:    cost = 300; break;
//         default: return;
//     }

//     if (ville.getBudget() < cost) {
//         return;
//     }

//     std::unique_ptr<Batiment> b;
//     int id = computeNextId(ville);

//     switch (buildMode) {
//         case BuildMode::HOUSE:
//             b = std::unique_ptr<Batiment>(
//                 new Maison(id, "Maison" + std::to_string(id),
//                            100, 20, 5.0, 5.0, 2.0));
//             break;

//         case BuildMode::FACTORY:
//             b = std::unique_ptr<Batiment>(
//                 new Usine(id, "Usine" + std::to_string(id),
//                           50.0, 10.0, 10.0, 20.0, -5.0));
//             break;

//         case BuildMode::PARK:
//             b = std::unique_ptr<Batiment>(
//                 new Parc(id, "Parc" + std::to_string(id),
//                          1000.0, 10.0, 2.0, 2.0));
//             break;

//         default:
//             return;
//     }

//     ville.setBudget(ville.getBudget() - cost);

//     b->setPosition(x, y);
//     logicGrid[y][x] = b.get();
//     ville.ajouterBatiment(std::move(b));

//     buildMode = BuildMode::NONE;
// }

// //---------------------------------------------------------
// // Input Handling
// //---------------------------------------------------------
// void GameState_Play::handleInput(sf::Event& event) {
//     // Handle delete confirmation dialog
//     if (awaitingDeleteConfirm) {
//         if (event.type == sf::Event::KeyPressed) {
//             if (event.key.code == sf::Keyboard::Y) {
//                 int refund = deleteConfirmBuilding->getBuildCost() / 2;
//                 ville.setBudget(ville.getBudget() + refund);
//                 logicGrid[deleteConfirmBuilding->getY()][deleteConfirmBuilding->getX()] = nullptr;
//                 ville.supprimerBatiment(deleteConfirmBuilding->getId());
//                 awaitingDeleteConfirm = false;
//                 deleteConfirmBuilding = nullptr;
//             }
//             else if (event.key.code == sf::Keyboard::N) {
//                 awaitingDeleteConfirm = false;
//                 deleteConfirmBuilding = nullptr;
//             }
//         }
//         return;
//     }

//     // Handle pause menu if paused
//     if (isPaused) {
//         pauseResumeButton.handleEvent(event, *window);
//         pauseQuitButton.handleEvent(event, *window);
        
//         if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
//             isPaused = false;
//         }
//         return;
//     }

//     if (awaitingConfirmation) {
//         if (event.type == sf::Event::KeyPressed) {
//             if (event.key.code == sf::Keyboard::Return) {
//                 handleTilePlacement(pendingTile);
//                 buildMode = BuildMode::NONE;
//                 awaitingConfirmation = false;
//             }
//             else if (event.key.code == sf::Keyboard::Escape) {
//                 buildMode = BuildMode::NONE;
//                 awaitingConfirmation = false;
//             }
//         }
//         return;
//     }

//     // Handle GUI (shop and pause buttons)
//     gui.handleEvent(event, *window);
//     camera.handleZoom(event);

//     // ESC to pause
//     if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
//         isPaused = true;
//         return;
//     }

//     // ENTER to advance cycle
//     if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Return) {
//         cycleTimer = 0.f;
//         return;
//     }

//     // Right-click delete in drag mode
//     if (isDragMode && event.type == sf::Event::MouseButtonPressed &&
//         event.mouseButton.button == sf::Mouse::Right) {
//         sf::Vector2i mouse = sf::Mouse::getPosition(*window);
//         sf::Vector2f world = window->mapPixelToCoords(mouse, camera.getView());

//         sf::Vector2i tile = isoScreenToMainTile(world.x, world.y);
//         int tx = tile.x, ty = tile.y;

//         if (tx >= 0 && ty >= 0 && tx < 50 && ty < 50 && logicGrid[ty][tx] != nullptr) {
//             awaitingDeleteConfirm = true;
//             deleteConfirmBuilding = logicGrid[ty][tx];
//         }
//         return;
//     }

//     // Left-click select / build / drag
//     if (event.type == sf::Event::MouseButtonPressed &&
//         event.mouseButton.button == sf::Mouse::Left)
//     {
//         sf::Vector2i mouse = sf::Mouse::getPosition(*window);
        
//         // Check sell button first (if building is selected)
//         if (selectedBuilding && !isDragMode) {
//             float panelWidth = 500.f;
//             float panelHeight = 600.f;
//             float panelX = (1920.f - panelWidth) / 2.f;
//             float panelY = (1080.f - panelHeight) / 2.f;
            
//             // Check close button (X) - top right of panel
//             sf::FloatRect closeBtnBounds(panelX + panelWidth - 45.f, panelY + 10.f, 35.f, 35.f);
//             if (closeBtnBounds.contains(static_cast<float>(mouse.x), static_cast<float>(mouse.y))) {
//                 selectedBuilding = nullptr;
//                 return;
//             }
            
//             // Check sell button - bottom center
//             float sellBtnWidth = 250.f;
//             float sellBtnHeight = 60.f;
//             float sellBtnX = panelX + (panelWidth - sellBtnWidth) / 2.f;
//             float sellBtnY = panelY + panelHeight - 80.f;
            
//             sf::FloatRect sellBtnBounds(sellBtnX, sellBtnY, sellBtnWidth, sellBtnHeight);
//             if (sellBtnBounds.contains(static_cast<float>(mouse.x), static_cast<float>(mouse.y))) {
//                 // SELL THE BUILDING
//                 int refund = selectedBuilding->getBuildCost() / 2;
//                 ville.setBudget(ville.getBudget() + refund);
//                 logicGrid[selectedBuilding->getY()][selectedBuilding->getX()] = nullptr;
//                 ville.supprimerBatiment(selectedBuilding->getId());
//                 selectedBuilding = nullptr;
//                 return;
//             }
//         }
        
//         sf::Vector2f world = window->mapPixelToCoords(mouse, camera.getView());
//         sf::Vector2i tile = isoScreenToMainTile(world.x, world.y);

//         if (isDragMode) {
//             // Start dragging a building
//             if (tile.x >= 0 && tile.y >= 0 && tile.x < 50 && tile.y < 50) {
//                 Batiment* clickedBuilding = logicGrid[tile.y][tile.x];
//                 if (clickedBuilding) {
//                     draggedBuilding = clickedBuilding;
//                 }
//             }
//         } else if (buildMode == BuildMode::NONE) {
//             // Check if clicking on an existing building
//             if (tile.x >= 0 && tile.y >= 0 && tile.x < 50 && tile.y < 50) {
//                 Batiment* clickedBuilding = logicGrid[tile.y][tile.x];
                
//                 if (clickedBuilding) {
//                     selectedBuilding = clickedBuilding;
//                 } else {
//                     selectedBuilding = nullptr;
//                 }
//             }
//         } else if (!awaitingConfirmation) {
//             pendingTile = tile;
//             awaitingConfirmation = true;
//         }
//     }

//     // Mouse release - drop building in drag mode
//     if (isDragMode && event.type == sf::Event::MouseButtonReleased &&
//         event.mouseButton.button == sf::Mouse::Left && draggedBuilding) {
//         sf::Vector2i mouse = sf::Mouse::getPosition(*window);
//         sf::Vector2f world = window->mapPixelToCoords(mouse, camera.getView());
//         sf::Vector2i tile = isoScreenToMainTile(world.x, world.y);

//         if (tile.x >= 0 && tile.y >= 0 && tile.x < 50 && tile.y < 50 &&
//             logicGrid[tile.y][tile.x] == nullptr) {
//             // Valid drop location
//             int oldX = draggedBuilding->getX();
//             int oldY = draggedBuilding->getY();
//             logicGrid[oldY][oldX] = nullptr;
//             logicGrid[tile.y][tile.x] = draggedBuilding;
//             draggedBuilding->setPosition(tile.x, tile.y);
//         }
//         // Always clear dragged building after release
//         draggedBuilding = nullptr;
//     }
// }

// //---------------------------------------------------------
// // UPDATE
// //---------------------------------------------------------
// void GameState_Play::update(float dt) {
//     // Don't update game logic when paused
//     if (isPaused) return;
    
//     camera.handleMovement(dt);

//     sf::Vector2i mouse = sf::Mouse::getPosition(*window);
//     sf::Vector2f world = window->mapPixelToCoords(mouse, camera.getView());

//     sf::Vector2i mainTile = isoScreenToMainTile(world.x, world.y);
//     int tx = mainTile.x, ty = mainTile.y;

//     hoveredTile = {tx, ty};
    
//     // Update hovered building for tooltip
//     hoveredBuilding = nullptr;
//     if (tx >= 0 && ty >= 0 && tx < 50 && ty < 50) {
//         hoveredBuilding = logicGrid[ty][tx];
//     }

//     // Ghost preview for dragged building or build mode
//     if (isDragMode && draggedBuilding) {
//         ghostValid = (tx >= 0 && ty >= 0 && tx < 50 && ty < 50) &&
//                      logicGrid[ty][tx] == nullptr;
//     } else {
//         ghostValid =
//             (tx >= 0 && ty >= 0 && tx < 50 && ty < 50) &&
//             logicGrid[ty][tx] == nullptr &&
//             buildMode != BuildMode::NONE;
//     }

//     if (ghostValid) {
//         if (!isDragMode) {
//             if      (buildMode == BuildMode::HOUSE)   previewSprite.setTexture(textureManager.get("house"));
//             else if (buildMode == BuildMode::FACTORY) previewSprite.setTexture(textureManager.get("factory"));
//             else if (buildMode == BuildMode::PARK)    previewSprite.setTexture(textureManager.get("park"));
//         } else if (draggedBuilding) {
//             if      (dynamic_cast<Maison*>(draggedBuilding))   previewSprite.setTexture(textureManager.get("house"));
//             else if (dynamic_cast<Usine*>(draggedBuilding))    previewSprite.setTexture(textureManager.get("factory"));
//             else if (dynamic_cast<Parc*>(draggedBuilding))     previewSprite.setTexture(textureManager.get("park"));
//         }

//         if (previewSprite.getTexture()) {
//             auto ts = previewSprite.getTexture()->getSize();
//             previewSprite.setOrigin(ts.x * 0.5f, ts.y);
//         }

//         sf::Vector2f screenPos = isoMainToScreen(tx, ty);
//         screenPos.y += 32.f; 
//         previewSprite.setPosition(screenPos);

//         previewSprite.setColor(sf::Color(255,255,255,150));
//     } else if ((buildMode != BuildMode::NONE || (isDragMode && draggedBuilding)) && 
//                (tx >= 0 && ty >= 0 && tx < 50 && ty < 50)) {
//         // Show red X when hovering over invalid location
//         previewSprite.setColor(sf::Color(255,0,0,120));
        
//         if (previewSprite.getTexture()) {
//             auto ts = previewSprite.getTexture()->getSize();
//             previewSprite.setOrigin(ts.x * 0.5f, ts.y);
//         }
        
//         sf::Vector2f screenPos = isoMainToScreen(tx, ty);
//         screenPos.y += 32.f;
//         previewSprite.setPosition(screenPos);
//     }

//     cycleTimer -= dt;

//     if (cycleTimer <= 0.f) {
//         ville.demarrerCycle();
//         ville.terminerCycle();

//         auto ev = eventManager.tryTrigger();
//         if (ev != RandomEventType::NONE) {
//             eventManager.applyEvent(ev, ville);
//         }

//         cycleTimer = CYCLE_DURATION;
//     }

//     // Update HUD every 0.1 seconds (10 times per second) for real-time updates
//     hudUpdateTimer -= dt;
//     if (hudUpdateTimer <= 0.f) {
//         updateHUD();
//         hudUpdateTimer = 0.1f;
//     }
// }

// //---------------------------------------------------------
// // RENDER
// //---------------------------------------------------------
// void GameState_Play::render(sf::RenderWindow& win) {
//     win.setView(camera.getView());

//     // Draw background if available
//     if (hasBackground) {
//         win.draw(backgroundSprite);
//     }

//     tilemap.draw(win);

//     sf::View v = win.getView();
//     sf::FloatRect vr(v.getCenter() - v.getSize()/2.f, v.getSize());

//     const int MAP_W = 50;
//     const int MAP_H = 50;
//     const float TILE_W = 128.f;
//     const float TILE_H = 64.f;

//     // Draw gridlines in drag mode
//     if (isDragMode) {
//         for (int y = 0; y < MAP_H; ++y) {
//             for (int x = 0; x < MAP_W; ++x) {
//                 sf::Vector2f base = isoMainToScreen(x, y);

//                 sf::ConvexShape diamond;
//                 diamond.setPointCount(4);
//                 diamond.setPoint(0, sf::Vector2f(0.f, -TILE_H));
//                 diamond.setPoint(1, sf::Vector2f(TILE_W * 0.5f, -TILE_H * 0.5f));
//                 diamond.setPoint(2, sf::Vector2f(0.f, 0.f));
//                 diamond.setPoint(3, sf::Vector2f(-TILE_W * 0.5f, -TILE_H * 0.5f));

//                 diamond.setPosition(base);
//                 diamond.setFillColor(sf::Color(100, 100, 150, 40));
//                 diamond.setOutlineThickness(1);
//                 diamond.setOutlineColor(sf::Color(150, 150, 200, 120));
//                 win.draw(diamond);
//             }
//         }
//     }

//     for (int y = 0; y < MAP_H; ++y) {
//         for (int x = 0; x < MAP_W; ++x) {
//             if (logicGrid[y][x] != nullptr) {
//                 sf::Vector2f screenPos = isoMainToScreen(x, y);

//                 if (screenPos.x + TILE_W < vr.left - TILE_W || screenPos.x - TILE_W > vr.left + vr.width + TILE_W ||
//                     screenPos.y + TILE_H < vr.top - TILE_H || screenPos.y - TILE_H > vr.top + vr.height + TILE_H)
//                 {
//                     continue;
//                 }

//                 sf::Sprite spr;
//                 if      (dynamic_cast<Maison*>(logicGrid[y][x])) spr.setTexture(textureManager.get("house"));
//                 else if (dynamic_cast<Usine*>(logicGrid[y][x]))  spr.setTexture(textureManager.get("factory"));
//                 else if (dynamic_cast<Parc*>(logicGrid[y][x]))   spr.setTexture(textureManager.get("park"));

//                 if (spr.getTexture()) {
//                     auto ts = spr.getTexture()->getSize();
//                     spr.setOrigin(ts.x * 0.5f, ts.y * 1.0f);
//                 }

//                 spr.setPosition(screenPos);
                
//                 // Dim buildings in drag mode (except dragged one)
//                 if (isDragMode && logicGrid[y][x] != draggedBuilding) {
//                     spr.setColor(sf::Color(150, 150, 150, 200));
//                 } else {
//                     spr.setColor(sf::Color::White);
//                 }
                
//                 win.draw(spr);
//             }
//         }
//     }

//     if (hoveredTile.x>=0 && hoveredTile.y>=0 && hoveredTile.x<50 && hoveredTile.y<50 && !isDragMode && buildMode == BuildMode::NONE) {
//         sf::Vector2f base = isoMainToScreen(hoveredTile.x, hoveredTile.y);

//         sf::ConvexShape diamond;
//         diamond.setPointCount(4);
//         diamond.setPoint(0, sf::Vector2f(0.f, -TILE_H));
//         diamond.setPoint(1, sf::Vector2f(TILE_W * 0.5f, -TILE_H * 0.5f));
//         diamond.setPoint(2, sf::Vector2f(0.f, 0.f));
//         diamond.setPoint(3, sf::Vector2f(-TILE_W * 0.5f, -TILE_H * 0.5f));

//         diamond.setPosition(base);
//         diamond.setFillColor(sf::Color(255,255,255,25));
//         diamond.setOutlineThickness(1);
//         diamond.setOutlineColor(sf::Color(200,200,200,120));
//         win.draw(diamond);
//     }

//     if (buildMode != BuildMode::NONE || isDragMode)
//         win.draw(previewSprite);
    
//     // MODE 1: Hover tooltip (top-left, compact)
//     if (hoveredBuilding && !selectedBuilding && !isDragMode) {
//         sf::RectangleShape hoverPanel({250.f, 120.f});
//         hoverPanel.setPosition(20.f, 150.f);
//         hoverPanel.setFillColor(sf::Color(40, 40, 40, 230));
//         hoverPanel.setOutlineThickness(2);
//         hoverPanel.setOutlineColor(sf::Color(100, 100, 100));
//         win.draw(hoverPanel);
        
//         // Building preview image
//         sf::Sprite previewImg;
//         if (dynamic_cast<Maison*>(hoveredBuilding)) previewImg.setTexture(textureManager.get("house"));
//         else if (dynamic_cast<Usine*>(hoveredBuilding)) previewImg.setTexture(textureManager.get("factory"));
//         else if (dynamic_cast<Parc*>(hoveredBuilding)) previewImg.setTexture(textureManager.get("park"));
        
//         if (previewImg.getTexture()) {
//             float scale = 60.f / previewImg.getTexture()->getSize().y;
//             previewImg.setScale(scale, scale);
//             previewImg.setPosition(40.f, 170.f);
//             win.draw(previewImg);
//         }

//         sf::Text hoverInfo;
//         hoverInfo.setFont(font);
//         hoverInfo.setCharacterSize(14);
//         hoverInfo.setFillColor(sf::Color::White);
//         hoverInfo.setPosition(120.f, 165.f);
        
//         std::string typeName = "Building";
//         if (dynamic_cast<Maison*>(hoveredBuilding)) typeName = "House";
//         else if (dynamic_cast<Usine*>(hoveredBuilding)) typeName = "Factory";
//         else if (dynamic_cast<Parc*>(hoveredBuilding)) typeName = "Park";
        
//         hoverInfo.setString(
//             "Type: " + typeName + "\n" +
//             "ID: " + std::to_string(hoveredBuilding->getId())
//         );
//         win.draw(hoverInfo);
//     }
    
//     // MODE 2: Selected building info panel (center screen, always in screen space)
//     if (selectedBuilding && !isDragMode) {
//         // Calculate center position (always in screen coords, unaffected by camera)
//         float panelWidth = 500.f;
//         float panelHeight = 600.f;
//         float panelX = (1920.f - panelWidth) / 2.f;
//         float panelY = (1080.f - panelHeight) / 2.f;
        
//         // Dark panel background
//         sf::RectangleShape panel({panelWidth, panelHeight});
//         panel.setPosition(panelX, panelY);
//         panel.setFillColor(sf::Color(30, 30, 30, 240));
//         panel.setOutlineThickness(3);
//         panel.setOutlineColor(sf::Color(200, 200, 200));
//         win.draw(panel);
        
//         // Building preview image (larger)
//         sf::Sprite previewImg;
//         if (dynamic_cast<Maison*>(selectedBuilding)) previewImg.setTexture(textureManager.get("house"));
//         else if (dynamic_cast<Usine*>(selectedBuilding)) previewImg.setTexture(textureManager.get("factory"));
//         else if (dynamic_cast<Parc*>(selectedBuilding)) previewImg.setTexture(textureManager.get("park"));
        
//         if (previewImg.getTexture()) {
//             float scale = 150.f / previewImg.getTexture()->getSize().y;
//             previewImg.setScale(scale, scale);
//             previewImg.setOrigin(previewImg.getTexture()->getSize().x / 2.f, previewImg.getTexture()->getSize().y / 2.f);
//             previewImg.setPosition(960.f, panelY + 120.f);
//             win.draw(previewImg);
//         }
        
//         // Close button (X) - top right of panel
//         sf::RectangleShape closeBtn({35.f, 35.f});
//         closeBtn.setPosition(panelX + panelWidth - 45.f, panelY + 10.f);
//         closeBtn.setFillColor(sf::Color(150, 0, 0));
//         win.draw(closeBtn);
        
//         sf::Text closeX;
//         closeX.setFont(font);
//         closeX.setString("X");
//         closeX.setCharacterSize(24);
//         closeX.setFillColor(sf::Color::White);
//         closeX.setStyle(sf::Text::Bold);
//         closeX.setPosition(panelX + panelWidth - 35.f, panelY + 12.f);
//         win.draw(closeX);

//         // Building info
//         sf::Text info;
//         info.setFont(font);
//         info.setCharacterSize(18);
//         info.setFillColor(sf::Color::White);
//         info.setPosition(panelX + 50.f, panelY + 240.f);

//         std::string typeName = "Building";
//         if (dynamic_cast<Maison*>(selectedBuilding)) typeName = "House";
//         else if (dynamic_cast<Usine*>(selectedBuilding)) typeName = "Factory";
//         else if (dynamic_cast<Parc*>(selectedBuilding)) typeName = "Park";
        
//         Maison* maison = dynamic_cast<Maison*>(selectedBuilding);
        
//         std::string infoStr = 
//             "Type: " + typeName + "\n" +
//             "ID: " + toString(selectedBuilding->getId()) + "\n" +
//             "Build Cost: $" + toString(selectedBuilding->getBuildCost()) + "\n";
        
//         if (maison) {
//             infoStr += "Population: " + toString(maison->getHabitantsActuels()) + "\n";
//         }

//         info.setString(infoStr);
//         win.draw(info);
        
//         // Sell button at bottom center
//         float sellBtnWidth = 250.f;
//         float sellBtnHeight = 60.f;
//         float sellBtnX = panelX + (panelWidth - sellBtnWidth) / 2.f;
//         float sellBtnY = panelY + panelHeight - 80.f;
        
//         // Store sell button bounds for click detection
//         storedSellBtnBounds = sf::FloatRect(sellBtnX, sellBtnY, sellBtnWidth, sellBtnHeight);
        
//         sf::RectangleShape sellBtn({sellBtnWidth, sellBtnHeight});
//         sellBtn.setPosition(sellBtnX, sellBtnY);
//         sellBtn.setFillColor(sf::Color(180, 50, 50));
//         sellBtn.setOutlineThickness(2);
//         sellBtn.setOutlineColor(sf::Color::White);
//         win.draw(sellBtn);
        
//         sf::Text sellTxt;
//         sellTxt.setFont(font);
//         sellTxt.setString("SELL");
//         sellTxt.setCharacterSize(20);
//         sellTxt.setFillColor(sf::Color::White);
//         sellTxt.setStyle(sf::Text::Bold);
//         sf::FloatRect sellBounds = sellTxt.getLocalBounds();
//         sellTxt.setOrigin(sellBounds.left + sellBounds.width/2.0f, sellBounds.top + sellBounds.height/2.0f);
//         sellTxt.setPosition(sellBtnX + sellBtnWidth/2.f, sellBtnY + sellBtnHeight/2.f);
//         win.draw(sellTxt);
//     }

//     // UI elements (always in screen space)
//     win.setView(win.getDefaultView());
    
//     if (awaitingConfirmation) {
//         sf::RectangleShape panel({320.f, 140.f});
//         panel.setPosition(800.f, 420.f);
//         panel.setFillColor(sf::Color(20,20,20,230));
//         panel.setOutlineThickness(2);
//         panel.setOutlineColor(sf::Color::White);
//         win.draw(panel);

//         sf::Text txt;
//         txt.setFont(font);
//         txt.setCharacterSize(18);
//         txt.setFillColor(sf::Color::White);
//         txt.setPosition(820.f, 440.f);
//         txt.setString("Confirm construction?\nENTER = Confirm\nESC = Cancel");
//         win.draw(txt);
//     }

//     // Delete confirmation dialog
//     if (awaitingDeleteConfirm) {
//         sf::RectangleShape overlay(sf::Vector2f(1920.f, 1080.f));
//         overlay.setFillColor(sf::Color(0, 0, 0, 150));
//         win.draw(overlay);

//         sf::RectangleShape panel({400.f, 200.f});
//         panel.setPosition(760.f, 440.f);
//         panel.setFillColor(sf::Color(30, 30, 30, 250));
//         panel.setOutlineThickness(2);
//         panel.setOutlineColor(sf::Color::White);
//         win.draw(panel);

//         sf::Text txt;
//         txt.setFont(font);
//         txt.setCharacterSize(20);
//         txt.setFillColor(sf::Color::White);
//         txt.setPosition(780.f, 460.f);
//         txt.setString("Delete building?\nRefund: 50% of cost\n\nY = Yes    N = No");
//         win.draw(txt);
//     }

//     // Pause menu
//     if (isPaused) {
//         // Dark overlay
//         sf::RectangleShape overlay(sf::Vector2f(1920.f, 1080.f));
//         overlay.setFillColor(sf::Color(0, 0, 0, 180));
//         win.draw(overlay);
        
//         // Pause menu panel
//         sf::RectangleShape panel({400.f, 300.f});
//         panel.setPosition(760.f, 390.f);
//         panel.setFillColor(sf::Color(40, 40, 40));
//         panel.setOutlineThickness(3);
//         panel.setOutlineColor(sf::Color::White);
//         win.draw(panel);
        
//         // Pause title
//         sf::Text pauseTitle;
//         pauseTitle.setFont(font);
//         pauseTitle.setString("PAUSED");
//         pauseTitle.setCharacterSize(48);
//         pauseTitle.setFillColor(sf::Color::White);
//         pauseTitle.setStyle(sf::Text::Bold);
//         sf::FloatRect bounds = pauseTitle.getLocalBounds();
//         pauseTitle.setOrigin(bounds.left + bounds.width/2.0f, bounds.top);
//         pauseTitle.setPosition(960.f, 320.f);
//         win.draw(pauseTitle);
        
//         // Buttons
//         pauseResumeButton.draw(win);
//         pauseQuitButton.draw(win);
//     }

//     gui.draw(win);
//     win.draw(hudText);
// }


#include "GameState_Play.hpp"
#include "GameState_Shop.hpp"
#include "StateManager.hpp"
#include <iostream>
#include <sstream>
#include <SFML/Window/Mouse.hpp>
#include <memory>
#include <cmath>
#include <cstdlib>
#include <ctime>

#include "Maison.hpp"
#include "Usine.hpp"
#include "Parc.hpp"
#include "RandomEventManager.hpp"   

//---------------------------------------------------------
// Custom toString helper
//---------------------------------------------------------
template<typename T>
std::string toString(T value) {
    std::ostringstream oss;
    oss << value;
    return oss.str();
}

//---------------------------------------------------------
// Constructor
//---------------------------------------------------------
GameState_Play::GameState_Play(StateManager* sm, sf::RenderWindow* win)
    : GameState(sm),
      window(win),
      tilemap(50, 50),
      camera(1920, 1080),
      ville(),
      buildMode(BuildMode::NONE),
      cycleTimer(CYCLE_DURATION),
      eventManager(10.f),
      ghostValid(false),
      selectedBuilding(nullptr),
      hoveredBuilding(nullptr),
      isPaused(false),
      isDragMode(false),
      draggedBuilding(nullptr),
      awaitingDeleteConfirm(false),
      deleteConfirmBuilding(nullptr)
{
    // Load font FIRST
    if (!font.loadFromFile("resources/arial.ttf")) {
        std::cerr << "ERROR: Missing font at resources/arial.ttf\n";
    }
    awaitingConfirmation = false;

    loadTextures();
    tilemap.load(textureManager);

    // Logic grid for buildings (50x50)
    logicGrid.resize(50, std::vector<Batiment*>(50, nullptr));

    setupGUI();
    setupHUD();
    setupPauseMenu();
    
    // Generate random world
    generateRandomWorld();

    // Ghost preview sprite
    previewSprite.setColor(sf::Color(255, 255, 255, 150));
    
    // Try to load background (optional)
    if (backgroundTexture.loadFromFile("resources/background.png")) {
        backgroundSprite.setTexture(backgroundTexture);
        hasBackground = true;
    } else {
        hasBackground = false;
    }
    
    // Load shop button texture (256x256px)
    if (shopButtonTexture.loadFromFile("resources/shop_button.png")) {
        shopButtonSprite.setTexture(shopButtonTexture);
        hasShopButtonTexture = true;
    } else {
        hasShopButtonTexture = false;
    }
}

//---------------------------------------------------------
// Generate Random World
//---------------------------------------------------------
void GameState_Play::generateRandomWorld() {
    // Random seed for different world each time
    srand((unsigned)time(nullptr));
    
    // Pick center point (middle of map)
    int centerX = 25;
    int centerY = 25;
    
    int buildingId = 1;
    
    // Create 2 houses
    for (int i = 0; i < 2; ++i) {
        int offsetX = (rand() % 4) - 2;  // -2 to +1
        int offsetY = (rand() % 4) - 2;
        int x = centerX + offsetX;
        int y = centerY + offsetY;
        
        // Make sure position is valid
        if (x >= 0 && x < 50 && y >= 0 && y < 50 && logicGrid[y][x] == nullptr) {
            std::unique_ptr<Batiment> house(
                new Maison(buildingId, "Maison" + std::to_string(buildingId),
                          100, 20, 5.0, 5.0, 2.0));
            house->setPosition(x, y);
            logicGrid[y][x] = house.get();
            ville.ajouterBatiment(std::move(house));
            buildingId++;
        }
    }
    
    // Create 1 park
    {
        int offsetX = (rand() % 4) - 2;
        int offsetY = (rand() % 4) - 2;
        int x = centerX + offsetX;
        int y = centerY + offsetY;
        
        if (x >= 0 && x < 50 && y >= 0 && y < 50 && logicGrid[y][x] == nullptr) {
            std::unique_ptr<Batiment> park(
                new Parc(buildingId, "Parc" + std::to_string(buildingId),
                        1000.0, 10.0, 2.0, 2.0));
            park->setPosition(x, y);
            logicGrid[y][x] = park.get();
            ville.ajouterBatiment(std::move(park));
            buildingId++;
        }
    }
    
    // Create 1 factory
    {
        int offsetX = (rand() % 4) - 2;
        int offsetY = (rand() % 4) - 2;
        int x = centerX + offsetX;
        int y = centerY + offsetY;
        
        if (x >= 0 && x < 50 && y >= 0 && y < 50 && logicGrid[y][x] == nullptr) {
            std::unique_ptr<Batiment> factory(
                new Usine(buildingId, "Usine" + std::to_string(buildingId),
                         50.0, 10.0, 10.0, 20.0, -5.0));
            factory->setPosition(x, y);
            logicGrid[y][x] = factory.get();
            ville.ajouterBatiment(std::move(factory));
            buildingId++;
        }
    }
    
    // Update HUD immediately to show generated buildings
    ville.calculerSatisfaction();
    updateHUD();
}
void GameState_Play::loadTextures() {
    textureManager.load("tiles", "resources/tiles.png");
    textureManager.load("house", "resources/house.png");
    textureManager.load("factory", "resources/factory.png");
    textureManager.load("park",  "resources/park.png");
}

//---------------------------------------------------------
// GUI Setup
//---------------------------------------------------------
void GameState_Play::setupGUI() {
    // Shop button - bottom right corner
    float shopX = 1920.f - 120.f - 20.f;
    float shopY = 1080.f - 120.f - 20.f;
    
    gui.add(std::make_unique<Button>(
        sf::Vector2f(120.f, 120.f), font, "SHOP",
        [this]() {
            stateManager->push(
                std::make_unique<GameState_Shop>(stateManager, window, &ville, this)
            );
        }
    ));
    gui.getButtons()[0]->setPosition(shopX, shopY);
    
    // Drag/Move mode button - top right (before pause)
    float dragX = 1920.f - 200.f - 20.f;
    float dragY = 20.f;
    
    gui.add(std::make_unique<Button>(
        sf::Vector2f(80.f, 40.f), font, "MOVE",
        [this]() {
            isDragMode = !isDragMode;
            draggedBuilding = nullptr;
            selectedBuilding = nullptr;
        }
    ));
    gui.getButtons()[1]->setPosition(dragX, dragY);
    
    // Pause button - top right corner
    float pauseX = 1920.f - 100.f - 20.f;
    float pauseY = 20.f;
    
    gui.add(std::make_unique<Button>(
        sf::Vector2f(80.f, 40.f), font, "PAUSE",
        [this]() {
            isPaused = !isPaused;
        }
    ));
    gui.getButtons()[2]->setPosition(pauseX, pauseY);
}

//---------------------------------------------------------
// Pause Menu Setup
//---------------------------------------------------------
void GameState_Play::setupPauseMenu() {
    // Resume button
    pauseResumeButton = Button({200.f, 60.f}, font, "RESUME", [this]() {
        isPaused = false;
    });
    pauseResumeButton.setPosition(860.f, 400.f);
    
    // Quit button
    pauseQuitButton = Button({200.f, 60.f}, font, "QUIT", [this]() {
        window->close();
    });
    pauseQuitButton.setPosition(860.f, 480.f);
}

//---------------------------------------------------------
// HUD Setup
//---------------------------------------------------------
void GameState_Play::setupHUD() {
    hudText.setFont(font);
    hudText.setCharacterSize(18);
    hudText.setFillColor(sf::Color::White);
    hudText.setPosition(20, 20);  // Left side instead of right
}

//---------------------------------------------------------
void GameState_Play::updateHUD() {
    int cycleSeconds = (int)cycleTimer;
    std::string statusText = 
        "CITY STATUS\n" +
        std::string(20, '-') + "\n" +
        "Budget: $" + toString(ville.getBudget()) + "\n" +
        "Pop: " + toString(ville.getPopulation()) + "\n" +
        "Water: " + toString(ville.getEau()) + "%\n" +
        "Power: " + toString(ville.getElectricite()) + "%\n" +
        "Pollution: " + toString(ville.getPollution()) + "%\n" +
        "Happy: " + toString(ville.getSatisfaction()) + "%\n\n" +
        "Cycle: " + toString(cycleSeconds) + "s\n" +
        "ENTER to skip";
    
    hudText.setString(statusText);
}

//---------------------------------------------------------
// Generate next building ID
//---------------------------------------------------------
static int computeNextId(const Ville& v) {
    int maxId = 0;
    for (auto& b : v.getBatiments()) {
        if (b && b->getId() > maxId) maxId = b->getId();
    }
    return maxId + 1;
}

//---------------------------------------------------------
// Helper: isometric projection
//---------------------------------------------------------
static sf::Vector2f isoMainToScreen(int x, int y) {
    return { (x - y) * 64.f, (x + y) * 32.f };
}

static std::pair<float,float> isoScreenToMainFrac(float sx, float sy) {
    // Proper inverse isometric transformation
    // For isometric: screen_x = (main_x - main_y) * 64
    //               screen_y = (main_x + main_y) * 32
    float main_x = (sx / 64.0f + sy / 32.0f) * 0.5f;
    float main_y = (sy / 32.0f - sx / 64.0f) * 0.5f;
    return { main_x, main_y };
}

static sf::Vector2i isoScreenToMainTile(float sx, float sy) {
    auto f = isoScreenToMainFrac(sx, sy);
    // Use floor to get the tile the cursor is actually inside
    int tx = (int)std::floor(f.first);
    int ty = (int)std::floor(f.second);
    return { tx, ty };
}

//---------------------------------------------------------
// Handle building placement
//---------------------------------------------------------
void GameState_Play::handleTilePlacement(sf::Vector2i tile) {
    int x = tile.x;
    int y = tile.y;

    if (x < 0 || y < 0 || x >= 50 || y >= 50) return;
    if (logicGrid[y][x] != nullptr) return;
    if (buildMode == BuildMode::NONE) return;

    int cost = 0;
    switch (buildMode) {
        case BuildMode::HOUSE:   cost = 200; break;
        case BuildMode::FACTORY: cost = 500; break;
        case BuildMode::PARK:    cost = 300; break;
        default: return;
    }

    if (ville.getBudget() < cost) {
        return;
    }

    std::unique_ptr<Batiment> b;
    int id = computeNextId(ville);

    switch (buildMode) {
        case BuildMode::HOUSE:
            b = std::unique_ptr<Batiment>(
                new Maison(id, "Maison" + std::to_string(id),
                           100, 20, 5.0, 5.0, 2.0));
            break;

        case BuildMode::FACTORY:
            b = std::unique_ptr<Batiment>(
                new Usine(id, "Usine" + std::to_string(id),
                          50.0, 10.0, 10.0, 20.0, -5.0));
            break;

        case BuildMode::PARK:
            b = std::unique_ptr<Batiment>(
                new Parc(id, "Parc" + std::to_string(id),
                         1000.0, 10.0, 2.0, 2.0));
            break;

        default:
            return;
    }

    ville.setBudget(ville.getBudget() - cost);

    b->setPosition(x, y);
    logicGrid[y][x] = b.get();
    ville.ajouterBatiment(std::move(b));

    buildMode = BuildMode::NONE;
}

//---------------------------------------------------------
// Input Handling
//---------------------------------------------------------
void GameState_Play::handleInput(sf::Event& event) {
    // Handle delete confirmation dialog
    if (awaitingDeleteConfirm) {
        if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::Y) {
                int refund = deleteConfirmBuilding->getBuildCost() / 2;
                ville.setBudget(ville.getBudget() + refund);
                logicGrid[deleteConfirmBuilding->getY()][deleteConfirmBuilding->getX()] = nullptr;
                ville.supprimerBatiment(deleteConfirmBuilding->getId());
                awaitingDeleteConfirm = false;
                deleteConfirmBuilding = nullptr;
            }
            else if (event.key.code == sf::Keyboard::N) {
                awaitingDeleteConfirm = false;
                deleteConfirmBuilding = nullptr;
            }
        }
        return;
    }

    // Handle pause menu if paused
    if (isPaused) {
        pauseResumeButton.handleEvent(event, *window);
        pauseQuitButton.handleEvent(event, *window);
        
        if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
            isPaused = false;
        }
        return;
    }

    if (awaitingConfirmation) {
        if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::Return) {
                handleTilePlacement(pendingTile);
                buildMode = BuildMode::NONE;
                awaitingConfirmation = false;
            }
            else if (event.key.code == sf::Keyboard::Escape) {
                buildMode = BuildMode::NONE;
                awaitingConfirmation = false;
            }
        }
        return;
    }

    // Handle GUI (shop and pause buttons)
    gui.handleEvent(event, *window);
    camera.handleZoom(event);

    // ESC to pause
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
        isPaused = true;
        return;
    }

    // ENTER to advance cycle
    if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Return) {
        cycleTimer = 0.f;
        return;
    }

    // Right-click delete in drag mode
    if (isDragMode && event.type == sf::Event::MouseButtonPressed &&
        event.mouseButton.button == sf::Mouse::Right) {
        sf::Vector2i mouse = sf::Mouse::getPosition(*window);
        sf::Vector2f world = window->mapPixelToCoords(mouse, camera.getView());

        sf::Vector2i tile = isoScreenToMainTile(world.x, world.y);
        int tx = tile.x, ty = tile.y;

        if (tx >= 0 && ty >= 0 && tx < 50 && ty < 50 && logicGrid[ty][tx] != nullptr) {
            awaitingDeleteConfirm = true;
            deleteConfirmBuilding = logicGrid[ty][tx];
        }
        return;
    }

    // Left-click select / build / drag
    if (event.type == sf::Event::MouseButtonPressed &&
        event.mouseButton.button == sf::Mouse::Left)
    {
        sf::Vector2i mouse = sf::Mouse::getPosition(*window);
        
        // Check sell button first (if building is selected)
        if (selectedBuilding && !isDragMode) {
            float panelWidth = 500.f;
            float panelHeight = 600.f;
            float panelX = (1920.f - panelWidth) / 2.f;
            float panelY = (1080.f - panelHeight) / 2.f;
            
            // Check close button (X) - top right of panel
            sf::FloatRect closeBtnBounds(panelX + panelWidth - 45.f, panelY + 10.f, 35.f, 35.f);
            if (closeBtnBounds.contains(static_cast<float>(mouse.x), static_cast<float>(mouse.y))) {
                selectedBuilding = nullptr;
                return;
            }
            
            // Check sell button - bottom center
            float sellBtnWidth = 250.f;
            float sellBtnHeight = 60.f;
            float sellBtnX = panelX + (panelWidth - sellBtnWidth) / 2.f;
            float sellBtnY = panelY + panelHeight - 80.f;
            
            sf::FloatRect sellBtnBounds(sellBtnX, sellBtnY, sellBtnWidth, sellBtnHeight);
            if (sellBtnBounds.contains(static_cast<float>(mouse.x), static_cast<float>(mouse.y))) {
                // SELL THE BUILDING
                int refund = selectedBuilding->getBuildCost() / 2;
                ville.setBudget(ville.getBudget() + refund);
                logicGrid[selectedBuilding->getY()][selectedBuilding->getX()] = nullptr;
                ville.supprimerBatiment(selectedBuilding->getId());
                selectedBuilding = nullptr;
                return;
            }
        }
        
        sf::Vector2f world = window->mapPixelToCoords(mouse, camera.getView());
        sf::Vector2i tile = isoScreenToMainTile(world.x, world.y);

        if (isDragMode) {
            // Start dragging a building
            if (tile.x >= 0 && tile.y >= 0 && tile.x < 50 && tile.y < 50) {
                Batiment* clickedBuilding = logicGrid[tile.y][tile.x];
                if (clickedBuilding) {
                    draggedBuilding = clickedBuilding;
                }
            }
        } else if (buildMode == BuildMode::NONE) {
            // Check if clicking on an existing building
            if (tile.x >= 0 && tile.y >= 0 && tile.x < 50 && tile.y < 50) {
                Batiment* clickedBuilding = logicGrid[tile.y][tile.x];
                
                if (clickedBuilding) {
                    selectedBuilding = clickedBuilding;
                } else {
                    selectedBuilding = nullptr;
                }
            }
        } else if (!awaitingConfirmation) {
            pendingTile = tile;
            awaitingConfirmation = true;
        }
    }

    // Mouse release - drop building in drag mode
    if (isDragMode && event.type == sf::Event::MouseButtonReleased &&
        event.mouseButton.button == sf::Mouse::Left && draggedBuilding) {
        sf::Vector2i mouse = sf::Mouse::getPosition(*window);
        sf::Vector2f world = window->mapPixelToCoords(mouse, camera.getView());
        sf::Vector2i tile = isoScreenToMainTile(world.x, world.y);

        if (tile.x >= 0 && tile.y >= 0 && tile.x < 50 && tile.y < 50 &&
            logicGrid[tile.y][tile.x] == nullptr) {
            // Valid drop location
            int oldX = draggedBuilding->getX();
            int oldY = draggedBuilding->getY();
            logicGrid[oldY][oldX] = nullptr;
            logicGrid[tile.y][tile.x] = draggedBuilding;
            draggedBuilding->setPosition(tile.x, tile.y);
        }
        // Always clear dragged building after release
        draggedBuilding = nullptr;
    }
}

//---------------------------------------------------------
// UPDATE
//---------------------------------------------------------
void GameState_Play::update(float dt) {
    // Don't update game logic when paused
    if (isPaused) return;
    
    camera.handleMovement(dt);

    sf::Vector2i mouse = sf::Mouse::getPosition(*window);
    sf::Vector2f world = window->mapPixelToCoords(mouse, camera.getView());

    sf::Vector2i mainTile = isoScreenToMainTile(world.x, world.y);
    int tx = mainTile.x, ty = mainTile.y;

    hoveredTile = {tx, ty};
    
    // Update hovered building for tooltip
    hoveredBuilding = nullptr;
    if (tx >= 0 && ty >= 0 && tx < 50 && ty < 50) {
        hoveredBuilding = logicGrid[ty][tx];
    }

    // Ghost preview for dragged building or build mode
    if (isDragMode && draggedBuilding) {
        ghostValid = (tx >= 0 && ty >= 0 && tx < 50 && ty < 50) &&
                     logicGrid[ty][tx] == nullptr;
    } else {
        ghostValid =
            (tx >= 0 && ty >= 0 && tx < 50 && ty < 50) &&
            logicGrid[ty][tx] == nullptr &&
            buildMode != BuildMode::NONE;
    }

    if (ghostValid) {
        if (!isDragMode) {
            if      (buildMode == BuildMode::HOUSE)   previewSprite.setTexture(textureManager.get("house"));
            else if (buildMode == BuildMode::FACTORY) previewSprite.setTexture(textureManager.get("factory"));
            else if (buildMode == BuildMode::PARK)    previewSprite.setTexture(textureManager.get("park"));
        } else if (draggedBuilding) {
            if      (dynamic_cast<Maison*>(draggedBuilding))   previewSprite.setTexture(textureManager.get("house"));
            else if (dynamic_cast<Usine*>(draggedBuilding))    previewSprite.setTexture(textureManager.get("factory"));
            else if (dynamic_cast<Parc*>(draggedBuilding))     previewSprite.setTexture(textureManager.get("park"));
        }

        if (previewSprite.getTexture()) {
            auto ts = previewSprite.getTexture()->getSize();
            previewSprite.setOrigin(ts.x * 0.5f, ts.y);
        }

        sf::Vector2f screenPos = isoMainToScreen(tx, ty);
        screenPos.y += 32.f; 
        previewSprite.setPosition(screenPos);

        previewSprite.setColor(sf::Color(255,255,255,150));
    } else if ((buildMode != BuildMode::NONE || (isDragMode && draggedBuilding)) && 
               (tx >= 0 && ty >= 0 && tx < 50 && ty < 50)) {
        // Show red X when hovering over invalid location
        previewSprite.setColor(sf::Color(255,0,0,120));
        
        if (previewSprite.getTexture()) {
            auto ts = previewSprite.getTexture()->getSize();
            previewSprite.setOrigin(ts.x * 0.5f, ts.y);
        }
        
        sf::Vector2f screenPos = isoMainToScreen(tx, ty);
        screenPos.y += 32.f;
        previewSprite.setPosition(screenPos);
    }

    cycleTimer -= dt;

    if (cycleTimer <= 0.f) {
        ville.demarrerCycle();
        ville.terminerCycle();

        auto ev = eventManager.tryTrigger();
        if (ev != RandomEventType::NONE) {
            eventManager.applyEvent(ev, ville);
        }

        cycleTimer = CYCLE_DURATION;
    }

    // Update HUD every 0.1 seconds (10 times per second) for real-time updates
    hudUpdateTimer -= dt;
    if (hudUpdateTimer <= 0.f) {
        updateHUD();
        hudUpdateTimer = 0.1f;
    }
}

//---------------------------------------------------------
// RENDER
//---------------------------------------------------------
void GameState_Play::render(sf::RenderWindow& win) {
    win.setView(camera.getView());

    // Draw background if available
    if (hasBackground) {
        win.draw(backgroundSprite);
    }

    tilemap.draw(win);

    sf::View v = win.getView();
    sf::FloatRect vr(v.getCenter() - v.getSize()/2.f, v.getSize());

    const int MAP_W = 50;
    const int MAP_H = 50;
    const float TILE_W = 128.f;
    const float TILE_H = 64.f;

    // Draw gridlines in drag mode
    if (isDragMode) {
        for (int y = 0; y < MAP_H; ++y) {
            for (int x = 0; x < MAP_W; ++x) {
                sf::Vector2f base = isoMainToScreen(x, y);

                sf::ConvexShape diamond;
                diamond.setPointCount(4);
                diamond.setPoint(0, sf::Vector2f(0.f, -TILE_H));
                diamond.setPoint(1, sf::Vector2f(TILE_W * 0.5f, -TILE_H * 0.5f));
                diamond.setPoint(2, sf::Vector2f(0.f, 0.f));
                diamond.setPoint(3, sf::Vector2f(-TILE_W * 0.5f, -TILE_H * 0.5f));

                diamond.setPosition(base);
                diamond.setFillColor(sf::Color(100, 100, 150, 40));
                diamond.setOutlineThickness(1);
                diamond.setOutlineColor(sf::Color(150, 150, 200, 120));
                win.draw(diamond);
            }
        }
    }

    for (int y = 0; y < MAP_H; ++y) {
        for (int x = 0; x < MAP_W; ++x) {
            if (logicGrid[y][x] != nullptr) {
                sf::Vector2f screenPos = isoMainToScreen(x, y);

                if (screenPos.x + TILE_W < vr.left - TILE_W || screenPos.x - TILE_W > vr.left + vr.width + TILE_W ||
                    screenPos.y + TILE_H < vr.top - TILE_H || screenPos.y - TILE_H > vr.top + vr.height + TILE_H)
                {
                    continue;
                }

                sf::Sprite spr;
                if      (dynamic_cast<Maison*>(logicGrid[y][x])) spr.setTexture(textureManager.get("house"));
                else if (dynamic_cast<Usine*>(logicGrid[y][x]))  spr.setTexture(textureManager.get("factory"));
                else if (dynamic_cast<Parc*>(logicGrid[y][x]))   spr.setTexture(textureManager.get("park"));

                if (spr.getTexture()) {
                    auto ts = spr.getTexture()->getSize();
                    spr.setOrigin(ts.x * 0.5f, ts.y * 1.0f);
                }

                spr.setPosition(screenPos);
                
                // Dim buildings in drag mode (except dragged one)
                if (isDragMode && logicGrid[y][x] != draggedBuilding) {
                    spr.setColor(sf::Color(150, 150, 150, 200));
                } else {
                    spr.setColor(sf::Color::White);
                }
                
                win.draw(spr);
            }
        }
    }

    if (hoveredTile.x>=0 && hoveredTile.y>=0 && hoveredTile.x<50 && hoveredTile.y<50 && !isDragMode && buildMode == BuildMode::NONE) {
        sf::Vector2f base = isoMainToScreen(hoveredTile.x, hoveredTile.y);

        sf::ConvexShape diamond;
        diamond.setPointCount(4);
        diamond.setPoint(0, sf::Vector2f(0.f, -TILE_H));
        diamond.setPoint(1, sf::Vector2f(TILE_W * 0.5f, -TILE_H * 0.5f));
        diamond.setPoint(2, sf::Vector2f(0.f, 0.f));
        diamond.setPoint(3, sf::Vector2f(-TILE_W * 0.5f, -TILE_H * 0.5f));

        diamond.setPosition(base);
        diamond.setFillColor(sf::Color(255,255,255,25));
        diamond.setOutlineThickness(1);
        diamond.setOutlineColor(sf::Color(200,200,200,120));
        win.draw(diamond);
    }

    if (buildMode != BuildMode::NONE || isDragMode)
        win.draw(previewSprite);
    
    // MODE 1: Hover tooltip (top-left, compact)
    if (hoveredBuilding && !selectedBuilding && !isDragMode) {
        sf::RectangleShape hoverPanel({250.f, 120.f});
        hoverPanel.setPosition(20.f, 150.f);
        hoverPanel.setFillColor(sf::Color(40, 40, 40, 230));
        hoverPanel.setOutlineThickness(2);
        hoverPanel.setOutlineColor(sf::Color(100, 100, 100));
        win.draw(hoverPanel);
        
        // Building preview image
        sf::Sprite previewImg;
        if (dynamic_cast<Maison*>(hoveredBuilding)) previewImg.setTexture(textureManager.get("house"));
        else if (dynamic_cast<Usine*>(hoveredBuilding)) previewImg.setTexture(textureManager.get("factory"));
        else if (dynamic_cast<Parc*>(hoveredBuilding)) previewImg.setTexture(textureManager.get("park"));
        
        if (previewImg.getTexture()) {
            float scale = 60.f / previewImg.getTexture()->getSize().y;
            previewImg.setScale(scale, scale);
            previewImg.setPosition(40.f, 170.f);
            win.draw(previewImg);
        }

        sf::Text hoverInfo;
        hoverInfo.setFont(font);
        hoverInfo.setCharacterSize(14);
        hoverInfo.setFillColor(sf::Color::White);
        hoverInfo.setPosition(120.f, 165.f);
        
        std::string typeName = "Building";
        if (dynamic_cast<Maison*>(hoveredBuilding)) typeName = "House";
        else if (dynamic_cast<Usine*>(hoveredBuilding)) typeName = "Factory";
        else if (dynamic_cast<Parc*>(hoveredBuilding)) typeName = "Park";
        
        hoverInfo.setString(
            "Type: " + typeName + "\n" +
            "ID: " + std::to_string(hoveredBuilding->getId())
        );
        win.draw(hoverInfo);
    }
    
    // MODE 2: Selected building info panel (center screen, always in screen space)
    if (selectedBuilding && !isDragMode) {
        // Calculate center position (always in screen coords, unaffected by camera)
        float panelWidth = 500.f;
        float panelHeight = 600.f;
        float panelX = (1920.f - panelWidth) / 2.f;
        float panelY = (1080.f - panelHeight) / 2.f;
        
        // Dark panel background
        sf::RectangleShape panel({panelWidth, panelHeight});
        panel.setPosition(panelX, panelY);
        panel.setFillColor(sf::Color(30, 30, 30, 240));
        panel.setOutlineThickness(3);
        panel.setOutlineColor(sf::Color(200, 200, 200));
        win.draw(panel);
        
        // Building preview image (larger)
        sf::Sprite previewImg;
        if (dynamic_cast<Maison*>(selectedBuilding)) previewImg.setTexture(textureManager.get("house"));
        else if (dynamic_cast<Usine*>(selectedBuilding)) previewImg.setTexture(textureManager.get("factory"));
        else if (dynamic_cast<Parc*>(selectedBuilding)) previewImg.setTexture(textureManager.get("park"));
        
        if (previewImg.getTexture()) {
            float scale = 150.f / previewImg.getTexture()->getSize().y;
            previewImg.setScale(scale, scale);
            previewImg.setOrigin(previewImg.getTexture()->getSize().x / 2.f, previewImg.getTexture()->getSize().y / 2.f);
            previewImg.setPosition(960.f, panelY + 120.f);
            win.draw(previewImg);
        }
        
        // Close button (X) - top right of panel
        sf::RectangleShape closeBtn({35.f, 35.f});
        closeBtn.setPosition(panelX + panelWidth - 45.f, panelY + 10.f);
        closeBtn.setFillColor(sf::Color(150, 0, 0));
        win.draw(closeBtn);
        
        sf::Text closeX;
        closeX.setFont(font);
        closeX.setString("X");
        closeX.setCharacterSize(24);
        closeX.setFillColor(sf::Color::White);
        closeX.setStyle(sf::Text::Bold);
        closeX.setPosition(panelX + panelWidth - 35.f, panelY + 12.f);
        win.draw(closeX);

        // Building info
        sf::Text info;
        info.setFont(font);
        info.setCharacterSize(18);
        info.setFillColor(sf::Color::White);
        info.setPosition(panelX + 50.f, panelY + 240.f);

        std::string typeName = "Building";
        if (dynamic_cast<Maison*>(selectedBuilding)) typeName = "House";
        else if (dynamic_cast<Usine*>(selectedBuilding)) typeName = "Factory";
        else if (dynamic_cast<Parc*>(selectedBuilding)) typeName = "Park";
        
        Maison* maison = dynamic_cast<Maison*>(selectedBuilding);
        
        std::string infoStr = 
            "Type: " + typeName + "\n" +
            "ID: " + toString(selectedBuilding->getId()) + "\n" +
            "Build Cost: $" + toString(selectedBuilding->getBuildCost()) + "\n";
        
        if (maison) {
            infoStr += "Population: " + toString(maison->getHabitantsActuels()) + "\n";
        }

        info.setString(infoStr);
        win.draw(info);
        
        // Sell button at bottom center
        float sellBtnWidth = 250.f;
        float sellBtnHeight = 60.f;
        float sellBtnX = panelX + (panelWidth - sellBtnWidth) / 2.f;
        float sellBtnY = panelY + panelHeight - 80.f;
        
        // Store sell button bounds for click detection
        storedSellBtnBounds = sf::FloatRect(sellBtnX, sellBtnY, sellBtnWidth, sellBtnHeight);
        
        sf::RectangleShape sellBtn({sellBtnWidth, sellBtnHeight});
        sellBtn.setPosition(sellBtnX, sellBtnY);
        sellBtn.setFillColor(sf::Color(180, 50, 50));
        sellBtn.setOutlineThickness(2);
        sellBtn.setOutlineColor(sf::Color::White);
        win.draw(sellBtn);
        
        sf::Text sellTxt;
        sellTxt.setFont(font);
        sellTxt.setString("SELL");
        sellTxt.setCharacterSize(20);
        sellTxt.setFillColor(sf::Color::White);
        sellTxt.setStyle(sf::Text::Bold);
        sf::FloatRect sellBounds = sellTxt.getLocalBounds();
        sellTxt.setOrigin(sellBounds.left + sellBounds.width/2.0f, sellBounds.top + sellBounds.height/2.0f);
        sellTxt.setPosition(sellBtnX + sellBtnWidth/2.f, sellBtnY + sellBtnHeight/2.f);
        win.draw(sellTxt);
    }

    // UI elements (always in screen space)
    win.setView(win.getDefaultView());
    
    if (awaitingConfirmation) {
        sf::RectangleShape panel({320.f, 140.f});
        panel.setPosition(800.f, 420.f);
        panel.setFillColor(sf::Color(20,20,20,230));
        panel.setOutlineThickness(2);
        panel.setOutlineColor(sf::Color::White);
        win.draw(panel);

        sf::Text txt;
        txt.setFont(font);
        txt.setCharacterSize(18);
        txt.setFillColor(sf::Color::White);
        txt.setPosition(820.f, 440.f);
        txt.setString("Confirm construction?\nENTER = Confirm\nESC = Cancel");
        win.draw(txt);
    }

    // Delete confirmation dialog
    if (awaitingDeleteConfirm) {
        sf::RectangleShape overlay(sf::Vector2f(1920.f, 1080.f));
        overlay.setFillColor(sf::Color(0, 0, 0, 150));
        win.draw(overlay);

        sf::RectangleShape panel({400.f, 200.f});
        panel.setPosition(760.f, 440.f);
        panel.setFillColor(sf::Color(30, 30, 30, 250));
        panel.setOutlineThickness(2);
        panel.setOutlineColor(sf::Color::White);
        win.draw(panel);

        sf::Text txt;
        txt.setFont(font);
        txt.setCharacterSize(20);
        txt.setFillColor(sf::Color::White);
        txt.setPosition(780.f, 460.f);
        txt.setString("Delete building?\nRefund: 50% of cost\n\nY = Yes    N = No");
        win.draw(txt);
    }

    // Pause menu
    if (isPaused) {
        // Dark overlay
        sf::RectangleShape overlay(sf::Vector2f(1920.f, 1080.f));
        overlay.setFillColor(sf::Color(0, 0, 0, 180));
        win.draw(overlay);
        
        // Pause menu panel
        sf::RectangleShape panel({400.f, 300.f});
        panel.setPosition(760.f, 390.f);
        panel.setFillColor(sf::Color(40, 40, 40));
        panel.setOutlineThickness(3);
        panel.setOutlineColor(sf::Color::White);
        win.draw(panel);
        
        // Pause title
        sf::Text pauseTitle;
        pauseTitle.setFont(font);
        pauseTitle.setString("PAUSED");
        pauseTitle.setCharacterSize(48);
        pauseTitle.setFillColor(sf::Color::White);
        pauseTitle.setStyle(sf::Text::Bold);
        sf::FloatRect bounds = pauseTitle.getLocalBounds();
        pauseTitle.setOrigin(bounds.left + bounds.width/2.0f, bounds.top);
        pauseTitle.setPosition(960.f, 320.f);
        win.draw(pauseTitle);
        
        // Buttons
        pauseResumeButton.draw(win);
        pauseQuitButton.draw(win);
    }

    gui.draw(win);
    win.draw(hudText);
}