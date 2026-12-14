#pragma once
#include "entities/Entity.h"
#include <string>

// Opponent entity with rank metadata, rewards, and status traits.
struct Enemy : public Entity {
    std::string rank;
    int         xpR       = 0;
    int         goldR     = 0;
    bool        canPoison = false;

    Enemy() = default;
    Enemy(std::string n, std::string r, int curHp, int mHp, int a, int d,
          int xpReward, int goldReward, bool poison);

    bool         isBoss() const;
    void         boostHealth(float mult);
    Color        rankColor() const;
    static Color colorForRank(const std::string& rank);
};
