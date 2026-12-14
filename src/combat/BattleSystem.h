#pragma once
#include "core/GameContext.h"
#include "entities/Enemy.h"

struct BattleActions {
    float moveDir    = 0.0f; // -1 left, +1 right
    bool  jump       = false;
    bool  dash       = false;
    bool  strike     = false;
    bool  special    = false;
    bool  guard      = false;
    bool  potion     = false;
    bool  run        = false;
    bool  toggleAuto = false;
};

// Real-time 2D physics action combat orchestrator: movement, jumping, dashing,
// swing hitboxes, class special skills, projectiles, stamina, guard/parry, and reactive enemy AI.
class BattleSystem {
public:
    static void  triggerRandomEvent(GameContext& ctx);
    static Enemy spawnEnemy(GameContext& ctx, bool forceBoss = false);
    static void  startBattle(GameContext& ctx, const Enemy& enemy, bool resetWave = true);
    static void  update(GameContext& ctx, float dt, const BattleActions& actions);
};
