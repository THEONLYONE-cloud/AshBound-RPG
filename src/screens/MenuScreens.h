#pragma once
#include "screens/Screen.h"

class MainMenuScreen : public Screen {
public:
    void update(GameContext& ctx, float dt) override;
    void draw(GameContext& ctx) override;
};

class ClassSelectScreen : public Screen {
public:
    void update(GameContext& ctx, float dt) override;
    void draw(GameContext& ctx) override;
};

class NameInputScreen : public Screen {
public:
    void update(GameContext& ctx, float dt) override;
    void draw(GameContext& ctx) override;
};
