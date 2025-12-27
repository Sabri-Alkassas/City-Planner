#pragma once
#include <SFML/Graphics.hpp>

class Camera {
private:
    sf::View view;
    float speed;
    float zoomLevel = 1.f;
    const float minZoom = 0.5f;
    const float maxZoom = 2.0f;


public:
    Camera(float w, float h);

    sf::View& getView();

    void move(float dx, float dy);
    void handleMovement(float dt);
    void handleZoom(const sf::Event& event);
};
