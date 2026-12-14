#include "customization/CustomizationScreen.h"
#include "customization/ClassDefinition.h"
#include "customization/EquipmentVisuals.h"
#include "renderer/SpriteCompositor.h"
#include "raylib.h"
#include <string>

namespace {
    constexpr Color kPanel   = { 20,  22,  38, 235 };
    constexpr Color kBorder  = { 60,  80, 140, 255 };
    constexpr Color kWhite   = { 230, 230, 240, 255 };
    constexpr Color kGold    = { 255, 200,  60, 255 };
    constexpr Color kCyan    = { 60,  200, 220, 255 };
    constexpr Color kGreen   = { 60,  200,  80, 255 };
    constexpr Color kGrey    = { 150, 155, 170, 255 };

    constexpr int kRightX    = 530;
    constexpr int kControlX  = kRightX + 215;
    constexpr int kRowCount  = 8;

    constexpr int kRowY[kRowCount] = {
        104, // 0: Body Build
        170, // 1: Skin Tone
        236, // 2: Hair Style
        302, // 3: Hair Color
        368, // 4: Expression
        434, // 5: Eye Color
        500, // 6: Outfit
        566  // 7: Cape Color
    };

    const Rectangle kBtnHeadgear = { 70.0f, 516.0f, 380.0f, 44.0f };
    const Rectangle kBtnRandom   = { 70.0f, 570.0f, 380.0f, 44.0f };

    Rectangle classPillRect(int idx) {
        return { (float)(70 + idx * 130), 148.0f, 120.0f, 34.0f };
    }
    Rectangle btnReset(int screenH) { return { 50.0f, (float)screenH - 64.0f, 250.0f, 46.0f }; }
    Rectangle btnConfirm(int screenW, int screenH) {
        return { (float)screenW / 2.0f - 120.0f, (float)screenH - 64.0f, 320.0f, 46.0f };
    }

    int wrapIndex(int val, int delta, int count) {
        return (val + delta + count) % count;
    }

    void drawUiButton(InputManager& input, Rectangle rec, const char* label, Color accent, int fontSize = 18) {
        bool hov = input.isHovered(rec);
        DrawRectangleRec(rec, hov ? Color{ 35, 42, 68, 255 } : Color{ 24, 27, 46, 255 });
        DrawRectangleLinesEx(rec, hov ? 2.0f : 1.0f, hov ? accent : kBorder);
        if (hov) DrawRectangle((int)rec.x, (int)rec.y, (int)rec.width, 3, accent);
        int tw = MeasureText(label, fontSize);
        DrawText(label, (int)(rec.x + rec.width / 2 - tw / 2), (int)(rec.y + rec.height / 2 - fontSize / 2),
                 fontSize, hov ? accent : kWhite);
    }

    void drawRowFocus(int y, bool focused) {
        if (!focused) return;
        DrawRectangle(kRightX - 18, y + 2, 4, 30, kCyan);
    }

    void drawSwatchRow(InputManager& input, const char* title, int y, bool focused, int count, int selectedIdx,
                       Color (*swatchFn)(int)) {
        drawRowFocus(y, focused);
        DrawText(title, kRightX, y + 8, 18, focused ? kCyan : kWhite);
        for (int i = 0; i < count; i++) {
            Rectangle r = { (float)(kControlX + i * 56), (float)y, 42.0f, 34.0f };
            bool sel = (i == selectedIdx);
            bool hov = input.isHovered(r);
            DrawRectangleRec(r, swatchFn(i));
            DrawRectangleLinesEx(r, sel ? 3.0f : (hov ? 2.0f : 1.0f), sel ? kGold : (hov ? WHITE : kBorder));
            if (sel) {
                DrawRectangleLinesEx({ r.x - 3, r.y - 3, r.width + 6, r.height + 6 }, 1.5f, WHITE);
            }
        }
    }

    bool updateSwatchRow(InputManager& input, int y, int count, int& selectedIdx) {
        for (int i = 0; i < count; i++) {
            Rectangle r = { (float)(kControlX + i * 56), (float)y, 42.0f, 34.0f };
            if (input.isClicked(r)) {
                selectedIdx = i;
                return true;
            }
        }
        return false;
    }

