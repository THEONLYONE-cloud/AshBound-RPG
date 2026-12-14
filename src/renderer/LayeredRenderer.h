#pragma once
#include "core/GameContext.h"
#include "screens/ScreenManager.h"

// Enforces deterministic frame draw ordering: screen -> particles -> overlay HUD -> buffer swap.
class LayeredRenderer {
public:
    void renderFrame(GameContext& ctx, ScreenManager& screens, int currentFps) const;

private:
    static void drawNotification(const GameContext& ctx);
};
