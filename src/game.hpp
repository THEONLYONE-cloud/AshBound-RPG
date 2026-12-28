#pragma once
#include "courtyard.hpp"
#include "storage.hpp"
#include "keeper.hpp"
#include <array>

namespace chapter {
constexpr int W = 1280, H = 720;
constexpr Rectangle pauseButton{1194,22,58,48};
enum class Screen { Title, Settings, Techniques, Pause, Play, Replace, Intro, Letter, Map, Lift, Finale };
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
    int nav=0, move=0, volumeStep=0;
    bool click=false, moved=false, enter=false, back=false, adjust=false;
    bool dodge=false,heal=false;
    bool stopTime=false;
    bool cast=false;
    int weapon=0;
    bool boss=false, gunnerPractice=false, techniques=false, materials=false;
    bool strike=false,guard=false,holdingStrike=false,down=false;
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
    input.weapon=IsKeyPressed(KEY_ONE)?1:IsKeyPressed(KEY_TWO)?2:IsKeyPressed(KEY_THREE)?3:0;
    input.techniques=IsKeyPressed(KEY_T);
    input.boss=IsKeyPressed(KEY_F7);
    input.gunnerPractice=IsKeyPressed(KEY_F8);
    input.cursor=view.local(GetMousePosition());
    auto delta=GetMouseDelta();
    input.moved=delta.x!=0 || delta.y!=0;
    input.click=IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    input.enter=IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER);
    input.back=IsKeyPressed(KEY_ESCAPE);
    input.nav=int(IsKeyPressed(KEY_DOWN)||IsKeyPressed(KEY_S)) -
              int(IsKeyPressed(KEY_UP)||IsKeyPressed(KEY_W));
    input.volumeStep=int(IsKeyPressed(KEY_RIGHT))-int(IsKeyPressed(KEY_LEFT));
    input.adjust=input.volumeStep!=0;
    input.move=int(IsKeyDown(KEY_D)||IsKeyDown(KEY_RIGHT)) -
               int(IsKeyDown(KEY_A)||IsKeyDown(KEY_LEFT));
    input.strike=IsKeyPressed(KEY_J) || (input.click && input.cursor.x>=0 && input.cursor.x<W &&
        input.cursor.y>=0 && input.cursor.y<H && !CheckCollisionPointRec(input.cursor,pauseButton));
    input.down=IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S);
    input.holdingStrike=IsKeyDown(KEY_J) || IsMouseButtonDown(MOUSE_BUTTON_LEFT);
    input.guard=IsKeyDown(KEY_S) || IsMouseButtonDown(MOUSE_BUTTON_RIGHT);
    input.interact=IsKeyPressed(KEY_E);
    input.dash=IsKeyPressed(KEY_Q);
    input.read=IsKeyPressed(KEY_L);
    input.skip=IsKeyDown(KEY_ESCAPE) || (IsMouseButtonDown(MOUSE_BUTTON_LEFT) &&
        CheckCollisionPointRec(input.cursor,{1020,651,240,60}));
    input.letter=IsKeyPressed(KEY_TAB);
    input.materials=IsKeyPressed(KEY_I);
    input.mute=IsKeyPressed(KEY_M);
    input.jump=IsKeyPressed(KEY_SPACE);
    input.held=IsKeyDown(KEY_SPACE);
    input.zoom=IsKeyPressed(KEY_Z);
    input.hide=IsKeyPressed(KEY_H);
    return input;
}

