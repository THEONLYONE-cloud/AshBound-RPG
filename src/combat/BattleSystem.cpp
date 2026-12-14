#include "combat/BattleSystem.h"
#include <algorithm>
#include <cmath>
#include <string>

namespace {
    constexpr float kGroundY = 460.0f;
    constexpr float kGravity = 1650.0f;

    Rectangle heroHurtbox(const BattleState& b) {
        return { b.heroXPos - 26.0f, b.heroYPos - 100.0f, 52.0f, 115.0f };
    }

    Rectangle enemyHurtbox(const BattleState& b) {
        return { b.enemyXPos - 34.0f, b.enemyYPos - 115.0f, 68.0f, 130.0f };
    }

    bool isRangedEnemy(const Enemy& e) {
        return e.name == "Lich" || e.name == "Dragon" || e.name == "Demon Lord" ||
               e.name == "Fire Imp" || e.name == "Wraith";
    }

    int enemyDodgeChance(const Enemy& e) {
        if (e.name == "Shadow Assassin" || e.isBoss()) return 75;
        if (e.name == "Goblin" || e.name == "Wraith" || e.name == "Fire Imp") return 65;
        if (e.name == "Orc" || e.name == "Troll" || e.name == "Skeleton" || e.name == "Wyvern") return 45;
        return 25; // Slime, Zombie
    }

    float moveToward(float cur, float target, float maxDelta) {
        if (cur < target) return std::min(target, cur + maxDelta);
        if (cur > target) return std::max(target, cur - maxDelta);
        return target;
    }

    void spawnFloatingText(BattleState& b, Vector2 pos, const std::string& text, Color col,
                           int size = 22, float maxLife = 0.85f) {
        FloatingText ft;
        ft.pos     = { pos.x + (float)rnd(-14, 14), pos.y };
        ft.vel     = { (float)rnd(-24, 24), -75.0f };
        ft.text    = text;
        ft.color   = col;
        ft.life    = maxLife;
        ft.maxLife = maxLife;
        ft.size    = size;
        b.floatingTexts.push_back(ft);
    }

    int computeHeroStrikeDamage(const Hero& h, const Enemy& e, int turnCount, bool& outCrit, bool& outBlk) {
        int base = std::max(2, h.atk + wAtk[h.weapon] - e.def + rnd(-1, 2));
        int cc   = wCrit[h.weapon] + (h.cls == "Archer" ? 30 : 0);
        outCrit  = rnd(1, 100) <= cc;
        if (outCrit) base = (int)(base * 1.5f);
        if (h.cls == "Mage") base += h.lvl * 2;
        int dmg = decayDmg(base, turnCount);
        outBlk  = !outCrit && rnd(1, 100) <= std::min(35, e.def * 3);
        if (outBlk) dmg = std::max(1, dmg / 2);
        return dmg;
    }

    void applyDamageToEnemy(GameContext& ctx, int dmg, bool crit) {
        Hero& h        = ctx.hero;
        Enemy& e       = ctx.currentEnemy;
        BattleState& b = ctx.battle;

        b.comboCount++;
        b.comboTimer.start(2.6f);
        float comboBonus = 1.0f + std::min(0.35f, (b.comboCount - 1) * 0.05f);
        dmg = std::max(1, (int)(dmg * comboBonus));

        b.turn++;
        e.takeDamage(dmg);
        ctx.audio.playHit();

        Color sparkCol = crit ? C_YELLOW : C_ORANGE;
        ctx.particles.spawn({ b.enemyXPos, b.enemyYPos - 45.f }, crit ? 22 : 12, sparkCol, crit ? 190.f : 110.f, 0.65f);
        b.shakeX = crit ? 7.0f : 3.0f;
        b.shakeTimer.start(crit ? 0.35f : 0.18f);
        b.hitStopTimer.start(crit ? 0.07f : 0.04f);
        b.enemyHitFlashTimer.start(0.12f);

        std::string popTxt = (crit ? "CRIT! -" : "-") + std::to_string(dmg);
        spawnFloatingText(b, { b.enemyXPos, b.enemyYPos - 100.0f }, popTxt,
                          crit ? C_YELLOW : C_WHITE, crit ? 28 : 22, 0.85f);

        b.flashMsg   = (crit ? "CRITICAL! -" : "-") + std::to_string(dmg) + " HP";
        b.flashColor = crit ? C_YELLOW : C_RED;
        b.animTimer.start(0.65f);

        if (h.poisoned && h.pTurns > 0) {
            h.takeDamage(3);
            h.pTurns--;
            ctx.particles.spawn({ b.heroXPos, b.heroYPos - 40.f }, 8, C_PURPLE);
            if (!h.pTurns) h.poisoned = false;
        }

        if (e.isBoss() && e.isAlive()) {
            double pct = (double)e.hp / e.maxHp * 100.0;
            if (pct <= 60 && pct > 30 && b.bossPhase == 1) {
                b.bossPhase = 2;
                e.atk += 3;
                ctx.showNotif(e.name + " ENRAGES! ATK+3");
                ctx.particles.spawn({ b.enemyXPos, b.enemyYPos - 40.f }, 20, C_RED);
            } else if (pct <= 30 && b.bossPhase == 2) {
                b.bossPhase = 3;
                e.atk += 5;
                ctx.showNotif(e.name + " DESPERATE MODE! ATK+5");
                ctx.particles.spawn({ b.enemyXPos, b.enemyYPos - 40.f }, 30, C_RED);
            }
        }

        // Physical knockback impulse + brief tactical retreat
        float kbDir = (b.enemyXPos >= b.heroXPos) ? 1.0f : -1.0f;
        b.enemyVx = kbDir * (crit ? 280.0f : 190.0f);
        if (b.enemyYPos >= kGroundY - 1.0f) {
            b.enemyVy = crit ? -220.0f : -130.0f;
        }
        b.enemyRetreatTimer.start(0.45f);
        b.enemyMoveDir = kbDir;
    }

