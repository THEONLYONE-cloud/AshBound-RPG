#pragma once
#include "raylib.h"

// Tracks mouse hover/click state and common action inputs per frame.
class InputManager {
public:
    bool hoverAny = false;

    void beginFrame();
    void applyCursor() const;

    bool isHovered(Rectangle rec);
    bool isClicked(Rectangle rec);

    bool confirmPressed() const;
    bool cancelPressed() const;
};
