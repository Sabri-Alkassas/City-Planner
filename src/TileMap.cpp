#include "TileMap.hpp"
#include <algorithm>
#include <cassert>
#include <vector>
#include <tuple>
#include <cmath>        // <-- for floor, ceil
#include <SFML/Graphics.hpp>

using namespace std;

TileMap::TileMap(int w, int h)
    : width(w), height(h)
{
    grid.resize(height, std::vector<Tile>(width));
}

// Convert main tile coords (x,y) to screen coords (isometric)
sf::Vector2f TileMap::mainToScreen(int x, int y) const {
    float isoX = (x - y) * (tileWidth  * 0.5f);
    float isoY = (x + y) * (tileHeight * 0.5f);
    return { isoX, isoY };
}

// Convert sub-grid coords (sx,sy) to screen coords (isometric)
sf::Vector2f TileMap::subToScreen(int sx, int sy) const {
    float isoX = (sx - sy) * (subWidth  * 0.5f);
    float isoY = (sx + sy) * (subHeight * 0.5f);
    return { isoX, isoY };
}

void TileMap::load(TextureManager& textures) {
    sf::Texture& tileset = textures.get("tiles");

    grassRect = sf::IntRect(0, 0, tileWidth, tileHeight);
    roadRect  = sf::IntRect(tileWidth, 0, tileWidth, tileHeight);
    waterRect = sf::IntRect(tileWidth * 2, 0, tileWidth, tileHeight);

    // Mini tiles (sub grid)
    miniGrassRect = sf::IntRect(0, tileHeight, subWidth, subHeight);
    miniRoadRect  = sf::IntRect(subWidth, tileHeight, subWidth, subHeight);
    miniWaterRect = sf::IntRect(subWidth * 2, tileHeight, subWidth, subHeight);

    // Initialize base tiles
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {

            grid[y][x] = Tile(TileType::GRASS, tileset, grassRect);

            grid[y][x].getBaseSprite().setOrigin(tileWidth / 2.f, tileHeight);

            grid[y][x].setBaseTexture(tileset);

            sf::Vector2f pos = mainToScreen(x, y);
            grid[y][x].getBaseSprite().setPosition(pos);
        }
    }

    // Example road line
    int mid = height / 2;
    for (int x = 0; x < width; ++x) {
        grid[mid][x].setType(TileType::ROAD);
        grid[mid][x].setBaseTexture(tileset);
        grid[mid][x].setBaseTextureRect(roadRect);
    }
}

Tile& TileMap::get(int x, int y) {
    assert(x >= 0 && x < width && y >= 0 && y < height);
    return grid[y][x];
}

void TileMap::setTileType(int x, int y, TileType t) {
    if (x < 0 || y < 0 || x >= width || y >= height) return;

    grid[y][x].setType(t);

    if (t == TileType::GRASS)            grid[y][x].setBaseTextureRect(grassRect);
    else if (t == TileType::ROAD)        grid[y][x].setBaseTextureRect(roadRect);
    else                                 grid[y][x].setBaseTextureRect(waterRect);
}

void TileMap::enableMiniGrid(int x, int y, bool enable) {
    if (x < 0 || y < 0 || x >= width || y >= height) return;
    grid[y][x].enableMiniGrid(enable);
}

void TileMap::setMiniTile(int x, int y, int index, TileType t,
                          const sf::Texture& tex, const sf::IntRect& rect)
{
    if (x < 0 || y < 0 || x >= width || y >= height) return;
    if (index < 0 || index >= 4) return;

    grid[y][x].enableMiniGrid(true);
    grid[y][x].setMiniTileType(index, t);
    grid[y][x].setMiniTileTexture(index, tex, rect);
    grid[y][x].setMiniTileOccupied(index, true);
}

void TileMap::draw(sf::RenderWindow& window) {
    std::vector<std::pair<float, const sf::Sprite*>> drawList;
    drawList.reserve(width * height * 4);

    // View rectangle
    sf::View v = window.getView();
    sf::FloatRect viewRect(v.getCenter() - v.getSize() * 0.5f, v.getSize());

    // Convert view to tile coordinates (safe coarse culling)
    int minX = std::max(0, (int)std::floor(viewRect.left / (float)tileWidth) - 4);
    int minY = std::max(0, (int)std::floor(viewRect.top  / (float)tileHeight) - 4);
    int maxX = std::min(width  - 1, (int)std::ceil((viewRect.left + viewRect.width)  / (float)tileWidth)  + 4);
    int maxY = std::min(height - 1, (int)std::ceil((viewRect.top  + viewRect.height) / (float)tileHeight) + 4);

    // Iterate full grid (safe)
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {

            sf::Vector2f p = mainToScreen(x, y);
            const sf::Sprite& base = grid[y][x].getBaseSprite();

            float depth = p.y;
            drawList.emplace_back(depth, &base);

            // Mini tiles
            if (grid[y][x].isMiniGridEnabled()) {
                static const int mapping[4][2] = {
                    {0,0}, {1,0},
                    {0,1}, {1,1}
                };

                for (int i = 0; i < 4; ++i) {
                    if (!grid[y][x].miniTileIsOccupied(i)) continue;

                    int sx = x * 2 + mapping[i][0];
                    int sy = y * 2 + mapping[i][1];

                    sf::Vector2f miniPos = subToScreen(sx, sy);

                    const sf::Sprite& spr = grid[y][x].getMiniSprite(i);
                    sf::Sprite* mod = const_cast<sf::Sprite*>(&spr);
                    mod->setPosition(miniPos);

                    float d = miniPos.y;
                    drawList.emplace_back(d, &spr);
                }
            }
        }
    }

    // Sort by depth
    std::sort(drawList.begin(), drawList.end(),
              [](const auto& a, const auto& b) { return a.first < b.first; });

    for (auto& e : drawList)
        window.draw(*e.second);
}
