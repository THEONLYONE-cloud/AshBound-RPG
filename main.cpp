// =============================================================================
//  MINI RPG: LEGENDS EDITION  —  Raylib GUI Version
//  Visual Studio 2022 + Raylib 5.x (Modular Architecture)
// =============================================================================

#include "raylib.h"
#include "core/GameContext.h"
#include "renderer/LayeredRenderer.h"
#include "screens/ScreenManager.h"
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <thread>

int main() {
    std::srand((unsigned)std::time(nullptr));

    InitWindow(SCREEN_W, SCREEN_H, "Mini RPG: Legends Edition");
    SetExitKey(KEY_NULL);

    GameContext ctx;
    ctx.assets.loadAll();
    ctx.audio.init();

    ScreenManager screens;
    screens.setScreen(ScreenID::MAIN_MENU, ctx);

    LayeredRenderer renderer;

    auto lastFrameTime = std::chrono::high_resolution_clock::now();
    int   currentFps   = FPS;
    int   frameCount   = 0;
    float fpsTimer     = 0.0f;

    while (!WindowShouldClose() && !ctx.shouldQuit) {
        auto now = std::chrono::high_resolution_clock::now();
        float dt = std::chrono::duration<float>(now - lastFrameTime).count();
        lastFrameTime = now;

        if (dt > 0.1f)  dt = 0.016f;
        if (dt <= 0.0f) dt = 0.016f;

        frameCount++;
        fpsTimer += dt;
        if (fpsTimer >= 0.5f) {
            currentFps = (int)(frameCount / fpsTimer);
            frameCount = 0;
            fpsTimer   = 0.0f;
        }

        ctx.input.beginFrame();
        ctx.notifTimer.update(dt);
        ctx.particles.update(dt);
        if (ctx.currentScreen != ScreenID::NAME_INPUT && IsKeyPressed(KEY_M)) {
            ctx.audio.toggleMute();
            ctx.showNotif(ctx.audio.muted ? "Audio Muted" : "Audio Enabled", 1.3f);
        }
        screens.update(ctx, dt);
        ctx.audio.update(ctx.currentScreen);

        renderer.renderFrame(ctx, screens, currentFps);

        ctx.input.applyCursor();

        // 60 FPS frame limiter
        auto frameEndTime = std::chrono::high_resolution_clock::now();
        float frameElapsed = std::chrono::duration<float>(frameEndTime - now).count();
        if (frameElapsed < 0.0166f) {
            int sleepMs = (int)((0.0166f - frameElapsed) * 1000.0f);
            if (sleepMs > 0) std::this_thread::sleep_for(std::chrono::milliseconds(sleepMs));
        }
    }

    ctx.audio.shutdown();
    ctx.assets.unloadAll();
    CloseWindow();
    return 0;
}
