#include "assets.hpp"

std::unordered_map<std::string, C2D_SpriteSheet> Assets::s_sheets;

void Assets::init() {
    loadSheet("ground",  "romfs:/gfx/ground/ground.t3x");
    loadSheet("bricks",  "romfs:/gfx/bricks/bricks.t3x");
    loadSheet("blocks",  "romfs:/gfx/blocks/blocks.t3x");
    loadSheet("pipes",   "romfs:/gfx/pipes/pipes.t3x");
    loadSheet("mario",   "romfs:/gfx/mario/mario.t3x");
    loadSheet("enemies", "romfs:/gfx/enemies/enemies.t3x");
    loadSheet("items",   "romfs:/gfx/items/items.t3x");
    loadSheet("scenery", "romfs:/gfx/scenery/scenery.t3x");
    loadSheet("ui",      "romfs:/gfx/ui/ui.t3x");
    loadSheet("castle",  "romfs:/gfx/castle/castle.t3x");
    loadSheet("misc",    "romfs:/gfx/misc/misc.t3x");
}

void Assets::shutdown() {
    for (auto& pair : s_sheets) {
        if (pair.second) {
            C2D_SpriteSheetFree(pair.second);
        }
    }
    s_sheets.clear();
}

bool Assets::loadSheet(const std::string& name, const std::string& path) {
    C2D_SpriteSheet sheet = C2D_SpriteSheetLoad(path.c_str());
    if (sheet) {
        s_sheets[name] = sheet;
        return true;
    }
    return false;
}

C2D_Image Assets::getImage(const std::string& sheet, int index) {
    auto it = s_sheets.find(sheet);
    if (it != s_sheets.end() && it->second) {
        return C2D_SpriteSheetGetImage(it->second, index);
    }
    // Return empty image if not found
    C2D_Image empty = {};
    return empty;
}

C2D_SpriteSheet Assets::getSheet(const std::string& name) {
    auto it = s_sheets.find(name);
    if (it != s_sheets.end()) {
        return it->second;
    }
    return nullptr;
}

bool Assets::hasSheet(const std::string& name) {
    return s_sheets.find(name) != s_sheets.end() && s_sheets[name] != nullptr;
}
