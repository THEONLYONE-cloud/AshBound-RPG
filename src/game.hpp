#pragma once
#include "courtyard.hpp"
#include "storage.hpp"
#include "keeper.hpp"
#include <array>

namespace chapter {
constexpr int W = 1280, H = 720;
constexpr Rectangle pauseButton{1194,22,58,48};
enum class Screen { Title, Settings, Pause, Play, Replace, Intro, Letter, Map, Lift, Finale };
struct Viewport {
    float scale, x, y;
    Viewport(int width,int height) {
        scale=std::max(.001f,std::min(width/float(W),height/float(H)));
        x=(width-W*scale)*.5f;
        y=(height-H*scale)*.5f;
    }
    Vector2 local(Vector2 p) const { return {(p.x-x)/scale,(p.y-y)/scale}; }
    Rectangle bounds() const { return {x,y,W*scale,H*scale}; }
};

struct Input {
    Vector2 cursor{-1,-1};
    int nav=0, move=0;
    bool click=false, moved=false, enter=false, back=false, adjust=false;
    bool dodge=false,heal=false;
    bool stopTime=false;
    bool cast=false;
    int weapon=0;
    bool boss=false;
    bool strike=false,guard=false;
    bool interact=false,dash=false,read=false;
    bool skip=false, letter=false, mute=false;
    bool jump=false, held=false, zoom=false, hide=false;
};

inline Input poll(const Viewport& view) {
    Input input;
    input.dodge=IsKeyPressed(KEY_LEFT_SHIFT) || IsKeyPressed(KEY_RIGHT_SHIFT);
    input.heal=IsKeyPressed(KEY_R);
    input.stopTime=IsKeyPressed(KEY_F);
    input.cast=IsKeyPressed(KEY_K);
    input.weapon=IsKeyPressed(KEY_ONE)?1:IsKeyPressed(KEY_TWO)?2:0;
    input.boss=IsKeyPressed(KEY_F7);
    input.cursor=view.local(GetMousePosition());
    auto delta=GetMouseDelta();
    input.moved=delta.x!=0 || delta.y!=0;
    input.click=IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    input.enter=IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER);
    input.back=IsKeyPressed(KEY_ESCAPE);
    input.nav=int(IsKeyPressed(KEY_DOWN)||IsKeyPressed(KEY_S)) -
              int(IsKeyPressed(KEY_UP)||IsKeyPressed(KEY_W));
    input.adjust=IsKeyPressed(KEY_RIGHT)||IsKeyPressed(KEY_LEFT);
    input.move=int(IsKeyDown(KEY_D)||IsKeyDown(KEY_RIGHT)) -
               int(IsKeyDown(KEY_A)||IsKeyDown(KEY_LEFT));
    input.strike=IsKeyPressed(KEY_J) || (input.click && input.cursor.x>=0 && input.cursor.x<W &&
        input.cursor.y>=0 && input.cursor.y<H && !CheckCollisionPointRec(input.cursor,pauseButton));
    input.guard=IsKeyDown(KEY_S) || IsMouseButtonDown(MOUSE_BUTTON_RIGHT);
    input.interact=IsKeyPressed(KEY_E);
    input.dash=IsKeyPressed(KEY_Q);
    input.read=IsKeyPressed(KEY_L);
    input.skip=IsKeyDown(KEY_ESCAPE) || (IsMouseButtonDown(MOUSE_BUTTON_LEFT) &&
        CheckCollisionPointRec(input.cursor,{1020,651,240,60}));
    input.letter=IsKeyPressed(KEY_TAB);
    input.mute=IsKeyPressed(KEY_M);
    input.jump=IsKeyPressed(KEY_SPACE);
    input.held=IsKeyDown(KEY_SPACE);
    input.zoom=IsKeyPressed(KEY_Z);
    input.hide=IsKeyPressed(KEY_H);
    return input;
}

