#pragma once
#include "raylib.h"

// Axis-aligned world-space combat hitbox.
struct HitBox {
    Rectangle rect   = {};
    bool      active = false;
    int       damage = 0;

    bool overlaps(Rectangle other) const {
        return active && CheckCollisionRecs(rect, other);
    }
};
