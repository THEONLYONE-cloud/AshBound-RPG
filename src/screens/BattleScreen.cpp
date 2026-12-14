#include "screens/BattleScreen.h"
#include "combat/BattleSystem.h"
#include "core/GameContext.h"
#include "renderer/SpriteCompositor.h"
#include "ui/UIHelpers.h"
#include <algorithm>
#include <cmath>
#include <string>

void ExploreScreen::update(GameContext& ctx, float /*dt*/) {
    bool clickCont = ctx.input.isClicked({ SCREEN_W / 2.f - 180.f, SCREEN_H / 2.f + 50.f, 360.f, 46.f });
    if (ctx.input.confirmPressed() || IsKeyPressed(KEY_SPACE) || clickCont) {
        ctx.battle.eventPending = false;
        Enemy e = BattleSystem::spawnEnemy(ctx);
        BattleSystem::startBattle(ctx, e);
    }
}

void ExploreScreen::draw(GameContext& ctx) {
    UI::drawBackground(ctx);
    UI::drawPanel(SCREEN_W / 2 - 350, SCREEN_H / 2 - 130, 700, 260, C_GOLD);
    UI::drawShadowText("FATE ENCOUNTER", SCREEN_W / 2 - MeasureText("FATE ENCOUNTER", 32) / 2,
                       SCREEN_H / 2 - 112, 32, C_GOLD);
    DrawLine(SCREEN_W / 2 - 310, SCREEN_H / 2 - 68, SCREEN_W / 2 + 310, SCREEN_H / 2 - 68, C_BORDER);
    DrawText(ctx.battle.eventMsg.c_str(),
             SCREEN_W / 2 - MeasureText(ctx.battle.eventMsg.c_str(), 22) / 2,
             SCREEN_H / 2 - 48, 22, C_WHITE);

    UI::drawButton(ctx, { SCREEN_W / 2.f - 180.f, SCREEN_H / 2.f + 50.f, 360.f, 46.f },
                   "[ ENTER / CLICK ] Continue", C_GREEN, 20);
}

void BattleScreen::onExit(GameContext& ctx) {
    ctx.battle.heroXPos  = 260.0f;
    ctx.battle.heroYPos  = 460.0f;
    ctx.battle.enemyXPos = 920.0f;
    ctx.battle.enemyYPos = 460.0f;
    ctx.battle.projectiles.clear();
}

void BattleScreen::update(GameContext& ctx, float dt) {
    BattleActions actions;

    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))  actions.moveDir -= 1.0f;
    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) actions.moveDir += 1.0f;

    bool clickPot  = ctx.input.isClicked({ 740.f, 560.f, 220.f, 42.f });
    bool clickRun  = ctx.input.isClicked({ 975.f, 560.f, 220.f, 42.f });
    bool clickAuto = ctx.input.isClicked({ 740.f, 612.f, 455.f, 36.f });

    Vector2 mp = GetMousePosition();
    bool mouseInArena = (mp.y < 510.0f);

    actions.jump       = IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP);
    actions.dash       = IsKeyPressed(KEY_Q) || IsKeyPressed(KEY_LEFT_CONTROL);
    actions.special    = IsKeyPressed(KEY_E);
    actions.toggleAuto = IsKeyPressed(KEY_T) || clickAuto;
    actions.potion     = IsKeyPressed(KEY_TWO)   || IsKeyPressed(KEY_KP_2) || clickPot;
    actions.run        = IsKeyPressed(KEY_THREE) || IsKeyPressed(KEY_KP_3) || clickRun;
    actions.guard      = IsMouseButtonDown(MOUSE_BUTTON_RIGHT) || IsKeyDown(KEY_S) || IsKeyDown(KEY_LEFT_SHIFT);
    actions.strike     = IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_J) || IsKeyPressed(KEY_ONE) ||
                         (mouseInArena && IsMouseButtonPressed(MOUSE_BUTTON_LEFT));

    BattleSystem::update(ctx, dt, actions);
}

