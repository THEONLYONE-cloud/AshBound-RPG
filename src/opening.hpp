// Included inside namespace chapter, after the shared text and scarf drawing helpers.
class IntroAudio {
    Music stream{};
    int clip=0;
    float last=-1;
    bool paused=false;
public:
#ifdef TEST_BUILD
    int activeClip()const{return last<0?0:clip;}
    bool looping()const{return stream.looping;}
    bool suspended()const{return paused;}
#endif
    void sync(const Game& game,bool focused){
        bool menu=game.screen==Screen::Title ||
            (game.screen==Screen::Settings && game.previous==Screen::Title) ||
            (game.screen==Screen::Techniques && game.bookFrom==Screen::Title);
        bool lift=game.screen==Screen::Lift;
        int wanted=menu?120:lift?109:game.screen==Screen::Intro?107:0;
        float position=menu?0.f:lift?game.liftTime:game.introTime;
        float volume=game.muted?0.f:menu?.05f*game.options.music:.075f*(lift?game.options.voice:game.options.music);
        if(clip!=wanted){
            if(last>=0 && stream.ctxData) StopMusicStream(stream);
            last=-1;
            paused=false;
        }
        if(!wanted)return;
        if(last<0){
            if(!IsAudioDeviceReady()) InitAudioDevice();
            if(!IsAudioDeviceReady()) return;
            if(clip!=wanted){
                if(stream.ctxData)UnloadMusicStream(stream);
                stream={};clip=wanted;
            }
            if(!stream.ctxData){
                int length=0;
                auto data=resource(clip,&length);
                stream=LoadMusicStreamFromMemory(".wav",data,length);
                if(!IsMusicValid(stream)) return;
                stream.looping=menu;
            }
            SetMusicVolume(stream,volume);
            PlayMusicStream(stream);
            last=0;
        }
        if(!focused){
            if(!paused) PauseMusicStream(stream);
            paused=true;
            return;
        }
        if(paused) ResumeMusicStream(stream);
        paused=false;
        if(position-last>.25f) SeekMusicStream(stream,position);
        SetMusicVolume(stream,volume);
        UpdateMusicStream(stream);
        last=position;
    }
    ~IntroAudio(){
        if(stream.ctxData) UnloadMusicStream(stream);
        if(IsAudioDeviceReady()) CloseAudioDevice();
    }
};

struct Opening {
    Texture2D city=readTexture(105), page=readTexture(106);
    Font handwriting=face("georgiai.ttf",64);
    // Extinguish warm lights in bands across the city, leaving the cool skyline.
    Shader blackout=LoadShaderFromMemory(nullptr,R"glsl(#version 330
        in vec2 fragTexCoord;
        out vec4 finalColor;
        uniform sampler2D texture0;
        uniform float progress;
        void main(){
            vec3 c=texture(texture0,fragTexCoord).rgb;
            vec2 cell=floor(fragTexCoord*vec2(21.,12.));
            float delay=.68*fragTexCoord.x+.13*fract(sin(dot(cell,vec2(23.,59.)))*687.4);
            float dark=smoothstep(delay,delay+.16,progress);
            float warm=smoothstep(-.04,.19,c.r-c.b);
            vec3 night=mix(c*vec3(.26,.38,.54),vec3(.045,.094,.15),warm);
            finalColor=vec4(mix(c,night,dark),1.);
        })glsl");
    int progress=GetShaderLocation(blackout,"progress");
    bool ready() const { return city.id && page.id; }
    void close(){
        UnloadTexture(city);
        UnloadTexture(page);
        if(handwriting.texture.id!=GetFontDefault().texture.id) UnloadFont(handwriting);
        UnloadShader(blackout);
    }
    static float ease(float t){
        t=std::clamp(t,0.f,1.f);
        return t*t*(3-2*t);
    }
    static void image(Texture2D tex,float scale=1){
        DrawTexturePro(tex,{0,0,float(tex.width),float(tex.height)},
            {W*.5f,H*.5f,W*scale,H*scale},{W*scale*.5f,H*scale*.5f},0,WHITE);
    }
    static void caption(Font f,const char* line,float alpha){
        DrawRectangleGradientV(0,422,W,298,Fade(deep,0),Fade(deep,.97f));
        text(f,line,640,585,34,Fade(paper,alpha),.2f,.5f);
    }
    // Bell echoes radiate through Veyr. Birds scatter in staggered arcs.
    static void cityMotion(float t,float scale) {
        Camera2D camera={{640,360},{640,360},0,scale};
        BeginMode2D(camera);
        for(int i=0;i<3;i++){
            float age=t-5.5f-i*.23f;
            if(age<0 || age>1.75f) continue;
            float r=27+age*230;
            float opacity=.32f*(1-ease(age/1.75f));
            DrawRing({210,293},r,r+1.7f,0,360,144,Fade(gold,opacity));
            DrawCircleGradient({210,293},r,Fade(gold,opacity*.38f),Fade(gold,0));
        }
        for(int i=0;i<13;i++) {
            float age=t-5.55f-.075f*(i%7);
            if(age<0) continue;
            float x=472+(i*47)%134+age*(66+(i%4)*22);
            float y=258+(i*31)%55-84*(1-expf(-age*2))-age*(24+i%6*11);
            float span=(5+i%4)*ease(age*3);
            float wing=span*sinf(age*(13+i%4)+i);
            Vector2 body={x,y};
            DrawLineEx({x-span,y+wing},body,1.8f,deep);
            DrawLineEx(body,{x+span*.8f,y+wing*.78f},1.75f,deep);
            DrawCircleV(body,span*.22f,deep);
        }
        EndMode2D();
    }

