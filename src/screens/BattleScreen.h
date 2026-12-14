#pragma once
#include "screens/Screen.h"

class ExploreScreen : public Screen {
public:
    void update(GameContext& ctx, float dt) override;
    void draw(GameContext& ctx) override;
};

class BattleScreen : public Screen {
public:
    void onExit(GameContext& ctx) override;
    void update(GameContext& ctx, float dt) override;
    void draw(GameContext& ctx) override;
};
