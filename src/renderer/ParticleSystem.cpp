#include "renderer/ParticleSystem.h"
#include "core/GameData.h"
#include <algorithm>
#include <cmath>

void ParticleSystem::spawn(Vector2 origin, int count, Color color, float speed, float life) {
    for (int i = 0; i < count; i++) {
        float angle = (float)rnd(0, 360) * DEG2RAD;
        float v     = (float)rnd(40, (int)speed);
        pool.push_back({
            origin,
            { std::cos(angle) * v, std::sin(angle) * v },
            life, life,
            (float)rnd(3, 7),
            color
        });
    }
}

void ParticleSystem::update(float dt) {
    for (auto& p : pool) {
        p.pos.x += p.vel.x * dt;
        p.pos.y += p.vel.y * dt;
        p.vel.y += 150.0f * dt;
        p.life  -= dt;
    }
    pool.erase(
        std::remove_if(pool.begin(), pool.end(), [](const Particle& p) { return p.life <= 0.0f; }),
        pool.end()
    );
}

void ParticleSystem::draw() const {
    for (const auto& p : pool) {
        float alpha = (p.maxLife > 0.0f) ? (p.life / p.maxLife) : 0.0f;
        Color c = { p.color.r, p.color.g, p.color.b, (unsigned char)(alpha * 255) };
        DrawCircle((int)p.pos.x, (int)p.pos.y, p.size * alpha, c);
    }
}

void ParticleSystem::clear() {
    pool.clear();
}