void BattleScreen::draw(GameContext& ctx) {
    const Hero& h        = ctx.hero;
    const Enemy& e       = ctx.currentEnemy;
    const BattleState& b = ctx.battle;

    float time = (float)GetTime();
    float parallaxX = (b.heroXPos - SCREEN_W * 0.5f) * -0.035f;

    Texture2D bgDungeon = ctx.assets.dungeonBackground(h.dungeon);
    if (bgDungeon.id != 0) {
        ctx.assets.drawBackgroundTexture(bgDungeon, SCREEN_W, SCREEN_H, { 230, 230, 245, 255 }, parallaxX);
        DrawRectangle(0, 0, SCREEN_W, SCREEN_H, { 0, 0, 0, 45 });
    } else {
        Color topCol    = (h.dungeon == 0) ? Color{ 10, 30, 10, 255 } :
                          (h.dungeon == 1) ? Color{ 20, 10, 30, 255 } :
                                             Color{ 30, 10, 10, 255 };
        Color bottomCol = (h.dungeon == 0) ? Color{ 20, 40, 20, 255 } :
                          (h.dungeon == 1) ? Color{ 35, 15, 50, 255 } :
                                             Color{ 50, 15, 15, 255 };
        DrawRectangleGradientV(0, 0, SCREEN_W, SCREEN_H, topCol, bottomCol);
    }

    // Atmospheric Zone Particles (Fireflies / Crypt Wisps / Dragon Embers)
    for (int i = 0; i < 16; ++i) {
        float phase = i * 1.37f;
        float px = std::fmod(i * 97.0f + time * (18.0f + (i % 3) * 8.0f) + parallaxX * 1.4f + SCREEN_W, (float)SCREEN_W);
        float py = (h.dungeon == 2)
                 ? (500.0f - std::fmod(time * (32.0f + (i % 4) * 10.0f) + i * 41.0f, 440.0f))
                 : (120.0f + std::fmod(i * 63.0f, 350.0f) + sinf(time * 2.0f + phase) * 18.0f);
        unsigned char alpha = (unsigned char)(110 + 90 * sinf(time * 3.1f + phase));
        Color ambCol = (h.dungeon == 0) ? Color{ 170, 255, 120, alpha } :
                       (h.dungeon == 1) ? Color{ 175, 115, 255, alpha } :
                                          Color{ 255, 130, 45,  alpha };
        DrawCircle((int)px, (int)py, 2.2f + (i % 2), ambCol);
    }

    // Ground plane with subtle arena lighting
    DrawRectangleGradientV(0, 468, SCREEN_W, 34, { 0, 0, 0, 0 }, { 10, 10, 14, 150 });
    DrawRectangle(0, 500, SCREEN_W, 4, C_BORDER);
    DrawRectangle(0, 504, SCREEN_W, SCREEN_H - 504, { 20, 16, 14, 255 });

    int sx = b.shakeTimer.active() ? rnd(-(int)b.shakeX, (int)b.shakeX) : 0;

    // Hero HUD
    UI::drawPanel(10, 10, 380, 130);
    UI::drawShadowText(h.name.c_str(), 24, 20, 22, C_CYAN);
    DrawText(("Lv." + std::to_string(h.lvl) + "  " + h.cls).c_str(), 24, 46, 16, C_WHITE);
    DrawText("HP", 24, 68, 15, C_WHITE);
    Color hpCol = h.hp <= h.maxHp / 4 ? C_RED : h.hp <= h.maxHp / 2 ? C_ORANGE : C_GREEN;
    UI::drawBar(64, 69, 274, 16, h.hp, h.maxHp, hpCol, C_DARKGREY);
    DrawText((std::to_string(h.hp) + "/" + std::to_string(h.maxHp)).c_str(), 344, 68, 14, hpCol);

    DrawText("STM", 24, 92, 14, C_ORANGE);
    UI::drawBar(64, 93, 274, 12, (int)h.stamina.current, (int)h.stamina.max, C_ORANGE, C_DARKGREY);
    DrawText((std::to_string((int)h.stamina.current) + "%").c_str(), 344, 91, 13, C_ORANGE);

    if (h.poisoned) DrawText(("PSN (" + std::to_string(h.pTurns) + " turns left)").c_str(), 24, 112, 14, C_PURPLE);

    // Enemy HUD
    UI::drawPanel(SCREEN_W - 390, 10, 380, 110, e.rankColor());
    UI::drawShadowText(e.name.c_str(), SCREEN_W - 376, 22, 22, e.rankColor());
    DrawText(("[" + e.rank + "]").c_str(), SCREEN_W - 376, 48, 16, C_WHITE);
    DrawText("HP", SCREEN_W - 376, 72, 16, C_WHITE);
    Color eHpCol = e.hp <= e.maxHp / 4 ? C_RED : e.hp <= e.maxHp / 2 ? C_ORANGE : C_GREEN;
    UI::drawBar(SCREEN_W - 340, 75, 280, 20, e.hp, e.maxHp, eHpCol, C_DARKGREY);
    DrawText((std::to_string(e.hp) + "/" + std::to_string(e.maxHp)).c_str(), SCREEN_W - 56, 72, 15, eHpCol);

    // Top-center Wave Indicator & Combo Badge
    if (!b.mimicBattle) {
        std::string waveTxt = (b.dungeonWave == b.maxDungeonWaves)
            ? ("BOSS WAVE  " + std::to_string(b.dungeonWave) + " / " + std::to_string(b.maxDungeonWaves))
            : ("WAVE  " + std::to_string(b.dungeonWave) + " / " + std::to_string(b.maxDungeonWaves));
        Color waveCol = (b.dungeonWave == b.maxDungeonWaves) ? C_RED : C_GOLD;
        int wtw = MeasureText(waveTxt.c_str(), 18);
        UI::drawPanel(SCREEN_W / 2 - wtw / 2 - 18, 12, wtw + 36, 36, waveCol);
        UI::drawShadowText(waveTxt.c_str(), SCREEN_W / 2 - wtw / 2, 21, 18, waveCol);
    }
    if (b.comboCount >= 2) {
        int pctBonus = std::min(35, (b.comboCount - 1) * 5);
        std::string comboTxt = "x" + std::to_string(b.comboCount) + " COMBO! (+" + std::to_string(pctBonus) + "% DMG)";
        int ctw = MeasureText(comboTxt.c_str(), 20);
        UI::drawShadowText(comboTxt.c_str(), SCREEN_W / 2 - ctw / 2, 56, 20, C_YELLOW);
    }

    // Enemy attack telegraph danger zone on ground
    if (b.enemyWindingUp) {
        if (std::abs(b.heroXPos - b.enemyXPos) <= 155.0f) {
            float ex = (b.enemyFacing > 0) ? (b.enemyXPos + 8.0f) : (b.enemyXPos - 105.0f);
            DrawRectangle((int)ex + sx, 488, 97, 12, { 220, 40, 40, 155 });
        }
        UI::drawShadowText("! INCOMING !", (int)b.enemyXPos - 55 + sx, (int)b.enemyYPos - 175, 22, C_RED);
    }

    // Dash invulnerability aura
    if (b.heroInvulnTimer.active()) {
        DrawCircle((int)b.heroXPos + sx, (int)b.heroYPos - 42, 46.0f, { 60, 220, 255, 70 });
        DrawCircleLines((int)b.heroXPos + sx, (int)b.heroYPos - 42, 46.0f, C_CYAN);
    }

    // Fighters at live 2D (x, y)
    HeroPose pose{ b.heroFacing, b.weapon.state, b.weapon.phaseProgress(), b.heroGuarding };
    SpriteCompositor::drawHero(h, (int)b.heroXPos + sx, (int)b.heroYPos, 1.45f, "", pose);
    SpriteCompositor::drawEnemy(e, (int)b.enemyXPos + sx, (int)b.enemyYPos, 1.45f,
                                b.enemyHitFlashTimer.active(), b.enemyWindingUp);

    // Projectiles (Hero & Enemy)
    for (const auto& p : b.projectiles) {
        if (!p.active) continue;
        float dir = (p.vel.x >= 0.0f) ? 1.0f : -1.0f;
        if (p.isArrow) {
            DrawLineEx({ p.pos.x - dir * 16.0f, p.pos.y }, { p.pos.x + dir * 14.0f, p.pos.y }, 3.0f, p.color);
            DrawTriangle({ p.pos.x + dir * 14.0f, p.pos.y - 5.0f },
                         { p.pos.x + dir * 14.0f, p.pos.y + 5.0f },
                         { p.pos.x + dir * 24.0f, p.pos.y }, { 230, 240, 250, 255 });
        } else {
            DrawCircle((int)p.pos.x, (int)p.pos.y, 13.0f, { p.color.r, p.color.g, p.color.b, 100 });
            DrawCircle((int)p.pos.x, (int)p.pos.y, 7.5f, p.color);
            DrawCircle((int)p.pos.x, (int)p.pos.y, 3.5f, p.fromHero ? C_YELLOW : C_RED);
        }
    }

    // Floating Combat Numbers
    for (const auto& ft : b.floatingTexts) {
        float ratio = std::clamp(ft.life / ft.maxLife, 0.0f, 1.0f);
        unsigned char a = (unsigned char)(ratio * 255.0f);
        Color c = { ft.color.r, ft.color.g, ft.color.b, a };
        DrawText(ft.text.c_str(), (int)ft.pos.x + 2 + sx, (int)ft.pos.y + 2, ft.size, { 0, 0, 0, a });
        DrawText(ft.text.c_str(), (int)ft.pos.x + sx, (int)ft.pos.y, ft.size, c);
    }

    if (!b.flashMsg.empty()) {
        int tw = MeasureText(b.flashMsg.c_str(), 32);
        int fx = SCREEN_W / 2 - tw / 2 + sx;
        DrawRectangle(fx - 20, 200, tw + 40, 54, { 0, 0, 0, 180 });
        DrawRectangleLines(fx - 20, 200, tw + 40, 54, b.flashColor);
        UI::drawShadowText(b.flashMsg.c_str(), fx, 211, 32, b.flashColor);
    }

    // Bottom Action Controls Panel
    UI::drawPanel(60, 520, 1160, 180, C_BORDER);
    UI::drawShadowText("REAL-TIME ACTION COMBAT", 86, 532, 20, C_GOLD);

    DrawText("[ A / D ]  or  [ Left / Right ]  :  Move",          86, 566, 17, C_WHITE);
    DrawText("[ W / Up ] Jump   |   [ Q / Ctrl ] Dash Dodge",    86, 594, 17, C_CYAN);
    DrawText("[ Left Click / Space ] Swing   |   [ RMB / Shift ] Guard", 86, 622, 17, C_GREEN);

    std::string specName = (h.cls == "Warrior") ? "Cleave" : (h.cls == "Mage" ? "Arcane Nova" : "Triple Volley");
    std::string specTxt = b.specialCooldown.finished()
        ? ("[ E ] " + specName + " (READY - 40 STM)")
        : ("[ E ] " + specName + " (" + std::to_string((int)std::ceil(b.specialCooldown.remaining)) + "s)");
    DrawText(specTxt.c_str(), 86, 650, 17, b.specialCooldown.finished() ? C_GOLD : C_GREY);
    DrawText(("Weapon: " + std::string(wName[h.weapon]) + "   Armor: " + aName[h.armor]).c_str(),
             86, 676, 14, C_GREY);

    std::string potLbl = "[ 2 ]  Potion (" + std::to_string(h.potions) + ")";
    UI::drawButton(ctx, { 740.f, 560.f, 220.f, 42.f }, potLbl.c_str(), C_GREEN, 18, h.potions <= 0);
    UI::drawButton(ctx, { 975.f, 560.f, 220.f, 42.f }, "[ 3 ]  Run Away", C_GREY, 18);

    std::string autoLbl = b.autoBattle ? "[ T ]  Auto-Assist: [ ON ]" : "[ T ]  Auto-Assist: [ OFF ]";
    UI::drawButton(ctx, { 740.f, 612.f, 455.f, 36.f }, autoLbl.c_str(), b.autoBattle ? C_GOLD : C_GREY, 17);
}
