#pragma once
#include "combat.hpp"

namespace chapter {
struct Keeper {
    static constexpr int Seal=12, Max=3*Seal, Attack=324, Recovery=330;
    static constexpr int OpeningCap=4;
    int openingDamage=0;
    unsigned acceptedString=0;
    int hp=Max, time=0, move=0, chain=0, light=0;
    enum Pattern { Ripple, Plume, Piston, Beam, Shot, Burst, Mortar, Saw };
    Pattern pattern=Ripple;
    static constexpr int GunSeal=8, GunMax=2*GunSeal;
    bool active=false, gunner=false, resolved=false, struck=false;
    int passed=0;
    int seal()const{return gunner?GunSeal:Seal;}
    int maximum()const{return gunner?GunMax:Max;}
    int release()const{return gunner?112+arrival():155;}
    bool aimed()const{return pattern==Plume || pattern==Piston || pattern==Mortar;}
    bool bullets()const{return pattern==Shot || pattern==Burst;}
    int shots()const{return pattern==Burst?3:1;}
    float speed()const{return bullets()?7.f:pattern==Saw?5.6f:4.3f;}
    int duration()const{return pattern==Plume?78:pattern==Beam?54:32;}
    void summon(){
        gunner=true;hp=GunMax;move=chain=passed=openingDamage=time=0;
        active=resolved=struck=false;direction=1;pattern=Shot;
    }
    static constexpr float Left=1380, RightEdge=2500, Reach=140;
    float target=0, center=2010, start=2010, goal=2010;
    int direction=1;
    float limit()const{return center-70;}
    int arrival()const{return gunner && move==1?96:0;}
    float stride()const{return std::clamp((time-arrival())/(gunner?78.f:124.f),0.f,1.f);}
    int phase()const{return 1+(maximum()-hp)/seal();}
    bool open()const{return time>=opening();}
    int opening()const{
        // Let the travelling pulse reach even the far end of the floor.
        int base=gunner?228+arrival():Attack;
        if(aimed() || pattern==Beam)return base;
        return std::max(base,release()+10+(shots()-1)*12+int((goal-40-Left)/speed()));
    }
    float wave()const{return goal-40-(time-release()-passed*12)*speed();}
    int width()const{return 55+phase()*9;}
#ifdef TEST_BUILD
    bool oneHit=false;
    int openings=0,connected=0,partial=0;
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
        bool second=gunner;
        *this=Keeper{};
        if(second)summon();
#ifdef TEST_BUILD
        observations=n;history=bits;mode=m;
#endif
    }
    void choose(float x){
        static constexpr Pattern first[]={Ripple,Plume,Piston,Beam,Plume,Ripple,Beam,Piston};
        static constexpr Pattern second[]={Shot,Mortar,Burst,Beam,Saw,Plume,Burst,Mortar};
        pattern=gunner?second[move%8]:first[move%8];
#ifdef TEST_BUILD
        if(mode){
            seed=1664525u*seed+1013904223u;
            pattern=(seed>>8)%100<unsigned(odds)?Plume:Ripple;
        }
        ++decisions;vents+=pattern==Plume;
#endif
        ++move;
        start=center;
        if(center>=RightEdge+70)direction=-1;
        if(center<=1960)direction=1;
        goal=std::clamp(center+direction*(gunner?310.f:205.f),1960.f,RightEdge+70);
        target=std::min(x,goal-70);
        time=passed=openingDamage=0;resolved=false;struck=false;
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
        if(!f.stopped && arrival() && time==arrival())f.cue(Lock);
        if(!f.stopped && time==release())f.cue(bullets()?Gunshot:pattern==Plume?Vent:pattern==Beam?Thunder:Slam);
        if(!f.stopped && pattern==Burst && (time==release()+12 || time==release()+24))f.cue(Gunshot);
        if(f.stopped && !open())return;
        if(!open()){
            int age=time-release();
            bool low=!aimed() && pattern!=Beam;
            bool contact=low?age>=passed*12 && wave()<=h.x+19:
                age>=0 && age<duration() && (aimed()?std::abs(h.x-target)<width():
                    h.feet()-Body<312 && h.feet()>294);
            if(contact && !resolved){
                resolved=++passed>=shots();
                bool jump=low && h.feet()<359;
#ifdef TEST_BUILD
                if(low)observe(jump);
#endif
                if(!jump && low && f.guard && f.guard<=28){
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
        if(!f.stopped && time==opening()){
            f.cue(Lock);
#ifdef TEST_BUILD
            ++openings;
#endif
        }
        // A gap in the string closes the core, even while the boss clock is frozen.
        if(openingDamage && (!f.combo || f.stringId!=acceptedString))struck=true;
        bool melee=!f.hit && !f.casting() && f.inArc() && f.wind>0 && h.x>=center-Reach && h.feet()>329;
        if(!struck && (f.coreHit || melee)){
#ifdef TEST_BUILD
            if(!openingDamage)++connected;
#endif
            acceptedString=f.stringId;
            f.hit=true;f.earn();
            f.freeze=7;f.burst(center-50,false);
            int remaining=1+(hp-1)%seal();
            int dealt=std::min({f.coreHit?2:f.damage(),OpeningCap-openingDamage,remaining});
            hp-=dealt;openingDamage+=dealt;
            struck=!f.combo || f.combo>=f.chainLimit() || openingDamage==OpeningCap || hp%seal()==0;
#ifdef TEST_BUILD
            if(oneHit)struck=true;
#endif
            if(hp%seal()==0)f.cue(Break);
            else if(f.coreHit)f.cue(Crack);
            else f.impactSound();
            if(hp%seal()==0)f.life=MaxLife;
            if(!hp){
                active=false;
                if(!gunner){
                    summon();
                    active=true;
                    choose(h.x);
                }
                return;
            }
        }
        if(!f.stopped && time>=opening()+Recovery){
#ifdef TEST_BUILD
            if(openingDamage && openingDamage<OpeningCap && hp%seal())++partial;
#endif
            chain=0;f.cue(Lock);choose(h.x);
        }
    }
};
}
