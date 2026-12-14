#include "customization/CharacterAppearance.h"
#include <algorithm>
#include <cstdlib>

namespace {
    constexpr Color kSkinPalette[CharacterAppearance::SKIN_COUNT] = {
        { 252, 224, 200, 255 }, // Fair
        { 240, 205, 175, 255 }, // Warm
        { 216, 170, 128, 255 }, // Tan
        { 175, 125,  85, 255 }, // Olive / Bronze
        { 118,  78,  52, 255 }  // Deep
    };

    constexpr Color kHairPalette[CharacterAppearance::HAIR_COUNT] = {
        {  90,  55,  32, 255 }, // Chestnut
        {  30,  30,  38, 255 }, // Raven Black
        { 230, 190,  85, 255 }, // Golden Blonde
        { 175,  45,  40, 255 }, // Crimson
        { 215, 220, 232, 255 }, // Silver
        {  45, 120,  75, 255 }  // Forest
    };

    constexpr Color kCapePalette[CharacterAppearance::CAPE_COUNT] = {
        { 180,  35,  45, 255 }, // Crimson
        {  40,  85, 175, 255 }, // Royal Blue
        { 110,  40, 160, 255 }, // Arcane Violet
        {  35, 110,  50, 255 }, // Ranger Green
        {  45,  48,  60, 255 }, // Obsidian
        { 195, 145,  35, 255 }  // Sun Gold
    };

    constexpr Color kCapeTrimPalette[CharacterAppearance::CAPE_COUNT] = {
        { 235,  95, 100, 255 },
        {  95, 155, 235, 255 },
        { 180,  80, 240, 255 },
        {  85, 185, 100, 255 },
        { 125, 135, 155, 255 },
        { 255, 225, 100, 255 }
    };

    constexpr Color kEyePalette[CharacterAppearance::EYE_COUNT] = {
        {  45, 120, 215, 255 }, // Azure
        {  50, 175,  95, 255 }, // Emerald
        { 245, 195,  55, 255 }, // Amber Gold
        { 225,  60,  70, 255 }, // Ruby
        {  60, 210, 230, 255 }  // Arcane Cyan
    };

    constexpr Color kOutfitPalette[CharacterAppearance::OUTFIT_COUNT] = {
        {  65,  80, 115, 255 }, // Steel Navy
        { 140,  42,  52, 255 }, // Crimson Tunic
        {  78,  38, 120, 255 }, // Mystic Violet
        {  45,  95,  55, 255 }, // Forest Tunic
        { 155, 115,  40, 255 }, // Gilded Amber
        {  52,  55,  66, 255 }  // Charcoal Slate
    };

    constexpr Color kOutfitTrimPalette[CharacterAppearance::OUTFIT_COUNT] = {
        { 115, 140, 185, 255 },
        { 195,  80,  90, 255 },
        { 140,  85, 200, 255 },
        {  85, 150,  95, 255 },
        { 225, 185,  85, 255 },
        { 100, 108, 125, 255 }
    };

    int clampIdx(int idx, int count) {
        return std::max(0, std::min(count - 1, idx));
    }
}

Color CharacterAppearance::skinTone()      const { return kSkinPalette[clampIdx(skinIdx, SKIN_COUNT)]; }
Color CharacterAppearance::hairColor()     const { return kHairPalette[clampIdx(hairIdx, HAIR_COUNT)]; }
Color CharacterAppearance::capeColor()     const { return kCapePalette[clampIdx(capeIdx, CAPE_COUNT)]; }
Color CharacterAppearance::capeTrimColor() const { return kCapeTrimPalette[clampIdx(capeIdx, CAPE_COUNT)]; }
Color CharacterAppearance::eyeColor()      const { return kEyePalette[clampIdx(eyeIdx, EYE_COUNT)]; }
Color CharacterAppearance::outfitColor()   const { return kOutfitPalette[clampIdx(outfitIdx, OUTFIT_COUNT)]; }
Color CharacterAppearance::outfitTrim()    const { return kOutfitTrimPalette[clampIdx(outfitIdx, OUTFIT_COUNT)]; }

float CharacterAppearance::bodyWidthScale() const {
    if (bodyPreset == 1) return 1.15f; // Broad
    if (bodyPreset == 2) return 0.88f; // Agile
    return 1.0f;                       // Balanced
}

const char* CharacterAppearance::hairStyleName() const {
    static const char* kNames[HAIR_STYLES] = { "Classic", "Spiky", "Long" };
    return kNames[clampIdx(hairStyle, HAIR_STYLES)];
}

const char* CharacterAppearance::bodyName() const {
    static const char* kNames[BODY_COUNT] = { "Balanced", "Broad", "Agile" };
    return kNames[clampIdx(bodyPreset, BODY_COUNT)];
}

const char* CharacterAppearance::faceName() const {
    static const char* kNames[FACE_COUNT] = { "Determined", "Calm", "Fierce" };
    return kNames[clampIdx(facePreset, FACE_COUNT)];
}

void CharacterAppearance::randomize() {
    skinIdx    = rand() % SKIN_COUNT;
    hairIdx    = rand() % HAIR_COUNT;
    hairStyle  = rand() % HAIR_STYLES;
    capeIdx    = rand() % CAPE_COUNT;
    eyeIdx     = rand() % EYE_COUNT;
    outfitIdx  = rand() % OUTFIT_COUNT;
    bodyPreset = rand() % BODY_COUNT;
    facePreset = rand() % FACE_COUNT;
}

CharacterAppearance CharacterAppearance::defaultForClass(const std::string& cls) {
    CharacterAppearance a;
    a.skinIdx      = 1;
    a.showHeadgear = true;
    if (cls == "Mage") {
        a.hairIdx    = 4; // Silver
        a.hairStyle  = 2; // Long
        a.capeIdx    = 2; // Arcane Violet
        a.eyeIdx     = 2; // Amber Gold
        a.outfitIdx  = 2; // Mystic Violet
        a.bodyPreset = 2; // Agile
        a.facePreset = 1; // Calm
    } else if (cls == "Archer") {
        a.hairIdx    = 0; // Chestnut
        a.hairStyle  = 1; // Spiky
        a.capeIdx    = 3; // Ranger Green
        a.eyeIdx     = 0; // Azure
        a.outfitIdx  = 3; // Forest Tunic
        a.bodyPreset = 2; // Agile
        a.facePreset = 0; // Determined
    } else { // Warrior
        a.hairIdx    = 0; // Chestnut
        a.hairStyle  = 0; // Classic
        a.capeIdx    = 0; // Crimson
        a.eyeIdx     = 4; // Arcane Cyan
        a.outfitIdx  = 0; // Steel Navy
        a.bodyPreset = 1; // Broad
        a.facePreset = 2; // Fierce
    }
    return a;
}

Color CharacterAppearance::skinSwatch(int idx)   { return kSkinPalette[clampIdx(idx, SKIN_COUNT)]; }
Color CharacterAppearance::hairSwatch(int idx)   { return kHairPalette[clampIdx(idx, HAIR_COUNT)]; }
Color CharacterAppearance::capeSwatch(int idx)   { return kCapePalette[clampIdx(idx, CAPE_COUNT)]; }
Color CharacterAppearance::eyeSwatch(int idx)    { return kEyePalette[clampIdx(idx, EYE_COUNT)]; }
Color CharacterAppearance::outfitSwatch(int idx) { return kOutfitPalette[clampIdx(idx, OUTFIT_COUNT)]; }
