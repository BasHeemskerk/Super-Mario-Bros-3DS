#include "tilemap.hpp"
#include "../graphics/renderer.hpp"

TileMap::TileMap() : m_width(0), m_height(0) {
}

TileMap::~TileMap() {
}

void TileMap::setSize(int width, int height) {
    m_width = width;
    m_height = height;

    m_tiles.resize(height);
    for (int y = 0; y < height; y++) {
        m_tiles[y].resize(width);
        for (int x = 0; x < width; x++) {
            m_tiles[y][x].type = TileType::Empty;
            m_tiles[y][x].solid = false;
            m_tiles[y][x].visible = false;
        }
    }
}

void TileMap::setTile(int x, int y, TileType type) {
    if (x < 0 || x >= m_width || y < 0 || y >= m_height) return;

    m_tiles[y][x].type = type;
    m_tiles[y][x].solid = (type != TileType::Empty);
    m_tiles[y][x].visible = (type != TileType::Empty);
}

Tile* TileMap::getTile(int x, int y) {
    if (x < 0 || x >= m_width || y < 0 || y >= m_height) return nullptr;
    return &m_tiles[y][x];
}

const char* TileMap::getSheetName(TileType type) {
    switch (type) {
        case TileType::Ground:
            return "ground";
        case TileType::Brick:
            return "bricks";
        case TileType::BlockQ:
        case TileType::BlockQ_Used:
            return "blocks";
        case TileType::PipeTopLeft:
        case TileType::PipeTopRight:
        case TileType::PipeBodyLeft:
        case TileType::PipeBodyRight:
            return "pipes";
        default:
            return nullptr;
    }
}

int TileMap::getSpriteIndex(TileType type) {
    switch (type) {
        case TileType::Ground:       return 7;
        case TileType::Brick:        return 2;
        case TileType::BlockQ:       return 0;
        case TileType::BlockQ_Used:  return 3;
        case TileType::PipeTopLeft:  return 0;
        case TileType::PipeTopRight: return 1;
        case TileType::PipeBodyLeft: return 2;
        case TileType::PipeBodyRight:return 3;
        default:                     return 0;
    }
}

void TileMap::draw(float cameraX, float cameraY) {
    int startX = (int)(cameraX / TILE_SIZE);
    int startY = (int)(cameraY / TILE_SIZE);
    int endX = startX + (400 / TILE_SIZE) + 2;
    int endY = startY + (240 / TILE_SIZE) + 2;

    if (startX < 0) startX = 0;
    if (startY < 0) startY = 0;
    if (endX > m_width) endX = m_width;
    if (endY > m_height) endY = m_height;

    for (int y = startY; y < endY; y++) {
        for (int x = startX; x < endX; x++) {
            Tile* tile = &m_tiles[y][x];
            if (tile->visible) {
                float drawX = x * TILE_SIZE - cameraX;
                float drawY = y * TILE_SIZE - cameraY;

                const char* sheet = getSheetName(tile->type);
                if (sheet) {
                    int index = getSpriteIndex(tile->type);
                    Renderer::drawSprite(sheet, index, drawX, drawY, 0.5f);
                } else {
                    Renderer::drawRect(drawX, drawY, TILE_SIZE, TILE_SIZE, 255, 0, 255);
                }
            }
        }
    }
}

int TileMap::getWidth() const {
    return m_width;
}

int TileMap::getHeight() const {
    return m_height;
}
