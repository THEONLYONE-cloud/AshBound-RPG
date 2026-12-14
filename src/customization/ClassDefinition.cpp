#include "customization/ClassDefinition.h"
#include <algorithm>

namespace {
    const ClassDefinition kClasses[ClassDefinition::COUNT] = {
        {
            "Warrior",
            "WARRIOR",
            "+20 HP  +3 DEF",
            "Steady frontline fighter",
            "Broadsword & Kite Shield",
            20, 0, 3, 1.00f,
            { 220, 60, 60, 255 }
        },
        {
            "Mage",
            "MAGE",
            "+6 ATK  -10 HP",
            "Magic scales with level",
            "Arcane Staff & Grimoire",
            -10, 6, 0, 1.00f,
            { 180, 80, 220, 255 }
        },
        {
            "Archer",
            "ARCHER",
            "+3 ATK  +30% Crit",
            "Fast and precise",
            "Recurve Bow & Quiver",
            0, 3, 0, 0.85f,
            { 60, 200, 80, 255 }
        }
    };
}

const ClassDefinition& ClassDefinition::get(const std::string& cls) {
    return byIndex(indexOf(cls));
}

const ClassDefinition& ClassDefinition::byIndex(int idx) {
    int clamped = std::max(0, std::min(COUNT - 1, idx));
    return kClasses[clamped];
}

int ClassDefinition::indexOf(const std::string& cls) {
    for (int i = 0; i < COUNT; i++) {
        if (kClasses[i].name == cls) return i;
    }
    return 0;
}
