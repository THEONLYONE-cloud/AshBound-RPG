#include "core/InputManager.h"

void InputManager::beginFrame() {
    hoverAny = false;
}

void InputManager::applyCursor() const {
    SetMouseCursor(hoverAny ? MOUSE_CURSOR_POINTING_HAND : MOUSE_CURSOR_DEFAULT);
}

bool InputManager::isHovered(Rectangle rec) {
    bool h = CheckCollisionPointRec(GetMousePosition(), rec);
    if (h) hoverAny = true;
    return h;
}

bool InputManager::isClicked(Rectangle rec) {
    return isHovered(rec) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

bool InputManager::confirmPressed() const {
    return IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER);
}

bool InputManager::cancelPressed() const {
    return IsKeyPressed(KEY_ESCAPE);
}