    void drawSelectorRow(InputManager& input, const char* title, const char* valueLabel, int y, bool focused) {
        drawRowFocus(y, focused);
        DrawText(title, kRightX, y + 8, 18, focused ? kCyan : kWhite);
        Rectangle rPrev = { (float)kControlX,         (float)y, 44.0f,  34.0f };
        Rectangle rVal  = { (float)(kControlX + 52),  (float)y, 180.0f, 34.0f };
        Rectangle rNext = { (float)(kControlX + 240), (float)y, 44.0f,  34.0f };

        bool hovPrev = input.isHovered(rPrev);
        DrawRectangleRec(rPrev, hovPrev ? Color{ 42, 48, 78, 255 } : Color{ 28, 32, 54, 255 });
        DrawRectangleLinesEx(rPrev, hovPrev ? 2.0f : 1.5f, hovPrev ? kCyan : kBorder);
        DrawText("<", (int)(rPrev.x + 16), (int)(rPrev.y + 6), 20, kCyan);

        DrawRectangleRec(rVal, { 16, 18, 30, 255 });
        DrawRectangleLinesEx(rVal, 1.0f, focused ? kCyan : kBorder);
        int tw = MeasureText(valueLabel, 18);
        DrawText(valueLabel, (int)(rVal.x + rVal.width / 2 - tw / 2), (int)(rVal.y + 8), 18, kGold);

        bool hovNext = input.isHovered(rNext);
        DrawRectangleRec(rNext, hovNext ? Color{ 42, 48, 78, 255 } : Color{ 28, 32, 54, 255 });
        DrawRectangleLinesEx(rNext, hovNext ? 2.0f : 1.5f, hovNext ? kCyan : kBorder);
        DrawText(">", (int)(rNext.x + 16), (int)(rNext.y + 6), 20, kCyan);
    }

    bool updateSelectorRow(InputManager& input, int y, int count, int& value) {
        Rectangle rPrev = { (float)kControlX,         (float)y, 44.0f, 34.0f };
        Rectangle rNext = { (float)(kControlX + 240), (float)y, 44.0f, 34.0f };
        if (input.isClicked(rPrev)) { value = wrapIndex(value, -1, count); return true; }
        if (input.isClicked(rNext)) { value = wrapIndex(value,  1, count); return true; }
        return false;
    }

    void cycleRowValue(CharacterAppearance& app, int row, int delta) {
        switch (row) {
        case 0: app.bodyPreset = wrapIndex(app.bodyPreset, delta, CharacterAppearance::BODY_COUNT);   break;
        case 1: app.skinIdx    = wrapIndex(app.skinIdx,    delta, CharacterAppearance::SKIN_COUNT);   break;
        case 2: app.hairStyle  = wrapIndex(app.hairStyle,  delta, CharacterAppearance::HAIR_STYLES);  break;
        case 3: app.hairIdx    = wrapIndex(app.hairIdx,    delta, CharacterAppearance::HAIR_COUNT);   break;
        case 4: app.facePreset = wrapIndex(app.facePreset, delta, CharacterAppearance::FACE_COUNT);   break;
        case 5: app.eyeIdx     = wrapIndex(app.eyeIdx,     delta, CharacterAppearance::EYE_COUNT);    break;
        case 6: app.outfitIdx  = wrapIndex(app.outfitIdx,  delta, CharacterAppearance::OUTFIT_COUNT); break;
        case 7: app.capeIdx    = wrapIndex(app.capeIdx,    delta, CharacterAppearance::CAPE_COUNT);   break;
        default: break;
        }
    }
}

void CustomizationScreen::onEnter(GameContext& /*ctx*/) {
    selectedRow = 0;
}

