#include "screens/TownScreens.h"
#include "core/GameContext.h"
#include "renderer/SpriteCompositor.h"
#include "ui/UIHelpers.h"
#include <string>

void ShopScreen::update(GameContext& ctx, float /*dt*/) {
    Hero& h = ctx.hero;
    auto tryBuyWeapon = [&](int i) {
        if (h.gold >= wCost[i]) {
            h.gold  -= wCost[i];
            h.weapon = i;
            ctx.showNotif(std::string(wName[i]) + " equipped!");
        } else {
            ctx.showNotif("Not enough gold!");
        }
    };
    auto tryBuyArmor = [&](int i) {
        if (h.gold >= aCost[i]) {
            h.gold -= aCost[i];
            h.armor = i;
            ctx.showNotif(std::string(aName[i]) + " equipped!");
        } else {
            ctx.showNotif("Not enough gold!");
        }
    };
    auto tryBuyPotion = [&]() {
        if (h.gold >= 15) {
            h.gold -= 15;
            h.potions++;
            ctx.showNotif("Potion purchased!");
        } else {
            ctx.showNotif("Not enough gold!");
        }
    };

    for (int i = 1; i < 4; i++) {
        int cy = 152 + (i - 1) * 110;
        if (ctx.input.isClicked({ 70.f,  (float)cy, 520.f, 96.f })) tryBuyWeapon(i);
        if (ctx.input.isClicked({ 670.f, (float)cy, 540.f, 96.f })) tryBuyArmor(i);
    }
    if (ctx.input.isClicked({ 50.f, 610.f, 560.f, 54.f })) tryBuyPotion();
    if (ctx.input.isClicked({ 650.f, 610.f, 220.f, 54.f })) ctx.requestScreen(ScreenID::HUB);

    if (IsKeyPressed(KEY_ONE)   || IsKeyPressed(KEY_KP_1)) tryBuyWeapon(1);
    if (IsKeyPressed(KEY_TWO)   || IsKeyPressed(KEY_KP_2)) tryBuyWeapon(2);
    if (IsKeyPressed(KEY_THREE) || IsKeyPressed(KEY_KP_3)) tryBuyWeapon(3);
    if (IsKeyPressed(KEY_FOUR)  || IsKeyPressed(KEY_KP_4)) tryBuyArmor(1);
    if (IsKeyPressed(KEY_FIVE)  || IsKeyPressed(KEY_KP_5)) tryBuyArmor(2);
    if (IsKeyPressed(KEY_SIX)   || IsKeyPressed(KEY_KP_6)) tryBuyArmor(3);
    if (IsKeyPressed(KEY_SEVEN) || IsKeyPressed(KEY_KP_7)) tryBuyPotion();
    if (IsKeyPressed(KEY_ZERO)  || ctx.input.cancelPressed()) ctx.requestScreen(ScreenID::HUB);
}

