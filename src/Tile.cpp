#include "Tile.hpp"
#include <cassert>


using namespace std;

Tile::Tile()
    : type(TileType::GRASS), occupied(false), useMiniGrid(false)
{
    miniType.fill(TileType::GRASS);
    miniOccupied.fill(false);
}

Tile::Tile(TileType tileType, const sf::Texture& texture, const sf::IntRect& texRect)
    : type(tileType), occupied(false), useMiniGrid(false)
{
    baseSprite.setTexture(texture);
    baseSprite.setTextureRect(texRect);

    // Set origin so position represents bottom-center of the tile:
    // tileWidth/2, tileHeight  -> (128/2, 64) = (64, 64)
    baseSprite.setOrigin(64.f, 64.f);

    miniType.fill(TileType::GRASS);
    miniOccupied.fill(false);

    // initialize mini sprites with correct origin (miniWidth/2, miniHeight)
    for (int i = 0; i < 4; ++i) {
        miniSprite[i].setOrigin(32.f, 32.f); // (64/2, 32)
    }
}

void Tile::setType(TileType t) { type = t; }
TileType Tile::getType() const { return type; }

void Tile::setOccupied(bool occ) { occupied = occ; }
bool Tile::isOccupied() const { return occupied; }

sf::Sprite& Tile::getBaseSprite() {
    return baseSprite;
}

void Tile::setBaseTextureRect(const sf::IntRect& rect) {
    baseSprite.setTextureRect(rect);
}

void Tile::enableMiniGrid(bool enable) {
    useMiniGrid = enable;
}

bool Tile::isMiniGridEnabled() const {
    return useMiniGrid;
}

void Tile::setMiniTileTexture(int index, const sf::Texture& tex, const sf::IntRect& rect) {
    if (index < 0 || index >= 4) return;
    miniSprite[index].setTexture(tex);
    miniSprite[index].setTextureRect(rect);
    // Ensure origin is correct in case texture changes
    miniSprite[index].setOrigin(32.f, 32.f);
    miniOccupied[index] = true;
}

void Tile::setMiniTileType(int index, TileType t) {
    if (index < 0 || index >= 4) return;
    miniType[index] = t;
}

TileType Tile::getMiniTileType(int index) const {
    if (index < 0 || index >= 4) return TileType::GRASS;
    return miniType[index];
}

void Tile::setMiniTileOccupied(int index, bool occ) {
    if (index < 0 || index >= 4) return;
    miniOccupied[index] = occ;
}

bool Tile::miniTileIsOccupied(int index) const {
    if (index < 0 || index >= 4) return false;
    return miniOccupied[index];
}

sf::Sprite& Tile::getMiniSprite(int index) {
    assert(index >= 0 && index < 4);
    return miniSprite[index];
}

void Tile::setBaseTexture(const sf::Texture& tex) {
    baseSprite.setTexture(tex);
}
