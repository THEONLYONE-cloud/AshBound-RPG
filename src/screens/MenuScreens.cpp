#include "screens/MenuScreens.h"
#include "core/GameContext.h"
#include "customization/ClassDefinition.h"
#include "persistence/SaveManager.h"
#include "renderer/SpriteCompositor.h"
#include "ui/UIHelpers.h"
#include <cctype>
#include <string>

void MainMenuScreen::update(GameContext& ctx, float /*dt*/) {
    bool clickNew  = ctx.input.isClicked({ SCREEN_W / 2.f - 160.f, 300.f, 320.f, 50.f });
    bool clickLoad = ctx.input.isClicked({ SCREEN_W / 2.f - 160.f, 380.f, 320.f, 50.f });
    bool clickQuit = ctx.input.isClicked({ SCREEN_W / 2.f - 160.f, 460.f, 320.f, 50.f });

    if (IsKeyPressed(KEY_ONE) || IsKeyPressed(KEY_KP_1) || clickNew) {
        ctx.menu.selectedClass = 0;
        ctx.requestScreen(ScreenID::CLASS_SELECT);
    }
    if (IsKeyPressed(KEY_TWO) || IsKeyPressed(KEY_KP_2) || clickLoad) {
        Hero tmp{};
        if (SaveManager::load(tmp)) {
            ctx.hero = tmp;
            ctx.showNotif("Welcome back, " + ctx.hero.name + "!");
            ctx.requestScreen(ScreenID::HUB);
        } else {
            ctx.showNotif("No save file found. Starting new game.");
            ctx.menu.selectedClass = 0;
            ctx.requestScreen(ScreenID::CLASS_SELECT);
        }
    }
    if (IsKeyPressed(KEY_ESCAPE) || clickQuit) {
        ctx.shouldQuit = true;
    }
}

void MainMenuScreen::draw(GameContext& ctx) {
    UI::drawBackground(ctx);
    DrawText("MINI RPG", SCREEN_W / 2 - MeasureText("MINI RPG", 90) / 2 + 3, 103, 90, { 40, 20, 80, 200 });
    DrawText("MINI RPG", SCREEN_W / 2 - MeasureText("MINI RPG", 90) / 2,     100, 90, C_PURPLE);
    UI::drawShadowText("LEGENDS EDITION", SCREEN_W / 2 - MeasureText("LEGENDS EDITION", 36) / 2, 200, 36, C_GOLD);
    DrawLine(SCREEN_W / 2 - 200, 250, SCREEN_W / 2 + 200, 250, C_BORDER);

    UI::drawButton(ctx, { SCREEN_W / 2.f - 160.f, 300.f, 320.f, 50.f }, "[ 1 ]  New Game",  C_GREEN);
    UI::drawButton(ctx, { SCREEN_W / 2.f - 160.f, 380.f, 320.f, 50.f }, "[ 2 ]  Load Game", C_CYAN);
    UI::drawButton(ctx, { SCREEN_W / 2.f - 160.f, 460.f, 320.f, 50.f }, "[ ESC ]  Quit",    C_GREY);

    const char* footer = "Click with Mouse  or  Press [1] / [2] / [ESC]";
    DrawText(footer, SCREEN_W / 2 - MeasureText(footer, 16) / 2, SCREEN_H - 40, 16, C_GREY);
}

void ClassSelectScreen::update(GameContext& ctx, float /*dt*/) {
    for (int i = 0; i < ClassDefinition::COUNT; i++) {
        int cx = 260 + i * 380;
        Rectangle cardRec = { (float)(cx - 130), 195.f, 260.f, 290.f };
        if (ctx.input.isClicked(cardRec)) {
            ctx.menu.selectedClass = i + 1;
        }
    }

    bool clickConfirm = ctx.input.isClicked({ SCREEN_W / 2.f - 160.f, SCREEN_H - 90.f, 320.f, 48.f });
    bool clickBack    = ctx.input.isClicked({ 40.f, SCREEN_H - 70.f, 150.f, 40.f });

    if (IsKeyPressed(KEY_ONE)   || IsKeyPressed(KEY_KP_1)) ctx.menu.selectedClass = 1;
    if (IsKeyPressed(KEY_TWO)   || IsKeyPressed(KEY_KP_2)) ctx.menu.selectedClass = 2;
    if (IsKeyPressed(KEY_THREE) || IsKeyPressed(KEY_KP_3)) ctx.menu.selectedClass = 3;

    if ((ctx.input.confirmPressed() || clickConfirm) && ctx.menu.selectedClass != 0) {
        ctx.menu.inputLen    = 0;
        ctx.menu.inputBuf[0] = '\0';
        ctx.requestScreen(ScreenID::NAME_INPUT);
    }
    if (ctx.input.cancelPressed() || clickBack) {
        ctx.requestScreen(ScreenID::MAIN_MENU);
    }
}