void ShopScreen::draw(GameContext& ctx) {
    UI::drawBackground(ctx);
    const Hero& h = ctx.hero;
    UI::drawShadowText("SHOP", SCREEN_W / 2 - MeasureText("SHOP", 48) / 2, 30, 48, C_GOLD);
    DrawText(("Gold: " + std::to_string(h.gold)).c_str(), 50, 32, 26, C_GOLD);

    UI::drawPanel(50, 100, 560, 490, C_BORDER);
    UI::drawShadowText("WEAPONS", 70, 116, 22, C_RED);
    for (int i = 1; i < 4; i++) {
        int cy = 152 + (i - 1) * 110;
        bool canBuy = h.gold >= wCost[i];
        bool owned  = h.weapon == i;
        Rectangle rItem = { 70.f, (float)cy, 520.f, 96.f };
        bool hov = ctx.input.isHovered(rItem);

        Color bc = owned ? C_GOLD : (hov ? C_WHITE : (canBuy ? C_RED : C_GREY));
        DrawRectangleRec(rItem, owned ? Color{ 40, 30, 10, 255 } : (hov ? Color{ 35, 40, 60, 255 } : C_DARKGREY));
        DrawRectangleLinesEx(rItem, hov || owned ? 2.0f : 1.0f, bc);

        UI::drawShadowText(("[" + std::to_string(i) + "]  " + wName[i]).c_str(), 90, cy + 8, 22, bc);
        DrawText(("ATK +" + std::to_string(wAtk[i]) + "   Crit " + std::to_string(wCrit[i]) + "%").c_str(),
                 90, cy + 38, 16, C_WHITE);
        DrawText((std::to_string(wCost[i]) + "G").c_str(), 90, cy + 64, 16, canBuy ? C_GOLD : C_GREY);
        if (owned)       DrawText("EQUIPPED",     420, cy + 64, 16, C_GOLD);
        else if (canBuy) DrawText("Click to Buy", 400, cy + 64, 15, C_GREEN);
    }

    UI::drawPanel(650, 100, 580, 490, C_BORDER);
    UI::drawShadowText("ARMOR", 670, 116, 22, C_CYAN);
    for (int i = 1; i < 4; i++) {
        int cy = 152 + (i - 1) * 110;
        bool canBuy = h.gold >= aCost[i];
        bool owned  = h.armor == i;
        Rectangle rItem = { 670.f, (float)cy, 540.f, 96.f };
        bool hov = ctx.input.isHovered(rItem);

        Color bc = owned ? C_GOLD : (hov ? C_WHITE : (canBuy ? C_CYAN : C_GREY));
        DrawRectangleRec(rItem, owned ? Color{ 10, 30, 40, 255 } : (hov ? Color{ 35, 40, 60, 255 } : C_DARKGREY));
        DrawRectangleLinesEx(rItem, hov || owned ? 2.0f : 1.0f, bc);

        UI::drawShadowText(("[" + std::to_string(i + 3) + "]  " + aName[i]).c_str(), 690, cy + 8, 22, bc);
        DrawText(("DEF +" + std::to_string(aDef[i])).c_str(), 690, cy + 38, 16, C_WHITE);
        DrawText((std::to_string(aCost[i]) + "G").c_str(), 690, cy + 64, 16, canBuy ? C_GOLD : C_GREY);
        if (owned)       DrawText("EQUIPPED",     1100, cy + 64, 16, C_GOLD);
        else if (canBuy) DrawText("Click to Buy", 1080, cy + 64, 15, C_GREEN);
    }

    int py = 610;
    Rectangle rPot = { 50.f, (float)py, 560.f, 54.f };
    bool hovPot = ctx.input.isHovered(rPot);
    DrawRectangleRec(rPot, hovPot ? Color{ 30, 45, 30, 255 } : C_DARKGREY);
    DrawRectangleLinesEx(rPot, hovPot ? 2.0f : 1.0f, h.gold >= 15 ? C_GREEN : C_GREY);
    DrawText("[ 7 ]  Potion - Restore 20-35 HP  |  15G", 70, py + 16, 18, h.gold >= 15 ? C_GREEN : C_GREY);
    DrawText(("Own: " + std::to_string(h.potions)).c_str(), 520, py + 16, 16, C_WHITE);

    UI::drawButton(ctx, { 650.f, 610.f, 220.f, 54.f }, "[ 0 ]  Back to Hub", C_GREY, 20);
}

void StatsScreen::update(GameContext& ctx, float /*dt*/) {
    bool clickBack = ctx.input.isClicked({ 60.f, SCREEN_H - 70.f, 220.f, 44.f });
    if (ctx.input.confirmPressed() || ctx.input.cancelPressed() || clickBack) {
        ctx.requestScreen(ScreenID::HUB);
    }
}

