#pragma once

#include "tile.hpp"
#include <vector>

class TileMap {
public:
    TileMap();
    ~TileMap();

    void setSize(int width, int height);
    void setTile(int x, int y, TileType type);
    Tile* getTile(int x, int y);

    void draw(float cameraX, float cameraY);

    int getWidth() const;
    int getHeight() const;

    static const int TILE_SIZE = 16;

private:
    std::vector<std::vector<Tile>> m_tiles;
    int m_width;
    int m_height;

    int getSpriteIndex(TileType type);
    const char* getSheetName(TileType type);
};
