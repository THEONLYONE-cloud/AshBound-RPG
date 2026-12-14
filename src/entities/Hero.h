#pragma once
#include "entities/Entity.h"
#include "combat/Stamina.h"
#include "customization/CharacterAppearance.h"
#include <string>
#include <vector>

// Player character entity with progression, inventory, quests, and appearance.
struct Hero : public Entity {
    std::string cls;
    int         lvl        = 1;
    int         xp         = 0;
    int         xpMax      = 15;
    int         gold       = 0;
    int         potions    = 0;
    int         weapon     = 0; // 0=Fists 1=Dagger 2=Sword 3=Axe
    int         armor      = 0; // 0=None 1=Leather 2=Chain 3=Plate
    int         dungeon    = 0; // 0=Greenwood 1=Crypt 2=DragonPeak
    bool        poisoned   = false;
    int         pTurns     = 0;
    bool        q1         = false;
    bool        q2         = false;
    bool        q3         = false;
    int         gKills     = 0;
    long long   reactSumMs = 0;
    int         reactCount = 0;

    Stamina             stamina;
    CharacterAppearance appearance;

    void  initNew(const std::string& heroName, const std::string& heroCls);
    void  applyClassBonus();
    void  switchClass(const std::string& newCls, bool applyClassLook = true);
    float attackCadence() const;
    void  levelUp(std::vector<std::string>& outMsgs);
};
