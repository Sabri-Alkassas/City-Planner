#pragma once
#include <map>
#include <string>
#include <SFML/Graphics.hpp>

class TextureManager {
private:
    std::map<std::string, sf::Texture> textures;

public:
    void load(const std::string& name, const std::string& filepath);
    sf::Texture& get(const std::string& name);
};
