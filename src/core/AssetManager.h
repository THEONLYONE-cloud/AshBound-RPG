#pragma once
#include "raylib.h"

// Owns loaded textures and handles safe unloading and background drawing.
class AssetManager {
public:
    Texture2D hub    = {};
    Texture2D forest = {};
    Texture2D crypt  = {};
    Texture2D dragon = {};

    void loadAll();
    void unloadAll();

    Texture2D dungeonBackground(int dungeonIndex) const;
    void drawBackgroundTexture(const Texture2D& tex, int screenW, int screenH,
                               Color tint = WHITE, float parallaxX = 0.0f) const;

private:
    static Texture2D tryLoadTexture(const char* path);
    static void safeUnload(Texture2D& tex);
};