    void applyDamageToHero(GameContext& ctx, int rawDmg, bool ult, bool allowBlock) {
        Hero& h        = ctx.hero;
        Enemy& e       = ctx.currentEnemy;
        BattleState& b = ctx.battle;

        if (b.heroInvulnTimer.active()) {
            spawnFloatingText(b, { b.heroXPos, b.heroYPos - 95.0f }, "DODGE!", C_CYAN, 22, 0.65f);
            b.flashMsg   = "DASH DODGE!";
            b.flashColor = C_CYAN;
            b.animTimer.start(0.5f);
            return;
        }

        if (allowBlock && b.heroGuarding && !ult) {
            ctx.audio.playParry();
            if (b.guardHoldTime <= 0.28f) {
                h.reactCount++;
                h.reactSumMs += (long long)(b.guardHoldTime * 1000.0f);
                b.hitStopTimer.start(0.06f);
                spawnFloatingText(b, { b.heroXPos, b.heroYPos - 105.0f }, "PARRY!", C_YELLOW, 28, 0.9f);
                b.flashMsg   = "PERFECT PARRY!";
                b.flashColor = C_YELLOW;
                b.animTimer.start(0.7f);
                ctx.particles.spawn({ b.heroXPos + b.heroFacing * 20.0f, b.heroYPos - 50.f }, 18, C_CYAN, 150.f, 0.5f);
                b.enemyVx = -b.enemyFacing * 280.0f;
                b.enemyVy = -180.0f;
            } else {
                int blockedDmg = std::max(1, rawDmg / 4);
                h.stamina.consume(12.0f);
                h.takeDamage(blockedDmg);
                spawnFloatingText(b, { b.heroXPos, b.heroYPos - 95.0f }, "BLOCK -" + std::to_string(blockedDmg), C_CYAN, 20, 0.75f);
                b.flashMsg   = "BLOCKED! -" + std::to_string(blockedDmg);
                b.flashColor = C_CYAN;
                b.animTimer.start(0.6f);
                ctx.particles.spawn({ b.heroXPos + b.heroFacing * 20.0f, b.heroYPos - 50.f }, 10, C_CYAN, 90.f, 0.45f);
                b.heroVx = b.enemyFacing * 150.0f;
            }
            return;
        }

        ctx.audio.playHit();
        h.takeDamage(rawDmg);
        b.comboCount = 0;
        b.comboTimer.reset();
        b.shakeX = ult ? 11.0f : 5.0f;
        b.shakeTimer.start(ult ? 0.6f : 0.28f);
        b.hitStopTimer.start(ult ? 0.08f : 0.045f);
        spawnFloatingText(b, { b.heroXPos, b.heroYPos - 100.0f }, "-" + std::to_string(rawDmg), C_RED, ult ? 28 : 22, 0.85f);
        b.flashMsg   = ult ? ("!!! ULTIMATE !!! -" + std::to_string(rawDmg)) : ("-" + std::to_string(rawDmg) + " HP");
        b.flashColor = C_RED;
        b.animTimer.start(0.75f);
        ctx.particles.spawn({ b.heroXPos, b.heroYPos - 45.f }, ult ? 24 : 12, C_RED, 130.f, 0.6f);

        // Knockback hop
        b.heroVx = b.enemyFacing * 220.0f;
        if (b.heroYPos >= kGroundY - 1.0f) b.heroVy = -180.0f;

        if (e.canPoison && !h.poisoned && rnd(1, 4) == 1) {
            h.poisoned = true;
            h.pTurns   = 3;
            ctx.showNotif("*** POISONED! ***");
            ctx.particles.spawn({ b.heroXPos, b.heroYPos - 30.f }, 10, C_PURPLE);
        }
    }

