#pragma once
#include "combat/WeaponController.h"
#include "entities/Enemy.h"
#include "entities/Hero.h"
#include <string>

struct HeroPose {
    int        facing        = 1; // +1 right, -1 left
    SwingState swingState    = SwingState::IDLE;
    float      swingProgress = 0.0f;
    bool       guarding      = false;
};

// Layered procedural renderer for customizable heroes and scaled enemies.
class SpriteCompositor {
public:
    static void drawHero(const Hero& hero, int x, int y, float scale = 1.45f,
                         const std::string& classOverride = "",
                         const HeroPose& pose = HeroPose{});
    static void drawEnemy(const Enemy& enemy, int x, int y, float scale = 1.45f,
                          bool hitFlash = false, bool windingUp = false);
};
