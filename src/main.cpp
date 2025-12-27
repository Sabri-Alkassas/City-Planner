#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>

#ifdef _WIN32
#include <windows.h>
#endif

#include "GameState_Play.hpp"
#include "StateManager.hpp"

// ----------------------------------------------------
// Utility: Check if file exists
// ----------------------------------------------------
static bool fileExists(const std::string &path) {
    std::ifstream f(path.c_str());
    return f.good();
}

// ----------------------------------------------------
// Utility: Locate resource in /resources
// ----------------------------------------------------
static std::string findResource(const std::string &name) {
#ifdef _WIN32
    char buf[MAX_PATH];
    if (GetModuleFileNameA(NULL, buf, MAX_PATH)) {
        std::string exe(buf);
        auto pos = exe.find_last_of("\\/");
        if (pos != std::string::npos) exe = exe.substr(0, pos);

        // Check /resources near EXE
        std::string candidate = exe + "\\resources\\" + name;
        if (fileExists(candidate)) return candidate;

        // Try parent folder
        std::string parent = exe.substr(0, exe.find_last_of("\\/"));
        std::string cand2 = parent + "\\resources\\" + name;
        if (fileExists(cand2)) return cand2;
    }

    // Try working directory
    char cwd[MAX_PATH];
    if (GetCurrentDirectoryA(MAX_PATH, cwd)) {
        std::string cand3 = std::string(cwd) + "\\resources\\" + name;
        if (fileExists(cand3)) return cand3;
    }
#else
    // Linux / Mac equivalent
    char cwdbuf[1024];
    if (getcwd(cwdbuf, sizeof(cwdbuf)) != nullptr) {
        std::string cand = std::string(cwdbuf) + "/resources/" + name;
        if (fileExists(cand)) return cand;
    }
#endif

    // fallback
    return std::string("resources/") + name;
}

// ----------------------------------------------------
// MAIN
// ----------------------------------------------------
int main() {
    const unsigned int WIN_W = 1920;
    const unsigned int WIN_H = 1080;

    sf::RenderWindow window(sf::VideoMode(WIN_W, WIN_H), "CityPlanner - Isometric");
    window.setVerticalSyncEnabled(true);
    window.setFramerateLimit(60);

    // Force-load font (UI depends on it)
    sf::Font debugFont;
    std::string fontpath = findResource("arial.ttf");

    if (!debugFont.loadFromFile(fontpath)) {
        std::cerr << "Warning: couldn't load font '" << fontpath << "'\n";
    } else {
        std::cout << "Loaded font: " << fontpath << "\n";
    }

    // State system
    StateManager stateManager;

    // Push the initial Play state onto the stack
    stateManager.push(std::make_unique<GameState_Play>(&stateManager, &window));

sf::Clock clock;
bool running = true;

while (running && window.isOpen()) {

    // ------------------------------
    // EVENT HANDLING
    // ------------------------------
    sf::Event event;
    while (window.pollEvent(event)) {

        if (event.type == sf::Event::Closed) {
            window.close();
            running = false;
        }

        // ALWAYS re-fetch current state
        if (GameState* state = stateManager.current()) {
            state->handleInput(event);
        }
    }

    // ------------------------------
    // UPDATE
    // ------------------------------
    float dt = clock.restart().asSeconds();
    if (dt > 0.5f) dt = 0.5f;

    if (GameState* state = stateManager.current()) {
        state->update(dt);
    }

    // ------------------------------
    // RENDER
    // ------------------------------
    window.clear(sf::Color::Black);

    if (GameState* state = stateManager.current()) {
        state->render(window);
    }

    window.display();
}


    return 0;
}