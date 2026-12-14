#pragma once
#include "core/GameContext.h"
#include "screens/Screen.h"

// Interactive character customization screen with live preview, color swatches,
// body/face presets, and ClassDefinition-backed class switching.
class CustomizationScreen : public Screen {
public:
    void onEnter(GameContext& ctx) override;
    void update(GameContext& ctx, float dt) override;
    void draw(GameContext& ctx) override;

private:
    int selectedRow = 0; // 0..7 for keyboard Up/Down/Left/Right navigation
};