    static void droplets(float elapsed){
        // Drops on the cobbles beside the letter.
        for(int i=0;i<19;i++) {
            float x=i%2 ? 1074+(i*41)%190 : 20+(i*31)%176;
            float y=40+(i*83)%179;
            float age=fmodf(elapsed+i*.347f,1.7f);
            if(age<.28f) {
                float fall=410*(.28f-age);
                DrawLineV({x+fall*.24f,y-fall},{x+fall*.24f+2,y-fall-10},Fade(paper,.47f));
            } else if(age<.98f){
                float u=(age-.28f)/.7f;
                DrawEllipseLines(int(x),int(y),20*u+1,6*u+1,Fade(paper,.62f*(1-u)));
            }
        }
    }

    void letter(Font ui,bool reading,float elapsed=8) const {
        image(page);
        Color ink{64,39,32,255};
        auto line=[&](const char* words,float x,float y,float size,float start){
            text(handwriting,words,x,y,size,Fade(ink,ease((elapsed-start)/.38f)));
        };
        line("Arkaeon,",330,185,44,0);
        line("If you hear the seventh bell, come find me.",330,262,35,.42f);
        line("I'm waiting beneath the Clocktower.",330,314,35,1.42f);
        line("Please hurry.",330,408,36,2.55f);
        line("Mira",820,495,49,3.1f);
        text(ui,"FROM YOUR SISTER",640,108,18,{116,70,44,255},3,.5f);
        if(reading){
            DrawRectangle(0,657,W,63,Fade(deep,.94f));
            text(ui,"Find Mira beneath the Clocktower.     Restore power to the Courtyard lift.",44,687,22,paper);
            text(ui,"Tab   Close",1220,687,21,gold,.3f,1);
        }
    }
    static void objectives(Font serif,Font ui,float a){
        DrawRectangleGradientH(0,0,645,143,Fade(deep,.94f*a),Fade(deep,0));
        text(ui,"A FAMILIAR VOICE",42,29,18,Fade(gold,a),3);
        text(serif,"Find Mira beneath the Clocktower.",42,65,29,Fade(paper,a));
        text(ui,"Restore power to the Courtyard lift.",42,105,23,Fade(paper,a));
    }
    void draw(const Game& g,Font logo,Font serif,Font ui,Texture2D title,Texture2D bg,Texture2D atlas) const {
        float t=g.introTime;
        bool motion=!g.options.reduced;
        float fade=0;
        if(t<11){
            float darkness=ease((t-5.55f)/3.55f);
            if(progress>=0) {
                SetShaderValue(blackout,progress,&darkness,SHADER_UNIFORM_FLOAT);
                BeginShaderMode(blackout);
            }
            float scale=motion?1+.052f*ease(t/10):1;
            image(city,scale);
            if(progress>=0) EndShaderMode();
            else DrawRectangle(0,0,W,H,Fade(deep,.75f*darkness));
            if(motion) cityMotion(t,scale);
            if(t<5.5f) {
                float a=ease(t/.75f)*ease((5.5f-t)/.5f);
                text(ui,"V E Y R",640,528,23,Fade(gold,a),5,.5f);
                caption(serif,"For three hundred years, the bells of Veyr never stopped ringing.",a);
            } else caption(serif,"Until the night they rang together.",ease((t-5.5f)/.5f)*ease((10.7f-t)/.55f));
            fade=1-ease(t/.6f)*ease((11-t)/.8f);
        } else if(t<19){
            letter(ui,false,motion?t-11:8.f);
            if(motion) droplets(t-11);
            fade=1-ease((t-11)/.45f)*ease((19-t)/.6f);
        } else if(t<24){
            Camera2D cam={{640,360},{640,360},0,motion?1.065f-.065f*ease((t-19)/5):1.f};
            BeginMode2D(cam);
            image(title);
            ribbon(motion?t:0,false);
            ribbon(motion?t:0,true);
            if(motion) atmosphere(t);
            EndMode2D();
            DrawRectangleGradientH(0,0,770,H,Fade(deep,.75f),Fade(deep,0));
            float reveal=motion?ease((t-19.35f)/.9f):1;
            float last=motion?ease((t-19.82f)/.88f):1;
            text(ui,"CHAPTER ONE",284,255,20,Fade(gold,reveal),5,.5f);
            crest(284,302);
            text(logo,"The City That",284,372+9*(1-reveal),61,Fade(paper,reveal),0,.5f);
            text(logo,"Fell Silent",284,440+9*(1-last),61,Fade(paper,last),0,.5f);
            fade=1-ease((t-19)/.55f)*ease((24-t)/.55f);
        } else {
            Runner arrival;
            float seconds=t-24;
            if(motion) {
                // Distance drives the same running gait used by playable Arkaeon.
                float u=std::min(1.f,seconds/1.48f);
                arrival.x=65+215*(2*u-u*u);
                arrival.vx=290.54f*(1-u);
                arrival.stride=arrival.x-65;
                arrival.idle=std::max(0.f,seconds-1.48f);
            }
            Game entry=g;
            entry.hero=arrival;
            entry.zoom=1.35f;
            entry.worldTime=seconds;
            entry.camera(true);
            drawRoute(entry,{},bg,atlas,ui,serif);
            objectives(serif,ui,motion?ease((seconds-.8f)/.65f):1);
            fade=1-ease((t-24)/.5f);
        }
        DrawRectangle(0,0,W,H,Fade(deep,fade));
        DrawRectangleGradientV(0,646,W,74,Fade(deep,0),Fade(deep,.94f));
        text(ui,g.muted?"Enter   Next       M   Unmute":"Enter   Next       M   Mute",43,688,18,paper,.3f);
        text(ui,"Hold Esc   Skip",1234,688,19,paper,.4f,1);
        if(g.skipTime>0) DrawRectangle(1107,705,int(127*g.skipTime/.7f),3,gold);
    }
};
