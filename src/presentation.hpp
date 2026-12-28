#pragma once
#include "game.hpp"

namespace chapter {
constexpr Color gold{245,194,111,255}, paper{255,245,219,255}, mist{176,202,210,255};
constexpr Color deep{5,14,29,255}, brass{191,139,73,255};

inline Font face(const char* filename, int px) {
    Font f=LoadFontEx(fontFile(filename).c_str(),px,nullptr,0);
    if(!f.texture.id) return GetFontDefault();
    if(f.texture.id!=GetFontDefault().texture.id) {
        GenTextureMipmaps(&f.texture);
        SetTextureFilter(f.texture,TEXTURE_FILTER_TRILINEAR);
    }
    return f;
}
inline void text(Font f,const char* s,float x,float y,float size,Color c,float space=0,float align=0) {
    x-=align*MeasureTextEx(f,s,size,space).x;
    DrawTextEx(f,s,{std::round(x),std::round(y-size*.5f)},size,space,c);
}
inline void diamond(float x,float y,float size,Color tint) {
    DrawRectanglePro({x,y,size,size},{size/2,size/2},45,tint);
}
inline void rule(float x,float y,float w,Color tint) {
    DrawLineEx({x-w*.5f,y},{x+w*.5f,y},1,tint);
}
inline void crest(float x,float y) {
    for (int s:{-1,1}) {
        DrawLineEx({x+s*24,y},{x+s*93,y},1,brass);
        DrawLineEx({x+s*27,y+4},{x+s*55,y+4},1,brass);
        diamond(x+s*99,y,4,gold);
        diamond(x+s*42,y,5,gold);
    }
    DrawRing({x,y},16,17,0,360,48,brass);
    DrawRing({x,y},12,13,0,360,48,gold);
    for(int i=-3;i<=3;i++) {
        float a=PI/6*i;
        DrawLineEx({x+13*sinf(a),y-13*cosf(a)},{x+16*sinf(a),y-16*cosf(a)},1,gold);
    }
    DrawLineEx({x,y+3},{x+7,y-7},2,gold);
    diamond(x,y+3,5,paper);
    diamond(x,y-20,5,gold);
    diamond(x,y+19,3,brass);
}

// Scarf tails are continuous ribbons anchored to the painted knot.
// A traveling bend moves from the neck towards each tapered tip.
inline void ribbon(float t, bool upper) {
    constexpr int segments=52;
    Vector2 edge[segments+1], bottom[segments+1], crease[segments+1];
    Vector2 mainStrip[2*(segments+1)],shadow[2*(segments+1)];
    for(int i=0;i<=segments;i++) {
        float u=i/float(segments);
        float x=1032+u*(upper?195:151);
        float wave=sinf(u*8.3f-3.5f*t+(upper?0:1.2f));
        float y=299 + u*(upper?-36:22) + 14*wave*u - (upper?18:10)*sinf(u*5.9f);
        float radius=(4+8*sinf(PI*u))*std::min(1.f,6*(1-u));
        edge[i]={x,y-radius};
        bottom[i]={x,y+radius};
        crease[i]={x,y+radius*(.25f+.55f*wave)};
        mainStrip[2*i]=edge[i]; mainStrip[2*i+1]=bottom[i];
        shadow[2*i]=crease[i]; shadow[2*i+1]=bottom[i];
    }
    DrawTriangleStrip(mainStrip,2*(segments+1),upper?Color{255,181,29,255}:Color{230,133,16,255});
    DrawTriangleStrip(shadow,2*(segments+1),upper?Color{220,119,16,255}:Color{165,72,15,255});
    DrawLineStrip(edge,segments+1,deep);
    DrawLineStrip(bottom,segments+1,deep);
    if(upper) {
        for(auto& point:edge) point.y+=1.4f;
        DrawLineStrip(edge,segments-3,{255,227,123,245});
    }
}
inline void atmosphere(float t) {
    for(int i=0;i<252;i++){
        float distance=t*(270+17*(i%11));
        float y=std::fmod(i*67.37f+distance,758.f)-15;
        float x=std::fmod(i*131.7f+1800-std::fmod(distance*.28f,1350.f),1350.f);
        float length=6+i%14;
        DrawLineV({x,y},{x-length*.28f,y+length},{194,236,255,(unsigned char)(26+9*(i%5))});
    }
    for(int i=0;i<46;i++) {
        float x=425+std::fmod(809+i*59.f+16*t+10*sinf(t+i),840.f);
        float y=660-std::fmod(i*83.f+t*(8+i%8),490.f);
        float strength=(.5f+.5f*sinf(t*1.8f+i*16))*std::min(1.f,(660-y)/50)*std::min(1.f,(y-170)/50);
        DrawCircleGradient({x,y},6,Fade(gold,strength*.52f),Fade(gold,0));
        DrawCircleV({x,y},1.4f,Fade(paper,strength));
    }
}

#include "route.hpp"
#include "opening.hpp"
#include "ending.hpp"
struct Art {
    Shader detail=LoadShaderFromMemory(nullptr,R"glsl(#version 330
in vec2 fragTexCoord;
in vec4 fragColor;
uniform sampler2D texture0;
uniform vec4 colDiffuse;
out vec4 finalColor;
void main(){
    vec4 c=texture(texture0,fragTexCoord,-0.65);
    finalColor=vec4(clamp((c.rgb-0.5)*1.055+0.5,0.0,1.0),c.a)*fragColor*colDiffuse;
})glsl");
    Shader silence=LoadShaderFromMemory(nullptr,R"glsl(#version 330
in vec2 fragTexCoord;
in vec4 fragColor;
uniform sampler2D texture0;
uniform vec4 colDiffuse;
out vec4 finalColor;
void main(){
    vec4 c=texture(texture0,fragTexCoord)*fragColor*colDiffuse;
    float v=dot(c.rgb,vec3(.299,.587,.114));
    finalColor=vec4(mix(c.rgb,vec3(.74,.93,1.08)*v,.92),c.a);
})glsl");
    Texture2D beasts[4]={readTexture(114),readTexture(115),readTexture(116),readTexture(117)};
    Texture2D pump=readTexture(108), passages=readTexture(112), descent=readTexture(113);
    Opening opening;
    Texture2D title=readTexture(104), courtyard=readTexture(101), sheet=readTexture(102),hammerSheet=readTexture(110);
    Font logo=face("pala.ttf",140),serif=face("georgia.ttf",62),ui=face("segoeui.ttf",38);
    bool ready() const { return beasts[2].id && beasts[3].id && beasts[0].id && beasts[1].id && pump.id && passages.id && descent.id && opening.ready() && title.id && courtyard.id && sheet.id && hammerSheet.id; }
    void close() {
        if(detail.id)UnloadShader(detail);
        if(silence.id)UnloadShader(silence);
        UnloadTexture(pump);
        for(auto texture:beasts)UnloadTexture(texture);
        UnloadTexture(passages);
        UnloadTexture(descent);
        opening.close();
        for(auto tex:{title,courtyard,sheet,hammerSheet}) if(tex.id) UnloadTexture(tex);
        for(auto f:{logo,serif,ui}) if(f.texture.id!=GetFontDefault().texture.id) UnloadFont(f);
    }

