#pragma once
#include "raylib.h"
#include <string>

// Immutable class definition: stat modifiers, cadence multiplier, UI labels, and gear theme.
struct ClassDefinition {
    std::string name;
    std::string displayName;
    std::string statSummary;
    std::string roleDesc;
    std::string gearLabel;
    int         hpBonus;
    int         atkBonus;
    int         defBonus;
    float       atkSpeedMult;
    Color       accentColor;

    static constexpr int COUNT = 3;
    static const ClassDefinition& get(const std::string& cls);
    static const ClassDefinition& byIndex(int idx);
    static int indexOf(const std::string& cls);
};
