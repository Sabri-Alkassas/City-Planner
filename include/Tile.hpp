#pragma once
#include <SFML/Graphics.hpp>
#include <array>

enum class TileType {
    GRASS = 0,
    ROAD  = 1,
    WATER = 2
};

class Tile {
private:
    TileType type;
    bool occupied;

    // Main tile (128x64)
    sf::Sprite baseSprite;

    // Mini-grid support (4 mini tiles, 64x32 each)
    bool useMiniGrid = false;
    std::array<sf::Sprite, 4> miniSprite;
    std::array<TileType, 4> miniType;
    std::array<bool, 4> miniOccupied;

public:
    Tile();
    Tile(TileType tileType, const sf::Texture& texture, const sf::IntRect& texRect);

    // type/occupied
    void setType(TileType t);
    TileType getType() const;

    void setOccupied(bool occ);
    bool isOccupied() const;

    // Base sprite access
    sf::Sprite& getBaseSprite();
    void setBaseTextureRect(const sf::IntRect& rect);

    // Mini-grid API
    void enableMiniGrid(bool enable);
    bool isMiniGridEnabled() const;

    // mini tiles operate index 0..3 (TL, TR, BL, BR)
    void setMiniTileTexture(int index, const sf::Texture& tex, const sf::IntRect& rect);
    void setMiniTileType(int index, TileType t);
    TileType getMiniTileType(int index) const;
    void setMiniTileOccupied(int index, bool occ);
    bool miniTileIsOccupied(int index) const;
    sf::Sprite& getMiniSprite(int index);

    // Utility: set texture for base sprite (keeps texture ownership outside)
    void setBaseTexture(const sf::Texture& tex);
};
