#pragma once
#include <vector>
#include <SFML/Graphics.hpp>
#include "Tile.hpp"
#include "TextureManager.hpp"

class TileMap {
private:
    int width;
    int height;

    // main tile sizes (Option B)
    const int tileWidth  = 128;
    const int tileHeight = 64;

    // sub-tile sizes (mini tiles)
    const int subWidth  = 64;
    const int subHeight = 32;

    std::vector<std::vector<Tile>> grid;

    // tileset rects for base tiles (assumed tiled horizontally)
    sf::IntRect grassRect;
    sf::IntRect roadRect;
    sf::IntRect waterRect;

    // mini tiles rects (Assume same tileset or other texture; user can pass proper rects)
    sf::IntRect miniGrassRect;
    sf::IntRect miniRoadRect;
    sf::IntRect miniWaterRect;

    // helper projection functions
    sf::Vector2f mainToScreen(int x, int y) const;
    sf::Vector2f subToScreen(int sx, int sy) const;

public:
    TileMap(int w = 50, int h = 50);

    void load(TextureManager& textures); // initialize tiles with textures

    Tile& get(int x, int y);
    void setTileType(int x, int y, TileType t);

    // mini API
    void enableMiniGrid(int x, int y, bool enable);
    void setMiniTile(int x, int y, int index, TileType t, const sf::Texture& tex, const sf::IntRect& rect);

    void draw(sf::RenderWindow& window);

    int getWidth() const { return width; }
    int getHeight() const { return height; }
};
