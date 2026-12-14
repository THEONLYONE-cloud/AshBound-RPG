#pragma once
#include "raylib.h"
#include "combat/HitBox.h"
#include "combat/ReflexSystem.h"
#include "combat/WeaponController.h"
#include "core/Timer.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <string>
#include <vector>

// Window & gameplay constants
constexpr int   SCREEN_W       = 1280;
constexpr int   SCREEN_H       = 720;
constexpr int   FPS            = 60;
constexpr float ENEMY_HP_MULT  = 10.0f;
constexpr float ENEMY_DMG_MULT = 1.25f;

// Shared UI color palette
constexpr Color C_BG       = {  12,  12,  20, 255 };
constexpr Color C_PANEL    = {  20,  22,  38, 255 };
constexpr Color C_BORDER   = {  60,  80, 140, 255 };
constexpr Color C_WHITE    = { 230, 230, 240, 255 };
constexpr Color C_GOLD     = { 255, 200,  60, 255 };
constexpr Color C_RED      = { 220,  60,  60, 255 };
constexpr Color C_GREEN    = {  60, 200,  80, 255 };
constexpr Color C_CYAN     = {  60, 200, 220, 255 };
constexpr Color C_PURPLE   = { 180,  80, 220, 255 };
constexpr Color C_ORANGE   = { 255, 140,  30, 255 };
constexpr Color C_GREY     = {  80,  80,  90, 255 };
constexpr Color C_DARKGREY = {  30,  30,  40, 255 };
constexpr Color C_YELLOW   = { 255, 240,  80, 255 };

// Equipment & dungeon lookup tables
inline constexpr const char* wName[4]  = { "Fists", "Dagger", "Iron Sword", "Battle Axe" };
inline constexpr int         wAtk[4]   = { 0, 3, 7, 12 };
inline constexpr int         wCrit[4]  = { 0, 10, 15, 8 };
inline constexpr int         wCost[4]  = { 0, 20, 60, 100 };

inline constexpr const char* aName[4]  = { "No Armor", "Leather", "Chain Mail", "Plate" };
inline constexpr int         aDef[4]   = { 0, 3, 6, 11 };
inline constexpr int         aCost[4]  = { 0, 30, 70, 130 };

inline constexpr const char* dName[3]  = { "Greenwood Forest", "Cursed Crypt", "Dragon Peak" };
inline constexpr int         dMinLv[3] = { 1, 1, 1 };

enum class ScreenID {
    MAIN_MENU,
    CLASS_SELECT,
    NAME_INPUT,
    CUSTOMIZE,
    HUB,
    EXPLORE,
    BATTLE,
    SHOP,
    STATS,
    QUESTS,
    DUNGEON_SEL,
    GAME_OVER,
    VICTORY,
    LEVEL_UP,
};

enum class BattlePhase {
    PLAYER_TURN,
    ANIM_PLAYER_ATK,
    ANIM_ENEMY_ATK,
    REFLEX_PROMPT,
    REFLEX_WAITING,
    ENEMY_DEAD,
    HERO_DEAD,
    RUN,
};

struct CombatProjectile {
    Vector2 pos      = {};
    Vector2 vel      = {};
    int     damage   = 0;
    bool    crit     = false;
    bool    isArrow  = false;
    bool    fromHero = true;
    bool    active   = false;
    Color   color    = WHITE;
};

struct FloatingText {
    Vector2     pos     = {};
    Vector2     vel     = {};
    std::string text;
    Color       color   = WHITE;
    float       life    = 0.0f;
    float       maxLife = 0.85f;
    int         size    = 22;
};

struct BattleState {
    BattlePhase      phase            = BattlePhase::PLAYER_TURN;
    int              turn             = 0;
    bool             autoBattle       = false; // Player-driven action combat by default
    WeaponController weapon;
    ReflexSystem     reflex;
    Timer            animTimer        = {};
    std::string      flashMsg;
    Color            flashColor       = C_WHITE;

    // 2D Physics (Arena floor at y = 460)
    float            heroXPos         = 260.0f;
    float            heroYPos         = 460.0f;
    float            heroVx           = 0.0f;
    float            heroVy           = 0.0f;
    int              heroFacing       = 1;     // +1 right, -1 left
    bool             heroGuarding     = false;
    float            guardHoldTime    = 0.0f;
    Timer            heroDashTimer    = {};
    Timer            heroDashCooldown = {};
    Timer            heroInvulnTimer  = {};

    float            enemyXPos        = 920.0f;
    float            enemyYPos        = 460.0f;
    float            enemyVx          = 0.0f;
    float            enemyVy          = 0.0f;
    int              enemyFacing      = -1;
    bool             enemyWindingUp   = false;
    Timer            enemyAtkTimer    = {};
    Timer            enemyWindupTimer = {};
    Timer            enemyRetreatTimer= {};
    Timer            enemyDodgeCd     = {};
    float            enemyMoveDir     = 0.0f;

    HitBox           heroHitbox       = {};
    HitBox           enemyHitbox      = {};
    std::vector<CombatProjectile> projectiles;
    std::vector<FloatingText>     floatingTexts;

    // Combat Juice, Combo, Special Skills & Multi-Wave Dungeon Runs
    Timer            hitStopTimer       = {};
    Timer            enemyHitFlashTimer = {};
    Timer            specialCooldown    = {};
    Timer            specialAnimTimer   = {};
    int              comboCount         = 0;
    Timer            comboTimer         = {};
    int              dungeonWave        = 1;
    int              maxDungeonWaves    = 3;

    float            shakeX           = 0.0f;
    Timer            shakeTimer       = {};
    int              bossPhase        = 1;
    bool             mimicBattle      = false;
    std::string      eventMsg;
    bool             eventPending     = false;

    int              xpGain           = 0;
    int              goldGain         = 0;
    int              shownXp          = 0;
    int              shownGold        = 0;

    bool             mimicUp          = false;
    bool             rareUp           = false;
};

struct MenuInputState {
    char inputBuf[64]  = {};
    int  inputLen      = 0;
    int  selectedClass = 0;
};

inline int rnd(int a, int b) {
    return a + rand() % (b - a + 1);
}

inline float myLerp(float a, float b, float t) {
    return a + (b - a) * t;
}

inline int decayDmg(int base, int round) {
    double mult = std::max(0.75, std::exp(-0.015 * round));
    return std::max(1, (int)(base * mult));
}

inline int scaleEnemyDamage(int dmg) {
    return std::max(1, (int)(dmg * ENEMY_DMG_MULT));
}
