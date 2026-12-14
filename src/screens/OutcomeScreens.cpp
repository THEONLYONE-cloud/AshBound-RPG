#include "screens/OutcomeScreens.h"
#include "core/GameContext.h"
#include "renderer/SpriteCompositor.h"
#include "ui/UIHelpers.h"
#include <algorithm>
#include <string>

void GameOverScreen::update(GameContext& ctx, float /*dt*/) {
    Hero& h = ctx.hero;
    bool clickHub = ctx.input.isClicked({ SCREEN_W / 2.f - 160.f, 440.f, 320.f, 50.f });
    if (ctx.input.confirmPressed() || IsKeyPressed(KEY_SPACE) || clickHub) {
        h.hp       = std::max(1, h.maxHp / 2);
        h.poisoned = false;
        h.pTurns   = 0;
        ctx.requestScreen(ScreenID::HUB);
    }
}

void GameOverScreen::draw(GameContext& ctx) {
    UI::drawBackground(ctx);
    DrawRectangle(0, 0, SCREEN_W, SCREEN_H, { 0, 0, 0, 160 });
    UI::drawShadowText("DEFEATED", SCREEN_W / 2 - MeasureText("DEFEATED", 60) / 2, 180, 60, C_RED);

    std::string fallen = "You have fallen, " + ctx.hero.name + "...";
    DrawText(fallen.c_str(), SCREEN_W / 2 - MeasureText(fallen.c_str(), 24) / 2, 280, 24, C_WHITE);
    DrawText("The village healer drags you back to safety.",
             SCREEN_W / 2 - MeasureText("The village healer drags you back to safety.", 20) / 2, 320, 20, C_GREY);
    std::string restored = "HP restored to " + std::to_string(ctx.hero.hp) + "/" + std::to_string(ctx.hero.maxHp);
    DrawText(restored.c_str(), SCREEN_W / 2 - MeasureText(restored.c_str(), 20) / 2, 356, 20, C_GREEN);

    UI::drawButton(ctx, { SCREEN_W / 2.f - 160.f, 440.f, 320.f, 50.f }, "[ ENTER ] Return to Hub", C_GOLD, 20);
}

void VictoryScreen::update(GameContext& ctx, float /*dt*/) {
    BattleState& b = ctx.battle;
    if (b.shownXp < b.xpGain)     b.shownXp   = std::min(b.xpGain,   b.shownXp   + std::max(1, b.xpGain / 60));
    if (b.shownGold < b.goldGain) b.shownGold = std::min(b.goldGain, b.shownGold + std::max(1, b.goldGain / 60));

    ctx.particles.spawn({ (float)rnd(200, SCREEN_W - 200), (float)rnd(100, 400) }, 1, C_GOLD, 50.f, 0.5f);

    bool clickCont = ctx.input.isClicked({ SCREEN_W / 2.f - 150.f, 580.f, 300.f, 48.f });
    if (ctx.input.confirmPressed() || IsKeyPressed(KEY_SPACE) || clickCont) {
        if (b.shownXp >= b.xpGain && b.shownGold >= b.goldGain) {
            if (!ctx.levelUpMsgs.empty() && ctx.levelUpIdx < (int)ctx.levelUpMsgs.size()) {
                ctx.requestScreen(ScreenID::LEVEL_UP);
            } else {
                ctx.levelUpMsgs.clear();
                ctx.requestScreen(ScreenID::HUB);
            }
        } else {
            b.shownXp   = b.xpGain;
            b.shownGold = b.goldGain;
        }
    }
}

void VictoryScreen::draw(GameContext& ctx) {
    UI::drawBackground(ctx);
    UI::drawShadowText("V I C T O R Y !", SCREEN_W / 2 - MeasureText("V I C T O R Y !", 52) / 2, 140, 52, C_GOLD);
    SpriteCompositor::drawHero(ctx.hero, SCREEN_W / 2, 355, 1.45f);
    std::string banner = ctx.hero.name + " STANDS TRIUMPHANT!";
    DrawText(banner.c_str(), SCREEN_W / 2 - MeasureText(banner.c_str(), 26) / 2, 420, 26, C_WHITE);
    DrawText(("+" + std::to_string(ctx.battle.shownXp) + " XP").c_str(),     SCREEN_W / 2 - 120, 470, 28, C_PURPLE);
    DrawText(("+" + std::to_string(ctx.battle.shownGold) + " Gold").c_str(), SCREEN_W / 2 + 20,  470, 28, C_GOLD);

    if (!ctx.levelUpMsgs.empty() && ctx.levelUpIdx < (int)ctx.levelUpMsgs.size()) {
        UI::drawShadowText(ctx.levelUpMsgs[ctx.levelUpIdx].c_str(),
                           SCREEN_W / 2 - MeasureText(ctx.levelUpMsgs[ctx.levelUpIdx].c_str(), 28) / 2,
                           530, 28, C_YELLOW);
    }
    if (ctx.battle.shownXp >= ctx.battle.xpGain && ctx.battle.shownGold >= ctx.battle.goldGain) {
        UI::drawButton(ctx, { SCREEN_W / 2.f - 150.f, 580.f, 300.f, 48.f }, "[ ENTER ] Continue", C_GREEN, 20);
    }
}

void LevelUpScreen::update(GameContext& ctx, float /*dt*/) {
    ctx.particles.spawn({ (float)SCREEN_W / 2, 380.f }, 3, C_GOLD, 80.f, 0.8f);
    bool clickOk = ctx.input.isClicked({ SCREEN_W / 2.f - 120.f, 510.f, 240.f, 48.f });
    if (ctx.input.confirmPressed() || IsKeyPressed(KEY_SPACE) || clickOk) {
        ctx.levelUpIdx++;
        if (ctx.levelUpIdx >= (int)ctx.levelUpMsgs.size()) {
            ctx.levelUpMsgs.clear();
            ctx.levelUpIdx = 0;
            ctx.requestScreen(ScreenID::HUB);
        }
    }
}

void LevelUpScreen::draw(GameContext& ctx) {
    UI::drawBackground(ctx);
    DrawRectangle(0, 0, SCREEN_W, SCREEN_H, { 0, 0, 0, 120 });
    UI::drawShadowText("LEVEL UP!", SCREEN_W / 2 - MeasureText("LEVEL UP!", 64) / 2, 180, 64, C_GOLD);
    if (!ctx.levelUpMsgs.empty() && ctx.levelUpIdx < (int)ctx.levelUpMsgs.size()) {
        DrawText(ctx.levelUpMsgs[ctx.levelUpIdx].c_str(),
                 SCREEN_W / 2 - MeasureText(ctx.levelUpMsgs[ctx.levelUpIdx].c_str(), 26) / 2,
                 290, 26, C_WHITE);
    }
    SpriteCompositor::drawHero(ctx.hero, SCREEN_W / 2, 435, 1.45f);
    UI::drawButton(ctx, { SCREEN_W / 2.f - 120.f, 510.f, 240.f, 48.f }, "[ ENTER ] OK", C_GOLD, 20);
}