struct Dialogue {
    enum Line {Market,Bell,Weapon,Draft,Stamp,Duty,Rest,Mira,SwingEffort,Landing,Pain,
        Slow,Saw,Down,Less,Cut,Weak,Standing,Close,Better,Retry,Seconds,Where,
        Bread,Noise,Bridge,Jumped,Steps,Pipes,Coat,Marks,Steam,ValveLine,
        Tongue,Boots,Glass,Seal,Candles,Made,Total};
    static constexpr int ms[]={2070,2770,2330,2120,1860,1440,1290,1320,750,850,860,
        1030,1380,1340,1390,1030,1300,1370,1390,1070,1440,2000,1250,2260,1700,
        1450,1510,1750,2420,1590,2420,1380,1320,1690,1850,2200,1520,1740,1530};
    static constexpr const char* words[]={
        "I used to hear the market from here.","Five seconds. I can work with that.",
        "Heavy. I like it.","That draft's coming through the stone.","Same mark as the vault.",
        "Still on duty?","Rest now.","Hold on, Mira.","[effort]","[lands hard]","[hurt]",
        "Too slow!", "Saw that coming.", "And stay down!",
        "That's one less.", "Clean cut.", "Found your weak spot.",
        "Still standing.", "That was close.", "That's better.",
        "One more try.", "Five seconds. Make them count.", "Now where were we?",
        "They sold hot bread right there.", "I miss the noise.", "Who broke this bridge?",
        "Mira would've jumped it.", "More stairs. Of course.", "Hear that? The pipes are singing.",
        "I'm cooking in this coat.", "Hammer marks. Someone's been here.", "Watch the steam.",
        "One last valve.", "A bell without a tongue.", "My boots are never drying.",
        "The glass. That's my opening.", "One seal closer.", "Someone kept the candles lit.",
        "So this is where they made them."};
    static_assert(std::size(ms)==Total && std::size(words)==Total);
    // Only the opening eight story lines use the persistent heard mask.
    std::array<float,Total> repeat{};
    float chatter=0,roomTime=0,quiet=0;
    int last=-1;
    bool react(int first,int second=-1){
        if(current>=0 || pending>=0 || chatter>0)return false;
        int id=first;
        if(second>=0 && (last==first || repeat[first]>0))id=second;
        if(repeat[id]>0 || id==last)return false;
        play(id);last=id;repeat[id]=id>=Bread?65.f:35.f;
        chatter=8;
        return true;
    }
    int current=-1,pending=-1,heard=0;
    float remaining=0,delay=0,cooldown=0;
    void stop(){current=pending=-1;remaining=0;}
    void queue(Line line,float wait=0){
        if(heard&(1<<line))return;
        pending=line;delay=wait;
    }
    void play(int line){
        current=line;remaining=ms[line]*.001f;
        if(line<SwingEffort){
            heard|=1<<line;
            chatter=5;
        }
        else cooldown=3.5f;
        pending=-1;
    }
};
struct Game {
    Dialogue voice;
    bool hardLanding=false;
    bool voicePaused()const{return screen!=Screen::Play || inventory || discovery;}
    void updateVoice(float dt,unsigned bits){
        auto& v=voice;
        if(practice || fight.ferrin || screen==Screen::Lift || screen==Screen::Title ||
           screen==Screen::Intro || screen==Screen::Finale){v.stop();return;}
        if(voicePaused())return;
        v.cooldown-=dt;v.chatter-=dt;v.quiet-=dt;v.roomTime+=dt;
        for(auto& time:v.repeat)if(time>0)time-=dt;
        bool opening=keeper.active && keeper.open() && hero.room==Pump;
        if(v.current>=0 && (v.remaining-=dt)<=0)v.current=-1;
        auto cue=[&](Cue id){return (bits&(1u<<id))!=0;};
        // Travel and exposed cores reuse the lock sound, but neither starts an attack.
        bool warning=cue(Lock) && v.roomTime>dt && !(hero.room==Pump && (!keeper.active || opening));
        if(cue(Gunshot)||cue(Vent)||cue(Slam)||cue(Rush)||warning||fight.fallen){
            v.stop();v.quiet=1.25f;return;
        }
        if(hero.room==Court && fight.cleared() && fight.lamp && !discovered(Vault) &&
           hero.feet()==523 && std::abs(hero.x-1840)<210 && v.pending<0)v.queue(Dialogue::Draft);
        if(hero.room==Gallery && hero.hasCore && !completed && hero.x>1470 && v.pending<0)
            v.queue(Dialogue::Mira);
        if(fight.attack && v.pending==Dialogue::Rest)return;
        if(cue(Hurt) || (fight.attack && v.current>=0 && v.current<Dialogue::SwingEffort))v.stop();
        if(v.pending>=0 && (v.delay-=dt)<=0 && v.current<0)v.play(v.pending);
        if(v.current>=0 || v.pending>=0)return;
        using D=Dialogue;
        if(cue(Hurt) && fight.life<=2)v.react(D::Standing,D::Close);
        else if(cue(Parry))v.react(D::Slow,D::Saw);
        else if(cue(Mend))v.react(D::Better);
        else if(cue(Halt))v.react(D::Seconds,D::Where);
        else if(cue(Break) && keeper.active && opening)v.react(D::Seal);
        else if(cue(Break))v.react(D::Down,D::Less);
        else if(cue(Lock) && opening)v.react(D::Glass);
        else if(cue(Crush) && fight.hit)v.react(fight.hammer?D::Weak:D::Cut,D::Weak);
        if(v.current>=0 || v.cooldown>0)return;
        if(!fight.attack && !fight.hurt && !fight.guard && !fight.smith && !keeper.active &&
           v.quiet<=0 && v.chatter<=0 && v.roomTime>.55f && std::abs(hero.vx)>40){
            switch(hero.room){
                case Court:if(fight.cleared())v.react(D::Bread,D::Noise);break;
                case Gallery:if(hero.x>485 && !hero.hasCore && fight.span()==2)v.react(D::Bridge,D::Jumped);break;
                case Stairs:if(!fight.sealed(Stairs) || !fight.active)v.react(D::Steps,D::Pipes);break;
                case Boilers:
                    if(!fight.sealed(Boilers) && hero.x>1250 && !restored())v.react(D::Marks);
                    else if(hero.x<420)v.react(D::Coat);
                    break;
                case Flues:if(hero.x<425)v.react(D::Steam);break;
                case Valve:if(!shortcut() && hero.x<425)v.react(D::ValveLine);break;
                case Chapel:v.react(D::Tongue,D::Candles);break;
                case Canal:if(hero.x<1100)v.react(D::Boots);break;
                case Forge:if(!restored())v.react(D::Made);break;
                case Vault:v.react(D::Pipes);break;
                default:break;
            }
        }
        if(v.current>=0 || v.quiet>0)return;
        if(cue(Hurt))v.play(Dialogue::Pain);
        else if(cue(HammerDrop))v.play(Dialogue::SwingEffort);
        else if(cue(Land) && hardLanding)v.play(Dialogue::Landing);
    }
    Storage disk;
    Settings options;
    Checkpoint save;
    Runner hero;
    Combat fight;
    Keeper keeper;
    static constexpr Rectangle replayButton{360,553,270,54}, titleButton{650,553,270,54};
    float liftTime=0;
    bool practice=false, ownsHammer=false;
    int loadout()const{return ownsHammer?(fight.hammer && !fight.ferrin?2:1):0;}
    void equip(int slot){
        if(!slot || fight.step || fight.attack || fight.queued || strikeQueued || fight.guard || fight.counter ||
           fight.freeze || fight.hurt || fight.fallen || hero.dashTicks)return;
        if(slot==2 && !ownsHammer){message("Find Thunderfall at the maintenance workshop.");return;}
        if(slot==3 && !restored()){message("Challenge the Hollow Smith in Blacksmith's Ruins.");return;}
        if(fight.ferrin==(slot==3) && fight.hammer==(slot!=1))return;
        fight.resetString();
        fight.ferrin=slot==3;
        fight.hammer=slot!=1;
        if(fight.ferrin)discoveries|=FerrinBit;else discoveries&=~FerrinBit;
        fight.cue(Lock);
        if(writable && !record())message("Could not save weapon selection.");
    }
    static constexpr Rectangle bossButton{87,596,355,42}, gunnerButton{465,596,330,42};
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
    int visited=1, discoveries=0;
    bool district=false;
    int districtIndex=0;
    bool inventory=false, forgeFailed=false;
    static constexpr Rectangle materialsButton{506,8,260,37};
    static constexpr Rectangle mapToggle{506,51,260,44};
    static constexpr Room districtRooms[]={Gallery,Court,Stairs,Boilers,Flues,Valve,Pump,Vault,Chapel,Forge,Canal};
    static Rectangle districtBox(int i){
        constexpr Vector2 pos[]={{313,133},{313,211},{313,289},{313,367},{313,445},{313,523},
            {571,523},{54,211},{54,133},{54,367},{54,523}};
        return {pos[i].x,pos[i].y,224,56};
    }
    bool discovered(Room r)const{
        if(sideRoom(r))return discoveries&discoveryBit(r);
        if(r==Pump)return shortcut() || hero.room==Pump;
        if(isDescent(r))return (visited&4) && fight.pipes>=2*(r-Stairs);
        return visited&(1<<r);
    }
    bool beside(float x,float y)const{
        return hero.grounded && hero.feet()==y && std::abs(hero.x-x)<54;
    }
    bool branchReady(const Branch& b)const{
        if(b.parent==Court)return fight.cleared() && fight.lamp;
        if(b.parent==Gallery)return fight.span()==2;
        return !fight.sealed(b.parent);
    }
    void travel(Room r,int x,int y){
        spawn(r,x,y);
        fight.cue(Lock);
        if(writable && !record())message("Could not save this checkpoint.");
    }
    bool gapSeen=false, completed=false, dashQueued=false;
    int safeY=523;
    float cameraX=0, cameraY=0, arenaView=0;
    int turns=0, pressure=0, miss=0;
    int required()const{return 4+hero.room-Stairs;}
    int target()const{return 18+(turns*37+int(hero.room)*23)%65;}
    int needle()const{return pressure*100/540;}
    bool aligned()const{return std::abs(needle()-target())<=7;}
    // Old campaigns that already descended retain their route.
    bool stairsOpen()const{return gapSeen || (visited&4);}
    bool atManual()const{return hero.room==Gallery && !fight.trained && hero.grounded &&
        hero.feet()==515 && std::abs(hero.x-265)<58;}
    static constexpr Rectangle bookBack{965,620,225,56};
    Screen bookFrom=Screen::Title;
    void book(){
        bookFrom=screen;
        open(Screen::Techniques);
    }
    bool lockCleared()const{return isDescent(hero.room) && fight.pipes>2*(hero.room-Stairs+1);}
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
        if(fight.smith)return "Ferrin, the Hollow Smith    /    E   Retreat";
        if(hero.room==Forge)return "Inspect the anvil on the last ledge.";
        if(auto c=cacheFor(hero.room)){
            if(guarded(*c))return "Defeat Tidejaw for steel or slip past.";
            if(!claimed(*c))return "Inspect the glowing seal on the last ledge.";
            if(hero.room==Canal)return "Use the sluice to return to the entrance.";
        }
        if(sideRoom(hero.room))return "Explore the passage. Both exits lead back.";
        if(hero.room==Court && fight.pipes>=2 && beside(revisit.x,revisit.y))return "E   Revisit the cleared descent.";
        if(hero.room==Court && beside(tower.x,tower.y))return "The Bell Tower stair is sealed.";
        if(hero.room==Gallery && !fight.trained)return "E   Read the manual at the brass stand.";
        if(atBell())return "Press E to claim the Chronobell.";
        if(hero.room==Court && !fight.cleared())return fight.bug.x<hero.x?"Defeat the Brass Crawler to your left.":"Defeat the Brass Crawler to your right.";
        if(hero.room==Court && !fight.lamp)return "Light the lamp under the steps.";
        if(hero.room==Gallery && fight.span()<2)return fight.sentry.hp?"Clear the Brass Crawler on the step.":"Sidestep steam. Strike the cooling Wisp.";
        if(completed && !restored()){
            if(hero.room==Gallery)return hero.x>=GapRight?"Dash left to find Ferrin.":"Left to the Courtyard for Ferrin.";
            if(hero.room==Court)return "Find Revisit stairs left of the lamp.";
            if(hero.room==Stairs)return "Go right to Boiler Walk for Ferrin.";
            if(hero.room==Boilers)return "Inspect the hammer marks below.";
        }
        if(isDescent(hero.room)){
            if(fight.sealed(hero.room)){
                constexpr const char* waves[]={"Crawler + Wisp","Razorclack","Kilnback","Razorclack + Wisp",
                    "Gloamspore","Crawler + Gloamspore","Razorclack + Gloamspore","Kilnback + Wisp"};
                return TextFormat("Wave %d / 2    %s",1+fight.pipes%2,waves[fight.pipes]);
            }
            return hero.room==Valve?"Turn the brass valve on the right.":"Follow the pipes to the right.";
        }
        if(completed && hero.room==Gallery && hero.x>=GapRight)return "E at the lift to replay Mira's message.";
        if(hero.hasCore){
            if(hero.room==Pump)return "Jump, then press Q in the air";
            if(hero.room==Gallery)return hero.x>=GapRight?"Press E at the lift when ready.":"Jump, then dash across to the lift.";
            return "Follow the lit steps to the Gallery.";
        }
        if(keeper.gunner && keeper.hp)return keeper.active?"Break the Ironspitter's two seals.":"Approach the Ironspitter.";
        if(keeper.active)return "Break the three pressure seals.";
        if(hero.room==Pump) return keeper.hp?"Approach the Bellows Keeper.":hero.x>2070?"Go left to the pressure core.":"E   Claim the pressure core.";
        if(hero.room==Gallery && !gapSeen) return "Follow the bridge to the right.";
        if(stairsOpen())return shortcut()?"Use the shortcut left of the lamp.":"Enter the Service Stairs left of the lamp.";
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
        if(completed)return disk.saveWorld({FileState::Valid,LandingX,451,Gallery,7,true,true,true,true,true,2,false,9,true,loadout(),bell,fight.trained,fight.descent,discoveries,voice.heard});
        bool atCheckpoint=hero.room==Court && fight.lamp && !gapSeen && !hero.hasCore;
        int x=atCheckpoint?LampX:safeX;
        int y=atCheckpoint?523:safeY;
        return disk.saveWorld({FileState::Valid,x,y,hero.room,visited,gapSeen,hero.hasCore,completed,fight.lamp,fight.cleared(),fight.span(),fight.second && !fight.cleared(),fight.pipes,!keeper.hp,loadout(),bell,fight.trained,fight.descent,discoveries,voice.heard,keeper.gunner && keeper.hp>0});
    }
    void spawn(Room room,int x,int y){
        // Room transfers retain earned energy and recharge timers only.
        fight.shards=fight.releaseRing=fight.shield=fight.mend=fight.stopped=fight.immune=fight.hurt=0;
        fight.freeze=fight.spark=fight.flash=0;
        fight.resetString();fight.hit=false;strikeQueued=false;
        fight.step=0;dodgeQueued=healQueued=false;
        fight.flying=Combat::None;fight.coreHit=false;fight.special=false;fight.arcs=fight.arcTicks=0;castQueued=false;
        fight.cycle=0;
        pressure=turns=miss=0;
        if(isDescent(room) && room>=Boilers && !fight.descent){
            fight.descent=true;fight.cue(Ignite);
            message("Boiler Walk   /   In air: S + J to plunge, hammer J to slam   /   T manual");
        }
        fight.smith=false;
        voice.stop();voice.roomTime=0;
        if(room==Pump && keeper.hp)voice.queue(Dialogue::Duty);
        hero.place(room,float(x),float(y));
        fight.attack=fight.guard=fight.counter=fight.queued=0;
        visited|=1<<region(room);
        discoveries|=discoveryBit(room);
        if(isDescent(room))fight.resetPair();
        if(room==Canal){
            fight.worker=Crawler{1700,-1,(discoveries&TidejawBit)?0:14};
            fight.spirit=0;fight.active=fight.jet=false;
        }
        safeX=x;safeY=y;
        dashQueued=jumpQueued=false;
        camera(true);
        objectiveTime=0;
    }
    bool claimed(const Cache& c)const{return discoveries&c.bit;}
    bool guarded(const Cache& c)const{return c.room==Canal && !(discoveries&TidejawBit);}
    void inspect(const Cache& c){
        if(guarded(c)){message("Defeat Tidejaw to unseal the steel.");return;}
        if(c.room==Chapel && discovered(Vault))voice.queue(Dialogue::Stamp,.32f);
        if(claimed(c)){
            if(c.room==Canal){
                auto door=sites[Canal][0];
                travel(Canal,int(door.x),int(door.y));
            }else message(c.note);
            return;
        }
        discoveries|=c.bit;
        if(!record()){
            discoveries&=~c.bit;
            message("Could not save. Press E to try again.");
            return;
        }
        fight.cue(Chime);
        message(std::string("+1 ")+c.site.label+"    /    "+c.note);
        toastTime=6;
    }
    // Persistent clears and unique claims are the ledger. No repeatable drops.
    int brassStock()const{
        return practice?0:2*(int(fight.cleared())+int(fight.span()==2)+std::min(4,fight.pipes/2))
            -(fight.reinforced?BladeBrass:0);
    }
    int steelStock()const{
        return practice?0:int(fight.pipes>=3)+int(claimed(*cacheFor(Canal)))-(fight.reinforced?BladeSteel:0);
    }
    bool restored()const{return !practice && (discoveries&SmithBit);}
    bool atForge()const{return hero.room==Forge && beside(anvil.x,anvil.y);}
    bool canForge()const{
        return atForge() && fight.ferrin && restored() && !fight.reinforced && brassStock()>=BladeBrass && steelStock()>=BladeSteel;
    }
    void reinforce(){
        if(!canForge())return;
        discoveries|=ReinforcedBit;
        if(!record()){
            discoveries&=~ReinforcedBit;
            forgeFailed=true;
            return;
        }
        fight.reinforced=true;
        inventory=false;
        fight.cue(Ignite);
        message("Reinforced Blade   /   Third cut now deals 3 damage");
    }
    void interact(){
        if(fight.smith){spawn(Forge,1390,425);message("Challenge withdrawn");return;}
        if(atForge() && !practice){inventory=true;forgeFailed=false;return;}
        if(sideRoom(hero.room)){
            auto c=cacheFor(hero.room);
            if(c && beside(c->site.x,c->site.y)){inspect(*c);return;}
            if(nearby()>=0){
                const auto& b=entrance(hero.room);
                travel(b.parent,b.x,b.y);
            }
            return;
        }
        for(const auto& b:branches)if(hero.room==b.parent && beside(b.x,b.y)){
            if(!branchReady(b)){message(objective());return;}
            auto door=sites[b.room][0];
            travel(b.room,int(door.x),int(door.y));
            return;
        }
        if(hero.room==Court && beside(tower.x,tower.y)){
            discoveries|=TowerBit;
            message("Seven brass seals. The Bell Tower stair is locked.");
            if(writable && !record())message("Could not save the tower discovery.");
            return;
        }
        if(hero.room==Court && fight.pipes>=2 && beside(revisit.x,revisit.y)){
            travel(Stairs,160,307);return;
        }
        if(atManual()){
            fight.trained=true;
            fight.cue(Chime);
            if(writable && !record())message("Training learned. Could not save.");
            book();
            return;
        }
        if(atBell()){
            bell=discovery=true;voice.queue(Dialogue::Bell,.22f);
            toastTime=0;
            fight.cue(Chime);
            if(writable && !record())message("Chronobell found. Could not save.");
            return;
        }
        if(atBench()){
            if(fight.attack || fight.hurt || fight.guard || fight.counter || fight.freeze)return;
            fight.resetString();
            voice.queue(Dialogue::Weapon,.35f);
            ownsHammer=fight.hammer=true;fight.ferrin=false;discoveries&=~FerrinBit;
            fight.cue(Ignite);
            message("Thunderfall   /   J twice or hold and release   /   K lightning");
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
                if(!stairsOpen()){message("Stairs locked. Inspect the broken span in the Gallery.");return;}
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
        } else if(isDescent(hero.room)){
            if(fight.sealed(hero.room))return;
            if(lockCleared()){
                if(hero.room==Valve)travel(Pump,1350,387);
                else{
                    Room next=Room(hero.room+1);
                    travel(next,160,int(sites[next][0].y));
                }
                return;
            }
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
        if(!fight.stopped && isDescent(hero.room) && nearby()==1){
            pressure=(pressure+1)%540;
            if(miss)--miss;
        }
        int stage=fight.span();
        bool first=!fight.second;
        bool wasAlive=!fight.cleared();
        fight.viewX=cameraX;fight.viewHalf=640/zoom;
        if(!hero.grounded)hardLanding=hero.vy < -520;
        fight.update(hero,input.move,jumpQueued,dashQueued,input.held,strikeQueued,input.guard,castQueued,dodgeQueued,healQueued,input.holdingStrike,input.down);
        if(hero.room==Gallery && !fight.trained && hero.x>302){
            hero.x=302;hero.vx=0;
        }
        fight.chain(hero,keeper.active?keeper.center:0);
        if(fight.smith && !fight.worker.hp){
            fight.smith=false;discoveries|=SmithBit;
            fight.cue(Ignite);fight.life=MaxLife;
            message("Ferrin joins you   /   +1 Ancient Bell Core   /   Press 3 to forge");
            toastTime=6;
            if(!record())message("Ferrin unlocked. Save failed. Return through the arch to retry.");
        }
        if(hero.room==Canal && !fight.worker.hp && !(discoveries&TidejawBit)){
            discoveries|=TidejawBit;
            message("Tidejaw defeated");
            if(writable && !record())message("Could not save Tidejaw defeat.");
        }
        bool alive=keeper.hp>0;
        bool engaged=keeper.active, secondBoss=keeper.gunner;
        keeper.update(hero,fight);
        if(!engaged && keeper.active)toastTime=0;
        if(!secondBoss && keeper.gunner){
            safeX=1450;safeY=387;
            fight.stopped=0;
            recharge=0;
            message("Keeper down    /    Ironspitter incoming");
            if(writable && !record())message("Could not save the second boss checkpoint.");
        }
        if(alive && !keeper.hp){
            voice.queue(Dialogue::Rest,.4f);
            safeX=int(hero.x);safeY=387;
            message("Chamber clear    /    E to claim the core");
            if(writable && !record())message("Could not save guardian defeat.");
        }
        dodgeQueued=healQueued=castQueued=strikeQueued=false;
        if(fight.fallen>=154){
            if(practice){bool second=keeper.gunner;enterWorld(false,true);if(second)keeper.summon();return;}
            bool courtClear=fight.cleared();
            bool lit=fight.lamp;
            if(keeper.hp)keeper.retry();
            int pipes=fight.pipes;
            bool equipped=fight.hammer, learned=fight.trained, descent=fight.descent;
            fight=Combat{};recharge=0;fight.reinforced=(discoveries&ReinforcedBit)!=0;
            fight.ferrin=(discoveries&FerrinBit)!=0;
            fight.hammer=equipped;fight.trained=learned;fight.descent=descent;
            fight.pipes=pipes;
            fight.lamp=lit;
            fight.restoreSpan(stage);
            if(!first && !courtClear)fight.nextCrawler();
            if(courtClear){fight.bug.hp=0;fight.bug.action=Action::Broken;}
            spawn(Court,lit?LampX:GateX,523);
            if(!fight.ferrin){voice.chatter=0;voice.react(Dialogue::Retry);}
            message(lit?"Restored at the Courtyard lamp":"Restored at the gate");
        }
        if(fight.fallen){jumpQueued=dashQueued=false;return;}
        if(fight.sealed(hero.room) && !fight.worker.hp && !fight.spirit){
            ++fight.pipes;
            fight.resetPair();
            fight.delay=150;
            fight.life=std::min(MaxLife,fight.life+2);
            safeX=510;safeY=451;
            message(fight.pipes%2?"First wave clear   /   Reinforcements incoming":"Passage clear   /   Follow the pipes");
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
            if(!hero.hasCore)message("Bridge out    /    Service Stairs unlocked in the Courtyard");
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
        inventory=false;forgeFailed=false;
        screen=target;
        selected=index;
        if (target==Screen::Title) {
            save=disk.readCheckpoint();
            if (index==0 && save.state!=FileState::Valid) selected=1;
        }
    }

    int count() const {
        switch(screen){
            case Screen::Title:return 5;
            case Screen::Pause:return 4;
            case Screen::Settings:return 6;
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
        voice=Dialogue{};
        hero=Runner{};
        Checkpoint data=resume?save:Checkpoint{};
        if(practice)data={FileState::Valid,1450,387,Pump,7,true,false,false,true,true};
        fight=Combat{};
        fight.descent=practice || data.knowsDive();
        fight.trained=practice || data.knowsBlade();
        discovery=false;recharge=0;bell=practice || data.chronobell;
        ownsHammer=practice || data.weapons!=0;
        fight.hammer=practice?keepHammer:data.weapons==2;
        keeper=Keeper{};
        if(data.defeated || data.core)keeper.hp=0;
        else if(data.gunner)keeper.summon();
        fight.pipes=data.core || data.room==Pump?9:data.pipes;
        fight.lamp=data.lit;
        if(data.firstDown)fight.nextCrawler();
        fight.restoreSpan(data.gap || data.lift ? 2:data.span);
        if(data.cleared){fight.bug.hp=0;fight.bug.action=Action::Broken;}
        visited=data.visited;discoveries=data.discoveries;
        voice.heard=data.spoken;
        if(resume)voice.heard|=1<<Dialogue::Market;
        fight.reinforced=(discoveries&ReinforcedBit)!=0;
        fight.ferrin=(discoveries&FerrinBit)!=0;
        if(fight.ferrin)fight.hammer=true;
        hero.hasCore=data.core;
        gapSeen=data.gap;
        completed=data.lift;
        zoom=1.35f;
        if(completed)spawn(Gallery,LandingX,451);
        else spawn(data.room,data.x,data.y);
        worldTime=4;
        if(!resume && !practice)voice.queue(Dialogue::Market,.15f);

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
                else if(selected==3)book();
                else quit=true;
                break;
            case Screen::Replace:
                if (selected==0) open(Screen::Title,1);
                else startIntro();
                break;
            case Screen::Settings:
                if(selected==5) {open(previous,previous==Screen::Title?2:1);break;}
                if(selected==0) options.fullscreen=!options.fullscreen;
                if(selected==1) options.reduced=!options.reduced;
                if(selected>=2){
                    int& level=selected==2?options.voice:selected==3?options.music:options.effects;
                    level=(level+1)%11;
                }
                if (!disk.writeSettings(options)) message("Could not save settings.");
                break;
            case Screen::Pause:
                if(selected==0) open(Screen::Play);
                else if(selected==1){previous=screen; open(Screen::Settings);}
                else if(selected==2)book();
                else leaveWorld();
                break;
            case Screen::Techniques:case Screen::Lift:case Screen::Finale:case Screen::Map:case Screen::Intro:case Screen::Letter:case Screen::Play:break;
        }
    }
    void step(Input input, float dt) {
        if(screen==Screen::Title || (screen==Screen::Play && practice)){
            bool click=screen==Screen::Title && input.click;
            bool second=input.gunnerPractice || (click && CheckCollisionPointRec(input.cursor,gunnerButton));
            if(second || input.boss || (click && CheckCollisionPointRec(input.cursor,bossButton))){
                enterWorld(false,true);
                if(second)keeper.summon();
                return;
            }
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
        if(inventory){
            if(input.back || input.letter || input.materials || input.interact)inventory=false;
            else if(screen==Screen::Play && input.enter){
                if(atForge() && !restored() && !practice){
                    inventory=false;
                    spawn(Forge,1300,425);
                    fight.smith=fight.active=true;
                    fight.pattern=fight.spirit=0;
                    fight.worker=Crawler{1610,-1,Combat::SmithLife};
                    fight.worker.start(Action::Tracking,0);
                    fight.cue(Lock);toastTime=0;
                }else reinforce();
            }
            return;
        }
        if(screen==Screen::Play && discovery){
            if(input.interact || input.enter || input.back || input.click || input.stopTime)discovery=false;
            if(!input.stopTime)return;
        }
        if(screen==Screen::Techniques){
            if(!options.reduced)clock+=std::clamp(dt,0.f,.08f);
            if(input.back || input.enter || input.techniques || input.interact ||
               (input.click && CheckCollisionPointRec(input.cursor,bookBack)))
                open(bookFrom,bookFrom==Screen::Title?3:bookFrom==Screen::Pause?2:0);
            return;
        }
        if(input.techniques && (screen==Screen::Play || screen==Screen::Pause || screen==Screen::Title)){
            book();return;
        }
        if(screen==Screen::Map){
            if(!practice && (input.materials || (input.click && CheckCollisionPointRec(input.cursor,materialsButton)))){
                inventory=true;forgeFailed=false;return;
            }
            if(input.back || input.letter) open(Screen::Play);
            else if(input.read || input.enter || (input.click && CheckCollisionPointRec(input.cursor,{855,642,250,60})))open(Screen::Letter);
            else if(input.click && CheckCollisionPointRec(input.cursor,{1105,642,150,60}))open(Screen::Play);
            else if(input.adjust || (input.click && CheckCollisionPointRec(input.cursor,mapToggle)))district=!district;
            else if(district){
                if(input.click){
                    for(int i=0;i<RoomCount;i++)if(CheckCollisionPointRec(input.cursor,districtBox(i)))districtIndex=i;
                }else districtIndex=(districtIndex+RoomCount+input.nav)%RoomCount;
            }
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
                case Screen::Techniques:case Screen::Lift:case Screen::Finale:case Screen::Map:case Screen::Intro:case Screen::Letter:case Screen::Title:break;
                case Screen::Replace:open(Screen::Title,1);break;
                case Screen::Settings:open(previous,previous==Screen::Title?2:1);break;
                case Screen::Pause:open(Screen::Play);break;
                case Screen::Play:open(Screen::Pause);break;
            }
            return;
        }
        if(screen==Screen::Play){
            if(input.letter){
                mapRow=region(hero.room)==Court?1:region(hero.room)==Gallery?0:2;
                district=sideRoom(hero.room) || isDescent(hero.room);
                for(int i=0;i<RoomCount;i++)if(districtRooms[i]==hero.room)districtIndex=i;
                open(Screen::Map);return;
            }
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
        if(screen==Screen::Settings && input.adjust && selected>=2 && selected<=4){
            int& level=selected==2?options.voice:selected==3?options.music:options.effects;
            level=std::clamp(level+input.volumeStep,0,10);
            if(!disk.writeSettings(options))message("Could not save settings.");
            return;
        }
        if ((input.click && hovered>=0) || input.enter ||
            (input.adjust && screen==Screen::Settings && selected<2)) activate();
    }
};
} // namespace chapter