void ClassSelectScreen::draw(GameContext& ctx) {
    UI::drawBackground(ctx);
    UI::drawShadowText("CHOOSE YOUR CLASS", SCREEN_W / 2 - MeasureText("CHOOSE YOUR CLASS", 40) / 2, 60, 40, C_GOLD);

    for (int i = 0; i < ClassDefinition::COUNT; i++) {
        const ClassDefinition& def = ClassDefinition::byIndex(i);
        int cx = 260 + i * 380;
        int cy = 215;
        bool sel = (ctx.menu.selectedClass == i + 1);
        Rectangle cardRec = { (float)(cx - 130), 195.f, 260.f, 290.f };
        bool hov = ctx.input.isHovered(cardRec);

        Color border = sel ? def.accentColor : (hov ? C_WHITE : C_BORDER);
        DrawRectangleRec(cardRec, sel ? Color{ 40, 30, 50, 255 } : (hov ? Color{ 30, 35, 55, 255 } : C_PANEL));
        DrawRectangleLinesEx(cardRec, sel || hov ? 2.0f : 1.0f, border);
        if (sel) DrawRectangle((int)cardRec.x, (int)cardRec.y, (int)cardRec.width, 4, def.accentColor);

        SpriteCompositor::drawHero(ctx.hero, cx, cy + 125, 1.15f, def.name);

        int tw = MeasureText(def.displayName.c_str(), 24);
        UI::drawShadowText(def.displayName.c_str(), cx - tw / 2, cy - 8, 24, sel ? def.accentColor : C_WHITE);
        DrawText(def.statSummary.c_str(), cx - MeasureText(def.statSummary.c_str(), 16) / 2, cy + 190, 16, sel ? C_WHITE : C_GREY);
        DrawText(def.roleDesc.c_str(),    cx - MeasureText(def.roleDesc.c_str(), 14) / 2,    cy + 214, 14, C_GREY);
        std::string lbl = sel ? "SELECTED" : ("[ " + std::to_string(i + 1) + " ]");
        DrawText(lbl.c_str(), cx - MeasureText(lbl.c_str(), 18) / 2, cy + 242, 18, sel ? def.accentColor : C_GREY);
    }

    UI::drawButton(ctx, { SCREEN_W / 2.f - 160.f, SCREEN_H - 90.f, 320.f, 48.f },
                   ctx.menu.selectedClass != 0 ? "[ ENTER ]  Confirm" : "Select a Class Above",
                   C_GOLD, 20, ctx.menu.selectedClass == 0);
    UI::drawButton(ctx, { 40.f, SCREEN_H - 70.f, 150.f, 40.f }, "[ ESC ] Back", C_GREY, 18);
}

void NameInputScreen::update(GameContext& ctx, float /*dt*/) {
    int key = GetCharPressed();
    while (key > 0) {
        if (std::isalpha(key) || key == ' ') {
            if (ctx.menu.inputLen < 20) {
                ctx.menu.inputBuf[ctx.menu.inputLen++] = (char)key;
                ctx.menu.inputBuf[ctx.menu.inputLen]   = '\0';
            }
        }
        key = GetCharPressed();
    }
    if (IsKeyPressed(KEY_BACKSPACE) && ctx.menu.inputLen > 0) {
        ctx.menu.inputBuf[--ctx.menu.inputLen] = '\0';
    }

    bool clickConfirm = ctx.input.isClicked({ SCREEN_W / 2.f - 140.f, 390.f, 280.f, 48.f });
    bool clickBack    = ctx.input.isClicked({ 40.f, SCREEN_H - 70.f, 150.f, 40.f });

    if ((ctx.input.confirmPressed() || clickConfirm) && ctx.menu.inputLen > 0) {
        std::string cls = (ctx.menu.selectedClass == 2 ? "Mage" : ctx.menu.selectedClass == 3 ? "Archer" : "Warrior");
        ctx.hero.initNew(std::string(ctx.menu.inputBuf), cls);
        ctx.showNotif("Customize " + ctx.hero.name + "'s look or confirm!");
        ctx.requestScreen(ScreenID::CUSTOMIZE);
    }
    if (ctx.input.cancelPressed() || clickBack) {
        ctx.requestScreen(ScreenID::CLASS_SELECT);
    }
}

void NameInputScreen::draw(GameContext& ctx) {
    UI::drawBackground(ctx);
    UI::drawShadowText("NAME YOUR HERO", SCREEN_W / 2 - MeasureText("NAME YOUR HERO", 40) / 2, 180, 40, C_GOLD);
    DrawText("Type on your keyboard. Click Confirm or press Enter.",
             SCREEN_W / 2 - MeasureText("Type on your keyboard. Click Confirm or press Enter.", 20) / 2, 240, 20, C_GREY);

    int bx = SCREEN_W / 2 - 200, by = 300;
    DrawRectangle(bx, by, 400, 55, C_PANEL);
    DrawRectangleLines(bx, by, 400, 55, C_CYAN);
    std::string display = std::string(ctx.menu.inputBuf) + "_";
    DrawText(display.c_str(), bx + 14, by + 13, 30, C_WHITE);

    UI::drawButton(ctx, { SCREEN_W / 2.f - 140.f, 390.f, 280.f, 48.f }, "[ ENTER ]  Confirm",
                   C_GREEN, 20, ctx.menu.inputLen == 0);
    UI::drawButton(ctx, { 40.f, SCREEN_H - 70.f, 150.f, 40.f }, "[ ESC ] Back", C_GREY, 18);
}
