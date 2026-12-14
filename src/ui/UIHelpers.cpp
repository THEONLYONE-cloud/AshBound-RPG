#include "ui/UIHelpers.h"
#include <algorithm>

namespace UI {

bool drawButton(GameContext& ctx, Rectangle rec, const char* label, Color accentCol,
                int fontSize, bool disabled) {
    bool hovered = !disabled && ctx.input.isHovered(rec);
    Color bgCol     = disabled ? Color{ 20, 20, 26, 255 } : (hovered ? Color{ 35, 42, 68, 255 } : C_PANEL);
    Color borderCol = disabled ? C_GREY : (hovered ? accentCol : C_BORDER);

    DrawRectangleRec(rec, bgCol);
    DrawRectangleLinesEx(rec, hovered ? 2.0f : 1.0f, borderCol);
    if (hovered) {
        DrawRectangle((int)rec.x, (int)rec.y, (int)rec.width, 3, accentCol);
    }

    int tw = MeasureText(label, fontSize);
    int tx = (int)(rec.x + rec.width / 2 - tw / 2);
    int ty = (int)(rec.y + rec.height / 2 - fontSize / 2);
    DrawText(label, tx + 1, ty + 1, fontSize, { 0, 0, 0, 160 });
    DrawText(label, tx, ty, fontSize, disabled ? C_GREY : (hovered ? accentCol : C_WHITE));

    return !disabled && hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

void drawShadowText(const char* text, int x, int y, int size, Color color) {
    DrawText(text, x + 2, y + 2, size, { 0, 0, 0, 160 });
    DrawText(text, x, y, size, color);
}

void drawBar(int x, int y, int w, int h, int val, int maxVal, Color fill, Color bg) {
    DrawRectangle(x, y, w, h, bg);
    if (maxVal > 0) {
        int fw = std::max(0, (int)((float)val / maxVal * w));
        DrawRectangle(x, y, fw, h, fill);
    }
    DrawRectangleLines(x, y, w, h, C_BORDER);
}

void drawPanel(int x, int y, int w, int h, Color border) {
    DrawRectangle(x, y, w, h, C_PANEL);
    DrawRectangleLines(x, y, w, h, border);
}

void drawBackground(const GameContext& ctx) {
    ScreenID s = ctx.currentScreen;
    if (s == ScreenID::HUB || s == ScreenID::SHOP || s == ScreenID::QUESTS || s == ScreenID::STATS) {
        ctx.assets.drawBackgroundTexture(ctx.assets.hub, SCREEN_W, SCREEN_H, { 170, 170, 190, 255 });
        DrawRectangle(0, 0, SCREEN_W, SCREEN_H, { 0, 0, 0, 70 });
    } else if (s == ScreenID::DUNGEON_SEL || s == ScreenID::EXPLORE) {
        Texture2D t = ctx.assets.dungeonBackground(ctx.hero.dungeon);
        ctx.assets.drawBackgroundTexture(t, SCREEN_W, SCREEN_H, { 180, 180, 200, 255 });
        DrawRectangle(0, 0, SCREEN_W, SCREEN_H, { 0, 0, 0, 80 });
    } else {
        ctx.assets.drawBackgroundTexture(ctx.assets.hub, SCREEN_W, SCREEN_H, { 140, 140, 160, 255 });
        DrawRectangle(0, 0, SCREEN_W, SCREEN_H, { 0, 0, 0, 90 });
    }
}

} // namespace UI
