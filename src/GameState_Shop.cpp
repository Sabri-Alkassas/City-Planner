#include "GameState_Shop.hpp"
#include "StateManager.hpp"
#include "GameState_Play.hpp"
#include <iostream>
#include <sstream>
#include <iomanip>

// Custom toString
template<typename T>
std::string toString(T value) {
    std::ostringstream oss;
    oss << value;
    return oss.str();
}

GameState_Shop::GameState_Shop(StateManager* stateManager, sf::RenderWindow* win, Ville* v, GameState_Play* play)
    : GameState(stateManager), sm(stateManager), window(win), ville(v), playState(play), shouldClose(false)
{
    if(!font.loadFromFile("resources/arial.ttf"))
        std::cerr << "Missing font\n";
    
    // Load building textures
    if(!houseTexture.loadFromFile("resources/house.png"))
        std::cerr << "House texture missing\n";
    if(!factoryTexture.loadFromFile("resources/factory.png"))
        std::cerr << "Factory texture missing\n";
    if(!parkTexture.loadFromFile("resources/park.png"))
        std::cerr << "Park texture missing\n";

    // Title
    titleText.setFont(font);
    titleText.setString("BUILDING SHOP");
    titleText.setCharacterSize(48);
    titleText.setFillColor(sf::Color::White);
    titleText.setStyle(sf::Text::Bold);
    
    // Center the title
    sf::FloatRect titleBounds = titleText.getLocalBounds();
    titleText.setOrigin(titleBounds.left + titleBounds.width/2.0f, titleBounds.top);
    titleText.setPosition(960.f, 80.f);

    // Budget display
    budgetText.setFont(font);
    budgetText.setCharacterSize(32);
    budgetText.setFillColor(sf::Color(255, 215, 0)); // Gold color
    budgetText.setStyle(sf::Text::Bold);
    updateBudgetText();
    
    // Center budget text
    sf::FloatRect budgetBounds = budgetText.getLocalBounds();
    budgetText.setOrigin(budgetBounds.left + budgetBounds.width/2.0f, budgetBounds.top);
    budgetText.setPosition(960.f, 150.f);

    // Shop items with colors
    struct BuildingData {
        std::string name;
        int cost;
        BuildMode mode;
        std::string description;
        sf::Color color;
    };
    
    std::vector<BuildingData> shopItems = {
        {"HOUSE", 200, BuildMode::HOUSE, 
         "Residential building\nProvides housing\nIncreases population", 
         sf::Color(147, 51, 234)},  // Purple
        
        {"FACTORY", 500, BuildMode::FACTORY, 
         "Industrial building\nProduces goods\nProvides jobs", 
         sf::Color(234, 88, 12)},   // Orange
        
        {"PARK", 300, BuildMode::PARK, 
         "Recreational area\nBoosts satisfaction\nImproves city appeal", 
         sf::Color(34, 197, 94)}    // Green
    };

    float startX = 320.f;
    float startY = 280.f;
    float cardWidth = 320.f;
    float cardHeight = 480.f;  // INCREASED from 400 to 480
    float spacing = 60.f;
    
    for (size_t i = 0; i < shopItems.size(); ++i) {
        auto& item = shopItems[i];
        float xPos = startX + i * (cardWidth + spacing);
        
        // Store card color
        cardColors.push_back(item.color);
        
        // Building name text
        sf::Text nameText;
        nameText.setFont(font);
        nameText.setString(item.name);
        nameText.setCharacterSize(28);
        nameText.setFillColor(sf::Color::White);
        nameText.setStyle(sf::Text::Bold);
        sf::FloatRect nameBounds = nameText.getLocalBounds();
        nameText.setOrigin(nameBounds.left + nameBounds.width/2.0f, nameBounds.top);
        nameText.setPosition(xPos + cardWidth/2.0f, startY + 20.f);
        buildingNames.push_back(nameText);
        
        // Description text - repositioned for new card height
        sf::Text desc;
        desc.setFont(font);
        desc.setString(item.description);
        desc.setCharacterSize(16);
        desc.setFillColor(sf::Color(220, 220, 220));
        desc.setPosition(xPos + 20.f, startY + 240.f);  // MOVED DOWN
        descriptions.push_back(desc);
        
        // Cost text - repositioned for new card height
        sf::Text costText;
        costText.setFont(font);
        std::stringstream ss;
        ss << "$" << item.cost;
        costText.setString(ss.str());
        costText.setCharacterSize(36);
        costText.setFillColor(sf::Color(255, 215, 0));
        costText.setStyle(sf::Text::Bold);
        sf::FloatRect costBounds = costText.getLocalBounds();
        costText.setOrigin(costBounds.left + costBounds.width/2.0f, costBounds.top + costBounds.height/2.0f);
        costText.setPosition(xPos + cardWidth/2.0f, startY + 410.f);  // Centered in button
        costTexts.push_back(costText);
        
        // Copy item values to avoid reference issues
        std::string itemName = item.name;
        int itemCost = item.cost;
        BuildMode itemMode = item.mode;
        
        // Create invisible button (we'll draw custom cards)
        buttons.push_back(std::make_unique<Button>(
            sf::Vector2f(cardWidth, cardHeight), font, "",
            [this, itemName, itemCost, itemMode]() {
                if(!ville) return;
                
                int currentBudget = ville->getBudget();
                
                if(currentBudget >= itemCost){
                    // FIXED: Only deduct once in the shop
                    ville->setBudget(currentBudget - itemCost);
                    
                    if(playState) {
                        playState->buildMode = itemMode;
                        shouldClose = true;
                    }
                }
            }
        ));
        buttons.back()->setPosition(xPos, startY);
        
        // Store card position for rendering
        cardPositions.push_back(sf::Vector2f(xPos, startY));
    }

    // Close button (bottom center)
    closeButton = std::make_unique<Button>(
        sf::Vector2f(200.f, 60.f), font, "BACK",
        [this]() {
            sm->pop();
        }
    );
    closeButton->setPosition(860.f, 830.f);
}