    void backdrop(const Game& game) const {
        DrawTexturePro(title,{0,0,float(title.width),float(title.height)},{0,0,W,H},{},0,WHITE);
        ribbon(game.clock,false);
        ribbon(game.clock,true);
        if(!game.options.reduced) atmosphere(game.clock);
        DrawRectangleGradientH(0,0,675,H,Fade(deep,.66f),Fade(deep,0));
        DrawRectangleGradientV(0,540,W,180,Fade(deep,0),Fade(deep,.94f));
    }

    void option(const Game& game,int i,const char* label,const char* detail=nullptr) const {
        auto row=game.row(i);
        float y=row.y+row.height/2;
        bool focus=i==game.selected;
        float shift=focus?(game.options.reduced?9.f:9.f*std::min(1.f,game.focusTime*9.f)):0;
        if(focus) {
            auto mid=Fade(gold,.18f),clear=Fade(gold,0);
            int x=int(row.x);
            DrawRectangleGradientH(x-17,int(y)-24,77,48,clear,mid);
            DrawRectangleGradientH(x+60,int(y)-24,int(row.width)-37,48,mid,clear);
            for(int s:{-1,1}){
                DrawRectangleGradientH(x+6,int(y)+s*24,int(row.width),1,Fade(gold,.75f),clear);
            }
            float center=row.x+17;
            float pulse=game.options.reduced?0:2*sinf(3*game.clock);
            DrawLineEx({center-22,y},{center+12+pulse,y},1.5f,gold);
            diamond(center-24,y,4,gold);
            diamond(center,y,11,gold);
            diamond(center,y,6,deep);
            diamond(center,y,3,paper);
        }
        Color tint=!game.active(i)?Color{121,140,153,255}:focus?gold:paper;
        text(serif,label,row.x+41+shift,y,game.screen==Screen::Title?34:30,tint,.7f);
        if(detail) text(ui,detail,row.x+row.width-8,y,20,focus?gold:mist,.45f,1);
    }

