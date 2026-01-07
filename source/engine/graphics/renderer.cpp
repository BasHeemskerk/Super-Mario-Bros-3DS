#include "renderer.hpp"
#include "assets.hpp"

C3D_RenderTarget* Renderer::s_topTarget = nullptr;
C3D_RenderTarget* Renderer::s_bottomTarget = nullptr;
C3D_RenderTarget* Renderer::s_currentTarget = nullptr;

void Renderer::init() {
    gfxInitDefault();
    C3D_Init(C3D_DEFAULT_CMDBUF_SIZE);
    C2D_Init(C2D_DEFAULT_MAX_OBJECTS);
    C2D_Prepare();

    s_topTarget = C2D_CreateScreenTarget(GFX_TOP, GFX_LEFT);
    s_bottomTarget = C2D_CreateScreenTarget(GFX_BOTTOM, GFX_LEFT);
    s_currentTarget = s_topTarget;
}

void Renderer::shutdown() {
    C2D_Fini();
    C3D_Fini();
    gfxExit();
}

void Renderer::beginFrame() {
    C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
}

void Renderer::endFrame() {
    C3D_FrameEnd(0);
}

void Renderer::targetTop() {
    s_currentTarget = s_topTarget;
    C2D_SceneBegin(s_topTarget);
}

void Renderer::targetBottom() {
    s_currentTarget = s_bottomTarget;
    C2D_SceneBegin(s_bottomTarget);
}

void Renderer::clear(u8 r, u8 g, u8 b) {
    C2D_TargetClear(s_currentTarget, C2D_Color32(r, g, b, 255));
}

void Renderer::drawSprite(const std::string& sheet, int index, float x, float y, float scale) {
    C2D_Image img = Assets::getImage(sheet, index);
    C2D_DrawImageAt(img, x, y, 0, nullptr, scale, scale);
}

void Renderer::drawSprite(const std::string& sheet, int index, float x, float y, float scaleX, float scaleY) {
    C2D_Image img = Assets::getImage(sheet, index);
    C2D_DrawImageAt(img, x, y, 0, nullptr, scaleX, scaleY);
}

void Renderer::drawSpriteFlip(const std::string& sheet, int index, float x, float y, float scale, bool flipH, bool flipV) {
    C2D_Image img = Assets::getImage(sheet, index);
    float scaleX = flipH ? -scale : scale;
    float scaleY = flipV ? -scale : scale;
    float offsetX = flipH ? img.subtex->width * scale : 0;
    float offsetY = flipV ? img.subtex->height * scale : 0;
    C2D_DrawImageAt(img, x + offsetX, y + offsetY, 0, nullptr, scaleX, scaleY);
}

void Renderer::drawRect(float x, float y, float w, float h, u8 r, u8 g, u8 b, u8 a) {
    C2D_DrawRectSolid(x, y, 0, w, h, C2D_Color32(r, g, b, a));
}

void Renderer::drawRectOutline(float x, float y, float w, float h, u8 r, u8 g, u8 b, u8 a) {
    u32 color = C2D_Color32(r, g, b, a);
    C2D_DrawRectSolid(x, y, 0, w, 1, color);         // Top
    C2D_DrawRectSolid(x, y + h - 1, 0, w, 1, color); // Bottom
    C2D_DrawRectSolid(x, y, 0, 1, h, color);         // Left
    C2D_DrawRectSolid(x + w - 1, y, 0, 1, h, color); // Right
}
