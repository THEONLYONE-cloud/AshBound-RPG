#include "screens/HubScreen.h"
#include "combat/BattleSystem.h"
#include "core/GameContext.h"
#include "persistence/SaveManager.h"
#include "renderer/SpriteCompositor.h"
#include "ui/UIHelpers.h"
#include <string>

void HubScreen::update(GameContext& ctx, float /*dt*/) {
    int bx = 420, by0 = 80;
    auto cardClicked = [&](int idx) {
        return ctx.input.isClicked({ (float)bx, (float)(by0 + idx * 78), 820.f, 66.f });
    };

    if (IsKeyPressed(KEY_ONE) || IsKeyPressed(KEY_KP_1) || cardClicked(0)) {
        BattleSystem::triggerRandomEvent(ctx);
        if (ctx.battle.eventPending) {
            ctx.requestScreen(ScreenID::EXPLORE);
        } else {
            Enemy e = BattleSystem::spawnEnemy(ctx);
            BattleSystem::startBattle(ctx, e);
        }
    }
    if (IsKeyPressed(KEY_TWO)   || IsKeyPressed(KEY_KP_2) || cardClicked(1)) ctx.requestScreen(ScreenID::SHOP);
    if (IsKeyPressed(KEY_THREE) || IsKeyPressed(KEY_KP_3) || cardClicked(2)) ctx.requestScreen(ScreenID::STATS);
    if (IsKeyPressed(KEY_FOUR)  || IsKeyPressed(KEY_KP_4) || cardClicked(3)) {
        Hero& h = ctx.hero;
        if (!h.q1 && h.gKills >= 3) { h.q1 = true; h.gold += 80; h.potions += 2; ctx.showNotif("Quest 1 Complete! +80G +2 Potions"); }
        if (!h.q2 && h.lvl >= 5)    { h.q2 = true; h.atk  += 4;  h.def     += 2; ctx.showNotif("Quest 2 Complete! +4ATK +2DEF"); }
        ctx.requestScreen(ScreenID::QUESTS);
    }
    if (IsKeyPressed(KEY_FIVE) || IsKeyPressed(KEY_KP_5) || cardClicked(4)) ctx.requestScreen(ScreenID::DUNGEON_SEL);
    if (IsKeyPressed(KEY_SIX)  || IsKeyPressed(KEY_KP_6) || cardClicked(5)) {
        SaveManager::save(ctx.hero);
        ctx.showNotif("Game saved successfully!");
    }
    if (IsKeyPressed(KEY_C) || ctx.input.isClicked({ 20.f, 644.f, 360.f, 44.f })) {
        ctx.requestScreen(ScreenID::CUSTOMIZE);
    }
    if (IsKeyPressed(KEY_ZERO) || ctx.input.cancelPressed() || cardClicked(6)) {
        ctx.shouldQuit = true;
    }
}

