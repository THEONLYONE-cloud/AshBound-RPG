#include "entities/Entity.h"
#include <algorithm>

bool Entity::isAlive() const {
    return hp > 0;
}

void Entity::takeDamage(int dmg) {
    hp = std::max(0, hp - dmg);
}

void Entity::heal(int amount) {
    if (amount > 0) {
        hp = std::min(maxHp, hp + amount);
    }
}

float Entity::hpRatio() const {
    if (maxHp <= 0) return 0.0f;
    return std::max(0.0f, std::min(1.0f, (float)hp / (float)maxHp));
}
