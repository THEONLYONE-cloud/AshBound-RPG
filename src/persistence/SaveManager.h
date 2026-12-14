#pragma once
#include "entities/Hero.h"

// Handles serializing and loading hero progress & appearance from save.txt.
class SaveManager {
public:
    static void save(const Hero& h);
    static bool load(Hero& h);
};
