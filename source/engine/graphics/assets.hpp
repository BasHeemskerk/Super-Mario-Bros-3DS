#pragma once

#include <citro2d.h>
#include <string>
#include <unordered_map>

class Assets {
public:
    static void init();
    static void shutdown();

    static C2D_Image getImage(const std::string& sheet, int index);
    static C2D_SpriteSheet getSheet(const std::string& name);
    static bool hasSheet(const std::string& name);

private:
    static std::unordered_map<std::string, C2D_SpriteSheet> s_sheets;
    static bool loadSheet(const std::string& name, const std::string& path);
};