void GameState_Shop::updateBudgetText() {
    std::stringstream ss;
    ss << "Budget: $" << toString(ville->getBudget());
    budgetText.setString(ss.str());
    
    // Re-center after text change
    sf::FloatRect bounds = budgetText.getLocalBounds();
    budgetText.setOrigin(bounds.left + bounds.width/2.0f, bounds.top);
}

void GameState_Shop::handleInput(sf::Event& event) {
    // Handle building cards
    for(auto& btn : buttons)
        btn->handleEvent(event, *window);
    
    // Handle close button
    if(closeButton)
        closeButton->handleEvent(event, *window);

    if(event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape){
        sm->pop();
    }
}

void GameState_Shop::update(float dt) {
    for(auto& btn : buttons)
        btn->update(dt);
    
    if(closeButton)
        closeButton->update(dt);
    
    updateBudgetText();
    
    // Check if we should close the shop after button click completes
    if(shouldClose) {
        sm->pop();
    }
}

void GameState_Shop::render(sf::RenderWindow& win) {
    // Dark overlay background
    sf::RectangleShape overlay(sf::Vector2f(win.getSize()));
    overlay.setFillColor(sf::Color(0, 0, 0, 220));
    win.draw(overlay);
    
    // Draw title
    win.draw(titleText);
    win.draw(budgetText);
    
    // Draw building cards
    for(size_t i = 0; i < cardPositions.size(); ++i) {
        float x = cardPositions[i].x;
        float y = cardPositions[i].y;
        float cardHeight = 480.f;  // Taller card
        
        // Main card background
        sf::RectangleShape card({320.f, cardHeight});
        card.setPosition(x, y);
        card.setFillColor(sf::Color(30, 30, 40));
        card.setOutlineThickness(3);
        card.setOutlineColor(cardColors[i]);
        win.draw(card);
        
        // Colored header bar
        sf::RectangleShape header({320.f, 70.f});
        header.setPosition(x, y);
        header.setFillColor(cardColors[i]);
        win.draw(header);
        
        // Building image in center
        sf::Sprite buildingImg;
        if (i == 0) buildingImg.setTexture(houseTexture);
        else if (i == 1) buildingImg.setTexture(factoryTexture);
        else if (i == 2) buildingImg.setTexture(parkTexture);
        
        if (buildingImg.getTexture()) {
            float scale = 100.f / buildingImg.getTexture()->getSize().y;
            buildingImg.setScale(scale, scale);
            buildingImg.setOrigin(buildingImg.getTexture()->getSize().x / 2.f, buildingImg.getTexture()->getSize().y / 2.f);
            buildingImg.setPosition(x + 160.f, y + 140.f);
            win.draw(buildingImg);
        }
        
        // Cost button background at bottom
        sf::RectangleShape costBg({200.f, 60.f});
        costBg.setPosition(x + 60.f, y + cardHeight - 80.f);
        costBg.setFillColor(sf::Color(20, 20, 25));
        costBg.setOutlineThickness(2);
        costBg.setOutlineColor(sf::Color(255, 215, 0));
        win.draw(costBg);
    }
    
    // Draw text elements
    for(auto& name : buildingNames)
        win.draw(name);
    
    for(auto& desc : descriptions)
        win.draw(desc);
    
    for(auto& cost : costTexts)
        win.draw(cost);
    
    // Draw close button
    if(closeButton)
        closeButton->draw(win);
}