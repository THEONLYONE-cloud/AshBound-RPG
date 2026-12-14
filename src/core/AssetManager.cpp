#include "core/AssetManager.h"

Texture2D AssetManager::tryLoadTexture(const char* path) {
    if (FileExists(path)) {
        Texture2D t = LoadTexture(path);
        SetTextureFilter(t, TEXTURE_FILTER_BILINEAR);
        return t;
    }
    return Texture2D{};
}

void AssetManager::safeUnload(Texture2D& tex) {
    if (tex.id != 0) {
        UnloadTexture(tex);
        tex = Texture2D{};
    }
}

void AssetManager::loadAll() {
    hub    = tryLoadTexture("assets/backgrounds/bg_hub.png");
    forest = tryLoadTexture("assets/backgrounds/bg_forest.png");
    crypt  = tryLoadTexture("assets/backgrounds/bg_crypt.png");
    dragon = tryLoadTexture("assets/backgrounds/bg_dragon.png");
}

void AssetManager::unloadAll() {
    safeUnload(hub);
    safeUnload(forest);
    safeUnload(crypt);
    safeUnload(dragon);
}

Texture2D AssetManager::dungeonBackground(int dungeonIndex) const {
    if (dungeonIndex == 0) return forest;
    if (dungeonIndex == 1) return crypt;
    return dragon;
}

void AssetManager::drawBackgroundTexture(const Texture2D& tex, int screenW, int screenH,
                                         Color tint, float parallaxX) const {
    if (tex.id != 0) {
        float shift = parallaxX;
        if (shift < -26.0f) shift = -26.0f;
        if (shift >  26.0f) shift =  26.0f;
        float pad = 28.0f;
        Rectangle src = { 0.0f, 0.0f, (float)tex.width, (float)tex.height };
        Rectangle dst = { -pad + shift, -pad * 0.5f, (float)screenW + pad * 2.0f, (float)screenH + pad };
        DrawTexturePro(tex, src, dst, { 0.0f, 0.0f }, 0.0f, tint);
    } else {
        DrawRectangleGradientV(0, 0, screenW, screenH, { 12, 12, 20, 255 }, { 20, 16, 26, 255 });
    }
}
