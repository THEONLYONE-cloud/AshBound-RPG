#pragma once
#include "raylib.h"
#include <string>

// Customizable visual attributes and presets for the Hero sprite.
struct CharacterAppearance {
    int  skinIdx      = 1;
    int  hairIdx      = 0;
    int  hairStyle    = 0;   // 0=Classic, 1=Spiky, 2=Long
    int  capeIdx      = 0;
    int  eyeIdx       = 4;
    int  outfitIdx    = 0;
    int  bodyPreset   = 0;   // 0=Balanced, 1=Broad, 2=Agile
    int  facePreset   = 0;   // 0=Determined, 1=Calm, 2=Fierce
    bool showHeadgear = true;

    Color skinTone()      const;
    Color hairColor()     const;
    Color capeColor()     const;
    Color capeTrimColor() const;
    Color eyeColor()      const;
    Color outfitColor()   const;
    Color outfitTrim()    const;

    float bodyWidthScale() const;
    const char* hairStyleName() const;
    const char* bodyName()      const;
    const char* faceName()      const;

    void randomize();
    static CharacterAppearance defaultForClass(const std::string& cls);

    // Palette counts & swatch accessors for UI pickers
    static constexpr int SKIN_COUNT   = 5;
    static constexpr int HAIR_COUNT   = 6;
    static constexpr int CAPE_COUNT   = 6;
    static constexpr int EYE_COUNT    = 5;
    static constexpr int OUTFIT_COUNT = 6;
    static constexpr int HAIR_STYLES  = 3;
    static constexpr int BODY_COUNT   = 3;
    static constexpr int FACE_COUNT   = 3;

    static Color skinSwatch(int idx);
    static Color hairSwatch(int idx);
    static Color capeSwatch(int idx);
    static Color eyeSwatch(int idx);
    static Color outfitSwatch(int idx);
};
