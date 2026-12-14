#pragma once
#include "screens/Screen.h"

class GameOverScreen : public Screen {
public:
    void update(GameContext& ctx, float dt) override;
    void draw(GameContext& ctx) override;
};

class VictoryScreen : public Screen {
public:
    void update(GameContext& ctx, float dt) override;
    void draw(GameContext& ctx) override;
};

class LevelUpScreen : public Screen {
public:
    void update(GameContext& ctx, float dt) override;
    void draw(GameContext& ctx) override;
};
