#include "combat/WeaponController.h"
#include <algorithm>

void WeaponController::reset() {
    state         = SwingState::IDLE;
    hitRegistered = false;
    phaseTimer.reset();
}

bool WeaponController::startSwing(float cadenceScale) {
    if (state != SwingState::IDLE) return false;
    float scale   = std::max(0.55f, std::min(1.5f, cadenceScale));
    windupTime    = 0.09f * scale;
    swingTime     = 0.16f;
    recoveryTime  = 0.20f * scale;
    hitRegistered = false;
    state         = SwingState::WINDUP;
    phaseTimer.start(windupTime);
    return true;
}

bool WeaponController::update(float dt) {
    if (state == SwingState::IDLE) return false;

    phaseTimer.update(dt);
    if (!phaseTimer.finished()) return false;

    if (state == SwingState::WINDUP) {
        state = SwingState::SWING;
        phaseTimer.start(swingTime);
        return true; // Entered active SWING frame
    }
    if (state == SwingState::SWING) {
        state = SwingState::RECOVERY;
        phaseTimer.start(recoveryTime);
        return false;
    }
    state = SwingState::IDLE;
    return false;
}

float WeaponController::phaseProgress() const {
    if (state == SwingState::IDLE) return 0.0f;
    return 1.0f - phaseTimer.ratio();
}