    void menuTitle(const Game& game) const {
        constexpr float cx=284;
        crest(cx,98);
        float size=88;
        while(MeasureTextEx(logo,"ASHBOUND",size,1).x>470) size--;
        text(logo,"ASHBOUND",cx,184,size,Fade(deep,.96f),1,.5f);
        text(logo,"ASHBOUND",cx,181,size,paper,1,.5f);
        text(ui,"THE LAST BELLRUNNER",cx,237,21,gold,5,.5f);
        rule(cx-177,237,38,brass);
        rule(cx+177,237,38,brass);
        diamond(cx-153,237,3,gold);
        diamond(cx+153,237,3,gold);
        option(game,0,"Continue",game.save.state==FileState::Valid?names[game.save.room]:nullptr);
        option(game,1,"New Game");
        option(game,2,"Settings");
        option(game,3,"Techniques");
        option(game,4,"Quit");
        DrawRectangleRounded(Game::bossButton,.3f,6,Fade(deep,.9f));
        text(ui,"F7    Both bosses",109,617,21,gold,.5f);
        DrawRectangleRounded(Game::gunnerButton,.3f,6,Fade(deep,.9f));
        text(ui,"F8    Ironspitter practice",487,617,21,gold,.5f);
        if(game.save.state==FileState::Invalid) text(ui,"This save could not be read.",105,588,15,gold);
        diamond(74,671,6,gold);
        text(ui,"NEVERMORE",91,671,17,mist,4);
        text(ui,"W / S   Navigate       Enter   Select",1209,671,20,paper,.5f,1);
    }

    void techniques(const Game& game) const {
        bool titleView=game.bookFrom==Screen::Title;
        bool learned=titleView?game.save.knowsBlade():game.fight.trained;
        bool bell=titleView?game.save.chronobell:game.bell;
        bool smith=titleView?(game.save.discoveries&SmithBit)!=0:game.restored();
        bool heavy=smith || (titleView?game.save.weapons!=0:game.ownsHammer);
        bool dive=titleView?game.save.knowsDive():game.fight.descent;
        bool dash=titleView?game.save.core:game.hero.hasCore;
        DrawTexturePro(courtyard,{0,0,float(courtyard.width),float(courtyard.height)},{0,0,W,H},{},0,Fade(WHITE,.18f));
        DrawRectangleGradientV(0,0,W,H,Fade(deep,.46f),deep);
        text(ui,"B E L L R U N N E R    /    FIELD MANUAL",88,59,17,gold,1);
        text(serif,"Combat Techniques",85,114,51,paper);
        text(ui,titleView?"CAMPAIGN":game.practice?"PRACTICE":"CURRENT RUN",1186,111,18,aqua,2,1);
        rule(638,161,1100,brass);
        auto row=[&](int i,const char* name,const char* keys,bool known,const char* hint){
            float x=i<7?88:667,y=188+45*(i%7);
            diamond(x+8,y,6,known?aqua:brass);
            text(ui,name,x+27,y,21,known?paper:mist,.3f);
            text(ui,known?keys:hint,x+512,y,18,known?gold:mist,.3f,1);
            rule(x+257.5f,y+22,515,Fade(brass,.33f));
        };
        row(0,"Basic slash","J  /  Left click",true,"");
        row(1,"Perfect parry","Tap S before impact",true,"");
        row(2,"Threefold Slash","J    J    J",learned,"Gallery manual");
        row(3,"Aerial Slash","Jump + J",learned,"Gallery manual");
        row(4,"Ember Slash","Blade + K",true,"");
        row(5,"Crushing follow-up","Hammer    J    J",heavy,"Workshop");
        row(6,"Charged smash","Hold J, release at gold",heavy,"Workshop");
        row(7,"Phantom Step","Shift",true,"");
        row(8,"Soul Mend","R   /   50 energy",true,"");
        row(9,"Chronobell","F",bell,"Old Courtyard");
        row(10,smith?"Ferrin  /  Lightning":"Thunderfall  /  Lightning",smith?"3   /   K":"2   /   K",heavy,"Service Stairs");
        row(11,"Air dash","Jump + Q",dash,"Keeper core");
        row(12,"Blade plunge","In air    S + J",dive,"Boiler Walk");
        row(13,"Ground slam","In air    Hammer + J",dive && heavy,heavy?"Boiler Walk":"Workshop");
        DrawRectangleRounded({87,492,1101,110},.12f,6,Fade(Color{23,42,57,255},.96f));
        text(serif,learned?"Threefold Slash":"The Gallery manual",111,524,29,gold);
        text(ui,learned?"Press once per cut. The third hit pushes enemies back.":"Read the brass stand at the Gallery entrance with E.",111,567,20,paper);
        if(learned){
            int tick=game.options.reduced?0:int(game.clock*120)%192;
            for(int i=0;i<3;i++){
                Combat demo;demo.combo=i+1;
                bool active=!game.options.reduced && tick/48==i;
                demo.attack=active?48-tick%48:24;
                float x=773+i*151.f;
                drawPose(sheet,x,573,demo.frame(game.hero),1,active?WHITE:Fade(WHITE,.83f));
                text(ui,i==0?"I":i==1?"II":"III",x,588,15,active?aqua:gold,.4f,.5f);
            }
        }
        text(ui,"T   Techniques      /      Esc   Back",88,651,19,mist);
        DrawRectangleRounded(Game::bookBack,.25f,6,Fade(brass,.23f));
        text(ui,"Back",1077,648,24,paper,.6f,.5f);
    }

