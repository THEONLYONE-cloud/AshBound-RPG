#pragma once
#include "core/Timer.h"

enum class SwingState {
    IDLE,
    WINDUP,
    SWING,
    RECOVERY
};

// Real-time weapon swing state machine: IDLE -> WINDUP -> SWING -> RECOVERY -> IDLE.
class WeaponController {
public:
    SwingState state         = SwingState::IDLE;
    Timer      phaseTimer    = {};
    float      windupTime    = 0.10f;
    float      swingTime     = 0.16f;
    float      recoveryTime  = 0.18f;
    bool       hitRegistered = false;

    void  reset();
    bool  startSwing(float cadenceScale = 1.0f);
    // Advances state machine; returns true on the exact frame SWING begins.
    bool  update(float dt);

    bool  isIdle()     const { return state == SwingState::IDLE; }
    bool  isWinding()  const { return state == SwingState::WINDUP; }
    bool  isHitting()  const { return state == SwingState::SWING; }
    bool  isRecovering() const { return state == SwingState::RECOVERY; }
    float phaseProgress() const;
};
