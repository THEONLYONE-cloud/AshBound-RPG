#pragma once
#include "core/Timer.h"
#include "raylib.h"
#include <string>

struct ReflexOutcome {
    bool        resolved    = false;
    bool        blocked     = false;
    int         finalDamage = 0;
    double      reactionMs  = 0.0;
    std::string tag;
    Color       tagColor    = WHITE;
    int         sparkCount  = 0;
};

// Manages the timed active-block reflex window during incoming enemy attacks.
class ReflexSystem {
public:
    float windowDuration = 0.65f;
    Timer windowTimer    = {};
    int   pendingDamage  = 0;

    void          reset();
    void          begin(int incomingDamage, float duration = 0.65f);
    void          startWaiting();
    float         remainingRatio() const;
    ReflexOutcome updateWaiting(float dt, bool blockPressed);
};