    void settings(const Game& game) const {
        text(ui,"ASHBOUND",91,84,17,gold,4);
        text(logo,"Settings",89,134,57,paper);
        option(game,0,"Display",game.options.fullscreen?"Borderless":"Windowed");
        option(game,1,"Reduced motion",game.options.reduced?"On":"Off");
        option(game,2,"Voice",TextFormat("%d%%",game.options.voice*10));
        option(game,3,"Music",TextFormat("%d%%",game.options.music*10));
        option(game,4,"Effects",TextFormat("%d%%",game.options.effects*10));
        option(game,5,"Back");
        bool playing=game.previous==Screen::Pause;
        bool hammer=playing?game.ownsHammer:game.save.weapons!=0;
        bool bell=playing?game.bell:game.save.chronobell;
        bool dash=playing?game.hero.hasCore:game.save.core;
        DrawRectangleRounded({548,78,660,566},.05f,8,Fade(deep,.95f));
        text(serif,"Controls",587,121,34,paper);
        int row=0;
        auto key=[&](const char* action,const char* binding){
            float y=171+row++*35;
            text(ui,action,588,y,19,paper);
            text(ui,binding,1168,y,18,aqua,.4f,1);
        };
        key("Move / Jump","A or D, arrows / Space");
        key("Strike / Guard or parry","J or left click / S or right click");
        key("Interact / Pause","E / Esc");
        bool smith=playing?game.restored():(game.save.discoveries&SmithBit)!=0;
        if(smith)key(hammer?"Blade / Thunderfall / Ferrin":"Blade / Ferrin",hammer?"1 / 2 / 3":"1 / 3");
        else if(hammer)key("Blade / Thunderfall","1 / 2");
        key((hammer || smith)?"Ember Slash / Chain Lightning":"Ember Slash","K");
        key("Phantom Step","Shift on the ground");
        key("Soul Mend","R   /   50 energy for up to 2 HP");
        if(bell)key("Chronobell","F   /   Freeze for 5 seconds");
        if(dash)key("Air dash","Q after jumping");
        key("Map / Letter / Techniques","Tab / L on the map / T");
        key("Hints / Zoom / Sound","H / Z / M");
        key("Boss practice","F7 both   /   F8 Ironspitter");
        text(ui,"ENERGY",92,560,17,gold,3);
        text(ui,"Hit +10    String cap +20    Parry +20",92,594,20,paper);
        text(ui,"Each full bar pays for one heal.",92,625,19,mist);
        text(ui,"Shield blocks one hit for 6s. Recharges in 20s.",92,660,17,mist);
    }

