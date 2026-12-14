#pragma once
#include "raylib.h"
#include <string>

// Base combat actor holding shared identity, health, stats, and world position.
struct Entity {
    std::string name;
    int         hp       = 0;
    int         maxHp    = 0;
    int         atk      = 0;
    int         def      = 0;
    Vector2     position = { 0.0f, 0.0f };

    virtual ~Entity() = default;

    bool  isAlive() const;
    void  takeDamage(int dmg);
    void  heal(int amount);
    float hpRatio() const;
};
