#include "smb.hpp"
#include "../engine/graphics/renderer.hpp"
#include "../engine/graphics/assets.hpp"

SMB::SMB() {
    romfsInit();
    Renderer::init();
    Assets::init();

    m_quit = false;
    m_keysHeld = 0;
    m_keysDown = 0;
    m_cameraX = 0;

    loadTestLevel();
}

SMB::~SMB() {
    for (auto* block : m_blocks) {
        delete block;
    }
    m_blocks.clear();

    Assets::shutdown();
    Renderer::shutdown();
    romfsExit();
}

void SMB::loadTestLevel() {
    m_tilemap.setSize(50, 15);

    // Ground
    for (int x = 0; x < 50; x++) {
        m_tilemap.setTile(x, 13, TileType::Ground);
        m_tilemap.setTile(x, 14, TileType::Ground);
    }

    // Bricks
    for (int x = 10; x < 15; x++) {
        m_tilemap.setTile(x, 9, TileType::Brick);
    }

    // Question blocks as interactive Block objects
    m_blocks.push_back(new Block(8 * 16, 9 * 16, BlockType::QuestionBlock, BlockContents::Coin));
    m_blocks.push_back(new Block(12 * 16, 5 * 16, BlockType::QuestionBlock, BlockContents::Mushroom));
    m_blocks.push_back(new Block(20 * 16, 9 * 16, BlockType::QuestionBlock, BlockContents::Coin));
}

void SMB::mainLoop() {
    while (aptMainLoop() && !m_quit) {
        input();
        update();
        draw();
    }
}

void SMB::input() {
    hidScanInput();
    m_keysHeld = hidKeysHeld();
    m_keysDown = hidKeysDown();

    if (m_keysDown & KEY_START) {
        m_quit = true;
    }
}

void SMB::update() {
    // Camera scroll
    if (m_keysHeld & KEY_LEFT) {
        m_cameraX -= 2;
        if (m_cameraX < 0) m_cameraX = 0;
    }
    if (m_keysHeld & KEY_RIGHT) {
        m_cameraX += 2;
    }

    // Update blocks
    for (auto* block : m_blocks) {
        block->update();
    }

    // Test: hit block with A button
    if (m_keysDown & KEY_A) {
        for (auto* block : m_blocks) {
            block->hit();
        }
    }
}

void SMB::draw() {
    Renderer::beginFrame();

    Renderer::targetTop();
    Renderer::clear(92, 148, 252);
    
    m_tilemap.draw(m_cameraX, 0);
    
    for (auto* block : m_blocks) {
        block->draw(m_cameraX, 0);
    }

    Renderer::targetBottom();
    Renderer::clear(0, 0, 0);

    Renderer::endFrame();
}
