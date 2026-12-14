#include "combat/ReflexSystem.h"
#include <algorithm>

void ReflexSystem::reset() {
    windowTimer.reset();
    pendingDamage = 0;
}

void ReflexSystem::begin(int incomingDamage, float duration) {
    windowDuration = duration;
    pendingDamage  = incomingDamage;
    windowTimer.start(duration);
}

void ReflexSystem::startWaiting() {
    windowTimer.start(windowDuration);
}

float ReflexSystem::remainingRatio() const {
    return windowTimer.ratio();
}

ReflexOutcome ReflexSystem::updateWaiting(float dt, bool blockPressed) {
    windowTimer.update(dt);
    bool timeout = windowTimer.finished();

    ReflexOutcome out;
    if (!blockPressed && !timeout) {
        return out;
    }

    out.resolved = true;
    double reduction = 0.0;
    if (blockPressed && !timeout) {
        double rt  = (double)(windowDuration - windowTimer.remaining);
        reduction  = std::max(0.0, std::min(0.95, 1.0 - (rt / windowDuration)));
        out.blocked    = true;
        out.reactionMs = rt * 1000.0;
        out.sparkCount = (int)(reduction * 20.0 + 5.0);

        if (reduction > 0.8) {
            out.tag      = "PERFECT BLOCK!";
            out.tagColor = { 255, 240, 80, 255 };
        } else if (reduction > 0.5) {
            out.tag      = "GREAT BLOCK!";
            out.tagColor = { 60, 200, 80, 255 };
        } else if (reduction > 0.2) {
            out.tag      = "BLOCKED!";
            out.tagColor = { 60, 200, 220, 255 };
        } else {
            out.tag      = "GRAZED...";
            out.tagColor = { 80, 80, 90, 255 };
        }
        out.tag += " (" + std::to_string((int)out.reactionMs) + "ms)";
    } else {
        out.tag      = "TOO SLOW!";
        out.tagColor = { 80, 80, 90, 255 };
    }

    out.finalDamage = std::max(1, (int)(pendingDamage * (1.0 - reduction)));
    return out;
}