    void resolveVictory(GameContext& ctx) {
        Hero& h        = ctx.hero;
        Enemy& e       = ctx.currentEnemy;
        BattleState& b = ctx.battle;

        h.xp   += e.xpR;
        h.gold += e.goldR;
        if (e.name == "Goblin") h.gKills++;
        if (e.name == "Dragon" && !h.q3) {
            h.q3    = true;
            h.maxHp += 15;
            h.hp    = h.maxHp;
            ctx.showNotif("Quest 3 Complete! +15 MaxHP!");
        }

        // Multi-wave Dungeon Run: advance to next wave until Wave 3 Boss is cleared
        if (!b.mimicBattle && b.dungeonWave < b.maxDungeonWaves) {
            b.dungeonWave++;
            int waveHeal = std::max(10, (int)(h.maxHp * 0.18f));
            h.heal(waveHeal);
            bool nextIsBoss = (b.dungeonWave == b.maxDungeonWaves);
            Enemy nextEnemy = BattleSystem::spawnEnemy(ctx, nextIsBoss);
            int savedXp   = b.xpGain + nextEnemy.xpR;
            int savedGold = b.goldGain + nextEnemy.goldR;
            BattleSystem::startBattle(ctx, nextEnemy, false);
            b.xpGain   = savedXp;
            b.goldGain = savedGold;
            ctx.showNotif(nextIsBoss
                ? ("BOSS WAVE " + std::to_string(b.dungeonWave) + "/" + std::to_string(b.maxDungeonWaves) + "! +" + std::to_string(waveHeal) + " HP")
                : ("WAVE " + std::to_string(b.dungeonWave) + "/" + std::to_string(b.maxDungeonWaves) + "! +" + std::to_string(waveHeal) + " HP"),
                2.0f);
            ctx.particles.spawn({ b.heroXPos, b.heroYPos - 45.f }, 16, C_GREEN, 100.f, 0.7f);
            return;
        }

        b.shownXp   = 0;
        b.shownGold = 0;
        size_t prevLvls = ctx.levelUpMsgs.size();
        h.levelUp(ctx.levelUpMsgs);
        if (ctx.levelUpMsgs.size() > prevLvls) {
            ctx.audio.playLevelUp();
        }
        ctx.levelUpIdx = 0;
        ctx.requestScreen(ScreenID::VICTORY);
    }
}

void BattleSystem::triggerRandomEvent(GameContext& ctx) {
    Hero& h        = ctx.hero;
    BattleState& b = ctx.battle;
    if (rnd(1, 10) > 4) {
        b.eventPending = false;
        b.eventMsg.clear();
        return;
    }
    int e = rnd(1, 6);
    if      (e == 1) { int g = rnd(10, 20); h.gold += g; b.eventMsg = "Found a coin pouch! +" + std::to_string(g) + "G"; }
    else if (e == 2) { h.hp = h.maxHp; b.eventMsg = "Glowing spring! HP fully restored!"; }
    else if (e == 3) { int d = rnd(3, 8); h.hp = std::max(1, h.hp - d); b.eventMsg = "Triggered a trap! -" + std::to_string(d) + " HP"; }
    else if (e == 4) { h.atk += 2; b.eventMsg = "A sage blesses your weapon! +2 ATK"; }
    else if (e == 5) { b.rareUp = true;  b.eventMsg = "Cursed zone! A dark presence lingers..."; }
    else             { b.mimicUp = true; b.eventMsg = "A chest begins to shake... MIMIC!"; }
    b.eventPending = true;
}

