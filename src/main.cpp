#include "presentation.hpp"
#include "effects.hpp"
#include "rlgl.h"
#include <cstdlib>
#include <iostream>

using namespace chapter;

static void render(const Art& art, const Game& game, RenderTexture2D canvas) {
    BeginTextureMode(canvas);
    rlMatrixMode(RL_PROJECTION);
    rlLoadIdentity();
    rlOrtho(0,W,H,0,-1,1);
    rlMatrixMode(RL_MODELVIEW);
    ClearBackground(deep);
    art.paint(game);
    EndTextureMode();
}

static void present(const Viewport& view,RenderTexture2D canvas) {
    BeginDrawing();
    ClearBackground(deep);
    DrawTexturePro(canvas.texture,{0,0,float(canvas.texture.width),-float(canvas.texture.height)},view.bounds(),{},0,WHITE);
    EndDrawing();
}

// Preserve logical coordinates and cap the cost on high-DPI displays.
static void resizeCanvas(RenderTexture2D& canvas,float scale){
    int k=std::clamp(int(ceilf(scale*80)),80,120);
    if(canvas.texture.width==16*k)return;
    auto next=LoadRenderTexture(16*k,9*k);
    if(!IsRenderTextureValid(next))return;
    SetTextureFilter(next.texture,TEXTURE_FILTER_BILINEAR);
    UnloadRenderTexture(canvas);
    canvas=next;
}

static void advanceFrame(Game& game,const Input& input,float dt,bool focused){
    if(focused)game.step(input,dt);
    else if(game.screen==Screen::Play)game.open(Screen::Pause);
    else if(game.screen==Screen::Intro)game.skipTime=0;
}

static void runGame(const Art& art,RenderTexture2D& canvas) {
    Game game({chapterFolder()});
    IntroAudio audio;
    Effects effects;
    bool fullscreen=false;
    bool pointing=false;
    while(!WindowShouldClose() && !game.quit) {
        if(game.options.fullscreen!=fullscreen) {
            ToggleBorderlessWindowed();
            fullscreen=game.options.fullscreen;
        }
        Viewport view(GetScreenWidth(),GetScreenHeight());
        if(IsWindowResized())resizeCanvas(canvas,view.scale);
        auto input=poll(view);
        advanceFrame(game,input,GetFrameTime(),IsWindowFocused());
        effects.sync(game);
        audio.sync(game,IsWindowFocused());
        bool hovered=game.hit(input.cursor)>=0 ||
            (game.screen==Screen::Play && CheckCollisionPointRec(input.cursor,pauseButton));
        if(hovered!=pointing){
            SetMouseCursor(hovered?MOUSE_CURSOR_POINTING_HAND:MOUSE_CURSOR_DEFAULT);
            pointing=hovered;
        }
        render(art,game,canvas);
        present(view,canvas);
    }
}

#ifdef TEST_BUILD
#include "checks.hpp"
#endif

int main() {
#ifdef TEST_BUILD
    SetConfigFlags(FLAG_WINDOW_HIDDEN);
#else
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);
#endif
    InitWindow(W,H,"Ashbound  |  The Last Bellrunner");
    if(!IsWindowReady()) return 1;
    SetWindowMinSize(800,450);
    SetExitKey(KEY_NULL);
    SetTargetFPS(120);
    Art art;
    auto canvas=LoadRenderTexture(W,H);
    if (!art.ready() || !canvas.id) return 2;
    SetTextureFilter(canvas.texture,TEXTURE_FILTER_BILINEAR);
#ifdef TEST_BUILD
    int status=checks(art,canvas);
#else
    runGame(art,canvas);
    int status=0;
#endif
    UnloadRenderTexture(canvas);
    art.close();
    CloseWindow();
    return status;
}
