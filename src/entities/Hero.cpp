#include "entities/Hero.h"
#include "customization/ClassDefinition.h"
#include <algorithm>

void Hero::initNew(const std::string& heroName, const std::string& heroCls) {
    *this      = Hero{};
    name       = heroName;
    cls        = heroCls;
    hp         = 50;
    maxHp      = 50;
    atk        = 10;
    def        = 2;
    lvl        = 1;
    xpMax      = 15;
    gold       = 0;
    potions    = 2;
    stamina.reset();
    appearance = CharacterAppearance::defaultForClass(heroCls);
    applyClassBonus();
}

void Hero::applyClassBonus() {
    const ClassDefinition& defInfo = ClassDefinition::get(cls);
    maxHp += defInfo.hpBonus;
    hp     = maxHp;
    atk   += defInfo.atkBonus;
    def   += defInfo.defBonus;
}

void Hero::switchClass(const std::string& newCls, bool applyClassLook) {
    if (cls == newCls) return;
    const ClassDefinition& oldDef = ClassDefinition::get(cls);
    const ClassDefinition& newDef = ClassDefinition::get(newCls);

    maxHp = std::max(10, maxHp - oldDef.hpBonus + newDef.hpBonus);
    atk   = std::max(1,  atk   - oldDef.atkBonus + newDef.atkBonus);
    def   = std::max(0,  def   - oldDef.defBonus + newDef.defBonus);
    hp    = std::min(maxHp, std::max(1, hp - oldDef.hpBonus + newDef.hpBonus));
    cls   = newDef.name;

    if (applyClassLook) {
        CharacterAppearance defApp = CharacterAppearance::defaultForClass(cls);
        appearance.capeIdx    = defApp.capeIdx;
        appearance.outfitIdx  = defApp.outfitIdx;
        appearance.bodyPreset = defApp.bodyPreset;
    }
}

float Hero::attackCadence() const {
    float baseCadence = 0.85f;
    switch (weapon) {
    case 1:  baseCadence = 0.50f; break; // Dagger: swift attacks
    case 2:  baseCadence = 0.80f; break; // Iron Sword: balanced cadence
    case 3:  baseCadence = 1.20f; break; // Battle Axe: heavy deliberate strikes
    default: baseCadence = 0.70f; break; // Fists
    }
    return baseCadence * ClassDefinition::get(cls).atkSpeedMult;
}

void Hero::levelUp(std::vector<std::string>& outMsgs) {
    while (xp >= xpMax) {
        xp -= xpMax;
        lvl++;
        xpMax  = lvl * 15;
        maxHp += 10;
        hp     = maxHp;
        atk   += 3;
        def   += 2;
        outMsgs.push_back("LEVEL UP!  Now Lv." + std::to_string(lvl) +
                          "  MaxHP+10  ATK+3  DEF+2");
    }
}
