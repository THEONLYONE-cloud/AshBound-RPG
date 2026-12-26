#pragma once
#include "combat.hpp"

namespace chapter {
struct Keeper {
    static constexpr int Seal=9, Max=3*Seal, Attack=324, Recovery=330;
    int hp=Max, time=0, move=0, chain=0, light=0;
    bool active=false, steam=false, resolved=false, struck=false;
    static constexpr float Left=1380, RightEdge=2500, Reach=140;
    float target=0, center=2010, start=2010, goal=2010;
    int direction=1;
    float limit()const{return center-70;}
    float stride()const{return std::min(time/124.f,1.f);}
    int phase()const{return 1+(Max-hp)/Seal;}
    bool open()const{return time>=opening();}
    int opening()const{
        // Let the travelling pulse reach even the far end of the floor.
        return steam?Attack:std::max(Attack,165+int((goal-40-Left)/4.3f));
    }
    float wave()const{return goal-40-(time-155)*4.3f;}
    int width()const{return 55+phase()*9;}
#ifdef TEST_BUILD
    int mode=0, observations=0, history=0, odds=30, decisions=0, vents=0, hits=0, ticks=0;
    unsigned seed=731;
    void observe(bool jump){
        history=((history<<1)|int(jump))&255;
        observations=std::min(8,observations+1);
    }
    void attempt(){
        int jumps=0;
        for(int b=history;b;b>>=1)jumps+=b&1;
        odds=mode==2 && observations>=4 && jumps*4>=3*observations?55:30;
        seed=731;decisions=vents=hits=ticks=0;
    }
#endif
    void retry(){
#ifdef TEST_BUILD
        int n=observations,bits=history,m=mode;
#endif
        *this=Keeper{};
#ifdef TEST_BUILD
        observations=n;history=bits;mode=m;
#endif
    }
    void choose(float x){
        static constexpr bool sequence[]={false,true,false,false,true,false,false,true,false,false};
        steam=sequence[move%10];
#ifdef TEST_BUILD
        if(mode){
            seed=1664525u*seed+1013904223u;
            steam=(seed>>8)%100<unsigned(odds);
        }
        ++decisions;vents+=steam;
#endif
        ++move;
        start=center;
        if(center>=RightEdge+70)direction=-1;
        if(center<=1960)direction=1;
        goal=std::clamp(center+direction*205.f,1960.f,RightEdge+70);
        target=std::min(x,goal-70);
        time=0;resolved=false;struck=false;
    }
    void update(Runner& h,Combat& f){
        if(light && !f.stopped)--light;
        if(!hp || h.room!=Pump || f.fallen)return;
        if(!active){
            if(h.x<1480)return;
            if(f.stopped){h.x=1480;return;}
            active=true;f.cue(Lock);
#ifdef TEST_BUILD
            attempt();
#endif
            choose(h.x);
        }
#ifdef TEST_BUILD
        if(!f.stopped)++ticks;
#endif

        if(!f.freeze && !f.stopped)++time;
        float u=stride();
        center=start+(goal-start)*u*u*(3-2*u);
        h.x=std::clamp(h.x,Left,limit());
        if(f.freeze)return;
        if(!f.stopped && time==155)f.cue(steam?Vent:Slam);
        if(f.stopped && !open())return;
        if(!open()){
            bool contact=steam?time>=155 && time<233 && std::abs(h.x-target)<width():time>=155 && wave()<=h.x+19;
            if(contact && !resolved){
                resolved=true;
                bool jump=!steam && h.feet()<359;
#ifdef TEST_BUILD
                if(!steam)observe(jump);
#endif
                if(!jump && !steam && f.guard && f.guard<=28){
                    f.counter=24;f.freeze=6;f.burst(h.x,true);f.earn(20);f.cue(Parry);
                }else if(!jump && f.takeHit()){
#ifdef TEST_BUILD
                    ++hits;
#endif

                }
            }
            return;
        }
        if(!f.stopped && time==opening() && ++chain<phase()){f.cue(Lock);choose(h.x);return;}
        if(!f.stopped && time==opening())f.cue(Lock);
        bool melee=!f.hit && !f.casting() && f.inArc() && f.wind>0 && h.x>=center-Reach && h.feet()>329;
        if(!struck && (f.coreHit || melee)){
            struck=f.hit=true;f.earn();
            f.freeze=7;f.burst(center-50,false);
            hp=std::max(((hp-1)/Seal)*Seal,hp-((f.coreHit || f.special)?2:1));
            f.cue(hp%Seal?(f.hammer?Crush:Impact):Break);
            if(hp%Seal==0)f.life=MaxLife;
            if(!hp){active=false;return;}
        }
        if(!f.stopped && time>=opening()+Recovery){chain=0;f.cue(Lock);choose(h.x);}
    }
};
}
