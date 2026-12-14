#include "renderer/LayeredRenderer.h"
#include "raylib.h"
#include <algorithm>

void LayeredRenderer::drawNotification(const GameContext& ctx) {
    if (!ctx.notifTimer.active()) return;
    float alpha = std::min(1.0f, ctx.notifTimer.remaining / 0.4f);
    Color c = { 255, 220, 60, (unsigned char)(alpha * 230) };
    int tw = MeasureText(ctx.notifMsg.c_str(), 20);
    int nx = SCREEN_W / 2 - tw / 2;
    int ny = 130;
    DrawRectangle(nx - 16, ny, tw + 32, 38, { 20, 20, 30, (unsigned char)(alpha * 210) });
    DrawRectangleLines(nx - 16, ny, tw + 32, 38, c);
    DrawText(ctx.notifMsg.c_str(), nx, ny + 9, 20, c);
}

void LayeredRenderer::renderFrame(GameContext& ctx, ScreenManager& screens, int currentFps) const {
    BeginDrawing();
    ClearBackground(C_BG);

    // 1. Active screen layers (background, entities, screen UI & HUD)
    screens.draw(ctx);

    // 2. Foreground particles
    ctx.particles.draw();

    // 3. Global overlay (toast notifications, audio toggle & FPS telemetry)
    drawNotification(ctx);
    DrawText(ctx.audio.muted ? "[M] MUTED" : "[M] AUDIO", SCREEN_W - 185, 4, 14,
             ctx.audio.muted ? C_RED : C_GREY);
    DrawText(TextFormat("FPS:%d", currentFps), SCREEN_W - 80, 4, 14, C_GREY);

    EndDrawing();
    SwapScreenBuffer();
    PollInputEvents();
}
