#include "core/AudioManager.h"

Music AudioManager::tryLoadMusic(const char* path) {
    if (FileExists(path)) {
        Music m = LoadMusicStream(path);
        m.looping = true;
        return m;
    }
    return Music{};
}

Sound AudioManager::tryLoadSound(const char* path) {
    if (FileExists(path)) {
        return LoadSound(path);
    }
    return Sound{};
}

void AudioManager::init() {
    InitAudioDevice();
    ready = IsAudioDeviceReady();
    if (!ready) return;

    hubMusic    = tryLoadMusic("assets/audio/hub_theme.wav");
    battleMusic = tryLoadMusic("assets/audio/battle_theme.wav");
    hasHub      = (hubMusic.stream.buffer != nullptr);
    hasBattle   = (battleMusic.stream.buffer != nullptr);

    if (hasHub)    SetMusicVolume(hubMusic,    0.45f);
    if (hasBattle) SetMusicVolume(battleMusic, 0.45f);

    sfxSword   = tryLoadSound("assets/audio/sfx_sword.wav");
    sfxMagic   = tryLoadSound("assets/audio/sfx_magic.wav");
    sfxBow     = tryLoadSound("assets/audio/sfx_bow.wav");
    sfxHit     = tryLoadSound("assets/audio/sfx_hit.wav");
    sfxParry   = tryLoadSound("assets/audio/sfx_parry.wav");
    sfxLevelUp = tryLoadSound("assets/audio/sfx_levelup.wav");
}

void AudioManager::shutdown() {
    if (!ready) return;
    if (hasHub)    UnloadMusicStream(hubMusic);
    if (hasBattle) UnloadMusicStream(battleMusic);

    if (sfxSword.stream.buffer)   UnloadSound(sfxSword);
    if (sfxMagic.stream.buffer)   UnloadSound(sfxMagic);
    if (sfxBow.stream.buffer)     UnloadSound(sfxBow);
    if (sfxHit.stream.buffer)     UnloadSound(sfxHit);
    if (sfxParry.stream.buffer)   UnloadSound(sfxParry);
    if (sfxLevelUp.stream.buffer) UnloadSound(sfxLevelUp);

    CloseAudioDevice();
    ready = false;
}

void AudioManager::update(ScreenID currentScreen) {
    if (!ready) return;

    MusicTrack desired = (currentScreen == ScreenID::BATTLE) ? MusicTrack::BATTLE : MusicTrack::HUB;
    if (desired != activeTrack) {
        if (activeTrack == MusicTrack::HUB && hasHub)       StopMusicStream(hubMusic);
        if (activeTrack == MusicTrack::BATTLE && hasBattle) StopMusicStream(battleMusic);

        activeTrack = desired;
        if (activeTrack == MusicTrack::HUB && hasHub)       PlayMusicStream(hubMusic);
        if (activeTrack == MusicTrack::BATTLE && hasBattle) PlayMusicStream(battleMusic);
    }

    float vol = muted ? 0.0f : 0.45f;
    if (activeTrack == MusicTrack::HUB && hasHub) {
        SetMusicVolume(hubMusic, vol);
        UpdateMusicStream(hubMusic);
    } else if (activeTrack == MusicTrack::BATTLE && hasBattle) {
        SetMusicVolume(battleMusic, vol);
        UpdateMusicStream(battleMusic);
    }
}

void AudioManager::toggleMute() {
    muted = !muted;
}

void AudioManager::playSafe(const Sound& s) {
    if (!ready || muted || s.stream.buffer == nullptr) return;
    SetSoundVolume(s, 0.70f);
    PlaySound(s);
}

void AudioManager::playClassAttack(const std::string& cls) {
    if (cls == "Mage")        playSafe(sfxMagic);
    else if (cls == "Archer") playSafe(sfxBow);
    else                      playSafe(sfxSword);
}

void AudioManager::playHit()     { playSafe(sfxHit); }
void AudioManager::playParry()   { playSafe(sfxParry); }
void AudioManager::playLevelUp() { playSafe(sfxLevelUp); }
