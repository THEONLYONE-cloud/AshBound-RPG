#pragma once
#include "core/GameContext.h"
#include "raylib.h"

namespace UI {
    bool drawButton(GameContext& ctx, Rectangle rec, const char* label, Color accentCol,
                    int fontSize = 22, bool disabled = false);
    void drawShadowText(const char* text, int x, int y, int size, Color color);
    void drawBar(int x, int y, int w, int h, int val, int maxVal, Color fill, Color bg);
    void drawPanel(int x, int y, int w, int h, Color border = C_BORDER);
    void drawBackground(const GameContext& ctx);
}
