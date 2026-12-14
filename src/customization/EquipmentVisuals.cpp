#include "customization/EquipmentVisuals.h"

namespace {
    Color blend(Color a, Color b, float t) {
        return {
            (unsigned char)(a.r + (b.r - a.r) * t),
            (unsigned char)(a.g + (b.g - a.g) * t),
            (unsigned char)(a.b + (b.b - a.b) * t),
            255
        };
    }
}

const char* EquipmentVisuals::classWeaponTitle(const std::string& cls, int weaponTier) {
    if (cls == "Mage") {
        if (weaponTier >= 3) return "Archmage Crystal Staff";
        if (weaponTier == 2) return "Runed Mana Staff";
        return "Oak Arcane Staff";
    }
    if (cls == "Archer") {
        if (weaponTier >= 3) return "Warlord Composite Bow";
        if (weaponTier == 2) return "Recurve Hunter Bow";
        return "Ashwood Longbow";
    }
    if (weaponTier >= 3) return "Templar Greatsword";
    if (weaponTier == 2) return "Knight Broadsword";
    return "Iron Arming Sword";
}

Color EquipmentVisuals::armorPrimary(int armorTier, Color outfitBase) {
    if (armorTier == 3) return blend(outfitBase, { 200, 210, 225, 255 }, 0.55f);
    if (armorTier == 2) return blend(outfitBase, { 130, 140, 155, 255 }, 0.45f);
    if (armorTier == 1) return blend(outfitBase, { 125,  82,  52, 255 }, 0.35f);
    return outfitBase;
}

Color EquipmentVisuals::armorHighlight(int armorTier, Color outfitTrim) {
    if (armorTier == 3) return { 240, 245, 255, 255 };
    if (armorTier == 2) return { 185, 195, 210, 255 };
    return outfitTrim;
}

Color EquipmentVisuals::bladeColor(int weaponTier) {
    return (weaponTier >= 3) ? Color{ 230, 240, 255, 255 } : Color{ 205, 218, 235, 255 };
}

Color EquipmentVisuals::guardColor(int weaponTier) {
    return (weaponTier >= 2) ? Color{ 255, 210, 70, 255 } : Color{ 190, 155, 65, 255 };
}

Color EquipmentVisuals::orbCoreColor(int weaponTier) {
    return (weaponTier >= 2) ? Color{ 120, 240, 255, 255 } : Color{ 210, 120, 255, 255 };
}

Color EquipmentVisuals::orbGlowColor(int weaponTier) {
    return (weaponTier >= 2) ? Color{ 80, 220, 255, 110 } : Color{ 190, 90, 255, 110 };
}

Color EquipmentVisuals::bowWoodColor(int weaponTier) {
    return (weaponTier >= 2) ? Color{ 165, 110, 52, 255 } : Color{ 130, 82, 40, 255 };
}
