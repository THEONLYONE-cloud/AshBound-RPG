#pragma once
#include <algorithm>

// Regenerating stamina resource used for attacks and active combat skills.
struct Stamina {
    float current   = 100.0f;
    float max       = 100.0f;
    float regenRate = 30.0f;

    bool canAct(float cost = 10.0f) const {
        return current >= cost;
    }

    void consume(float cost) {
        current = std::max(0.0f, current - cost);
    }

    void update(float dt) {
        if (current < max) {
            current = std::min(max, current + regenRate * dt);
        }
    }

    float ratio() const {
        if (max <= 0.0f) return 0.0f;
        return std::max(0.0f, std::min(1.0f, current / max));
    }

    void reset() {
        current = max;
    }
};
