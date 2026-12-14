#pragma once
#include "screens/Screen.h"

class HubScreen : public Screen {
public:
    void update(GameContext& ctx, float dt) override;
    void draw(GameContext& ctx) override;
};
