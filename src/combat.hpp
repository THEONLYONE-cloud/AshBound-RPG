#pragma once
#include "courtyard.hpp"

namespace chapter {
constexpr int LampX=810, GateX=280, MaxLife=5, Armor=4;
enum class Action { Waiting, Tracking, Locked, Charging, Turning, Stunned, Broken };
enum Cue { Swing, Impact, Lock, Rush, Parry, Blocked, Hurt, Break, Ignite, Chime,
    Heavy, Crush, Thunder, Crack, Crescent, Mend, Shatter, Ward, Slip, Air, Leap, Land,
    Halt, ReleaseBell, Vent, Slam, Count };

struct Crawler {
    float x=563;
    int direction=-1, hp=Armor, remaining=0;
    Action action=Action::Waiting;
    bool riposte=false;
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
    int damage()const{return hammer || special?2:1;}
    void zap(Vector2 from,Vector2 to){
        if(arcs>=2)return;
        if(!arcs)bolts[0]=from;
        bolts[++arcs]=to;
        arcTicks=30;cue(Crack);
    }
    // Head offsets for the eight Thunderfall swing frames in Baker.cs.
    Vector2 hammerHead(const Runner& h)const{
        constexpr Vector2 head[]={{-31,-51},{-37,-59},{-20,-72},{22,-74},{49,-43},{48,-16},{42,-19},{37,-27}};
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
        bool pair=h.room>=Stairs, gallery=h.room==Gallery;
        auto& foe=pair?worker:gallery?sentry:bug;
        int& orb=pair?spirit:wisp;
        float floor=gallery||pair?451.f:Ground;
        Vector2 body{foe.x,floor-23};
        float drop=wispDrop(pair);
        Vector2 air{pair?spiritX():575.f,304+116*drop};
        auto dist=[](Vector2 a,Vector2 b){return std::hypot(a.x-b.x,a.y-b.y);};
        bool lane=pair?(active && !delay && sealed(h.room)):gallery || (h.room==Court && !arrival);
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
            if(pair && orb){retreatHeight=drop;retreat=true;cycle=330;}
        }
        freeze=5;
    }
    int swingFrame()const{return (hammer?80-attack:48-attack)/(hammer?10:6);}
    int life=MaxLife;
    int energy=0,shield=0,rearm=0,step=0,stepWait=0,mend=0;
    void earn(int amount=10){energy=std::min(100,energy+amount);}
    bool takeHit(){
        if(fallen || immune || step || stopped)return false;
        immune=102;
        if(shield){
            shield=0;shards=33;cue(Shatter);
            return false;
        }
        hurt=31;attack=guard=queued=0;cue(Hurt);
        if(!--life)fallen=1;
        else if(!rearm){shield=720;cue(Ward);rearm=2400;}
        return true;
    }
    Crawler bug, sentry{475};
    int wisp=3, cycle=0;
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
    bool sealed(Room r)const{return r>=Stairs && pipes<2*(r-Stairs+1);}
    int spiritLife()const{return 3+pipes/3;}
    float wispDrop(bool pair)const{
        float u=std::clamp(std::min((cycle-142)/18.f,(360-cycle)/30.f),0.f,1.f);
        return pair && retreat?u*retreatHeight:u;
    }
    float spiritX()const{
        float start=(pipes%2?615.f:888.f)+(pipes/2%2?60.f:0.f);
        float opposite=1510-start;
        bool flip=(spiritLife()-spirit)%2;
        float target=flip?opposite:start;
        float u=std::clamp((cycle-330)/145.f,0.f,1.f);
        return retreat?1510-target+(2*target-1510)*u*u*(3-2*u):target;
    }
    void resetPair(){
        worker=Crawler{pipes%2?960.f:750.f};
        spirit=spiritLife();retreat=false;cycle=0;active=false;delay=0;
    }
    void steam(Runner& h,int& wisp,float wx){
        bool pair=h.room>=Stairs;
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
        if(!casting() && cooling() && inArc() && !hit && h.feet()>397 && (wx-h.x)*wind>=-16 && (wx-h.x)*wind<=86){
            hit=true;earn();freeze=5;burst(wx,true);
            if(pair){retreatHeight=1;retreat=true;cycle=330;}
            wisp=std::max(0,wisp-damage());cue(wisp?(hammer?Crush:Impact):Break);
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
    void burst(float x,bool blue){
        spark=29;
        sparkX=x;
        cool=blue;
    }
    int frame(const Runner& h) const {
        if(fallen)return 38+std::min(3,fallen/13);
        if(step)return 22;
        if(hurt)return hurt>14?36:37;
        if(attack)return 24+swingFrame();
        if(counter)return counter>12?34:35;
        if(guard)return guard<10?32:33;
        return h.pose();
    }
    bool inArc()const {return hammer ? attack<=40 && attack>20 : attack<=30 && attack>12;}
    bool cleared()const {return bug.hp==0;}
    bool atLamp(const Runner& h)const {
        return h.room==Court && h.grounded && h.feet()==Ground && std::abs(h.x-LampX)<54;
    }
    void update(Runner& h,int move,bool jump,bool dash,bool held,bool strike,bool defend,bool cast=false,bool dodge=false,bool heal=false){
        if(fallen){++fallen;return;}
        for(int* timer:{&shield,&rearm,&shards,&releaseRing,&stepWait,&mend})if(*timer)--*timer;
        if(step && !freeze)--step;
        bool ready=!freeze && !hurt && !attack && !step && !h.dashTicks && !counter;
        if(ready && dodge && !stepWait && h.grounded){
            step=18;stepWait=240;guard=queued=0;
            if(move)h.facing=move;
            cue(Slip);
        }else if(ready && heal && life<MaxLife && energy>=50){
            life=std::min(MaxLife,life+2);
            energy-=50;mend=85;cue(Mend);
        }
        if(step)strike=cast=defend=jump=dash=false;
        if(arcTicks && !--arcTicks)arcs=0;
        if(ember)--ember;
        if(lightning)--lightning;
        bool start=cast && !cooldown() && !attack && !guard && !hurt && !freeze && !defend && !h.dashTicks;
        if(strike || start)queued=12;
        if(freeze){--freeze;return;}
        for(int* timer:{&counter,&hurt,&immune,&spark,&flash,&attack})
            if(*timer>0)--*timer;
        guard=defend && !attack && !hurt && !h.dashTicks ? std::min(guard+1,200):0;
        if(queued && !attack && !guard && !hurt && !h.dashTicks){
            wind=move?move:h.facing;
            special=start;
            if(start){if(hammer)lightning=1440;else ember=720;}
            attack=hammer?80:48;
            hit=false;
            queued=counter=0;
        }
        if(queued)--queued;
        if(attack==(hammer?44:32) && !casting())cue(special?Crescent:(hammer?Heavy:Swing));
        bool ground=h.grounded, rushing=h.dashTicks!=0;
        h.update(hurt || (attack && h.grounded) || guard ? 0:move,
                 jump && !hurt,dash && !attack && !guard && !hurt,held,step);
        if(!rushing && h.dashTicks)cue(Air);
        else if(!ground && h.grounded)cue(Land);
        else if(ground && !h.grounded && jump)cue(Leap);
        if(attack)h.facing=wind;
        bool gallery=h.room==Gallery;
        if(gallery && span()<2 && h.x>648){h.x=648;h.vx=0;h.dashTicks=0;}
        if(gallery && !sentry.hp){steam(h,wisp,575);return;}
        bool pair=h.room>=Stairs;
        if(pair){
            if(!sealed(h.room))return;
            if(h.x>1090){h.x=1090;h.vx=0;h.dashTicks=0;}
            if(delay){if(!stopped)--delay;return;}
            if(h.x<455 && !active)return;
            active=true;
            if(h.x<447){h.x=447;h.vx=std::max(0.f,h.vx);}
            steam(h,spirit,spiritX());
            if(fallen || !worker.hp)return;
        }else if(!gallery && (h.room!=Court || cleared()))return;
        if(!gallery && !pair && arrival){
            if(stopped)return;
            --arrival;
            if(!arrival)cue(Lock);
            return;
        }
        auto& bug=pair?worker:gallery?sentry:this->bug;
        float floorY=gallery || pair?451.f:Ground;
        float lo=pair?465.f:gallery?379.f:40.f, hi=pair?1080.f:gallery?519.f:Right-40;

        float dx=h.x-bug.x;
        float distance=std::abs(dx);
        bool onLane=h.feet()>floorY-54 && h.feet()<=floorY+5;
        if(!stopped){
        if(bug.remaining>0)--bug.remaining;
        switch(bug.action){
        case Action::Waiting:
            if(gallery ? h.x>345 : (h.x>345 || distance<176))bug.start(Action::Tracking,0);
            break;
        case Action::Tracking:
            bug.direction=dx<0?-1:1;
            if(distance>166)bug.x+=bug.direction*92*Tick;
            else if(onLane && (!pair || !spirit || (cycle>=145 && cycle<265))){
                bug.start(Action::Locked,pair?Crawler::PairLock:Crawler::SoloLock);
                cue(Lock);
            }
            break;
        case Action::Locked:
            if(!bug.remaining){bug.start(Action::Charging,80);cue(Rush);}
            break;
        case Action::Charging:
            bug.x+=bug.direction*405*Tick;
            if(!bug.remaining || bug.x<lo+2 || bug.x>hi-2)
                bug.start(Action::Turning,128);
            break;
        case Action::Turning:case Action::Stunned:
            if(!bug.remaining)bug.start(Action::Tracking,0);
            break;
        case Action::Broken:break;
        }
        bug.x=std::clamp(bug.x,lo,hi);
        }
        float offset=bug.x-h.x;
        if(!stopped && bug.action==Action::Charging && std::abs(offset)<42 &&
           onLane && h.feet()>floorY-38 && !step && !immune && !h.dashTicks){
            if(guard && guard<=28){
                bug.start(Action::Stunned,170);
                bug.riposte=true;
                bug.x=std::clamp(bug.x-17*bug.direction,lo,hi);
                counter=24;
                freeze=7;
                burst(bug.x+bug.direction*21,true);
                earn(20);cue(Parry);
            } else if(guard){
                bug.start(Action::Turning,86);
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
        if(!casting() && inArc() && !hit && onLane && offset*wind>=-16 && offset*wind<=86){
            hit=true;
            earn();flash=16;
            freeze=5;
            burst(bug.x-wind*19,false);
            bool counterHit=bug.action==Action::Stunned && bug.riposte && !hammer && !special;
            bug.riposte=false;
            bug.hp=std::max(0,bug.hp-(counterHit?2:damage()));
            if(counterHit)cue(Parry);
            if(!bug.hp){
                cue(Break);
                bug.start(Action::Broken,0);
                if(!pair && !gallery && !second)nextCrawler();
            } else {
                cue(hammer?Crush:Impact);
                if(bug.action==Action::Waiting)bug.start(Action::Tracking,0);
            }
        }
    }
};
}
