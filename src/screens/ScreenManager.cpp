#include "screens/ScreenManager.h"
#include "customization/CustomizationScreen.h"
#include "screens/BattleScreen.h"
#include "screens/HubScreen.h"
#include "screens/MenuScreens.h"
#include "screens/OutcomeScreens.h"
#include "screens/TownScreens.h"
#include <utility>

std::unique_ptr<Screen> ScreenManager::createScreen(ScreenID id) {
    switch (id) {
    case ScreenID::MAIN_MENU:    return std::make_unique<MainMenuScreen>();
    case ScreenID::CLASS_SELECT: return std::make_unique<ClassSelectScreen>();
    case ScreenID::NAME_INPUT:   return std::make_unique<NameInputScreen>();
    case ScreenID::CUSTOMIZE:    return std::make_unique<CustomizationScreen>();
    case ScreenID::HUB:          return std::make_unique<HubScreen>();
    case ScreenID::EXPLORE:      return std::make_unique<ExploreScreen>();
    case ScreenID::BATTLE:       return std::make_unique<BattleScreen>();
    case ScreenID::SHOP:         return std::make_unique<ShopScreen>();
    case ScreenID::STATS:        return std::make_unique<StatsScreen>();
    case ScreenID::QUESTS:       return std::make_unique<QuestScreen>();
    case ScreenID::DUNGEON_SEL:  return std::make_unique<DungeonSelectScreen>();
    case ScreenID::GAME_OVER:    return std::make_unique<GameOverScreen>();
    case ScreenID::VICTORY:      return std::make_unique<VictoryScreen>();
    case ScreenID::LEVEL_UP:     return std::make_unique<LevelUpScreen>();
    }
    return std::make_unique<MainMenuScreen>();
}

void ScreenManager::push(std::unique_ptr<Screen> screen, GameContext& ctx) {
    if (!screen) return;
    stack.push_back(std::move(screen));
    stack.back()->onEnter(ctx);
}

void ScreenManager::pop(GameContext& ctx) {
    if (stack.empty()) return;
    stack.back()->onExit(ctx);
    stack.pop_back();
}

void ScreenManager::replace(std::unique_ptr<Screen> screen, GameContext& ctx) {
    if (!stack.empty()) {
        stack.back()->onExit(ctx);
        stack.pop_back();
    }
    if (screen) {
        stack.push_back(std::move(screen));
        stack.back()->onEnter(ctx);
    }
}

void ScreenManager::setScreen(ScreenID id, GameContext& ctx) {
    ctx.currentScreen = id;
    ctx.nextScreen    = id;
    replace(createScreen(id), ctx);
}

void ScreenManager::update(GameContext& ctx, float dt) {
    if (!stack.empty()) {
        stack.back()->update(ctx, dt);
    }
    if (ctx.nextScreen != ctx.currentScreen) {
        setScreen(ctx.nextScreen, ctx);
    }
}

void ScreenManager::draw(GameContext& ctx) {
    if (!stack.empty()) {
        stack.back()->draw(ctx);
    }
}
