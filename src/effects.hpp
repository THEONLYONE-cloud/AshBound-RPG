// Short mechanical and contact sounds synthesized locally from noise and damped impacts.
#pragma once
#include <vector>
#include <random>
namespace chapter {
struct Effects {
    static constexpr int rate=24000;
    Sound sound[Count]{},speech[Dialogue::Total]{};
    int speaking=-1;
    bool pausedVoice=false;
    void loadSpeech(int resourceId,int first,int end){
        int size=0;
        auto bytes=resource(resourceId,&size);
        if(!bytes)return;
        Wave wav=LoadWaveFromMemory(".wav",bytes,size);
        if(!wav.data)return;
        unsigned offset=0;
        for(int i=first;i<end;i++){
            Wave clip=wav;
            clip.frameCount=Dialogue::ms[i]*wav.sampleRate/1000;
            if(offset+clip.frameCount>wav.frameCount)break;
            clip.data=static_cast<unsigned char*>(wav.data)+offset*wav.channels*wav.sampleSize/8;
            speech[i]=LoadSoundFromWave(clip);
            offset+=clip.frameCount;
        }
        UnloadWave(wav);
    }
    void syncSpeech(const Game& g){
        int line=g.voice.current;
        bool start=line!=speaking;
        if(start && speaking>=0 && IsSoundValid(speech[speaking]))StopSound(speech[speaking]);
        speaking=line;
        if(line<0 || !IsSoundValid(speech[line])){pausedVoice=false;return;}
        auto clip=speech[line];
        SetSoundVolume(clip,g.muted?0.f:g.options.voice*.11f);
        if(start){PlaySound(clip);pausedVoice=false;}
        if(g.voicePaused() && !pausedVoice)PauseSound(clip);
        if(!g.voicePaused() && pausedVoice)ResumeSound(clip);
        pausedVoice=g.voicePaused();
    }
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
            case Gunshot:
                v=(noise*.86f+.48f*sinf(2*PI*t*(240-620*t)))*expf(-29*t)
                    +.22f*sinf(2*PI*960*t)*expf(-18*t);
                break;
            case Leap: case Land: case Slip: case Air: case Heavy: case Crescent:{
                float pitch=id==Heavy?85:id==Crescent?430:id==Leap?235:135;
                float gain=id==Land?.28f:id==Leap?.18f:id==Air?.81f:.65f;
                float rise=id==Land?0.f:id==Heavy?-72.f:340.f;
                v=gain*(smoothed+.36f*sinf(2*PI*t*(pitch+rise*t)))*std::min(1.f,t*55)*expf((id==Land?-28:-10)*t);
                if(id==Crescent)v+=.21f*sinf(2*PI*1330*t)*expf(-7*t);
                break;
            }
            case Backhand: case Thrust:{
                float u=(t-.055f)/.043f;
                float pitch=id==Backhand?375+1200*t:560-930*t;
                v=(.84f*smoothed+.12f*sinf(2*PI*pitch*t))*expf(-u*u);
                if(id==Thrust)v+=.24f*sinf(2*PI*142*t)*expf(-14*t);
                break;
            }
            case ChargeReady:
                v=(.21f*sinf(2*PI*760*t)+.14f*sinf(2*PI*1531*t)+smoothed*.14f)*expf(-8*t);
                break;
            case DiveHit: case HammerDrop:{
                float hz=id==DiveHit?147:64;
                v=.61f*sinf(2*PI*t*(hz+122*expf(-42*t)))*expf(-8*t)+.48f*noise*expf(-30*t);
                if(t>.052f)v+=smoothed*.61f*expf(-12*(t-.052f));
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
        game.updateVoice(std::min(.08f,GetFrameTime()),bits);
        bool panel=game.screen==Screen::Map || game.screen==Screen::Letter || game.screen==Screen::Pause ||
            (game.screen==Screen::Settings && game.previous==Screen::Pause) ||
            (game.screen==Screen::Techniques && game.bookFrom!=Screen::Title);
        bool boss=game.keeper.active && !game.fight.fallen && game.hero.room==Pump &&
            (game.screen==Screen::Play || panel);
        bool quiet=game.muted || panel || game.inventory;
        if(!initialized && game.voice.current<0 && (quiet || (!bits && !boss)))return;
        if(!initialized){
            initialized=true;
            if(!IsAudioDeviceReady())InitAudioDevice();
            if(!IsAudioDeviceReady())return;
            loadSpeech(118,0,Dialogue::Slow);
            loadSpeech(119,Dialogue::Slow,Dialogue::Total);
            for(int i=0;i<Count;i++){
                auto pcm=samples(i);
                Wave w{(unsigned)pcm.size(),rate,16,1,pcm.data()};
                sound[i]=LoadSoundFromWave(w);
            }
        }
        if(!IsAudioDeviceReady())return;
        syncSpeech(game);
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
                auto& k=game.keeper;
                float target=k.gunner?.57f:.39f+.045f*(k.phase()-1);
                if(k.time<k.release())target*=.83f;
                if(game.fight.stopped)target=.10f;
                if(speaking>=0 && game.options.voice)target*=.58f;
                level+=(target-level)*std::min(1.f,GetFrameTime()*7);
                SetMusicVolume(battle,level*game.options.music*.1f);
                UpdateMusicStream(battle);
            }
        }
        // Reserve the foreground for warnings and damage even during chained hits.
        int voices=0;
        for(int i:{Lock,Vent,Slam,Gunshot,Rush,Hurt,Parry,Shatter,Break,HammerDrop,DiveHit,Crush,Impact,Blocked,
                   Halt,ReleaseBell,Chime,Ward,Mend,Thunder,Crack,Crescent,ChargeReady,Ignite,Air,Slip,Heavy,Backhand,Thrust,Swing,Leap,Land}){
            if(!IsSoundValid(sound[i]))continue;
            bool start=bits&(1u<<i);
            if(!start && !IsSoundPlaying(sound[i]))continue;
            if(quiet || ++voices>5){StopSound(sound[i]);continue;}
            if(start){
                SetSoundVolume(sound[i],game.options.effects*.1f*(i==Lock?.95f:.68f));
                PlaySound(sound[i]);
            }
        }
    }
    ~Effects(){
        if(battle.ctxData)UnloadMusicStream(battle);
        for(auto s:speech)if(IsSoundValid(s))UnloadSound(s);
        for(auto s:sound)if(IsSoundValid(s))UnloadSound(s);
    }
};
}
