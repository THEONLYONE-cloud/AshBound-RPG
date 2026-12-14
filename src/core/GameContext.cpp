#include "core/GameContext.h"

void GameContext::requestScreen(ScreenID id) {
    nextScreen = id;
}

void GameContext::showNotif(const std::string& msg, float duration) {
    notifMsg = msg;
    notifTimer.start(duration);
}