void StatsScreen::draw(GameContext& ctx) {
    UI::drawBackground(ctx);
    UI::drawShadowText("HERO STATS", SCREEN_W / 2 - MeasureText("HERO STATS", 42) / 2, 30, 42, C_GOLD);

    const Hero& h = ctx.hero;
    UI::drawPanel(60, 90, 500, 530, C_BORDER);
    auto row = [&](const char* label, const std::string& val, int y, Color vc = C_WHITE) {
        DrawText(label, 80, y, 20, C_GREY);
        DrawText(val.c_str(), 280, y, 20, vc);
    };

    row("Name:",    h.name,                     105, C_CYAN);
    row("Class:",   h.cls,                      135, C_WHITE);
    row("Level:",   std::to_string(h.lvl),      165, C_GOLD);
    row("HP:",      std::to_string(h.hp) + "/" + std::to_string(h.maxHp), 195, h.hp <= h.maxHp / 4 ? C_RED : C_GREEN);
    row("ATK:",     std::to_string(h.atk),      225, C_RED);
    row("DEF:",     std::to_string(h.def),      255, C_CYAN);
    row("XP:",      std::to_string(h.xp) + "/" + std::to_string(h.xpMax), 285, C_PURPLE);
    row("Gold:",    std::to_string(h.gold),     315, C_GOLD);
    row("Potions:", std::to_string(h.potions),  345, C_GREEN);
    row("Weapon:",  wName[h.weapon],            375, C_ORANGE);
    row("Armor:",   aName[h.armor],             405, C_ORANGE);
    row("Dungeon:", dName[h.dungeon],           435, C_CYAN);
    row("Status:",  h.poisoned ? "POISONED" : "Healthy", 465, h.poisoned ? C_PURPLE : C_GREEN);

    DrawLine(80, 500, 540, 500, C_BORDER);
    DrawText("QUEST PROGRESS", 80, 508, 16, C_GOLD);
    DrawText(("Q1 Goblin Slayer: " + std::string(h.q1 ? "DONE" : std::to_string(h.gKills) + "/3 Goblins")).c_str(),
             80, 530, 16, h.q1 ? C_GOLD : C_GREY);
    DrawText(("Q2 Rising Hero:   " + std::string(h.q2 ? "DONE" : "Reach Lv5")).c_str(),
             80, 550, 16, h.q2 ? C_GOLD : C_GREY);
    DrawText(("Q3 Dragon Slayer:  " + std::string(h.q3 ? "DONE" : "Slay Dragon")).c_str(),
             80, 570, 16, h.q3 ? C_GOLD : C_GREY);

    UI::drawPanel(600, 90, 620, 230, C_BORDER);
    UI::drawShadowText("REFLEX PERFORMANCE", 620, 110, 22, C_CYAN);
    if (h.reactCount > 0) {
        double avg = (double)h.reactSumMs / h.reactCount;
        std::string tier = avg < 200 ? "Lightning Reflexes!" :
                           avg < 350 ? "Sharp Reflexes" :
                           avg < 500 ? "Steady Guard" : "Room for Practice";
        DrawText(("Average Reaction: " + std::to_string((int)avg) + " ms").c_str(), 620, 150, 20, C_WHITE);
        DrawText(("Total Blocks: " + std::to_string(h.reactCount)).c_str(), 620, 180, 18, C_GREY);
        UI::drawShadowText(tier.c_str(), 620, 214, 22, C_GOLD);
    } else {
        DrawText("No blocks recorded yet.", 620, 150, 18, C_GREY);
        DrawText("Block incoming enemy attacks\nto record reflex telemetry!", 620, 180, 16, C_GREY);
    }

    SpriteCompositor::drawHero(h, 910, 545, 1.65f);
    UI::drawButton(ctx, { 60.f, SCREEN_H - 70.f, 220.f, 44.f }, "[ ESC ] Back to Hub", C_GREY, 18);
}

void QuestScreen::update(GameContext& ctx, float /*dt*/) {
    bool clickBack = ctx.input.isClicked({ 60.f, SCREEN_H - 70.f, 220.f, 44.f });
    if (ctx.input.confirmPressed() || ctx.input.cancelPressed() || clickBack) {
        ctx.requestScreen(ScreenID::HUB);
    }
}

void QuestScreen::draw(GameContext& ctx) {
    UI::drawBackground(ctx);
    UI::drawShadowText("QUEST BOARD", SCREEN_W / 2 - MeasureText("QUEST BOARD", 44) / 2, 30, 44, C_GOLD);
    const Hero& h = ctx.hero;

    struct QuestRow { const char* title; std::string progress; bool done; const char* reward; };
    QuestRow qs[] = {
        { "Goblin Slayer", std::to_string(h.gKills) + "/3 Goblins killed",        h.q1, "+80 Gold, +2 Potions" },
        { "Rising Hero",   "Reach Level 5 (Lv." + std::to_string(h.lvl) + ")",    h.q2, "+4 ATK, +2 DEF" },
        { "Dragon Slayer", "Defeat the Dragon in Dragon Peak",                    h.q3, "+15 MaxHP" },
    };
    for (int i = 0; i < 3; i++) {
        auto& q = qs[i];
        int qy = 120 + i * 160;
        Rectangle rQ = { 60.f, (float)qy, SCREEN_W - 120.f, 140.f };
        bool hov = ctx.input.isHovered(rQ);

        Color bc = q.done ? C_GOLD : (hov ? C_WHITE : C_BORDER);
        DrawRectangleRec(rQ, q.done ? Color{ 35, 30, 15, 255 } : (hov ? Color{ 30, 35, 55, 255 } : C_PANEL));
        DrawRectangleLinesEx(rQ, q.done || hov ? 2.0f : 1.0f, bc);
        if (q.done) DrawRectangle((int)rQ.x, (int)rQ.y, (int)rQ.width, 5, C_GOLD);

        UI::drawShadowText(("[Q" + std::to_string(i + 1) + "]  " + q.title).c_str(), 86, qy + 14, 26, q.done ? C_GOLD : C_WHITE);
        DrawText(q.progress.c_str(), 86, qy + 52, 20, q.done ? C_GOLD : C_GREY);
        DrawText(("Reward: " + std::string(q.reward)).c_str(), 86, qy + 80, 18, C_CYAN);
        if (q.done) DrawText("COMPLETED!", SCREEN_W - 260, qy + 60, 24, C_GOLD);
    }

    UI::drawButton(ctx, { 60.f, SCREEN_H - 70.f, 220.f, 44.f }, "[ ESC ] Back to Hub", C_GREY, 18);
}

