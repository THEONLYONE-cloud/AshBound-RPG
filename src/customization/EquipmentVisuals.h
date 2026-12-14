#pragma once
#include "raylib.h"
#include <string>

// Visual styling helpers for equipped weapon and armor tiers.
class EquipmentVisuals {
public:
    static const char* classWeaponTitle(const std::string& cls, int weaponTier);
    static Color       armorPrimary(int armorTier, Color outfitBase);
    static Color       armorHighlight(int armorTier, Color outfitTrim);
    static Color       bladeColor(int weaponTier);
    static Color       guardColor(int weaponTier);
    static Color       orbCoreColor(int weaponTier);
    static Color       orbGlowColor(int weaponTier);
    static Color       bowWoodColor(int weaponTier);
};
