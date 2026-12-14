#include "entities/Enemy.h"
#include <algorithm>
#include <utility>

Enemy::Enemy(std::string n, std::string r, int curHp, int mHp, int a, int d,
             int xpReward, int goldReward, bool poison)
    : rank(std::move(r)), xpR(xpReward), goldR(goldReward), canPoison(poison) {
    name  = std::move(n);
    hp    = curHp;
    maxHp = mHp;
    atk   = a;
    def   = d;
}

bool Enemy::isBoss() const {
    return rank == "Boss";
}

void Enemy::boostHealth(float mult) {
    maxHp = std::max(1, (int)(maxHp * mult));
    hp    = maxHp;
}

Color Enemy::rankColor() const {
    return colorForRank(rank);
}

Color Enemy::colorForRank(const std::string& rank) {
    if (rank == "Boss")    return { 220,  60,  80, 255 };
    if (rank == "Strong")  return { 200,  80,  60, 255 };
    if (rank == "UNIQUE")  return { 180,  60, 220, 255 };
    if (rank == "JACKPOT") return { 255, 200,  40, 255 };
    return { 160, 120,  80, 255 };
}
