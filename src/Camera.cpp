#include "Camera.hpp"

Camera::Camera(float w, float h)
    : view(sf::FloatRect(0, 0, w, h)), speed(400.f)
{}

sf::View& Camera::getView() {
    return view;
}

void Camera::move(float dx, float dy) {
    view.move(dx, dy);
}

void Camera::handleMovement(float dt) {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
        view.move(0, -speed * dt);
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
        view.move(0,  speed * dt);
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
        view.move(-speed * dt, 0);
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
        view.move( speed * dt, 0);
}

void Camera::handleZoom(const sf::Event& event) {
    if (event.type == sf::Event::MouseWheelScrolled) {
        if (event.mouseWheelScroll.delta > 0)
            zoomLevel -= 0.1f;
        else
            zoomLevel += 0.1f;

        zoomLevel = std::clamp(zoomLevel, minZoom, maxZoom);
        view.setSize(1920.f * zoomLevel, 1080.f * zoomLevel);
    }
}

