#pragma once
#include "core/AssetManager.h"
#include "core/AudioManager.h"
#include "core/GameData.h"
#include "core/InputManager.h"
#include "core/Timer.h"
#include "entities/Enemy.h"
#include "entities/Hero.h"
#include "renderer/ParticleSystem.h"
#include <string>
#include <vector>

// Shared application state passed by reference to screens and systems.
struct GameContext {
    AssetManager             assets;
    AudioManager             audio;
    InputManager             input;
    Timer                    notifTimer;
    std::string              notifMsg;

    Hero                     hero;
    Enemy                    currentEnemy;
    BattleState              battle;
    MenuInputState           menu;
    ParticleSystem           particles;
    std::vector<std::string> levelUpMsgs;
    int                      levelUpIdx    = 0;

    ScreenID                 currentScreen = ScreenID::MAIN_MENU;
    ScreenID                 nextScreen    = ScreenID::MAIN_MENU;
    bool                     shouldQuit    = false;

    void requestScreen(ScreenID id);
    void showNotif(const std::string& msg, float duration = 2.5f);
};
