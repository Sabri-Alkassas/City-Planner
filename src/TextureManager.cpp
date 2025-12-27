#include "TextureManager.hpp"
#include <iostream>

void TextureManager::load(const std::string& name, const std::string& filepath) {
    sf::Texture texture;
    if (!texture.loadFromFile(filepath)) {
        std::cerr << "ERROR: Failed to load texture: " << filepath << std::endl;
    }
    textures[name] = std::move(texture);
}

sf::Texture& TextureManager::get(const std::string& name) {
    return textures.at(name);
}