void CustomizationScreen::update(GameContext& ctx, float /*dt*/) {
    CharacterAppearance& app = ctx.hero.appearance;

    // Class switcher pills (updates ClassDefinition stats + class gear + palette defaults)
    for (int i = 0; i < ClassDefinition::COUNT; i++) {
        if (ctx.input.isClicked(classPillRect(i))) {
            const ClassDefinition& def = ClassDefinition::byIndex(i);
            if (ctx.hero.cls != def.name) {
                ctx.hero.switchClass(def.name, true);
                ctx.showNotif("Switched class to " + def.name + "!", 1.8f);
            }
        }
    }

    if (IsKeyPressed(KEY_R) || ctx.input.isClicked(kBtnRandom)) {
        app.randomize();
        ctx.showNotif("Randomized hero appearance!", 1.8f);
    }
    if (IsKeyPressed(KEY_H) || ctx.input.isClicked(kBtnHeadgear)) {
        app.showHeadgear = !app.showHeadgear;
    }

    // Keyboard Up/Down/Left/Right navigation
    if (IsKeyPressed(KEY_UP))    selectedRow = wrapIndex(selectedRow, -1, kRowCount);
    if (IsKeyPressed(KEY_DOWN))  selectedRow = wrapIndex(selectedRow,  1, kRowCount);
    if (IsKeyPressed(KEY_LEFT))  cycleRowValue(app, selectedRow, -1);
    if (IsKeyPressed(KEY_RIGHT)) cycleRowValue(app, selectedRow,  1);

    // Mouse interaction (also focuses the clicked row)
    if (updateSelectorRow(ctx.input, kRowY[0], CharacterAppearance::BODY_COUNT,   app.bodyPreset)) selectedRow = 0;
    if (updateSwatchRow  (ctx.input, kRowY[1], CharacterAppearance::SKIN_COUNT,   app.skinIdx))    selectedRow = 1;
    if (updateSelectorRow(ctx.input, kRowY[2], CharacterAppearance::HAIR_STYLES,  app.hairStyle))  selectedRow = 2;
    if (updateSwatchRow  (ctx.input, kRowY[3], CharacterAppearance::HAIR_COUNT,   app.hairIdx))    selectedRow = 3;
    if (updateSelectorRow(ctx.input, kRowY[4], CharacterAppearance::FACE_COUNT,   app.facePreset)) selectedRow = 4;
    if (updateSwatchRow  (ctx.input, kRowY[5], CharacterAppearance::EYE_COUNT,    app.eyeIdx))     selectedRow = 5;
    if (updateSwatchRow  (ctx.input, kRowY[6], CharacterAppearance::OUTFIT_COUNT, app.outfitIdx))  selectedRow = 6;
    if (updateSwatchRow  (ctx.input, kRowY[7], CharacterAppearance::CAPE_COUNT,   app.capeIdx))    selectedRow = 7;

    if (ctx.input.isClicked(btnReset(SCREEN_H))) {
        app = CharacterAppearance::defaultForClass(ctx.hero.cls);
        ctx.showNotif("Reset to class default look", 1.8f);
    }

    if (ctx.input.cancelPressed()) {
        ctx.requestScreen(ScreenID::HUB);
        return;
    }

    if (ctx.input.confirmPressed() || ctx.input.isClicked(btnConfirm(SCREEN_W, SCREEN_H))) {
        ctx.showNotif("Hero appearance saved!", 2.0f);
        ctx.requestScreen(ScreenID::HUB);
    }
}

