#pragma once
#include "core/GameContext.h"
#include "screens/Screen.h"
#include <memory>
#include <vector>

// Stack-based screen manager handling transitions via GameContext::nextScreen.
class ScreenManager {
public:
    void push(std::unique_ptr<Screen> screen, GameContext& ctx);
    void pop(GameContext& ctx);
    void replace(std::unique_ptr<Screen> screen, GameContext& ctx);

    void setScreen(ScreenID id, GameContext& ctx);
    void update(GameContext& ctx, float dt);
    void draw(GameContext& ctx);

private:
    std::vector<std::unique_ptr<Screen>> stack;
    static std::unique_ptr<Screen> createScreen(ScreenID id);
};