struct Game {
    Storage disk;
    Settings options;
    Checkpoint save;
    Runner hero;
    Combat fight;
    Keeper keeper;
    static constexpr Rectangle replayButton{360,553,270,54}, titleButton{650,553,270,54};
    float liftTime=0;
    bool practice=false, ownsHammer=false;
    int loadout()const{return ownsHammer?(fight.hammer?2:1):0;}
    void equip(int slot){
        if(!slot || fight.step || fight.attack || fight.queued || strikeQueued || fight.guard || fight.counter ||
           fight.freeze || fight.hurt || fight.fallen || hero.dashTicks)return;
        if(slot==2 && !ownsHammer){message("Find Thunderfall at the maintenance workshop.");return;}
        if(fight.hammer==(slot==2))return;
        fight.hammer=slot==2;
        fight.cue(Lock);
        if(writable && !record())message("Could not save weapon selection.");
    }
    static constexpr Rectangle bossButton{87,596,355,42};
    static constexpr int BellX=678, StopTicks=600, Recharge=3600;
    bool bell=false, discovery=false;
    int recharge=0;
    bool bellVisible()const{return !bell && (fight.second || fight.cleared());}
    bool atBell()const{return hero.room==Court && hero.grounded && hero.feet()==Ground &&
        bellVisible() && std::abs(hero.x-BellX)<54;}
    bool dodgeQueued=false,healQueued=false;
    bool castQueued=false;
    bool workshop(Room r)const{return !ownsHammer && (r==Stairs || (r==Court && fight.pipes>=2));}
    bool atBench()const{return workshop(hero.room) && hero.grounded && std::abs(hero.x-295)<61;}
    bool strikeQueued=false;
    Screen screen=Screen::Title, previous=Screen::Title;
    int selected=1, safeX=280;
    float clock=0, worldTime=0, focusTime=0, toastTime=0;
    double remainder=0;
    float zoom=1.7f;
    bool quit=false, jumpQueued=false, help=true, writable=false;
    std::string toast;
    float introTime=0, skipTime=0, objectiveTime=0;
    bool muted=false;