Enemy BattleSystem::spawnEnemy(GameContext& ctx, bool forceBoss) {
    int lvl = ctx.hero.lvl;
    int dng = ctx.hero.dungeon;
    BattleState& b = ctx.battle;

    Enemy chosen;
    if (!forceBoss && b.mimicUp) {
        b.mimicUp = false;
        chosen = { "Golden Mimic", "JACKPOT", 40 + lvl * 4, 40 + lvl * 4, 0, 1, 5, 300, false };
        chosen.boostHealth(ENEMY_HP_MULT);
        return chosen;
    }
    if (!forceBoss && b.rareUp) {
        b.rareUp = false;
        chosen = { "Shadow Assassin", "UNIQUE", 35 + lvl * 5, 35 + lvl * 5, 14 + lvl, 2, 90, 120, true };
        chosen.boostHealth(ENEMY_HP_MULT);
        return chosen;
    }
    Enemy g[3][4] = {
        { { "Slime",      "Weak",   18 + lvl * 3, 18 + lvl * 3,  6 + lvl, 0,  12,  6, false },
          { "Goblin",     "Normal", 27 + lvl * 4, 27 + lvl * 4, 10 + lvl, 1,  24, 12, false },
          { "Orc",        "Strong", 45 + lvl * 6, 45 + lvl * 6, 17 + lvl, 3,  42, 18, false },
          { "Troll",      "Strong", 50 + lvl * 6, 50 + lvl * 6, 15 + lvl, 4,  36, 22, false } },
        { { "Skeleton",   "Normal", 33 + lvl * 4, 33 + lvl * 4, 13 + lvl, 2,  30, 14, true  },
          { "Zombie",     "Normal", 40 + lvl * 4, 40 + lvl * 4, 12 + lvl, 1,  34, 17, false },
          { "Wraith",     "Strong", 50 + lvl * 6, 50 + lvl * 6, 19 + lvl, 3,  48, 24, true  },
          { "Lich",       "Boss",   80 + lvl * 7, 80 + lvl * 7, 25 + lvl, 5,  85, 42, true  } },
        { { "Fire Imp",   "Normal", 37 + lvl * 4, 37 + lvl * 4, 17 + lvl, 2,  36, 18, false },
          { "Wyvern",     "Strong", 58 + lvl * 6, 58 + lvl * 6, 22 + lvl, 4,  60, 30, false },
          { "Dragon",     "Boss",   90 + lvl * 7, 90 + lvl * 7, 28 + lvl, 6,  96, 48, false },
          { "Demon Lord", "Boss",  115 + lvl * 8,115 + lvl * 8, 34 + lvl, 7, 120, 60, true  } }
    };
    int idx = forceBoss ? 3 : rnd(0, std::min(2, std::max(1, lvl / 2)));
    chosen = g[dng][idx];
    chosen.boostHealth(ENEMY_HP_MULT);
    return chosen;
}

void BattleSystem::startBattle(GameContext& ctx, const Enemy& enemy, bool resetWave) {
    BattleState& b   = ctx.battle;
    ctx.currentEnemy = enemy;
    ctx.hero.stamina.reset();

    if (resetWave) {
        b.dungeonWave     = 1;
        b.maxDungeonWaves = 3;
        b.comboCount      = 0;
        b.comboTimer.reset();
        b.floatingTexts.clear();
    }

    b.phase            = BattlePhase::PLAYER_TURN;
    b.turn             = 0;
    b.weapon.reset();
    b.reflex.reset();
    b.animTimer.reset();
    b.flashMsg.clear();
    b.hitStopTimer.reset();
    b.enemyHitFlashTimer.reset();
    b.specialCooldown.reset();
    b.specialAnimTimer.reset();

    b.heroXPos         = 260.0f;
    b.heroYPos         = kGroundY;
    b.heroVx           = 0.0f;
    b.heroVy           = 0.0f;
    b.heroFacing       = 1;
    b.heroGuarding     = false;
    b.guardHoldTime    = 0.0f;
    b.heroDashTimer.reset();
    b.heroDashCooldown.reset();
    b.heroInvulnTimer.reset();

    b.enemyXPos        = 920.0f;
    b.enemyYPos        = kGroundY;
    b.enemyVx          = 0.0f;
    b.enemyVy          = 0.0f;
    b.enemyFacing      = -1;
    b.enemyWindingUp   = false;
    b.enemyAtkTimer.start(1.0f);
    b.enemyWindupTimer.reset();
    b.enemyRetreatTimer.reset();
    b.enemyDodgeCd.reset();
    b.enemyMoveDir     = 0.0f;

    b.heroHitbox       = {};
    b.enemyHitbox      = {};
    b.projectiles.clear();
    b.shakeX           = 0.0f;
    b.shakeTimer.reset();
    b.bossPhase        = 1;
    b.mimicBattle      = (enemy.name == "Golden Mimic");
    b.xpGain           = enemy.xpR;
    b.goldGain         = enemy.goldR;
    b.shownXp          = 0;
    b.shownGold        = 0;
    ctx.requestScreen(ScreenID::BATTLE);
}