void DungeonSelectScreen::update(GameContext& ctx, float /*dt*/) {
    auto tryDungeon = [&](int i) {
        if (ctx.hero.lvl >= dMinLv[i]) {
            ctx.hero.dungeon = i;
            ctx.showNotif("Entering " + std::string(dName[i]) + "!");
            ctx.requestScreen(ScreenID::HUB);
        } else {
            ctx.showNotif("Need Level " + std::to_string(dMinLv[i]) + " to enter!");
        }
    };

    for (int i = 0; i < 3; i++) {
        int dy = 120 + i * 160;
        if (ctx.input.isClicked({ 80.f, (float)dy, SCREEN_W - 160.f, 140.f })) tryDungeon(i);
    }
    bool clickBack = ctx.input.isClicked({ 80.f, SCREEN_H - 70.f, 200.f, 44.f });

    if (IsKeyPressed(KEY_ONE)   || IsKeyPressed(KEY_KP_1)) tryDungeon(0);
    if (IsKeyPressed(KEY_TWO)   || IsKeyPressed(KEY_KP_2)) tryDungeon(1);
    if (IsKeyPressed(KEY_THREE) || IsKeyPressed(KEY_KP_3)) tryDungeon(2);
    if (ctx.input.cancelPressed() || clickBack) ctx.requestScreen(ScreenID::HUB);
}

void DungeonSelectScreen::draw(GameContext& ctx) {
    UI::drawBackground(ctx);
    UI::drawShadowText("CHOOSE DUNGEON", SCREEN_W / 2 - MeasureText("CHOOSE DUNGEON", 44) / 2, 30, 44, C_GOLD);
    const Hero& h = ctx.hero;
    Color dCols[3] = { C_GREEN, C_PURPLE, C_RED };
    for (int i = 0; i < 3; i++) {
        int dy = 120 + i * 160;
        bool unlocked = h.lvl >= dMinLv[i];
        bool current  = h.dungeon == i;
        Rectangle rDng = { 80.f, (float)dy, SCREEN_W - 160.f, 140.f };
        bool hov = unlocked && ctx.input.isHovered(rDng);

        Color bc = current ? C_GOLD : (hov ? C_WHITE : (unlocked ? dCols[i] : C_GREY));
        DrawRectangleRec(rDng, current ? Color{ 35, 30, 15, 255 } : (hov ? Color{ 30, 35, 55, 255 } : C_PANEL));
        DrawRectangleLinesEx(rDng, current || hov ? 2.0f : 1.0f, bc);
        if (current) DrawRectangle((int)rDng.x, (int)rDng.y, (int)rDng.width, 5, C_GOLD);

        UI::drawShadowText(("[" + std::to_string(i + 1) + "]  " + dName[i]).c_str(), 110, dy + 14, 28, unlocked ? bc : C_GREY);
        DrawText(("Min Level: " + std::to_string(dMinLv[i])).c_str(), 110, dy + 54, 18, unlocked ? C_WHITE : C_GREY);
        if (!unlocked)     DrawText("LOCKED - Level up first!", SCREEN_W - 400, dy + 54, 18, C_GREY);
        if (current)       DrawText("CURRENT",        SCREEN_W - 260, dy + 54, 22, C_GOLD);
        else if (unlocked) DrawText("Click to Enter", SCREEN_W - 300, dy + 54, 18, C_GREEN);
    }
    UI::drawButton(ctx, { 80.f, SCREEN_H - 70.f, 200.f, 44.f }, "[ ESC ] Back to Hub", C_GREY, 18);
}
