#include "persistence/SaveManager.h"
#include <fstream>

void SaveManager::save(const Hero& h) {
    std::ofstream f("save.txt");
    const auto& a = h.appearance;
    f << h.name   << "\n" << h.cls << "\n"
      << h.hp     << " " << h.maxHp << " " << h.atk << " " << h.def << "\n"
      << h.lvl    << " " << h.xp    << " " << h.xpMax << "\n"
      << h.gold   << " " << h.potions << "\n"
      << h.weapon << " " << h.armor   << " " << h.dungeon << "\n"
      << h.poisoned << " " << h.pTurns << "\n"
      << h.q1 << " " << h.q2 << " " << h.q3 << " " << h.gKills << "\n"
      << h.reactSumMs << " " << h.reactCount << "\n"
      << a.skinIdx << " " << a.hairIdx << " " << a.hairStyle << " "
      << a.capeIdx << " " << a.eyeIdx  << " " << a.outfitIdx << " "
      << a.bodyPreset << " " << a.facePreset << " " << (a.showHeadgear ? 1 : 0) << "\n";
}

bool SaveManager::load(Hero& h) {
    std::ifstream f("save.txt");
    if (!f) return false;
    if (!std::getline(f, h.name) || !std::getline(f, h.cls)) return false;
    if (!(f >> h.hp >> h.maxHp >> h.atk >> h.def))            return false;
    if (!(f >> h.lvl >> h.xp >> h.xpMax))                     return false;
    if (!(f >> h.gold >> h.potions))                          return false;
    if (!(f >> h.weapon >> h.armor >> h.dungeon))             return false;
    if (!(f >> h.poisoned >> h.pTurns))                       return false;
    if (!(f >> h.q1 >> h.q2 >> h.q3 >> h.gKills))             return false;
    if (!(f >> h.reactSumMs >> h.reactCount)) {
        h.reactSumMs = 0;
        h.reactCount = 0;
    }
    h.appearance = CharacterAppearance::defaultForClass(h.cls);
    int hg = 1;
    if (f >> h.appearance.skinIdx >> h.appearance.hairIdx >> h.appearance.hairStyle
          >> h.appearance.capeIdx >> h.appearance.eyeIdx  >> h.appearance.outfitIdx
          >> h.appearance.bodyPreset >> h.appearance.facePreset >> hg) {
        h.appearance.showHeadgear = (hg != 0);
    }
    return true;
}