    void paint(const Game& game) const {
        if(game.inventory){
            if(game.screen==Screen::Map)drawMap(game,ui,serif);
            else drawRoute(game,beasts,passages,game.fight.hammer?hammerSheet:sheet,ui,serif,silence,detail);
            drawMaterials(game,ui,serif);
            return;
        }
        if(game.discovery && game.screen==Screen::Play){
            drawRoute(game,beasts,courtyard,game.fight.hammer?hammerSheet:sheet,ui,serif,{},detail);
            DrawRectangle(0,0,W,H,Fade(deep,.86f));
            clockFace({640,197},89,1);
            bellIcon({640,197});
            text(ui,"BELLRUNNER RELIC",640,328,19,aqua,4,.5f);
            text(serif,"The Chronobell",640,390,54,gold,1,.5f);
            text(ui,"For five seconds, the city falls still. You can still move and strike.",640,457,23,paper,.4f,.5f);
            text(ui,"F   Stop time      /      30 second recharge",640,513,22,aqua,.6f,.5f);
            text(ui,"E   Continue",640,610,21,paper,.6f,.5f);
            return;
        }
        if(game.screen==Screen::Lift || game.screen==Screen::Finale){
            ending(game,beasts,opening.city,game.fight.hammer?hammerSheet:sheet,ui,serif);
            return;
        }
        if(game.screen==Screen::Intro){
            opening.draw(game,logo,serif,ui,title,courtyard,sheet);
            return;
        }
        if(game.screen==Screen::Techniques){techniques(game);return;}
        if(game.screen==Screen::Map){drawMap(game,ui,serif);return;}
        if(game.screen==Screen::Letter){
            opening.letter(ui,true);
            return;
        }
        bool inWorld=game.screen==Screen::Play || game.screen==Screen::Pause ||
                     (game.screen==Screen::Settings && game.previous==Screen::Pause);
        if(inWorld){
            Room room=game.hero.room;
            auto backdrop=sideRoom(room)?passages:isDescent(room)?descent:
                room==Pump?pump:room==Gallery?opening.city:courtyard;
            drawRoute(game,beasts,backdrop,game.fight.hammer?hammerSheet:sheet,ui,serif,silence,detail);
            if(game.screen!=Screen::Play) DrawRectangle(0,0,W,H,Fade(deep,.47f));
        } else backdrop(game);
        if(game.screen!=Screen::Title && game.screen!=Screen::Play){
            DrawRectangle(0,0,353,H,Fade(deep,.92f));
            DrawRectangleGradientH(353,0,450,H,Fade(deep,.92f),Fade(deep,0));
            DrawRectangleGradientH(0,0,740,H,Fade(deep,.87f),Fade(deep,0));
        }
        switch(game.screen) {
        case Screen::Techniques:break;
        case Screen::Title:menuTitle(game);break;
        case Screen::Settings:settings(game);break;
        case Screen::Replace:
            text(ui,"NEW GAME",96,171,18,gold,4);
            text(logo,"Start again?",92,229,54,paper);
            text(ui,"This will replace your current checkpoint.",96,292,22,paper);
            option(game,0,"Cancel");
            option(game,1,"Start New Game");
            break;
        case Screen::Pause:
            text(ui,names[game.hero.room],96,152,18,gold,4);
            text(logo,"Paused",91,209,60,paper);
            option(game,0,"Resume");
            option(game,1,"Settings");
            option(game,2,"Techniques");
            option(game,3,"Return to Title");
            text(ui,game.writable?"Returning saves your progress.":"Playing without saving.",96,561,20,mist);
            break;
        case Screen::Play:
            if(game.objectiveTime>0) opening.objectives(serif,ui,std::min(1.f,game.objectiveTime*2));
            DrawRectangleRounded(pauseButton,.25f,8,Fade(deep,.83f));
            for(int x:{1215,1227}) DrawRectangle(x,37,5,18,paper);
            if(game.help) {
                text(ui,"A/D  Move     Space  Jump     J  Strike     S  Guard     E  Use     Tab  Map     T  Techniques     Esc  Pause     H  Hide hints",640,706,16,mist,.25f,.5f);
            }
            break;
        }
        if(!game.voicePaused() && game.voice.current>=0){
            const char* words=Dialogue::words[game.voice.current];
            float w=MeasureTextEx(ui,words,22,0).x+176;
            DrawRectangleRounded({640-w/2,544,w,41},.26f,6,Fade(deep,.96f));
            text(ui,"ARKAEON",660-w/2,564,17,aqua,2);
            text(ui,words,790-w/2,564,22,paper);
        }
        if(game.toastTime>0){
            float w=std::max(580.f,MeasureTextEx(ui,game.toast.c_str(),21,0).x+36);
            DrawRectangleRec({640-w/2,15,w,48},Fade(deep,.96f));
            text(ui,game.toast.c_str(),640,39,21,gold,0,.5f);
        }
    }
};
} // namespace chapter


