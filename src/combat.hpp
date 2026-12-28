#pragma once
#include "courtyard.hpp"

namespace chapter {
constexpr int LampX=810, GateX=280, MaxLife=5, Armor=4;
enum class Action { Waiting, Tracking, Locked, Charging, Turning, Stunned, Broken };
enum Cue { Swing, Impact, Lock, Rush, Parry, Blocked, Hurt, Break, Ignite, Chime,
    Heavy, Crush, Thunder, Crack, Crescent, Mend, Shatter, Ward, Slip, Air, Leap, Land,
    Halt, ReleaseBell, Vent, Slam, Backhand, Thrust, HammerDrop, DiveHit, ChargeReady, Gunshot, Count };

struct Crawler {
    float x=563;
    int direction=-1, hp=Armor, remaining=0;
    Action action=Action::Waiting;
    bool riposte=false;
    int resist=0;
    bool braced()const{return action==Action::Turning && remaining<=55;}
    void recoil(int power,int directionOfHit,float lo,float hi){
        // Committed warnings, parries and active charges keep their original timing.
        if(resist || action==Action::Locked || action==Action::Charging ||
           action==Action::Stunned || action==Action::Broken)return;
        if(braced() && power<2)return;
        int duration=power>=3?48:power==2?30:9;
        if(action==Action::Turning)duration=std::max(remaining,duration);
        start(Action::Stunned,duration);
        resist=duration+(power>=2?115:48);
        x=std::clamp(x+directionOfHit*(power>=3?32.f:power==2?19.f:5.f),lo,hi);
    }
    static constexpr int SoloLock=96, PairLock=120;
    void start(Action next,int ticks) { action=next; remaining=ticks; }
};

struct Combat {
    int stopped=0, shards=0, releaseRing=0;
    bool hammer=false, special=false;
    int ember=0, lightning=0, arcTicks=0, arcs=0;
    Vector2 bolts[3]{};
    int cooldown()const{return hammer?lightning:ember;}
    bool casting()const{return hammer && special && attack;}
    static constexpr int GalleryArmor=7, GalleryWisp=4;
    bool ferrin=false, trained=false, aerial=false, reinforced=false;
    int combo=0, window=0, stringEnergy=0;
    unsigned stringId=0;
    static constexpr int FullCharge=84;
    int charge=0,recovery=0;
    bool charged=false, descent=false, dive=false;
    int chainLimit()const{return hammer?2:3;}
    void resetString(){
        combo=window=stringEnergy=charge=recovery=0;
        aerial=charged=dive=false;
    }
    int damage()const{
        if(dive)return 3;
        if(charged)return 5;
        if(hammer && combo==2)return 3;
        if(reinforced && combo==3 && !hammer && !special && !aerial)return 3;
        return hammer || special || aerial || combo==3?2:1;
    }
    void zap(Vector2 from,Vector2 to){
        if(arcs>=2)return;
        if(!arcs)bolts[0]=from;
        bolts[++arcs]=to;
        arcTicks=30;cue(Crack);
    }
    // Head offsets for the eight Thunderfall swing frames in Baker.cs.
    Vector2 hammerHead(const Runner& h)const{
        constexpr Vector2 head[]={{-31,-51},{-37,-59},{-20,-72},{22,-74},{49,-43},{48,-16},{42,-19},{37,-27}};
        if(ferrin)return attack>40?Vector2{h.x-wind*15,h.feet()-71}:Vector2{h.x+wind*40,h.feet()-30};
        auto p=head[swingFrame()];
        return {h.x+wind*p.x,h.feet()+p.y};
    }
    enum Target {None,Free,Shell,Wisp,KeeperCore};
    Target flying=None;
    Vector2 bolt{},origin{};
    int flight=0,dir=1;
    bool coreHit=false;
    void chain(const Runner& h,float keeperX=0){
        coreHit=false;
        if(fallen){flying=None;return;}
        bool launch=casting() && attack==40 && !hit;
        if(!launch && !flying)return;
        bool canal=h.room==Canal, pair=isDescent(h.room)||canal||smith, gallery=h.room==Gallery;
        auto& foe=pair?worker:gallery?sentry:bug;
        int& orb=pair?spirit:wisp;
        float floor=smith?425.f:canal?430.f:gallery||pair?451.f:Ground;
        Vector2 body{foe.x,floor-23};
        float drop=wispDrop(pair);
        Vector2 air{pair?spiritX():575.f,304+116*drop};
        auto dist=[](Vector2 a,Vector2 b){return std::hypot(a.x-b.x,a.y-b.y);};
        if(pair && hasSpore() && !canal)air={SporeX,420};
        bool lane=smith || canal?active:pair?(active && !delay && sealed(h.room)):gallery || (h.room==Court && !arrival);
        bool shell=lane && foe.hp;
        bool wispHere=lane && orb && (pair || (gallery && !foe.hp));
        if(launch){
            hit=true;origin=bolt=hammerHead(h);dir=wind;flight=0;
            flying=Free;
            float range=720;
            auto aim=[&](Target id,Vector2 p){
                float d=dist({h.x,origin.y},p);
                if((p.x-h.x)*dir>=-16 && d<=range){range=d;flying=id;}
            };
            if(shell)aim(Shell,body);
            if(wispHere)aim(Wisp,air);
            if(keeperX)aim(KeeperCore,{keeperX,310});
            cue(Thunder);
            return;
        }
        if(++flight>60 || (flying==Shell && !shell) || (flying==Wisp && !wispHere) ||
           (flying==KeeperCore && !keeperX)){flying=None;return;}
        Vector2 goal=flying==Shell?body:flying==Wisp?air:flying==KeeperCore?Vector2{keeperX,310}:Vector2{bolt.x+24*dir,bolt.y};
        float distance=dist(bolt,goal);
        if(distance>12){
            bolt.x+=(goal.x-bolt.x)*12/distance;
            bolt.y+=(goal.y-bolt.y)*12/distance;
            if((gallery && span()<2 && bolt.x>=664) || (pair && sealed(h.room) && bolt.x>=1109) ||
               bolt.x<0 || bolt.x>extent(h.room))flying=None;
            return;
        }
        bool firstShell=flying==Shell;
        coreHit=flying==KeeperCore;
        flying=None;
        bolt=goal;
        zap(origin,goal);
        if(coreHit)return;
        earn();
        bool both=shell && wispHere && dist(body,air)<=440;
        if(both)zap(goal,firstShell?air:body);
        if(firstShell || both){
            foe.riposte=false;
            foe.hp=std::max(0,foe.hp-2);
            if(!foe.hp){
                foe.start(Action::Broken,0);
                if(!pair && !gallery && !second)nextCrawler();
            }
        }
        if(!firstShell || both){
            orb=std::max(0,orb-2);
            if(pair && orb && !hasSpore()){retreatHeight=drop;retreat=true;cycle=330;}
        }
        freeze=5;
    }
    int swingFrame()const{return (hammer?80-attack:48-attack)/(hammer?10:6);}
    int life=MaxLife;
    int energy=0,shield=0,rearm=0,step=0,stepWait=0,mend=0;
    void earn(int amount=10){
        if(combo && amount==10){
            if(stringEnergy>=20)return;
            stringEnergy+=amount;
        }
        energy=std::min(100,energy+amount);
    }
    bool takeHit(){
        if(fallen || immune || step || stopped)return false;
        immune=102;
        if(shield){
            shield=0;shards=33;cue(Shatter);
            return false;
        }
        resetString();hurt=31;attack=guard=queued=0;cue(Hurt);
        if(!--life)fallen=1;
        else if(!rearm){shield=720;cue(Ward);rearm=2400;}
        return true;
    }
    Crawler bug, sentry{475,-1,GalleryArmor};
    int wisp=GalleryWisp, cycle=0;
    float vent=575;
    bool cooling()const{return cycle>=160 && cycle<330;}
    int span()const{return sentry.hp?0:wisp?1:2;}
    void restoreSpan(int stage){
        if(stage){sentry.hp=0;sentry.action=Action::Broken;}
        if(stage==2)wisp=0;
    }
    Crawler worker{970};
    int pipes=0, spirit=3, delay=0;
    float retreatHeight=1;
    bool active=false, retreat=false;
    static constexpr int SmithLife=35;
    bool smith=false;
    int pattern=0;
    float smithSparkX()const{return worker.x+worker.direction*(62-worker.remaining)*7.f;}
    void duelSmith(Runner& h){
        auto& b=worker;
        h.x=std::clamp(h.x,1230.f,1698.f);
        float dx=h.x-b.x;
        if(!stopped){
            if(b.remaining)--b.remaining;
            if(b.action==Action::Tracking){
                b.direction=dx<0?-1:1;
                if(std::abs(dx)>(pattern==2?310:102))b.x+=b.direction*112*Tick;
                else{b.start(Action::Locked,pattern==1?145:110);cue(Lock);}
            }else if(!b.remaining){
                if(b.action==Action::Locked){
                    b.start(Action::Charging,pattern==2?62:22);
                    cue(pattern==1?Slam:pattern==2?Crack:Rush);
                }else if(b.action==Action::Charging)b.start(Action::Turning,196);
                else{pattern=(pattern+1)%3;b.start(Action::Tracking,0);}
            }
            if(b.action==Action::Charging && !step && !h.dashTicks && !immune){
                float ahead=dx*b.direction;
                bool danger=pattern==0?(ahead>=-12 && ahead<136 && h.feet()>369):
                    pattern==1?(std::abs(dx)<148 && h.feet()>395):
                    (std::abs(h.x-smithSparkX())<23 && h.feet()>391);
                if(danger){
                    if(pattern==0 && guard){
                        b.start(Action::Turning,210);
                        if(guard<=28){earn(20);cue(Parry);counter=24;}
                        else cue(Blocked);
                    }else if(takeHit() && fallen)return;
                }
            }
        }
        if(!casting() && !hit && inArc() && h.feet()>366 && reaches(-dx*wind)){
            hit=true;freeze=5;flash=16;earn();burst(b.x,false);
            b.hp=std::max(0,b.hp-damage());
            if(b.hp)impactSound();else cue(Break);
        }
    }
    bool sealed(Room r)const{return isDescent(r) && pipes<2*(r-Stairs+1);}
    enum Kind {CrawlerKind,Razorclack,Kilnback,Gloamspore,Tidejaw};
    Kind kind()const{
        constexpr Kind waves[]={CrawlerKind,Razorclack,Kilnback,Razorclack,Gloamspore,CrawlerKind,Razorclack,Kilnback};
        return waves[std::clamp(pipes,0,7)];
    }
    bool hasSpore()const{return pipes>=4 && pipes<=6;}
    static constexpr float SporeX=886;
    float viewX=0,viewHalf=640,sporeShot=0;
    int aim=-1;
    bool jet=false;
    int spiritLife()const{return hasSpore()?7:(pipes==0 || pipes==3 || pipes==7)?4:0;}
    bool committed()const{return worker.hp && (worker.action==Action::Locked || worker.action==Action::Charging);}
    void sporeAttack(Runner& h){
        if(!spirit)return;
        if(!stopped){
            bool visible=std::abs(viewX-SporeX)<viewHalf-36;
            if(cycle==0){
                if(visible && !committed()){
                    aim=h.x<SporeX?-1:1;cycle=1;cue(Lock);
                }
            }else if(cycle<120){
                if(!visible)cycle=0;
                else if(++cycle==120){sporeShot=SporeX;cue(Rush);}
                else if(cycle==45 || cycle==85)cue(Lock);
            }else if(cycle<190){
                sporeShot+=aim*7;
                ++cycle;
                if(std::abs(h.x-sporeShot)<19 && h.feet()>426 && !h.dashTicks && !step && !immune){
                    if(guard)cue(Blocked);else takeHit();
                    cycle=190;
                }
            }else if(++cycle>=420)cycle=0;
        }
        if(!fallen && !casting() && inArc() && !hit && h.feet()>397 && reaches((SporeX-h.x)*wind)){
            spirit=std::max(0,spirit-damage());hit=true;freeze=5;earn();burst(SporeX,false);
            if(spirit)impactSound();else cue(Break);
        }
    }
    float wispDrop(bool pair)const{
        float u=std::clamp(std::min((cycle-142)/18.f,(360-cycle)/30.f),0.f,1.f);
        return pair && retreat?u*retreatHeight:u;
    }
    float spiritX()const{
        if(hasSpore())return SporeX;
        float start=(pipes%2?615.f:888.f)+(pipes/2%2?60.f:0.f);
        float opposite=1510-start;
        bool flip=(spiritLife()-spirit)%2;
        float target=flip?opposite:start;
        float u=std::clamp((cycle-330)/145.f,0.f,1.f);
        return retreat?1510-target+(2*target-1510)*u*u*(3-2*u):target;
    }
    int workerLife()const{
        return kind()==Kilnback?18:kind()==Razorclack?10:kind()==Gloamspore?0:8;
    }
    void resetPair(){
        worker=Crawler{hasSpore()?667.f:pipes%2?960.f:750.f,-1,workerLife()};
        spirit=spiritLife();retreat=false;cycle=0;active=false;delay=0;
    }
    void steam(Runner& h,int& wisp,float wx){
        bool pair=isDescent(h.room);
        if(!wisp)return;
        if(!stopped){
        if(!pair && h.x<355){cycle=0;return;}
        // Finish a committed charge before choosing a new steam target.
        if(pair && !cycle && worker.hp &&
           (worker.action==Action::Locked || worker.action==Action::Charging))return;
        if(!cycle){vent=pair?std::clamp(h.x,458.f,1080.f):std::clamp(h.x,385.f,640.f);cue(Lock);}
        cycle=(cycle+1)%(pair?480:360);
        if(!cycle)retreat=false;
        if(cycle==102)cue(Rush);
        if(cycle>=102 && cycle<142 && std::abs(h.x-vent)<38 && !immune && !h.dashTicks){
            takeHit();
        }
        }
        if(!casting() && cooling() && inArc() && !hit && h.feet()>397 && reaches((wx-h.x)*wind)){
            hit=true;earn();freeze=5;burst(wx,true);
            if(pair){retreatHeight=1;retreat=true;cycle=330;}
            wisp=std::max(0,wisp-damage());
            if(wisp)impactSound();else cue(Break);
        }
    }
    bool lamp=false, second=false;
    int arrival=0;
    void nextCrawler(){
        second=true;
        bug=Crawler{1080};
        arrival=84;
    }
    int attack=0, wind=1, guard=0, counter=0, hurt=0, immune=0, fallen=0;
    int spark=0, flash=0, freeze=0, queued=0;
    float sparkX=0;
    bool hit=false, cool=false;
    unsigned sounds=0;
    void cue(Cue sound){ sounds|=1u<<sound; }
    void impactSound(){
        if(charged || dive)return; // These moves already sound at ground contact.
        cue(hammer && combo==2?HammerDrop:hammer || combo==3?Crush:Impact);
    }
    void burst(float x,bool blue){
        spark=29;
        sparkX=x;
        cool=blue;
    }
    int frame(const Runner& h) const {
        if(fallen)return 38+std::min(3,fallen/13);
        if(step)return 22;
        if(hurt)return hurt>14?36:37;
        if(attack){
            if(dive)return (hammer?64:72)+(attack==33?0:1+(32-attack)/5);
            if(hammer && (charged || combo==2))return 56+std::min(7,(80-attack)/10);
            if(combo==2)return 56+(48-attack)/6;
            if(combo==3)return 64+(48-attack)/6;
            if(aerial)return 24+std::min(7,(48-attack)/6);
            // Keep gameplay on the original ticks. The hammer launches from pose 28 at tick 40.
            constexpr int poses[]={24,50,25,51,26,52,27,53,28,54,29,30,55,31};
            int elapsed=(hammer?80:48)-attack;
            int anticipation=hammer?40:18, recovery=hammer?20:12;
            int firstContact=hammer?8:6;
            if(elapsed<anticipation)return poses[elapsed*firstContact/anticipation];
            if(attack<=recovery)return poses[11+(recovery-attack)*3/recovery];
            return poses[firstContact+(elapsed-anticipation)*(11-firstContact)/(hammer?20:18)];
        }
        if(counter)return counter>12?34:35;
        if(guard)return guard<10?32:33;
        return h.pose();
    }
    bool reaches(float forward)const{
        if(dive)return std::abs(forward)<=(hammer?94:58);
        if(charged)return forward>=-45 && forward<=114;
        return forward>=-16 && forward<=86;
    }
    bool inArc()const {return dive?(attack>=23 && attack<=32):hammer ? attack<=40 && attack>20 : attack<=30 && attack>12;}
    bool cleared()const {return bug.hp==0;}
    bool atLamp(const Runner& h)const {
        return h.room==Court && h.grounded && h.feet()==Ground && std::abs(h.x-LampX)<54;
    }
    void update(Runner& h,int move,bool jump,bool dash,bool held,bool strike,bool defend,bool cast=false,bool dodge=false,bool heal=false,bool holdingStrike=false,bool down=false){
        if(fallen){++fallen;return;}
        for(int* timer:{&shield,&rearm,&shards,&releaseRing,&stepWait,&mend})if(*timer)--*timer;
        if(step && !freeze)--step;
        bool ready=!freeze && !hurt && !attack && !step && !h.dashTicks && !counter;
        if(ready && dodge && !stepWait && h.grounded){
            resetString();step=18;stepWait=240;guard=queued=0;
            if(move)h.facing=move;
            cue(Slip);
        }else if(ready && heal && life<MaxLife && energy>=50){
            life=std::min(MaxLife,life+2);
            resetString();energy-=50;mend=85;cue(Mend);
        }
        if(step)strike=cast=defend=jump=dash=false;
        if(arcTicks && !--arcTicks)arcs=0;
        if(ember)--ember;
        if(lightning)--lightning;
        bool plunge=descent && !h.grounded && (hammer || down) && strike && !attack &&
                    !hurt && !freeze && !h.dashTicks && !cast;
        if(plunge){guard=0;defend=false;}
        bool start=cast && !cooldown() && !attack && !guard && !hurt && !freeze && !defend && !h.dashTicks;
        // Accept one follow-up from contact through recovery. Repeated clicks never stack.
        if((strike && !defend) || start)queued=(combo && combo<chainLimit() && attack<=(hammer?40:30))?std::max(12,attack):12;
        if(freeze){--freeze;return;}
        // Start winding immediately. A tap never has to wait for a hold threshold.
        bool holdPose=dive && attack==33;
        if(charge){
            if(holdingStrike){
                if(charge<FullCharge && ++charge==FullCharge)cue(ChargeReady);
                holdPose=attack==56;
            }else{
                charged=charge==FullCharge;
                charge=0;
                if(charged){combo=queued=0;recovery=24;}
            }
        }
        if(!attack && window && !--window)resetString();
        if(attack==1 && recovery){--recovery;holdPose=true;}
        if(attack==1 && combo>0 && combo<chainLimit())window=30;
        if(attack==1 && !window && !holdPose)resetString();
        if(attack && !holdPose)--attack;
        for(int* timer:{&counter,&hurt,&immune,&spark,&flash})
            if(*timer>0)--*timer;
        guard=defend && !attack && !hurt && !h.dashTicks ? std::min(guard+1,200):0;
        if(guard)queued=0;
        if(guard || h.dashTicks || (!attack && !h.grounded))resetString();
        if(queued && !attack && !guard && !hurt && !h.dashTicks){
            wind=move?move:h.facing;
            special=start;
            if((trained || hammer) && !special && h.grounded && !jump && !counter){
                if(!window)++stringId;
                combo=window?combo+1:1;
                window=0;
            }else{
                resetString();
                aerial=trained && !hammer && !special && (!h.grounded || jump);
            }
            if(start){if(hammer)lightning=1440;else ember=720;}
            if(hammer && combo==1 && holdingStrike)charge=1;
            dive=plunge;
            attack=dive?33:hammer?80:48;
            if(dive){h.vy=-805;h.buffer=0;cue(Heavy);}
            hit=false;
            queued=counter=0;
        }
        if(queued)--queued;
        if(!dive && attack==(hammer?44:32) && !casting()){
            if(special)cue(Crescent);
            else if(hammer)cue(Heavy);
            else cue(combo==2?Backhand:combo==3?Thrust:Swing);
        }
        if(charged && attack==40)cue(HammerDrop);
        bool ground=h.grounded, rushing=h.dashTicks!=0;
        h.update(hurt || (attack && h.grounded) || guard ? 0:move,
                 jump && !hurt && !dive,dash && !attack && !guard && !hurt,held,step);
        if(dive && attack==33 && h.grounded){
            attack=32;
            cue(hammer?HammerDrop:DiveHit);
        }
        if(!rushing && h.dashTicks){resetString();cue(Air);}
        else if(!ground && h.grounded)cue(Land);
        else if(ground && !h.grounded && jump)cue(Leap);
        if(attack)h.facing=wind;
        bool gallery=h.room==Gallery;
        if(gallery && span()<2 && h.x>648){h.x=648;h.vx=0;h.dashTicks=0;}
        if(gallery && !sentry.hp){steam(h,wisp,575);return;}
        if(smith){duelSmith(h);return;}
        bool canal=h.room==Canal;
        bool pair=isDescent(h.room)||canal;
        if(canal){
            if(!worker.hp || h.x<1424)return;
            active=true;
        }else if(pair){
            if(!sealed(h.room))return;
            if(h.x>1090){h.x=1090;h.vx=0;h.dashTicks=0;}
            if(delay){if(!stopped)--delay;return;}
            if(h.x<455 && !active)return;
            active=true;
            if(h.x<447){h.x=447;h.vx=std::max(0.f,h.vx);}
            if(hasSpore())sporeAttack(h);else steam(h,spirit,spiritX());
            if(fallen || !worker.hp)return;
        }else if(!gallery && (h.room!=Court || cleared()))return;
        if(!gallery && !pair && arrival){
            if(stopped)return;
            --arrival;
            if(!arrival)cue(Lock);
            return;
        }
        auto& bug=pair?worker:gallery?sentry:this->bug;
        Kind type=canal?Tidejaw:pair?kind():CrawlerKind;
        float floorY=canal?430.f:gallery || pair?451.f:Ground;
        float lo=canal?1460.f:pair?465.f:gallery?379.f:40.f, hi=canal?1760.f:pair?1080.f:gallery?519.f:extent(Court)-40;

        float dx=h.x-bug.x;
        float distance=std::abs(dx);
        bool onLane=h.feet()>floorY-54 && h.feet()<=floorY+5;
        if(!stopped){
        if(bug.resist)--bug.resist;
        if(bug.remaining>0)--bug.remaining;
        switch(bug.action){
        case Action::Waiting:
            if(gallery ? h.x>345 : (h.x>345 || distance<176))bug.start(Action::Tracking,0);
            break;
        case Action::Tracking:{
            bug.direction=dx<0?-1:1;
            float reach=type==Kilnback?134.f:type==Razorclack?103.f:type==Tidejaw?(jet?350.f:148.f):166.f;
            if(distance>reach)bug.x+=bug.direction*92*Tick;
            else if(onLane && (!pair || !spirit || (hasSpore()?cycle>=190:cycle>=145 && cycle<265))){
                bug.start(Action::Locked,type==Kilnback?144:type==Razorclack?88:pair?Crawler::PairLock:Crawler::SoloLock);
                cue(Lock);
            }
            break;
        }case Action::Locked:
            if(!bug.remaining){bug.start(Action::Charging,type==Razorclack?66:type==CrawlerKind?80:22);cue(type==Kilnback?Slam:Rush);}
            break;
        case Action::Charging:
            if(type!=CrawlerKind){
                if(type==Razorclack && bug.remaining==12)cue(Swing);
                if(!bug.remaining){
                    if(canal)jet=!jet;
                    bug.start(Action::Turning,type==Kilnback?205:135);
                }
                break;
            }
            bug.x+=bug.direction*405*Tick;
            if(!bug.remaining || bug.x<lo+2 || bug.x>hi-2)
                bug.start(Action::Turning,128);
            break;
        case Action::Turning:case Action::Stunned:
            if(!bug.remaining){bug.riposte=false;bug.start(Action::Tracking,0);}
            break;
        case Action::Broken:break;
        }
        bug.x=std::clamp(bug.x,lo,hi);
        }
        float offset=bug.x-h.x;
        float front=-offset*bug.direction;
        bool contact=type==Kilnback?std::abs(offset)<151:
            type==Razorclack?front>=-10 && front<119 && (bug.remaining>54 || bug.remaining<=12):
            canal?front>=-10 && front<(jet?375:164):std::abs(offset)<42;
        if(!stopped && bug.action==Action::Charging && contact &&
           onLane && h.feet()>floorY-38 && !step && !immune && !h.dashTicks){
            if(type==Kilnback || (canal && jet)){
                takeHit();
                if(fallen)return;
            }else if(guard && guard<=28 && (type!=Razorclack || bug.remaining<=12)){
                bug.start(Action::Stunned,170);
                bug.riposte=true;
                bug.x=std::clamp(bug.x-17*bug.direction,lo,hi);
                counter=24;
                freeze=7;
                burst(bug.x+bug.direction*21,true);
                earn(20);cue(Parry);
            } else if(guard){
                if(type!=Razorclack || bug.remaining<=12)bug.start(Action::Turning,86);
                h.vx=bug.direction*350;
                burst(bug.x+bug.direction*21,false);
                cue(Blocked);
            } else {
                if(takeHit())h.vx=bug.direction*420;
                bug.start(Action::Turning,116);
                if(fallen)return;
            }
        }
        // One contact per swing, even during the impact freeze.
        if(!casting() && inArc() && !hit && onLane && reaches(offset*wind)){
            hit=true;
            if(type==Razorclack && bug.action==Action::Locked && front>0 && !stopped){
                if(!hammer && combo!=3 && !dive && !special){cue(Blocked);burst(bug.x,false);return;}
                bug.start(Action::Stunned,95);cue(Shatter);
            }
            earn();flash=16;
            freeze=5;
            burst(bug.x-wind*19,false);
            bool counterHit=bug.action==Action::Stunned && bug.riposte && !hammer && !special;
            bug.riposte=false;
            bug.hp=std::max(0,bug.hp-(counterHit?(trained?3:2):damage()));
            if(counterHit)cue(Parry);
            if(!bug.hp){
                cue(Break);
                bug.start(Action::Broken,0);
                if(!pair && !gallery && !second)nextCrawler();
            } else {
                if(!stopped && (pair || gallery || trained)){
                    int power=combo==3 || dive || charged || (hammer && combo==2)?3:hammer?2:1;
                    if(bug.braced() && !bug.resist && power>=2){cue(Shatter);burst(bug.x,true);}
                    bug.recoil(power,dive && offset<0?-1:wind,lo,hi);
                }
                impactSound();
                if(bug.action==Action::Waiting)bug.start(Action::Tracking,0);
            }
        }
    }
};
}
