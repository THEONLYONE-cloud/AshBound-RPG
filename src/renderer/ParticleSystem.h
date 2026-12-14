#pragma once
#include "raylib.h"
#include <vector>

struct Particle {
    Vector2 pos, vel;
    float   life, maxLife, size;
    Color   color;
};

// Owns, updates, and draws screen-space particle bursts.
class ParticleSystem {
public:
    void spawn(Vector2 origin, int count, Color color, float speed = 120.0f, float life = 0.6f);
    void update(float dt);
    void draw() const;
    void clear();

private:
    std::vector<Particle> pool;
};
