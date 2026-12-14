#pragma once
#include "screens/Screen.h"

class ShopScreen : public Screen {
public:
    void update(GameContext& ctx, float dt) override;
    void draw(GameContext& ctx) override;
};

class StatsScreen : public Screen {
public:
    void update(GameContext& ctx, float dt) override;
    void draw(GameContext& ctx) override;
};

class QuestScreen : public Screen {
public:
    void update(GameContext& ctx, float dt) override;
    void draw(GameContext& ctx) override;
};

class DungeonSelectScreen : public Screen {
public:
    void update(GameContext& ctx, float dt) override;
    void draw(GameContext& ctx) override;
};
