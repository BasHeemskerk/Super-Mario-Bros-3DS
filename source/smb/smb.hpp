#pragma once

#include <3ds.h>
#include "../engine/level/tilemap.hpp"
#include "../engine/level/block.hpp"
#include <vector>

class SMB {
public:
    SMB();
    ~SMB();

    void mainLoop();

private:
    void input();
    void update();
    void draw();

    void loadTestLevel();

    TileMap m_tilemap;
    std::vector<Block*> m_blocks;
    
    float m_cameraX;
    bool m_quit;

    u32 m_keysHeld;
    u32 m_keysDown;
};
