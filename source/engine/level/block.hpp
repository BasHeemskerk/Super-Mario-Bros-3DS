#pragma once

#include <3ds.h>

#include "../graphics/sprite_indices.hpp"

enum class BlockType {
    Brick,
    QuestionBlock
};

enum class BlockContents {
    Empty,
    Coin,
    Mushroom,
    FireFlower,
    Star,
    OneUp
};

enum class BlockState {
    Active,
    Used,
    Destroyed
};

class Block {
public:
    Block(float x, float y, BlockType type, BlockContents contents = BlockContents::Coin);
    ~Block();

    void update();
    void draw(float cameraX, float cameraY);
    void hit();

    float getX() const { return m_x; }
    float getY() const { return m_y; }
    float getWidth() const { return 16.0f; }
    float getHeight() const { return 16.0f; }
    
    BlockState getState() const { return m_state; }
    BlockType getType() const { return m_type; }
    BlockContents getContents() const { return m_contents; }
    
    bool isSolid() const { return m_state != BlockState::Destroyed; }

private:
    float m_x, m_y;
    BlockType m_type;
    BlockContents m_contents;
    BlockState m_state;

    float m_bumpOffset;
    bool m_bumping;
    int m_animFrame;
    u64 m_lastAnimTime;
};
