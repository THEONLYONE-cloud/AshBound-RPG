// Short mechanical and contact sounds synthesized locally from noise and damped impacts.
#pragma once
#include <vector>
#include <random>
namespace chapter {
struct Effects {
    static constexpr int rate=24000;
    Sound sound[Count]{};
    bool initialized=false, playing=false, suspended=false;
    Music battle{};
    float level=0;
    static_assert(Count<=32);
    static std::vector<short> samples(int id){
        std::vector<short> pcm(id==Chime?rate*2:rate/2);
        std::mt19937 random(503+id);
        float smoothed=0;
        for(int i=0;i<int(pcm.size());i++){
            float t=float(i)/rate;
            float noise=float(random()%20001)/10000-1;
            smoothed+=.26f*(noise-smoothed);
            float v=0;
            switch(id){
            case Leap: case Land: case Slip: case Air: case Heavy: case Crescent:{
                float pitch=id==Heavy?85:id==Crescent?430:id==Leap?235:135;
                float gain=id==Land?.28f:id==Leap?.18f:id==Air?.81f:.65f;
                float rise=id==Land?0.f:id==Heavy?-72.f:340.f;
                v=gain*(smoothed+.36f*sinf(2*PI*t*(pitch+rise*t)))*std::min(1.f,t*55)*expf((id==Land?-28:-10)*t);
                if(id==Crescent)v+=.21f*sinf(2*PI*1330*t)*expf(-7*t);
                break;
            }
            case Vent: case Thunder: case Crack: case Slam: case Crush:{
                float low=id==Crush?125:id==Slam?82:65;
                v=.59f*sinf(2*PI*(low*t+.72f*(1-expf(-38*t))))*expf(-10*t);
                if(id==Vent)v=.92f*smoothed*expf(-4*t);
                else if(id==Crush)v+=(noise*.48f+.3f*sinf(2*PI*769*t))*expf(-17*t);
                else if(id==Slam)v+=smoothed*.85f*expf(-7*t);
                else v+=noise*(.35f+.5f*std::max(0.f,cosf((id==Crack?174:92)*t)))*expf((id==Crack?-19:-7)*t);
                break;
            }
            case Ward: case Shatter: case Halt: case ReleaseBell: case Mend:{
                float tone=id==Ward?655:id==Mend?522:id==Shatter?1450:id==Halt?880:440;
                float shift=id==Halt?-650:id==ReleaseBell?530:0;
                v=(.31f*sinf(2*PI*t*(tone+t*shift))+.16f*sinf(2*PI*t*tone*2.012f))*expf(-6*t);
                if(id==Shatter)v+=noise*.57f*expf(-10*t);
                if(t>.11f)v+=.22f*sinf(2*PI*(t-.11f)*tone*(id==Mend?1.5f:1.2f))*expf(-9*(t-.11f));
                break;
            }
            case Chime:
                v=(.44f*sinf(2*PI*587*t)+.24f*sinf(2*PI*1201*t)+.16f*sinf(2*PI*1724*t))*expf(-3.1f*t);
                break;
            case Swing: case Rush:
                v=smoothed*std::exp(-std::pow((t-.09f)/.055f,2.f))*(id==Swing?.72f:1.16f);
                break;
            case Impact: case Hurt: case Break:
                v=(.62f*smoothed+.45f*sinf(2*PI*(id==Hurt?74:132)*t))*expf(-18*t);
                if(id==Break)v+=noise*.45f*expf(-9*t);
                break;
            case Lock:case Blocked:case Parry:case Ignite:
                float f=id==Parry?1294:id==Ignite?822:id==Lock?438:298;
                v=noise*.37f*expf(-85*t)+(.22f*sinf(2*PI*f*t)+.15f*sinf(2*PI*2.39f*f*t))*expf((id==Parry||id==Ignite?-9:-32)*t);
                if(id==Lock && t>.12f)v+=.45f*noise*expf(-82*(t-.12f));
                break;
            }
            v*=std::min(1.f,(pcm.size()-i)/480.f);
            pcm[i]=short(std::clamp(v,-1.f,1.f)*22500);
        }
        return pcm;
    }
    void sync(Game& game){
        unsigned bits=game.fight.sounds;
        game.fight.sounds=0;
        bool boss=game.keeper.active && !game.fight.fallen && game.hero.room==Pump &&
            (game.screen==Screen::Play || game.screen==Screen::Map || game.screen==Screen::Pause);
        bool quiet=game.muted || game.screen==Screen::Pause || game.screen==Screen::Map;
        if(!initialized && (quiet || (!bits && !boss)))return;
        if(!initialized){
            initialized=true;
            if(!IsAudioDeviceReady())InitAudioDevice();
            if(!IsAudioDeviceReady())return;
            for(int i=0;i<Count;i++){
                auto pcm=samples(i);
                Wave w{(unsigned)pcm.size(),rate,16,1,pcm.data()};
                sound[i]=LoadSoundFromWave(w);
            }
        }
        if(!IsAudioDeviceReady())return;
        if(boss && !quiet && !playing){
            if(!battle.ctxData){
                int size=0;
                auto data=resource(111,&size);
                if(data)battle=LoadMusicStreamFromMemory(".wav",data,size);
            }
            if(IsMusicValid(battle)){
                battle.looping=true;
                SetMusicVolume(battle,level=0);
                PlayMusicStream(battle);
                playing=true;
            }
        }
        if(playing){
            if(!boss){StopMusicStream(battle);playing=suspended=false;}
            else if(quiet){
                if(!suspended)PauseMusicStream(battle);
                suspended=true;
            }else{
                if(suspended)ResumeMusicStream(battle);
                suspended=false;
                float target=game.fight.stopped?.06f:game.keeper.time<170?.21f:.36f;
                level+=(target-level)*std::min(1.f,GetFrameTime()*7);
                SetMusicVolume(battle,level);
                UpdateMusicStream(battle);
            }
        }
        // Reserve the foreground for warnings and damage even during chained hits.
        int voices=0;
        for(int i:{Lock,Vent,Slam,Rush,Hurt,Parry,Shatter,Break,Crush,Impact,Blocked,
                   Halt,ReleaseBell,Chime,Ward,Mend,Thunder,Crack,Crescent,Ignite,Air,Slip,Heavy,Swing,Leap,Land}){
            if(!IsSoundValid(sound[i]))continue;
            bool start=bits&(1u<<i);
            if(!start && !IsSoundPlaying(sound[i]))continue;
            if(quiet || ++voices>5){StopSound(sound[i]);continue;}
            if(start){
                SetSoundVolume(sound[i],i==Lock?.95f:.68f);
                PlaySound(sound[i]);
            }
        }
    }
    ~Effects(){
        if(battle.ctxData)UnloadMusicStream(battle);
        for(auto s:sound)if(IsSoundValid(s))UnloadSound(s);
    }
};
}