void BattleSystem::update(GameContext& ctx, float dt, const BattleActions& actions) {
    Hero& h        = ctx.hero;
    Enemy& e       = ctx.currentEnemy;
    BattleState& b = ctx.battle;

    // Update Floating Combat Text even during hit-stop
    for (auto& ft : b.floatingTexts) {
        ft.pos.x += ft.vel.x * dt;
        ft.pos.y += ft.vel.y * dt;
        ft.vel.y += 95.0f * dt; // subtle gravity arc
        ft.life  -= dt;
    }
    b.floatingTexts.erase(
        std::remove_if(b.floatingTexts.begin(), b.floatingTexts.end(),
                       [](const FloatingText& ft) { return ft.life <= 0.0f; }),
        b.floatingTexts.end()
    );

    // Brief Hit-Stop freeze frame for weighty impact feel
    if (b.hitStopTimer.active()) {
        b.hitStopTimer.update(dt);
        b.shakeTimer.update(dt);
        if (b.shakeTimer.finished()) b.shakeX = 0.0f;
        return;
    }

    // Timers
    if (b.shakeTimer.active()) {
        b.shakeTimer.update(dt);
        if (b.shakeTimer.finished()) b.shakeX = 0.0f;
    }
    if (b.animTimer.active()) {
        b.animTimer.update(dt);
        if (b.animTimer.finished()) b.flashMsg.clear();
    }
    b.heroDashTimer.update(dt);
    b.heroDashCooldown.update(dt);
    b.heroInvulnTimer.update(dt);
    b.enemyHitFlashTimer.update(dt);
    b.specialCooldown.update(dt);
    b.specialAnimTimer.update(dt);
    if (b.comboTimer.active()) {
        b.comboTimer.update(dt);
        if (b.comboTimer.finished()) b.comboCount = 0;
    }

    if (actions.toggleAuto) {
        b.autoBattle = !b.autoBattle;
        ctx.showNotif(b.autoBattle ? "AUTO-ASSIST ENABLED" : "FULL MANUAL ACTION");
    }

    // Potions & Run
    if (actions.potion) {
        if (h.potions > 0) {
            if (h.poisoned) { h.poisoned = false; h.pTurns = 0; }
            int hl = rnd(20, 35);
            h.heal(hl);
            h.potions--;
            ctx.particles.spawn({ b.heroXPos, b.heroYPos - 45.f }, 15, C_GREEN, 80.f, 0.6f);
            b.flashMsg   = "+" + std::to_string(hl) + " HP Healed!";
            b.flashColor = C_GREEN;
            b.animTimer.start(0.9f);
        } else {
            ctx.showNotif("No potions left!");
        }
    }
    if (actions.run) {
        if (rnd(1, 4) == 1) {
            int ed = scaleEnemyDamage(std::max(1, e.atk - h.def + rnd(-2, 3)));
            applyDamageToHero(ctx, ed, false, false);
            if (!h.isAlive()) {
                ctx.requestScreen(ScreenID::GAME_OVER);
                return;
            }
        } else {
            ctx.requestScreen(ScreenID::HUB);
            return;
        }
    }

    // Hero Guard & Stamina
    bool heroGrounded = (b.heroYPos >= kGroundY - 0.5f);
    b.heroGuarding = actions.guard && b.weapon.isIdle() && !b.heroDashTimer.active() && h.stamina.canAct(4.0f);
    if (b.heroGuarding) {
        b.guardHoldTime += dt;
        h.stamina.update(dt * 0.25f);
    } else {
        b.guardHoldTime = 0.0f;
        if (b.weapon.isIdle() && !b.heroDashTimer.active()) {
            h.stamina.update(dt);
        }
    }

    // Hero Jump & Dodge Dash
    if (actions.jump && heroGrounded && !b.heroDashTimer.active()) {
        b.heroVy = -590.0f;
        ctx.particles.spawn({ b.heroXPos, kGroundY + 10.f }, 6, C_GREY, 70.f, 0.35f);
    }
    if (actions.dash && b.heroDashCooldown.finished() && h.stamina.canAct(20.0f)) {
        h.stamina.consume(20.0f);
        float dashDir = (std::abs(actions.moveDir) > 0.01f) ? actions.moveDir : (float)b.heroFacing;
        b.heroFacing  = (dashDir > 0.0f) ? 1 : -1;
        b.heroVx      = dashDir * 660.0f;
        b.heroDashTimer.start(0.18f);
        b.heroDashCooldown.start(0.55f);
        b.heroInvulnTimer.start(0.24f);
        ctx.particles.spawn({ b.heroXPos, b.heroYPos - 35.f }, 12, C_CYAN, 130.f, 0.4f);
    }

    // Hero 2D Movement Physics (acceleration + friction + gravity)
    if (!b.heroDashTimer.active()) {
        float maxSpeed = b.heroGuarding ? 135.0f : (h.cls == "Archer" ? 310.0f : 265.0f);
        float targetVx = actions.moveDir * maxSpeed;
        float accel    = (std::abs(actions.moveDir) > 0.01f)
                       ? (heroGrounded ? 2400.0f : 1400.0f)
                       : (heroGrounded ? 2600.0f : 500.0f);
        b.heroVx = moveToward(b.heroVx, targetVx, accel * dt);
        if (std::abs(actions.moveDir) > 0.01f) {
            b.heroFacing = (actions.moveDir > 0.0f) ? 1 : -1;
        }
    } else {
        ctx.particles.spawn({ b.heroXPos, b.heroYPos - 35.f }, 1, C_CYAN, 40.f, 0.25f);
    }

    b.heroVy   += kGravity * dt;
    b.heroXPos  = std::clamp(b.heroXPos + b.heroVx * dt, 70.0f, 1210.0f);
    b.heroYPos += b.heroVy * dt;
    if (b.heroYPos >= kGroundY) {
        b.heroYPos = kGroundY;
        b.heroVy   = 0.0f;
    }

    // Hero Special Skill [ E ] (40 Stamina, 2.5s CD)
    if (actions.special && b.specialCooldown.finished() && !b.heroGuarding) {
        constexpr float kSpecStamina = 40.0f;
        if (h.stamina.canAct(kSpecStamina)) {
            h.stamina.consume(kSpecStamina);
            b.specialCooldown.start(2.5f);
            b.specialAnimTimer.start(0.32f);
            ctx.audio.playClassAttack(h.cls);

            if (h.cls == "Warrior") {
                // Whirlwind Cleave: lunge forward + wide 165px 1.75x AoE slash
                b.heroVx = b.heroFacing * 520.0f;
                b.heroDashTimer.start(0.18f);
                b.heroInvulnTimer.start(0.22f);
                ctx.particles.spawn({ b.heroXPos + b.heroFacing * 45.0f, b.heroYPos - 45.0f }, 26, C_GOLD, 210.f, 0.55f);
                spawnFloatingText(b, { b.heroXPos, b.heroYPos - 115.0f }, "CLEAVE!", C_GOLD, 24, 0.7f);
                Rectangle cleaveBox = {
                    b.heroXPos - (b.heroFacing > 0 ? 30.0f : 145.0f),
                    b.heroYPos - 115.0f, 175.0f, 120.0f
                };
                if (CheckCollisionRecs(cleaveBox, enemyHurtbox(b))) {
                    bool crit = false, blk = false;
                    int dmg = (int)(computeHeroStrikeDamage(h, e, b.turn, crit, blk) * 1.75f);
                    applyDamageToEnemy(ctx, dmg, true);
                }
            } else if (h.cls == "Mage") {
                // Arcane Nova: 3-bolt fan spread
                ctx.particles.spawn({ b.heroXPos + b.heroFacing * 30.0f, b.heroYPos - 48.0f }, 22, C_PURPLE, 180.f, 0.5f);
                spawnFloatingText(b, { b.heroXPos, b.heroYPos - 115.0f }, "ARCANE NOVA!", C_PURPLE, 24, 0.7f);
                float vyOffsets[3] = { -110.0f, 0.0f, 110.0f };
                for (float vyOff : vyOffsets) {
                    bool crit = false, blk = false;
                    int dmg = computeHeroStrikeDamage(h, e, b.turn, crit, blk);
                    b.projectiles.push_back({
                        { b.heroXPos + b.heroFacing * 34.0f, b.heroYPos - 48.0f },
                        { b.heroFacing * 640.0f, vyOff },
                        dmg, crit, false, true, true, Color{ 205, 110, 255, 255 }
                    });
                }
            } else {
                // Archer: Triple Volley
                ctx.particles.spawn({ b.heroXPos + b.heroFacing * 30.0f, b.heroYPos - 48.0f }, 16, C_GOLD, 160.f, 0.45f);
                spawnFloatingText(b, { b.heroXPos, b.heroYPos - 115.0f }, "TRIPLE VOLLEY!", C_GOLD, 24, 0.7f);
                float vyOffsets[3] = { -95.0f, 0.0f, 95.0f };
                for (float vyOff : vyOffsets) {
                    bool crit = false, blk = false;
                    int dmg = computeHeroStrikeDamage(h, e, b.turn, crit, blk);
                    b.projectiles.push_back({
                        { b.heroXPos + b.heroFacing * 34.0f, b.heroYPos - 48.0f },
                        { b.heroFacing * 760.0f, vyOff },
                        dmg, crit, true, true, true, Color{ 245, 225, 140, 255 }
                    });
                }
            }
        } else {
            ctx.showNotif("Need 40 Stamina for Special!", 0.7f);
        }
    }

    // Hero Swing Trigger
    float distToEnemy = std::abs(b.enemyXPos - b.heroXPos);
    bool autoInRange  = (h.cls == "Warrior") ? (distToEnemy <= 115.0f) : (distToEnemy <= 520.0f);
    bool wantSwing    = actions.strike || (b.autoBattle && autoInRange);

    if (wantSwing && b.weapon.isIdle() && !b.heroGuarding) {
        constexpr float kSwingStamina = 16.0f;
        if (h.stamina.canAct(kSwingStamina)) {
            if (b.autoBattle && !actions.strike) {
                b.heroFacing = (b.enemyXPos >= b.heroXPos) ? 1 : -1;
            }
            h.stamina.consume(kSwingStamina);
            b.weapon.startSwing(h.attackCadence());
        } else if (actions.strike) {
            ctx.showNotif("Not enough stamina!", 0.7f);
        }
    }

    bool enteredSwing = b.weapon.update(dt);
    if (enteredSwing) {
        ctx.audio.playClassAttack(h.cls);
        if (h.cls == "Mage" || h.cls == "Archer") {
            bool crit = false, blk = false;
            int dmg = computeHeroStrikeDamage(h, e, b.turn, crit, blk);
            bool isArrow = (h.cls == "Archer");
            float spd    = isArrow ? 700.0f : 580.0f;
            Color pCol   = isArrow ? Color{ 235, 225, 180, 255 } : Color{ 190, 95, 255, 255 };
            b.projectiles.push_back({
                { b.heroXPos + b.heroFacing * 34.0f, b.heroYPos - 48.0f },
                { b.heroFacing * spd, 0.0f },
                dmg, crit, isArrow, true, true, pCol
            });
        }
    }

    // Active Warrior Sword HitBox
    if (h.cls == "Warrior" && b.weapon.isHitting()) {
        float hx = (b.heroFacing > 0) ? (b.heroXPos + 15.0f) : (b.heroXPos - 125.0f);
        b.heroHitbox = { { hx, b.heroYPos - 100.0f, 110.0f, 100.0f }, true, 0 };

        if (!b.weapon.hitRegistered && b.heroHitbox.overlaps(enemyHurtbox(b))) {
            b.weapon.hitRegistered = true;
            bool crit = false, blk = false;
            int dmg = computeHeroStrikeDamage(h, e, b.turn, crit, blk);
            applyDamageToEnemy(ctx, dmg, crit);
        }
    } else {
        b.heroHitbox.active = false;
    }

    // Update Projectiles (Hero & Enemy)
    Rectangle eBox = enemyHurtbox(b);
    Rectangle hBox = heroHurtbox(b);
    for (auto& p : b.projectiles) {
        if (!p.active) continue;
        p.pos.x += p.vel.x * dt;
        p.pos.y += p.vel.y * dt;

        Rectangle pRect = { p.pos.x - 10.0f, p.pos.y - 6.0f, 20.0f, 12.0f };
        if (p.fromHero && CheckCollisionRecs(pRect, eBox)) {
            p.active = false;
            applyDamageToEnemy(ctx, p.damage, p.crit);
        } else if (!p.fromHero && CheckCollisionRecs(pRect, hBox)) {
            p.active = false;
            applyDamageToHero(ctx, p.damage, false, true);
        } else if (p.pos.x < 0.0f || p.pos.x > (float)SCREEN_W) {
            p.active = false;
        }
    }
    b.projectiles.erase(
        std::remove_if(b.projectiles.begin(), b.projectiles.end(),
                       [](const CombatProjectile& p) { return !p.active; }),
        b.projectiles.end()
    );

    if (!e.isAlive()) {
        resolveVictory(ctx);
        return;
    }

    // Enemy Reactive Dodge, Retreat, Jump, Lunge & Ranged AI
    b.enemyFacing = (b.heroXPos >= b.enemyXPos) ? 1 : -1;
    b.enemyAtkTimer.update(dt);
    b.enemyDodgeCd.update(dt);
    b.enemyRetreatTimer.update(dt);

    bool enemyGrounded = (b.enemyYPos >= kGroundY - 0.5f);

    // Check if Hero is swinging nearby or shooting a projectile at Enemy
    bool projectileThreat = false;
    for (const auto& p : b.projectiles) {
        if (!p.fromHero || !p.active) continue;
        float dx = b.enemyXPos - p.pos.x;
        bool headingToEnemy = (dx * p.vel.x > 0.0f) && (std::abs(dx) < 190.0f);
        if (headingToEnemy && std::abs(p.pos.y - (b.enemyYPos - 50.0f)) < 55.0f) {
            projectileThreat = true;
            break;
        }
    }
    bool meleeThreat = (b.weapon.isWinding() || b.weapon.isHitting()) && (distToEnemy < 155.0f);

    if ((meleeThreat || projectileThreat) && b.enemyDodgeCd.finished() &&
        !b.enemyWindingUp && !b.mimicBattle && enemyGrounded) {
        b.enemyDodgeCd.start(e.isBoss() ? 1.5f : 2.2f);
        if (rnd(1, 100) <= enemyDodgeChance(e)) {
            float awayDir = (b.enemyXPos >= b.heroXPos) ? 1.0f : -1.0f;
            // If near arena wall, leap inward over Hero instead of backing into corner!
            if ((awayDir > 0.0f && b.enemyXPos > 1060.0f) || (awayDir < 0.0f && b.enemyXPos < 220.0f)) {
                b.enemyVx = -awayDir * 340.0f;
                b.enemyVy = -520.0f;
            } else if (projectileThreat || rnd(1, 2) == 1) {
                // Jump-evade backwards
                b.enemyVx = awayDir * 300.0f;
                b.enemyVy = -460.0f;
            } else {
                // Quick backstep dash
                b.enemyVx = awayDir * 430.0f;
                b.enemyRetreatTimer.start(0.45f);
                b.enemyMoveDir = awayDir;
            }
            ctx.particles.spawn({ b.enemyXPos, kGroundY + 10.f }, 8, C_GREY, 90.f, 0.35f);
        }
    }

    if (b.enemyWindingUp) {
        b.enemyWindupTimer.update(dt);
        b.enemyVx = moveToward(b.enemyVx, 0.0f, 1800.0f * dt);
        if (b.enemyWindupTimer.finished()) {
            b.enemyWindingUp = false;
            float distNow = std::abs(b.heroXPos - b.enemyXPos);

            if (isRangedEnemy(e) && distNow > 155.0f && e.atk > 0) {
                // Ranged Dark Bolt / Fireball
                int ed = scaleEnemyDamage(std::max(1, e.atk - h.def - aDef[h.armor] + rnd(-2, 3)));
                Color shotCol = (e.name == "Dragon" || e.name == "Fire Imp") ? C_ORANGE : C_PURPLE;
                b.projectiles.push_back({
                    { b.enemyXPos + b.enemyFacing * 32.0f, b.enemyYPos - 52.0f },
                    { b.enemyFacing * 430.0f, 0.0f },
                    ed, false, false, false, true, shotCol
                });
            } else {
                // Lunge melee strike
                b.enemyVx = b.enemyFacing * 340.0f;
                float ex = (b.enemyFacing > 0) ? (b.enemyXPos + 8.0f) : (b.enemyXPos - 105.0f);
                b.enemyHitbox = { { ex, b.enemyYPos - 105.0f, 97.0f, 110.0f }, true, 0 };

                if (b.enemyHitbox.overlaps(heroHurtbox(b))) {
                    int ed = scaleEnemyDamage(std::max(1, e.atk - h.def - aDef[h.armor] + rnd(-2, 3)));
                    bool ult = (e.isBoss() && b.bossPhase == 3 && rnd(1, 3) == 1);
                    if (ult) ed *= 2;
                    applyDamageToHero(ctx, ed, ult, true);
                } else {
                    b.flashMsg   = "DODGED!";
                    b.flashColor = C_CYAN;
                    b.animTimer.start(0.55f);
                }
            }

            b.enemyHitbox.active = false;
            b.enemyMoveDir = (float)(-b.enemyFacing);
            b.enemyRetreatTimer.start(0.45f);
            b.enemyAtkTimer.start(e.isBoss() ? 1.0f : 1.45f);
        }
    } else if (b.enemyRetreatTimer.active()) {
        float retreatSpd = e.isBoss() ? 175.0f : 135.0f;
        if (enemyGrounded) {
            b.enemyVx = moveToward(b.enemyVx, b.enemyMoveDir * retreatSpd, 1500.0f * dt);
        }
    } else {
        b.enemyHitbox.active = false;
        float aiSpd = (e.name == "Shadow Assassin") ? 235.0f : (e.isBoss() ? 185.0f : 145.0f);
        if (b.mimicBattle) aiSpd = 100.0f;

        float attackRange = (isRangedEnemy(e) && b.enemyAtkTimer.finished()) ? 440.0f : 86.0f;
        if (distToEnemy > attackRange) {
            float dir = (b.heroXPos > b.enemyXPos) ? 1.0f : -1.0f;
            b.enemyVx = moveToward(b.enemyVx, dir * aiSpd, 1400.0f * dt);
        } else {
            b.enemyVx = moveToward(b.enemyVx, 0.0f, 1800.0f * dt);
            if (e.atk > 0 && b.enemyAtkTimer.finished()) {
                b.enemyWindingUp = true;
                b.enemyWindupTimer.start(e.isBoss() ? 0.48f : 0.58f);
            }
        }
    }

    // Apply 2D Enemy Velocity + Gravity
    b.enemyVy   += kGravity * dt;
    b.enemyXPos  = std::clamp(b.enemyXPos + b.enemyVx * dt, 70.0f, 1210.0f);
    b.enemyYPos += b.enemyVy * dt;
    if (b.enemyYPos >= kGroundY) {
        b.enemyYPos = kGroundY;
        b.enemyVy   = 0.0f;
    }

    if (!h.isAlive()) {
        ctx.requestScreen(ScreenID::GAME_OVER);
    }
}
