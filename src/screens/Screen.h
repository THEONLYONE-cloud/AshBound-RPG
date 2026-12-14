#pragma once

struct GameContext;

// Abstract base class for all game screens.
class Screen {
public:
    virtual ~Screen() = default;

    virtual void onEnter(GameContext& ctx) {}
    virtual void onExit(GameContext& ctx) {}
    virtual void update(GameContext& ctx, float dt) = 0;
    virtual void draw(GameContext& ctx) = 0;
};
