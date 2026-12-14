#pragma once
#include <algorithm>

// Reusable countdown timer measured in seconds.
struct Timer {
    float duration  = 0.0f;
    float remaining = 0.0f;

    void start(float seconds) {
        duration  = seconds;
        remaining = seconds;
    }

    void reset() {
        duration  = 0.0f;
        remaining = 0.0f;
    }

    void update(float dt) {
        if (remaining > 0.0f) {
            remaining = std::max(0.0f, remaining - dt);
        }
    }

    bool active()   const { return remaining > 0.0f; }
    bool finished() const { return remaining <= 0.0f; }

    // Fraction of duration remaining in [0.0, 1.0].
    float ratio() const {
        if (duration <= 0.0f) return 0.0f;
        return std::max(0.0f, std::min(1.0f, remaining / duration));
    }
};
