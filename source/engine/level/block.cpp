#include "block.hpp"
#include "../graphics/renderer.hpp"

Block::Block(float x, float y, BlockType type, BlockContents contents)
    : m_x(x), m_y(y), m_type(type), m_contents(contents),
      m_state(BlockState::Active), m_bumpOffset(0), m_bumping(false),
      m_animFrame(0), m_lastAnimTime(0) {
}

Block::~Block() {
}

void Block::update() {
    // Animate question block
    if (m_type == BlockType::QuestionBlock && m_state == BlockState::Active) {
        u64 now = osGetTime();
        if (now - m_lastAnimTime > 150) {
            m_lastAnimTime = now;
            m_animFrame = (m_animFrame + 1) % 3;
        }
    }

    // Bump animation
    if (m_bumping) {
        m_bumpOffset -= 1.0f;
        if (m_bumpOffset <= -8.0f) {
            m_bumping = false;
        }
    } else if (m_bumpOffset < 0) {
        m_bumpOffset += 1.0f;
        if (m_bumpOffset > 0) {
            m_bumpOffset = 0;
        }
    }
}

void Block::draw(float cameraX, float cameraY) {
    if (m_state == BlockState::Destroyed) return;

    float drawX = m_x - cameraX;
    float drawY = m_y - cameraY + m_bumpOffset;

    // Cull off-screen
    if (drawX < -16 || drawX > 400 || drawY < -16 || drawY > 240) return;

    if (m_state == BlockState::Used) {
        Renderer::drawSprite("blocks", SprBlocks::BLOCKQ1_USED, drawX, drawY, 0.5f);
    } else if (m_type == BlockType::QuestionBlock) {
        Renderer::drawSprite("blocks", SprBlocks::BLOCKQ1_0 + m_animFrame, drawX, drawY, 0.5f);
    } else if (m_type == BlockType::Brick) {
        Renderer::drawSprite("bricks", SprBricks::BRICKRED, drawX, drawY, 0.5f);
    }
}

void Block::hit() {
    if (m_state != BlockState::Active) return;

    m_bumping = true;
    m_bumpOffset = 0;

    if (m_type == BlockType::QuestionBlock) {
        m_state = BlockState::Used;
        // TODO: spawn item based on m_contents
    } else if (m_type == BlockType::Brick) {
        // TODO: if mario is big, destroy brick
        // TODO: if brick has contents, spawn item
    }
}