    int mapRow=1;
    static constexpr Room rows[]={Gallery,Court,Pump};
    static Rectangle mapBox(int i){return {58,128.f+168*i,798,154};}
    int visited=1;
    bool gapSeen=false, completed=false, dashQueued=false;
    int safeY=523;
    float cameraX=0, cameraY=0, arenaView=0;
    int turns=0, pressure=0, miss=0;
    int required()const{return 4+hero.room-Stairs;}
    int target()const{return 18+(turns*37+int(hero.room)*23)%65;}
    int needle()const{return pressure*100/540;}
    bool aligned()const{return std::abs(needle()-target())<=7;}
    bool shortcut()const{return fight.pipes==9;}
    int nearby() const {
        if(!hero.grounded) return -1;
        for(int i=0;i<2;i++){
            auto s=sites[hero.room][i];
            if(std::abs(s.x-hero.x)<62 && s.y==hero.feet())return i;
        }
        return -1;
    }
    const char* objective() const {
        if(atBell())return "Press E to claim the Chronobell.";
        if(hero.room==Court && !fight.cleared())return fight.bug.x<hero.x?"Defeat the Brass Crawler to your left.":"Defeat the Brass Crawler to your right.";
        if(hero.room==Court && !fight.lamp)return "Light the lamp under the steps.";
        if(hero.room==Gallery && fight.span()<2)return fight.sentry.hp?"Clear the Brass Crawler on the step.":"Sidestep steam. Strike the cooling Wisp.";
        if(hero.room>=Stairs){
            if(fight.sealed(hero.room))return fight.pipes%2?"Wave 2 / 2    Clear the second pair.":"Wave 1 / 2    Dodge steam, then counter.";
            return hero.room==Valve?"Turn the brass valve on the right.":"Follow the pipes to the right.";
        }
        if(completed && hero.room==Gallery && hero.x>=GapRight)return "E at the lift to replay Mira's message.";
        if(hero.hasCore){
            if(hero.room==Pump)return "Jump, then press Q in the air";
            if(hero.room==Gallery)return hero.x>=GapRight?"Press E at the lift when ready.":"Jump, then dash across to the lift.";
            return "Follow the lit steps to the Gallery.";
        }
        if(keeper.active)return "Break the three pressure seals.";
        if(hero.room==Pump) return keeper.hp?"Approach the Bellows Keeper.":hero.x>2070?"Go left to the pressure core.":"E   Claim the pressure core.";
        if(hero.room==Gallery && !gapSeen) return "Follow the bridge to the right.";
        if(gapSeen) return "Find the Pump Chamber left of the lamp.";
        if(hero.height<60 && hero.x>710) return "Go left to the lowest floating step.";
        return "Jump up the steps to the Gallery.";
    }
    void camera(bool reset){
        float hw=640/zoom, hh=360/zoom;
        float cx=std::clamp(hero.x+(options.reduced?0:hero.vx*.29f),hw,extent(hero.room)-hw);
        if(hero.room==Gallery && hero.x>520 && fight.span()==2)
            cx=std::max(cx,std::min(1560-hw,hw+(hero.x-520)*6));
        float wide=keeper.active?1.f:0.f;
        arenaView=reset || options.reduced?wide:arenaView+(wide-arenaView)*.095f;
        if(keeper.active)cx=2010;
        if(fight.sealed(hero.room) && (fight.active || fight.delay))cx=765;
        float cy=std::clamp(hero.feet()-92,hh-150,834-hh);
        if(reset || options.reduced){cameraX=cx;cameraY=cy;}
        else {cameraX+=(cx-cameraX)*(hero.room==Gallery?.16f:.095f);cameraY+=(cy-cameraY)*.061f;}
    }
    bool record(){
        if(practice || !writable)return false;
        if(completed)return disk.saveWorld({FileState::Valid,1470,451,Gallery,7,true,true,true,true,true,2,false,9,true,loadout(),bell});
        bool atCheckpoint=hero.room==Court && fight.lamp && !gapSeen && !hero.hasCore;
        int x=atCheckpoint?LampX:safeX;
        int y=atCheckpoint?523:safeY;
        return disk.saveWorld({FileState::Valid,x,y,hero.room,visited,gapSeen,hero.hasCore,completed,fight.lamp,fight.cleared(),fight.span(),fight.second && !fight.cleared(),fight.pipes,!keeper.hp,loadout(),bell});
    }
    void spawn(Room room,int x,int y){
        // Room transfers retain earned energy and recharge timers only.
        fight.shards=fight.releaseRing=fight.shield=fight.mend=fight.stopped=fight.immune=fight.hurt=0;
        fight.freeze=fight.spark=fight.flash=0;
        fight.hit=false;strikeQueued=false;
        fight.step=0;dodgeQueued=healQueued=false;
        fight.flying=Combat::None;fight.coreHit=false;fight.special=false;fight.arcs=fight.arcTicks=0;castQueued=false;
        fight.cycle=0;
        pressure=turns=miss=0;
        hero.place(room,float(x),float(y));
        fight.attack=fight.guard=fight.counter=fight.queued=0;
        visited|=1<<std::min(room,Pump);
        if(room>=Stairs)fight.resetPair();
        safeX=x;safeY=y;
        dashQueued=jumpQueued=false;
        camera(true);
        objectiveTime=0;
    }
    void interact(){
        if(atBell()){
            bell=discovery=true;
            toastTime=0;
            fight.cue(Chime);
            if(writable && !record())message("Chronobell found. Could not save.");
            return;
        }
        if(atBench()){
            if(fight.attack || fight.hurt || fight.guard || fight.counter || fight.freeze)return;
            ownsHammer=fight.hammer=true;
            fight.cue(Ignite);
            message("Thunderfall   /   K shoots lightning   /   1 or 2 to swap");
            if(writable && !record())message("Could not save Thunderfall.");
            return;
        }
        if(shortcut() && fight.atLamp(hero)){
            fight.life=MaxLife;
            spawn(Pump,1350,387);
            message("Valve shortcut   /   Pump Chamber");
            if(writable && !record())message("Could not save checkpoint.");
            return;
        }
        if(hero.room==Pump && shortcut() && hero.grounded && std::abs(hero.x-1300)<49){
            spawn(Court,LampX,523);
            fight.life=MaxLife;
            if(writable && !record())message("Could not save checkpoint.");
            return;
        }
        if(fight.atLamp(hero)){
            fight.lamp=true;
            fight.life=MaxLife;
            fight.cue(Ignite);
            message(writable && record()?"Courtyard lamp lit   /   Checkpoint saved":"Lamp lit   /   Could not save to disk");
            return;
        }
        int i=nearby();
        if(i<0)return;
        if(hero.room==Court) {
            if(!fight.cleared() || !fight.lamp){message(objective());return;}
            if(i==0){
                if(shortcut())spawn(Pump,1350,387);
                else{
                    Room r=Room(Stairs+std::min(3,fight.pipes/2));
                    spawn(r,160,int(sites[r][0].y));
                }
            }
            else spawn(Gallery,185,515);
        } else if(i==0){
            if(hero.room==Gallery)spawn(Court,1345,283);
            else spawn(Court,165,523);
        } else if(hero.room>=Stairs){
            if(fight.sealed(hero.room))return;
            if(!aligned()){miss=42;fight.cue(Blocked);return;}
            fight.cue(Ignite);
            pressure=miss=0;
            if(++turns<required())return;
            fight.life=MaxLife;
            if(hero.room==Valve){
                fight.pipes=9;
                spawn(Pump,1350,387);
                fight.cue(Ignite);
                message("Valve opened   /   Lamp shortcut unlocked");
            }else{
                Room next=Room(hero.room+1);
                spawn(next,160,int(sites[next][0].y));
            }
        } else if(hero.room==Pump){
            if(keeper.hp || hero.hasCore || fight.fallen)return;
            hero.hasCore=true;
            keeper.light=180;
            fight.cue(Ignite);
            message("Air dash unlocked    /    Jump, then press Q");
        } else if(hero.hasCore){
            if(writable && !completed)record();
            liftTime=toastTime=0;
            open(Screen::Lift);
            return;
        }
        if(writable && !record()) message("Could not save this checkpoint.");
    }
    void tick(const Input& input){
        if(recharge)--recharge;
        if(!fight.stopped && hero.room>=Stairs && nearby()==1){
            pressure=(pressure+1)%540;
            if(miss)--miss;
        }
        int stage=fight.span();
        bool first=!fight.second;
        bool wasAlive=!fight.cleared();
        fight.update(hero,input.move,jumpQueued,dashQueued,input.held,strikeQueued,input.guard,castQueued,dodgeQueued,healQueued);
        fight.chain(hero,keeper.active?keeper.center:0);
        bool alive=keeper.hp>0;
        bool engaged=keeper.active;
        keeper.update(hero,fight);
        if(!engaged && keeper.active)toastTime=0;
        if(alive && !keeper.hp){
            safeX=int(hero.x);safeY=387;
            message("Keeper silenced    /    E to claim the core");
            if(writable && !record())message("Could not save guardian defeat.");
        }
        dodgeQueued=healQueued=castQueued=strikeQueued=false;
        if(fight.fallen>=154){
            if(practice){enterWorld(false,true);return;}
            bool courtClear=fight.cleared();
            bool lit=fight.lamp;
            if(keeper.hp)keeper.retry();
            int pipes=fight.pipes;
            bool equipped=fight.hammer;
            fight=Combat{};recharge=0;
            fight.hammer=equipped;
            fight.pipes=pipes;
            fight.lamp=lit;
            fight.restoreSpan(stage);
            if(!first && !courtClear)fight.nextCrawler();
            if(courtClear){fight.bug.hp=0;fight.bug.action=Action::Broken;}
            spawn(Court,lit?LampX:GateX,523);
            message(lit?"Restored at the Courtyard lamp":"Restored at the gate");
        }
        if(fight.fallen){jumpQueued=dashQueued=false;return;}
        if(fight.sealed(hero.room) && !fight.worker.hp && !fight.spirit){
            ++fight.pipes;
            fight.resetPair();
            fight.delay=150;
            fight.life=std::min(MaxLife,fight.life+2);
            safeX=510;safeY=451;
            message(fight.pipes%2?"First pair down   /   Reinforcements incoming":"Passage clear   /   Follow the pipes");
            if(writable && !record())message("Could not save checkpoint.");
        }
        if(first && fight.second){
            message("Another Brass Crawler approaches from the right");
            if(writable && !record())message("Could not save the encounter.");
        }
        if(stage!=fight.span()){
            toastTime=0;
            if(writable && !record())message("Could not save this encounter.");
        }
        if(wasAlive && fight.cleared()){
            message(fight.lamp?"Brass Crawler defeated":"Brass Crawler defeated   /   Light the lamp");
            if(writable && !record())message("Could not save the encounter.");
        }
        jumpQueued=dashQueued=false;
        if(hero.room==Gallery && hero.x>668 && fight.span()==2 && !gapSeen){
            gapSeen=true;
            if(!hero.hasCore)message("Bridge out    /    Find the pump in the Courtyard");
            if(writable && !record()) message("Could not save this checkpoint.");
        }
        if(hero.grounded){
            int px=int(std::round(hero.x));
            int py=int(hero.feet());
            if(stable(hero.room,px,py)){safeX=px;safeY=py;}
        }
        if(hero.feet()>750){
            if(hero.room==Gallery) {
                spawn(Gallery,695,451);
                message(hero.hasCore?"Hold jump, then press Q in midair":"The gap needs air dash. Return to the pump.");
            } else spawn(hero.room,safeX,safeY);
        }
        camera(false);
        if(fight.stopped){
            if(!--fight.stopped){fight.releaseRing=48;fight.cue(ReleaseBell);}
        }else worldTime+=Tick;
    }

