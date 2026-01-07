#pragma once

#include <citro2d.h>
#include <citro3d.h>
#include <string>

class Renderer {
public:
    static void init();
    static void shutdown();

    static void beginFrame();
    static void endFrame();

    static void targetTop();
    static void targetBottom();

    static void clear(u8 r, u8 g, u8 b);

    // Sprite drawing
    static void drawSprite(const std::string& sheet, int index, float x, float y, float scale = 1.0f);
    static void drawSprite(const std::string& sheet, int index, float x, float y, float scaleX, float scaleY);
    static void drawSpriteFlip(const std::string& sheet, int index, float x, float y, float scale, bool flipH, bool flipV = false);

    // Primitive drawing
    static void drawRect(float x, float y, float w, float h, u8 r, u8 g, u8 b, u8 a = 255);
    static void drawRectOutline(float x, float y, float w, float h, u8 r, u8 g, u8 b, u8 a = 255);

private:
    static C3D_RenderTarget* s_topTarget;
    static C3D_RenderTarget* s_bottomTarget;
    static C3D_RenderTarget* s_currentTarget;
};