void CustomizationScreen::draw(GameContext& ctx) {
    ctx.assets.drawBackgroundTexture(ctx.assets.hub, SCREEN_W, SCREEN_H, { 150, 150, 175, 255 });
    DrawRectangle(0, 0, SCREEN_W, SCREEN_H, { 0, 0, 0, 105 });

    const char* title = "CUSTOMIZE YOUR HERO";
    DrawText(title, SCREEN_W / 2 - MeasureText(title, 38) / 2 + 2, 24, 38, { 0, 0, 0, 170 });
    DrawText(title, SCREEN_W / 2 - MeasureText(title, 38) / 2,     22, 38, kGold);

    // Left Showcase Panel
    DrawRectangle(50, 82, 420, 558, kPanel);
    DrawRectangleLines(50, 82, 420, 558, kBorder);

    const ClassDefinition& activeDef = ClassDefinition::get(ctx.hero.cls);
    std::string header = ctx.hero.name + "  (" + activeDef.name + ")";
    DrawText(header.c_str(), 260 - MeasureText(header.c_str(), 22) / 2, 94, 22, kCyan);

    std::string statsLine = "HP " + std::to_string(ctx.hero.maxHp) +
                            "   ATK " + std::to_string(ctx.hero.atk) +
                            "   DEF " + std::to_string(ctx.hero.def);
    DrawText(statsLine.c_str(), 260 - MeasureText(statsLine.c_str(), 15) / 2, 122, 15, kWhite);

    // Class Switcher Pills
    for (int i = 0; i < ClassDefinition::COUNT; i++) {
        const ClassDefinition& def = ClassDefinition::byIndex(i);
        Rectangle rPill = classPillRect(i);
        bool sel = (ctx.hero.cls == def.name);
        bool hov = ctx.input.isHovered(rPill);
        DrawRectangleRec(rPill, sel ? Color{ 38, 44, 72, 255 } : (hov ? Color{ 30, 34, 54, 255 } : Color{ 20, 22, 36, 255 }));
        DrawRectangleLinesEx(rPill, sel ? 2.0f : 1.0f, sel ? def.accentColor : (hov ? kWhite : kBorder));
        int tw = MeasureText(def.name.c_str(), 16);
        DrawText(def.name.c_str(), (int)(rPill.x + rPill.width / 2 - tw / 2), (int)(rPill.y + 9), 16,
                 sel ? def.accentColor : kWhite);
    }

    const char* wpnTitle = EquipmentVisuals::classWeaponTitle(ctx.hero.cls, ctx.hero.weapon);
    DrawText(wpnTitle, 260 - MeasureText(wpnTitle, 15) / 2, 192, 15, kGold);

    // Stone pedestal & live scaled hero preview
    DrawEllipse(260, 466, 118.0f, 24.0f, { 40, 44, 62, 255 });
    DrawEllipseLines(260, 466, 118.0f, 24.0f, kBorder);
    SpriteCompositor::drawHero(ctx.hero, 260, 416, 1.80f);

    const CharacterAppearance& app = ctx.hero.appearance;
    drawUiButton(ctx.input, kBtnHeadgear,
                 app.showHeadgear ? "[ H ] Headgear: SHOWN" : "[ H ] Headgear: HIDDEN",
                 kCyan, 18);
    drawUiButton(ctx.input, kBtnRandom, "[ R ] Randomize Look", kGold, 18);

    // Right Controls Panel
    DrawRectangle(500, 82, 730, 558, kPanel);
    DrawRectangleLines(500, 82, 730, 558, kBorder);

    drawSelectorRow(ctx.input, "Body Build:", app.bodyName(),      kRowY[0], selectedRow == 0);
    drawSwatchRow  (ctx.input, "Skin Tone:",  kRowY[1], selectedRow == 1, CharacterAppearance::SKIN_COUNT,   app.skinIdx,   CharacterAppearance::skinSwatch);
    drawSelectorRow(ctx.input, "Hair Style:", app.hairStyleName(), kRowY[2], selectedRow == 2);
    drawSwatchRow  (ctx.input, "Hair Color:", kRowY[3], selectedRow == 3, CharacterAppearance::HAIR_COUNT,   app.hairIdx,   CharacterAppearance::hairSwatch);
    drawSelectorRow(ctx.input, "Expression:", app.faceName(),      kRowY[4], selectedRow == 4);
    drawSwatchRow  (ctx.input, "Eye Color:",  kRowY[5], selectedRow == 5, CharacterAppearance::EYE_COUNT,    app.eyeIdx,    CharacterAppearance::eyeSwatch);
    drawSwatchRow  (ctx.input, "Outfit:",     kRowY[6], selectedRow == 6, CharacterAppearance::OUTFIT_COUNT, app.outfitIdx, CharacterAppearance::outfitSwatch);
    drawSwatchRow  (ctx.input, "Cape Color:", kRowY[7], selectedRow == 7, CharacterAppearance::CAPE_COUNT,   app.capeIdx,   CharacterAppearance::capeSwatch);

    const char* hint = "Tip: Click options/swatches or use Arrow Keys (Up/Down/Left/Right)";
    DrawText(hint, 865 - MeasureText(hint, 14) / 2, 616, 14, kGrey);

    // Bottom Actions
    drawUiButton(ctx.input, btnReset(SCREEN_H), "[ Reset Default ]", kGrey, 18);
    drawUiButton(ctx.input, btnConfirm(SCREEN_W, SCREEN_H), "[ ENTER ]  Confirm Look", kGreen, 20);
}
