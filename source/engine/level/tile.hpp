#pragma once

enum class TileType {
    Empty = 0,
    Ground,
    Brick,
    BlockQ,
    BlockQ_Used,
    PipeTopLeft,
    PipeTopRight,
    PipeBodyLeft,
    PipeBodyRight,
};

struct Tile {
    TileType type;
    bool solid;
    bool visible;
};