void HubScreen::draw(GameContext& ctx) {
    UI::drawBackground(ctx);
    const Hero& h = ctx.hero;

    // Header
    DrawRectangle(0, 0, SCREEN_W, 54, C_DARKGREY);
    DrawLine(0, 54, SCREEN_W, 54, C_BORDER);
    UI::drawShadowText("MINI RPG: LEGENDS EDITION", 24, 14, 28, C_GOLD);
    const char* dun = dName[h.dungeon];
    DrawText(dun, SCREEN_W - MeasureText(dun, 22) - 24, 18, 22, C_CYAN);

    // Hero stats panel (left)
    UI::drawPanel(20, 70, 360, 340);
    UI::drawShadowText(h.name.c_str(), 36, 84, 26, C_CYAN);
    std::string clslvl = h.cls + "  Lv." + std::to_string(h.lvl);
    DrawText(clslvl.c_str(), 36, 114, 20, C_WHITE);

    DrawText("HP", 36, 150, 18, C_WHITE);
    Color hpCol = h.hp <= h.maxHp / 4 ? C_RED : h.hp <= h.maxHp / 2 ? C_ORANGE : C_GREEN;
    UI::drawBar(80, 153, 240, 18, h.hp, h.maxHp, hpCol, C_DARKGREY);
    DrawText((std::to_string(h.hp) + "/" + std::to_string(h.maxHp)).c_str(), 326, 150, 16, hpCol);

    DrawText("XP", 36, 182, 18, C_WHITE);
    UI::drawBar(80, 185, 240, 14, h.xp, h.xpMax, C_PURPLE, C_DARKGREY);
    DrawText((std::to_string(h.xp) + "/" + std::to_string(h.xpMax)).c_str(), 326, 182, 14, C_PURPLE);

    auto stat = [&](const char* lbl, int val, int x, int y, Color c) {
        DrawText(lbl, x, y, 16, C_GREY);
        UI::drawShadowText(std::to_string(val).c_str(), x + MeasureText(lbl, 16) + 6, y, 16, c);
    };
    stat("ATK:",     h.atk,     36,  215, C_RED);
    stat("DEF:",     h.def,     140, 215, C_CYAN);
    stat("Gold:",    h.gold,    36,  240, C_GOLD);
    stat("Potions:", h.potions, 180, 240, C_GREEN);

    DrawText(("Weapon: " + std::string(wName[h.weapon])).c_str(), 36, 272, 16, C_WHITE);
    DrawText(("Armor:  " + std::string(aName[h.armor])).c_str(),  36, 294, 16, C_WHITE);

    if (h.poisoned) DrawText("*** POISONED ***", 36, 326, 18, C_PURPLE);
    else            DrawText("Status: Healthy",  36, 326, 16, C_GREEN);

    // Hero Showcase Panel & Customize button
    UI::drawPanel(20, 424, 360, 208, C_BORDER);
    DrawText("HERO PREVIEW", 36, 434, 14, C_GREY);
    DrawEllipse(200, 594, 72.0f, 16.0f, { 38, 42, 60, 255 });
    SpriteCompositor::drawHero(h, 200, 562, 1.35f);
    UI::drawButton(ctx, { 20.f, 644.f, 360.f, 44.f }, "[ C ]  Customize Hero", C_GOLD, 20);

    // Navigation Menu (right)
    struct MenuBtn { int key; const char* label; const char* hint; Color col; };
    MenuBtn btns[] = {
        { 1, "Explore", "Fight enemies and encounter fate events", C_GREEN  },
        { 2, "Shop",    "Buy weapons, armor, and potions",         C_GOLD   },
        { 3, "Stats",   "View character build and reflex log",     C_CYAN   },
        { 4, "Quests",  "Track goals and claim rewards",           C_PURPLE },
        { 5, "Dungeon", "Switch challenge dungeon",                C_ORANGE },
        { 6, "Save",    "Save current game progress",              C_WHITE  },
        { 0, "Quit",    "Exit to desktop",                         C_RED    },
    };
    int bx = 420, by0 = 80;
    for (int i = 0; i < 7; i++) {
        auto& b = btns[i];
        int bby = by0 + i * 78;
        Rectangle rCard = { (float)bx, (float)bby, 820.f, 66.f };
        bool hov = ctx.input.isHovered(rCard);

        Color bg = hov ? Color{ 32, 38, 62, 255 } : C_PANEL;
        DrawRectangleRec(rCard, bg);
        DrawRectangleLinesEx(rCard, hov ? 2.0f : 1.0f, hov ? b.col : C_BORDER);
        if (hov) DrawRectangle((int)rCard.x, (int)rCard.y, (int)rCard.width, 3, b.col);

        std::string keyLbl = "[ " + (b.key == 0 ? std::string("0") : std::to_string(b.key)) + " ]  " + b.label;
        UI::drawShadowText(keyLbl.c_str(), bx + 20, bby + 10, 22, hov ? b.col : C_WHITE);
        DrawText(b.hint, bx + 20, bby + 38, 16, C_GREY);
    }
}