    void startIntro() {
        introTime=skipTime=toastTime=0;
        open(Screen::Intro);
    }

    explicit Game(Storage store):disk(store),options(disk.readSettings()),save(disk.readCheckpoint()) {
        selected=save.state==FileState::Valid ? 0 : 1;
    }
    void message(std::string s) { toast=std::move(s); toastTime=3.5f; }

    void open(Screen target, int index=0) {
        hero.buffer=fight.queued=0;
        dodgeQueued=healQueued=castQueued=strikeQueued=false;
        jumpQueued=dashQueued=false;
        remainder=focusTime=0;
        screen=target;
        selected=index;
        if (target==Screen::Title) {
            save=disk.readCheckpoint();
            if (index==0 && save.state!=FileState::Valid) selected=1;
        }
    }

    int count() const {
        switch(screen){
            case Screen::Title:return 4;
            case Screen::Pause:case Screen::Settings:return 3;
            case Screen::Replace:return 2;
            default:return 0;
        }
    }
    bool active(int i) const {
        return i>=0 && i<count() && (screen!=Screen::Title || i!=0 || save.state==FileState::Valid);
    }
    Rectangle row(int i) const {
        switch(screen) {
            case Screen::Title:return {86,313.f+58*i,356,52};
            case Screen::Pause:return {92,288.f+62*i,368,55};
            case Screen::Settings:return {77,188.f+60*i,444,54};
            case Screen::Replace:return {92,354.f+62*i,375,55};
            default:return {};
        }
    }
    int hit(Vector2 p) const {
        for (int i=0;i<count();i++) if(active(i) && CheckCollisionPointRec(p,row(i))) return i;
        return -1;
    }
    void enterWorld(bool resume,bool testBoss=false) {
        bool keepHammer=practice && screen==Screen::Play && fight.hammer;
        practice=testBoss;
        hero=Runner{};
        Checkpoint data=resume?save:Checkpoint{};
        if(practice)data={FileState::Valid,1450,387,Pump,7,true,false,false,true,true};
        fight=Combat{};
        discovery=false;recharge=0;bell=practice || data.chronobell;
        ownsHammer=practice || data.weapons!=0;
        fight.hammer=practice?keepHammer:data.weapons==2;
        keeper=Keeper{};
        if(data.defeated || data.core)keeper.hp=0;
        fight.pipes=data.core || data.room==Pump?9:data.pipes;
        fight.lamp=data.lit;
        if(data.firstDown)fight.nextCrawler();
        fight.restoreSpan(data.gap || data.lift ? 2:data.span);
        if(data.cleared){fight.bug.hp=0;fight.bug.action=Action::Broken;}
        visited=data.visited;
        hero.hasCore=data.core;
        gapSeen=data.gap;
        completed=data.lift;
        zoom=1.35f;
        if(completed)spawn(Gallery,1470,451);
        else spawn(data.room,data.x,data.y);
        worldTime=4;

        help=true;
        writable=!practice && save.state!=FileState::Invalid;
        toastTime=0;
        if(practice){objectiveTime=0;open(Screen::Play);return;}
        if (!writable) message("Unrecognized save. Playing without saving.");
        else if (!resume && !record()) {
            writable=false;
            message("Could not create checkpoint. Playing without saving.");
        }
        objectiveTime=hero.hasCore?0:resume ? 4.f : 7.f;
        open(Screen::Play);
    }
    void leaveWorld() {
        if (writable && !record()) {
            message("Save failed. The previous checkpoint was kept.");
        }
        open(Screen::Title);
    }
    void activate() {
        switch(screen) {
            case Screen::Title:
                if (selected==0) enterWorld(true);
                else if (selected==1) {
                    if(save.state==FileState::Valid) open(Screen::Replace);
                    else startIntro();
                } else if(selected==2) {previous=screen; open(Screen::Settings);}
                else quit=true;
                break;
            case Screen::Replace:
                if (selected==0) open(Screen::Title,1);
                else startIntro();
                break;
            case Screen::Settings:
                if(selected==2) {open(previous,previous==Screen::Title?2:1);break;}
                if(selected==0) options.fullscreen=!options.fullscreen;
                if(selected==1) options.reduced=!options.reduced;
                if (!disk.writeSettings(options)) message("Could not save display settings.");
                break;
            case Screen::Pause:
                if(selected==0) open(Screen::Play);
                else if(selected==1){previous=screen; open(Screen::Settings);}
                else leaveWorld();
                break;
            case Screen::Lift:case Screen::Finale:case Screen::Map:case Screen::Intro:case Screen::Letter:case Screen::Play:break;
        }
    }
    void step(Input input, float dt) {
        if((screen==Screen::Title && (input.boss || (input.click && CheckCollisionPointRec(input.cursor,bossButton)))) ||
           (screen==Screen::Play && practice && input.boss)){
            enterWorld(false,true);
            return;
        }
        if(input.mute){ muted=!muted; message(muted?"Sound off":"Sound on"); }
        if(screen==Screen::Lift){
            liftTime+=std::clamp(dt,0.f,.08f);
            if(liftTime>=16){
                completed=true;
                open(Screen::Finale);
                if(!practice && !record())message("Chapter complete. Save unavailable.");
            }
            return;
        }
        if(screen==Screen::Finale){
            if(input.nav || input.adjust)selected=1-selected;
            if(input.moved || input.click){
                if(CheckCollisionPointRec(input.cursor,replayButton))selected=0;
                if(CheckCollisionPointRec(input.cursor,titleButton))selected=1;
            }
            if(input.back){open(Screen::Title);return;}
            if(input.enter || (input.click && CheckCollisionPointRec(input.cursor,selected?titleButton:replayButton))){
                if(selected)open(Screen::Title);
                else{liftTime=0;open(Screen::Lift);}
            }
            return;
        }
        if(screen==Screen::Play && discovery){
            if(input.interact || input.enter || input.back || input.click || input.stopTime)discovery=false;
            if(!input.stopTime)return;
        }
        if(screen==Screen::Map){
            if(input.back || input.letter) open(Screen::Play);
            else if(input.read || input.enter || (input.click && CheckCollisionPointRec(input.cursor,{855,642,250,60})))open(Screen::Letter);
            else if(input.click && CheckCollisionPointRec(input.cursor,{1105,642,150,60}))open(Screen::Play);
            else if(input.click){
                for(int i=0;i<3;i++)if(CheckCollisionPointRec(input.cursor,mapBox(i)))mapRow=i;
            }else mapRow=(mapRow+3+input.nav)%3;
            return;
        }
        if(screen==Screen::Letter){
            if(input.letter || input.back || input.enter || input.click || input.read) open(Screen::Map);
            return;
        }
        if(screen==Screen::Intro) {
            skipTime=input.skip ? skipTime+dt : 0.f;
            introTime+=dt;
            if(input.enter || (input.click && !input.skip)){
                if(introTime<5.5f) introTime=5.5f;
                else if(introTime<11) introTime=11;
                else if(introTime<19) introTime=19;
                else if(introTime<24) introTime=24;
                else introTime=28;
            }
            if(skipTime>=.7f || introTime>=28.f) enterWorld(false);
            return;
        }
        dt=std::clamp(dt,0.f,.08f);
        if (!options.reduced) clock+=dt;
        focusTime+=dt;
        toastTime-=dt;
        if (input.back) {
            switch(screen){
                case Screen::Lift:case Screen::Finale:case Screen::Map:case Screen::Intro:case Screen::Letter:case Screen::Title:break;
                case Screen::Replace:open(Screen::Title,1);break;
                case Screen::Settings:open(previous,previous==Screen::Title?2:1);break;
                case Screen::Pause:open(Screen::Play);break;
                case Screen::Play:open(Screen::Pause);break;
            }
            return;
        }
        if(screen==Screen::Play){
            if(input.letter){mapRow=hero.room==Court?1:hero.room==Gallery?0:2;open(Screen::Map);return;}
            if(input.interact && !fight.fallen){interact();return;}
            if(input.stopTime && bell && !recharge && !fight.fallen){
                fight.stopped=StopTicks;
                recharge=Recharge;
                fight.cue(Halt);
            }
            equip(input.weapon);
            dodgeQueued|=input.dodge;healQueued|=input.heal;
            castQueued|=input.cast;
            strikeQueued|=input.strike;
            dashQueued|=input.dash;
            if(fight.bug.action!=Action::Waiting) objectiveTime=0;
            objectiveTime=std::max(0.f,objectiveTime-dt);
            if(input.click && CheckCollisionPointRec(input.cursor,pauseButton)){open(Screen::Pause);return;}
            if(input.zoom){zoom=zoom==1 ? 1.35f : 1;camera(true);}
            if(input.hide) help=!help;
            jumpQueued|=input.jump;
            remainder+=double(dt)*120.0;
            while (remainder>=1.0) {
                tick(input);
                remainder-=1.0;
            }
            return;
        }
        int hovered=hit(input.cursor);
        int before=selected;
        if(input.nav) {
            do {selected=(selected+input.nav+count())%count();} while(!active(selected));
        } else if ((input.moved || input.click) && hovered>=0) selected=hovered;
        if(before!=selected) focusTime=0;
        if ((input.click && hovered>=0) || input.enter ||
            (input.adjust && screen==Screen::Settings && selected<2)) activate();
    }
};
} // namespace chapter

