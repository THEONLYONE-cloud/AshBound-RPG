#pragma once
#include "core/GameData.h"
#include "raylib.h"
#include <string>

enum class MusicTrack {
    NONE,
    HUB,
    BATTLE
};

// Manages background music streaming (auto-switching Hub/Battle) and combat SFX.
class AudioManager {
public:
    bool muted = false;

    void init();
    void shutdown();
    void update(ScreenID currentScreen);
    void toggleMute();

    void playClassAttack(const std::string& cls);
    void playHit();
    void playParry();
    void playLevelUp();

private:
    bool       ready        = false;
    MusicTrack activeTrack  = MusicTrack::NONE;
    Music      hubMusic     = {};
    Music      battleMusic  = {};
    bool       hasHub       = false;
    bool       hasBattle    = false;

    Sound      sfxSword     = {};
    Sound      sfxMagic     = {};
    Sound      sfxBow       = {};
    Sound      sfxHit       = {};
    Sound      sfxParry     = {};
    Sound      sfxLevelUp   = {};

    static Music tryLoadMusic(const char* path);
    static Sound tryLoadSound(const char* path);
    void         playSafe(const Sound& s);
};
