// Shared camera and screen coordinates are expressed in the 1280 x 720 design space.
constexpr Color aqua{144,246,225,255};
#include "battleArt.hpp"
#include "keeperArt.hpp"
#include "environment.hpp"
inline void masonry(Block b,bool powered){
    constexpr Color stone{32,48,63,255}, trim{127,93,63,255};
    DrawRectangleRec({b.x,b.y,b.w,b.h},deep);
    for(float x=b.x;x<b.x+b.w;x+=48){
        float width=std::min(48.f,b.x+b.w-x);
        DrawRectangleRec({x+1,b.y+2,width-2,b.oneWay?10.f:22.f},stone);
        DrawRectangleRec({x,b.y+1,width-1,4},brass);
        if(width>15)DrawCircleV({x+7,b.y+9},1.7f,brass);
        if(b.h>90 && int((x-b.x)/48)%3==0){
            DrawRectangleRec({x+3,b.y+23,11,b.h-23},stone);
            DrawLineV({x+4,b.y+23},{x+4,b.y+b.h},trim);
        }
    }
    if(b.h>80){
        // Recessed stonework and brass braces behind the exposed pressure line.
        for(float x=b.x;x+48<=b.x+b.w;x+=48) {
            for(int k=0;k<5 && 55+k*34<b.h;k++) {
                float y=b.y+52+k*34;
                float high=std::min(31.f,b.y+b.h-y);
                Color fill=(int((x-b.x)/48)+k)%3==0?Color{26,43,55,255}:Color{20,34,49,255};
                DrawRectangleRec({x+2,y,44,high},fill);
                DrawLineEx({x+2,y},{x+44,y},1,Color{55,77,82,255});
            }
        }
        for(float x=b.x+70;x+70<=b.x+b.w;x+=144) {
            for(int sign:{-1,1}){
                DrawLineEx({x+sign*57,b.y+51},{x,b.y+108},7,deep);
                DrawLineEx({x+sign*57,b.y+51},{x,b.y+108},2,trim);
            }
            DrawLineEx({x,b.y+45},{x,b.y+std::min(310.f,b.h)},12,deep);
            DrawLineEx({x-4,b.y+45},{x-4,b.y+std::min(310.f,b.h)},2,trim);
            diamond(x,b.y+105,12,brass);
            diamond(x,b.y+105,7,deep);
        }
        DrawRectangleRec({b.x,b.y+31,b.w,13},trim);
        DrawRectangleRec({b.x,b.y+33,b.w,8},stone);
        DrawRectangleRec({b.x,b.y+34,b.w,2},powered?aqua:brass);
        for(float x=b.x+30;x<b.x+b.w-9;x+=106){
            DrawRectangleRec({x,b.y+28,9,19},trim);
            DrawRectangleRec({x+1,b.y+29,2,17},gold);
        }
    }
    if(b.y==0) {
        DrawRectangleRec({b.x,b.h-9,b.w,9},trim);
        DrawRectangleRec({b.x,b.h-6,b.w,4},deep);
        for(float x=b.x+12;x<b.x+b.w;x+=26) diamond(x,b.h-6,5,gold);
    }
    if(b.oneWay){
        for(int side:{-1,1}){
            float x=b.x+b.w/2+side*(b.w/2-12);
            diamond(x,b.y+8,11,brass);
            diamond(x,b.y+8,6,deep);
        }
    }
    DrawRectangleRec({b.x,b.y,b.w,2},b.oneWay?aqua:paper);
}

inline void arch(float x,float y,bool live,bool lift){
    Color light=live?aqua:gold;
    for(int i=0;i<4;i++){
        float radius=45.f-i*4;
        Color c=i==0?deep:i==1?brass:i==2?Color{42,66,70,255}:deep;
        DrawCircleV({x,y-71},radius,c);
        DrawRectangleRec({x-radius,y-71,2*radius,71},c);
    }
    DrawCircleGradient({x,y-60},33,Fade(light,.25f),Fade(light,0));
    if(lift)for(int i=-2;i<=2;i++) DrawRectangle(int(x)+i*12,int(y)-90,3,90,brass);
    for(int s : {-1,1}){
        DrawRectangle(int(x)+s*39-7,int(y)-10,14,10,brass);
        diamond(x+s*39,y-70,8,light);
    }
    diamond(x,y-93,13,light);
    diamond(x,y-93,7,deep);
}

inline void clockFace(Vector2 p,float r,float amount){
    DrawCircleGradient(p,r*1.4f,Fade(aqua,.32f),Fade(aqua,0));
    DrawRing(p,r-2,r,0,360,80,Fade(aqua,.52f));
    DrawRing(p,r+3,r+6,-90,-90+360*amount,80,aqua);
    for(int i=0;i<60;i++){
        float a=i*PI/30;
        Vector2 u{cosf(a),sinf(a)};
        float d=r-(i%5?5:12);
        DrawLineEx({p.x+d*u.x,p.y+d*u.y},{p.x+r*u.x,p.y+r*u.y},i%5?1:3,i%5?aqua:gold);
    }
    float a=2*PI*amount-PI/2;
    DrawLineEx(p,{p.x+r*.8f*cosf(a),p.y+r*.8f*sinf(a)},2,gold);
}
inline void bellIcon(Vector2 p){
    DrawCircleV(p,22,deep);
    DrawRing(p,20,22,0,360,36,gold);
    DrawCircleV({p.x,p.y-12},3,brass);
    DrawRectangleRounded({p.x-8,p.y-10,16,18},.85f,8,gold);
    DrawRectangle(int(p.x)-8,int(p.y),16,7,gold);
    DrawRectangle(int(p.x)-11,int(p.y)+6,22,3,brass);
    diamond(p.x,p.y+11,3,aqua);
    diamond(p.x,p.y-2,4,deep);
}
inline void drawRoute(const Game& g,const Texture2D (&beasts)[4],Texture2D backdrop,Texture2D atlas,Font ui,Font serif,Shader silence={},Shader detail={}){
    bool stop=g.fight.stopped>0;
    if(stop && silence.id)BeginShaderMode(silence);
    const Runner& h=g.hero;
    Room room=h.room;
    bool powered=h.hasCore;
    float t=g.options.reduced?0:g.worldTime;
    scenery::background(g,backdrop,t);
    Camera2D cam={{640,360},{g.cameraX,g.cameraY},0,g.zoom+((g.zoom==1?.8f:.87f)-g.zoom)*g.arenaView};
    BeginMode2D(cam);
    if(!isDescent(room))scenery::fixtures(g,t);
    for(auto b:terrain(room)) masonry(b,powered);
    auto sign=[&](float x,float y,const char* title,bool lit){
        bool close=g.beside(x,y);
        Color c=lit?aqua:gold;
        DrawRectangle(int(x)-20,int(y)-50,40,50,deep);
        DrawRectangleLinesEx({x-20,y-50,40,50},2,brass);
        diamond(x,y-27,10,c);
        diamond(x,y-27,5,deep);
        std::string s=(close?"[E]  ":"")+std::string(title);
        float width=MeasureTextEx(ui,s.c_str(),16,.3f).x+22;
        float labelY=y-((room==Boilers || room==Valve)?61:77);
        DrawRectangleRounded({x-width/2,labelY-13,width,26},.2f,5,Fade(deep,.96f));
        text(ui,s.c_str(),x,labelY,16,close?paper:c,.3f,.5f);
    };
    for(auto& b:branches)if(b.parent==room && g.branchReady(b))
        sign(float(b.x),float(b.y),g.discovered(b.room)?names[b.room]:b.clue,g.discovered(b.room));
    if(room==Court){
        if(g.fight.pipes>=2)sign(revisit.x,revisit.y,revisit.label,true);
        for(int i=-3;i<=3;i++)DrawRectangle(int(tower.x)+i*14,54,5,146,brass);
        sign(tower.x,tower.y,"Bell Tower   /   Locked",false);
    }
    if(powered){
        auto pipe=[&](Vector2 a,Vector2 b){
            DrawLineEx(a,b,8,deep);DrawLineEx(a,b,3,aqua);
            float u=fmodf(t*.68f,1.f);
            diamond(a.x+(b.x-a.x)*u,a.y+(b.y-a.y)*u,5,paper);
        };
        if(room==Pump){
            masonry(practiceStep,true);
            pipe({2000,400},{1300,400});
            text(ui,"<   Lamp",1480,364,17,paper,.5f,.5f);
        }else if(room==Court){
            pipe({810,538},{575,538});
            for(auto b:terrain(Court))if(b.oneWay)pipe({b.x,b.y+7},{b.x+b.w,b.y+7});
        }else if(room==Gallery){
            pipe({355,464},{GapLeft,464});
            pipe({GapRight,464},{LiftX,464});
        }
    }
    if(room==Court){
        Color light=g.fight.lamp?aqua:brass;
        DrawRectangle(LampX-5,458,10,65,deep);
        DrawRectangle(LampX-2,458,4,65,brass);
        DrawCircleGradient({LampX,464},48,Fade(light,g.fight.lamp?.85f:.38f),Fade(light,0));
        diamond(LampX,464,24,deep);diamond(LampX,464,19,light);
        diamond(LampX,464,12,g.fight.lamp?paper:deep);
        if(g.screen!=Screen::Intro) drawCrawler(g.fight,t);
        if(g.fight.cleared())for(int i=0;i<3;i++)diamond(452+i*13.f,482-i*11.f,6,deep);
        if(g.fight.cleared() && g.fight.lamp && h.x>865 && h.height<35){
            DrawRectangleRounded({h.x-95,388,190,28},.3f,5,Fade(deep,.88f));
            text(ui,"<   Steps to Gallery",h.x,401,18,paper,.4f,.5f);
        }
    }
    if(room==Pump){
        for(int j=0;j<3;j++) {
            float x=646+j*58;
            DrawCircleV({x,326},20,deep);
            DrawCircleV({x,326},16,brass);
            DrawCircleV({x,326},13,Color{30,62,64,255});
            float needle=(powered?7.f:-7.f)+2.4f*sinf(t*2+x);
            DrawLineEx({x,326},{x+needle,317},2,paper);
        }
    }
    if(room==Court && g.voice.current==Dialogue::Bell && !g.options.reduced && !g.fight.stopped){
        float u=1-g.voice.remaining*1000/Dialogue::ms[Dialogue::Bell];
        DrawRing({h.x,h.feet()-32},38+54*u,40+54*u,0,360,48,Fade(aqua,.6f*(1-u)));
    }
    if(room==Court && g.bellVisible()){
        Vector2 p{Game::BellX,479+3*sinf(t*3)};
        DrawCircleGradient(p,50,Fade(aqua,.8f),Fade(aqua,0));
        bellIcon(p);
        DrawRectangleRounded({611,413,136,27},.25f,6,deep);
        text(ui,g.atBell()?"E   Chronobell":"Chronobell",679,426,17,gold,.4f,.5f);
    }
    if(g.workshop(room)){
        int y=room==Stairs?379:523;
        DrawRectangleRounded({239,float(y-120),112,120},.18f,8,Fade(deep,.89f));
        DrawCircleGradient({295,float(y-74)},54,Fade(aqua,.52f),Fade(aqua,0));
        for(int x:{245,335})DrawRectangle(x,y-42,9,42,brass);
        DrawRectangle(234,y-48,122,10,deep);
        DrawRectangle(234,y-48,122,3,gold);
        DrawLineEx({274,float(y-55)},{312,float(y-93)},9,brass);
        DrawLineEx({295,float(y-109)},{329,float(y-75)},22,deep);
        DrawLineEx({295,float(y-109)},{329,float(y-75)},16,gold);
        diamond(312,y-92,9,deep);diamond(312,y-92,6,aqua);
        DrawRectangleRounded({210,float(y-150),170,26},.2f,6,deep);
        text(ui,g.atBench()?"E   Take Thunderfall":"Workshop",295,y-137,17,gold,.4f,.5f);
    }
    if(room==Court)pipeMark(110,414,powered);
    if(room==Pump){
        if(g.keeper.hp)drawKeeper(g.keeper,t);
        else{
            for(int s:{-1,1}){
                DrawEllipse(2010+s*90,382,46,6,deep);
                DrawRing({2010.f+s*90,382},27,35,180,360,22,deep);
                DrawRing({2010.f+s*90,382},29,32,180,360,22,brass);
                for(int j=0;j<5;j++){
                    float u=fmodf(t*.56f+j*.2f,1.f);
                    DrawCircleV({2010+s*(90+12*sinf(u*6)),374-102*u},6+12*u,Fade(mist,.33f*(1-u)));
                }
            }
        }
        if(g.keeper.light){
            float p=2010-4*(180-g.keeper.light);
            DrawLineEx({p,380},{2010,380},5,aqua);
            DrawCircleGradient({p,380},54,paper,Fade(aqua,0));
        }
        if(g.shortcut()){
            arch(1300,387,true,false);
            text(ui,"E   Lamp",1300,251,18,paper,.5f,.5f);
        }
    }
    if(isDescent(room)){
        auto& f=g.fight;
        float end=sites[room][1].x, base=sites[room][1].y;
        for(int i=0;i<2;i++){
            int y=187+i*19;
            DrawRectangle(0,y,int(extent(room)),16,deep);
            DrawRectangle(0,y+3,int(extent(room)),10,brass);
            DrawRectangle(0,y+4,int(extent(room)),2,gold);
            for(int x=42;x<int(extent(room));x+=135)DrawRectangle(x,y-2,9,20,deep);
        }
        scenery::fixtures(g,t);
        pipeMark(334,205,false);
        pipeMark(end,base-98,!f.sealed(room));
        if(f.sealed(room)){
            for(int j=0;j<11;j++)diamond(1109,441-20*j,5,gold);
            if(!f.delay){
                if(f.worker.hp){
                    if(f.kind()==Combat::CrawlerKind)drawCrawler(f,t,true,true);
                    else drawBeast(beasts,f,f.kind(),t);
                }
                if(f.hasSpore() && f.spirit)drawBeast(beasts,f,Combat::Gloamspore,t);
                else
                if(f.spirit)drawWisp(f,t,true,g.options.reduced);
            }
        }
    }
    if(room==Gallery){
        auto& f=g.fight;
        if(!f.trained){
            DrawRectangle(261,464,8,51,brass);
            DrawRectangle(245,506,40,9,deep);
            DrawRectangle(241,449,48,25,deep);
            DrawRectangleLinesEx({241,449,48,25},2,gold);
            DrawLineEx({265,451},{265,472},2,brass);
            for(int x:{247,270})for(int i=0;i<3;i++)DrawRectangle(x,455+5*i,12,2,paper);
            diamond(265,435,7,aqua);
            DrawRectangleRounded({185,391,160,31},.25f,6,Fade(deep,.96f));
            text(ui,g.atManual()?"E   Learn technique":"Training manual",265,406,17,gold,.3f,.5f);
        }
        drawCrawler(f,t,true);
        if(f.span()==1)drawWisp(f,t,false,g.options.reduced);
        if(f.span()<2){
            for(int i=0;i<10;i++)diamond(664,440-21*i,5,brass);
            DrawLineEx({664,450},{664,243},2,gold);
        }
        DrawLineEx({670,451},{GapLeft,451},4,paper);
        DrawLineEx({GapRight,451},{1340,451},4,paper);
        pipeMark(814,408,powered);
        DrawRectangle(789,374,50,8,deep);
        if(powered)DrawRectangle(791,376,46,4,aqua);
        for(int s:{-1,1}){
            float x=s<0?GapLeft-10:GapRight+10;
            DrawRectangle(int(x)-3,409,6,42,deep);
            if(s>0)diamond(x,408,12,powered?aqua:gold);
        }
        if(powered)for(int i=0;i<9;i++)
            diamond(GapLeft+21+i*31,426-53*sinf(PI*i/8),4,Fade(aqua,.72f));
    }
    for(int j=0;j<2;j++){
        auto p=sites[room][j];
        bool near=g.nearby()==j;
        const char* name=p.label;
        if(g.fight.smith || (room==Pump && j && g.keeper.hp))continue;
        if(room==Gallery && j && powered)name=g.completed?"Replay message":"Board lift";
        if(room==Court && !j && !g.shortcut())name=g.stairsOpen()?"Service Stairs":"Locked  /  Gallery first";
        if(isDescent(room) && j && g.fight.sealed(room))name="Locked";
        if(room==Valve && j){
            DrawRectangle(int(p.x)-7,int(p.y)-60,14,60,deep);
            DrawRing({p.x,p.y-54},27,34,0,360,36,gold);
            for(int i=0;i<6;i++)DrawLineEx({p.x,p.y-54},{p.x+29*cosf(i*PI/3),p.y-54+29*sinf(i*PI/3)},5,brass);
            diamond(p.x,p.y-54,10,paper);
        }else if(room==Pump && j==1){
            DrawRectangle(int(p.x)-18,int(p.y)-52,36,52,deep);
            DrawCircleV({p.x,p.y-62},31,deep);
            DrawCircleV({p.x,p.y-62},27,brass);
            DrawCircleV({p.x,p.y-62},24,deep);
            Color c=powered?aqua:gold;
            DrawCircleGradient({p.x,p.y-62},53,Fade(c,.84f),Fade(c,0));
            diamond(p.x,p.y-62,19,c);
            diamond(p.x,p.y-62,11,deep);
            if(powered)name="Core online";
        } else arch(p.x,p.y,powered,room==Gallery && j==1);
        std::string label=(near?"[E]  ":"")+std::string(name);
        float w=MeasureTextEx(ui,label.c_str(),17,.4f).x+22;
        DrawRectangleRounded({p.x-w/2,p.y-156,w,27},.25f,6,Fade(deep,.91f));
        text(ui,label.c_str(),p.x,p.y-143,17,near?gold:paper,.4f,.5f);
    }
    if(g.fight.smith)drawSmith(beasts,g.fight,t);
    else if(room==Forge){
        float x=anvil.x,y=anvil.y;
        Color edge=g.restored()?aqua:gold;
        DrawCircleGradient({x,y-31},77,Fade(edge,.28f),Fade(edge,0));
        DrawRectangle(int(x)-24,int(y)-38,48,38,deep);
        DrawRectangle(int(x)-38,int(y)-11,76,11,brass);
        DrawTriangle({x-65,y-54},{x-27,y-34},{x-27,y-54},brass);
        DrawRectangle(int(x)-31,int(y)-54,73,20,deep);
        DrawRectangle(int(x)-64,int(y)-55,107,5,edge);
        diamond(x,y-31,10,edge);diamond(x,y-31,6,deep);
        DrawRectangleRounded({x-96,y-124,192,28},.3f,5,Fade(deep,.95f));
        text(ui,g.atForge()?"[E]   Inspect forge":g.restored()?"Restored forge":"Dormant forge",x,y-110,17,edge,.3f,.5f);
    }
    if(auto c=cacheFor(room)){
        float x=c->site.x,y=c->site.y;
        bool taken=g.claimed(*c), locked=g.guarded(*c), close=g.beside(x,y);
        Color tint=locked?mist:taken?aqua:room==Chapel?Color{255,129,69,255}:room==Vault?aqua:paper;
        float cy=y-106+(taken?0:4*sinf(t*3));
        DrawCircleGradient({x,cy},58,Fade(tint,taken?.16f:.42f),Fade(tint,0));
        for(int i=0;i<3;i++){
            DrawRectangle(int(x)-26+6*i,int(y)-9*(i+1),52-12*i,9,deep);
            DrawRectangle(int(x)-26+6*i,int(y)-9*(i+1),52-12*i,2,brass);
        }
        // The split bell is the maker's mark shared by both clues.
        DrawRing({x,cy},22,24,0,360,36,brass);
        DrawRing({x,cy},10,13,180,360,20,tint);
        DrawRectangle(int(x)-13,int(cy),26,6,tint);
        DrawRectangle(int(x)-16,int(cy)+6,32,3,tint);
        DrawLineEx({x+3,cy-13},{x-3,cy+9},3,deep);
        diamond(x,cy+11,4,gold);
        if(!taken && !locked)for(int i=0;i<5;i++){
            float a=t*1.5f+i*2*PI/5;
            diamond(x+30*cosf(a),cy+30*sinf(a),3,tint);
        }
        const char* title=locked?"Tidejaw seal":!taken?c->site.label:
            room==Canal?"Sluice to entrance":room==Chapel?"Repair note":"Maker's stamp";
        std::string label=std::string(close?"[E]  ":"")+title;
        float w=MeasureTextEx(ui,label.c_str(),16,.3f).x+18;
        float labelX=x-(room==Chapel?0.f:28.f);
        DrawRectangleRounded({labelX-w/2,y-171,w,26},.25f,5,Fade(deep,.95f));
        text(ui,label.c_str(),labelX,y-158,16,tint,.3f,.5f);
    }
    if(room==Canal && g.fight.worker.hp)drawBeast(beasts,g.fight,Combat::Tidejaw,t);
    if(stop){
        if(silence.id)EndShaderMode();
        clockFace({h.x,h.feet()-33},64,g.options.reduced?1.f:g.fight.stopped/600.f);
    }
    if(h.grounded)DrawEllipse(int(h.x),int(h.feet()),16,3,Fade(BLACK,.55f));
    if(!g.options.reduced)for(auto e:h.echoes)if(e.life>0)
        if(g.fight.ferrin)drawFerrin(beasts,12,e.x,Ground-e.height,e.facing,Fade(SKYBLUE,e.life*2));
        else drawPose(atlas,e.x,Ground-e.height,e.frame,e.facing,Fade(SKYBLUE,e.life*2));
    if(powered && !g.fight.ferrin)for(int s:{-1,1}){
        Vector2 a{h.x-8*h.facing,h.feet()-41};
        float speed=std::min(1.f,std::abs(h.vx)/240.f);
        float wave=g.options.reduced?0:(3+3*speed)*sinf(t*(7+4*speed)+s);
        DrawLineBezier(a,{a.x-h.facing*(29+5*s+speed*12),a.y+5*s+wave-speed*4},3,s>0?aqua:gold);
    }
    float kick=!g.options.reduced && g.fight.hammer && g.fight.hit && g.fight.attack?
        std::min(5,g.fight.freeze)*.85f:0;
    if(detail.id)BeginShaderMode(detail);
    if(g.fight.ferrin && g.screen!=Screen::Intro)
        drawFerrin(beasts,ferrinPose(g.fight,h),h.x-kick*h.facing,h.feet(),h.facing);
    else drawPose(atlas,h.x-kick*h.facing,h.feet()-kick*.4f,g.screen==Screen::Intro?h.pose():g.fight.frame(h),h.facing,
        g.fight.hurt?Color{255,140,138,255}:WHITE);
    if(detail.id)EndShaderMode();
    if(g.screen!=Screen::Intro){
        auto& f=g.fight;
        Vector2 p{h.x,h.feet()-30};
        if(f.releaseRing || f.shards){
            bool bell=f.releaseRing>0;
            float life=bell?f.releaseRing/48.f:f.shards/33.f;
            float r=41+(g.options.reduced?0:(1-life)*(bell?62:26));
            for(int i=0;i<12;i++){
                float a=i*30.f;
                DrawRing(p,r-2,r,a,a+(bell?27:13),5,Fade(bell?gold:aqua,life));
                diamond(p.x+r*cosf(a*DEG2RAD),p.y+r*sinf(a*DEG2RAD),3,Fade(paper,life));
            }
        }
        if(f.shield){
            DrawCircleGradient(p,41,Fade(SKYBLUE,.04f),Fade(aqua,.26f));
            DrawRing(p,39,41,0,360,56,aqua);
            for(int i=0;i<6;i++){
                float a=i*PI/3+(g.options.reduced?0:f.shield*.004f);
                diamond(p.x+40*cosf(a),p.y+40*sinf(a),4,paper);
            }
        }
        if(f.mend){
            float u=f.mend/85.f;
            for(int i=0;i<12;i++){
                float a=g.options.reduced?i/12.f:fmodf(i*.41f+1-u,1.f);
                diamond(p.x+(19+9*sinf(a*PI))*sinf(i*2.4f+a*2),p.y+30-83*a,2+3*sinf(a*PI),Fade(Color{146,255,168,255},u));
            }
            DrawRectangle(int(p.x)-2,int(p.y)-53,4,16,Fade(aqua,u));
            DrawRectangle(int(p.x)-8,int(p.y)-47,16,4,Fade(aqua,u));
        }
        if(f.step)DrawRing(p,29,32,0,360,40,Fade(SKYBLUE,.72f));
        drawStrike(f,h,g.options.reduced);
    }
    EndMode2D();
    if(g.fight.smith){
        auto& f=g.fight;
        DrawRectangleRounded({455,14,370,78},.25f,6,Fade(deep,.94f));
        text(ui,TextFormat("FERRIN    /    %d HP",f.worker.hp),640,34,18,gold,2,.5f);
        DrawRectangle(480,50,320*f.worker.hp/Combat::SmithLife,6,ORANGE);
        const char* hint=f.worker.action==Action::Turning?"Recovering   /   Strike":
            f.pattern==0?"Sweep   /   Guard":f.pattern==1?"Slam   /   Jump":"Sparks   /   Jump";
        text(ui,hint,640,72,17,paper,0,.5f);
    }
    if(g.screen==Screen::Intro)return;
    DrawRectangleGradientV(0,574,W,146,Fade(deep,0),Fade(deep,.93f));
    if(g.objectiveTime<=0){
        DrawRectangleGradientH(0,0,534,92,Fade(deep,.95f),Fade(deep,0));
        text(serif,names[room],33,29,28,paper,.6f);
        text(ui,g.objective(),34,62,19,gold);
    }
    combatHUD(g,ui,serif);
    keeperHUD(g,ui);
    if(g.practice)text(ui,g.keeper.gunner?"Practice   /   F8 retry":"Practice   /   F7 retry",33,114,19,gold);
    const auto& f=g.fight;
    DrawRectangleRounded({949,22,232,49},.22f,6,Fade(deep,.94f));
    DrawLineEx({965,58},{985,35},4,gold);
    if(f.hammer){
        DrawLineEx({976,29},{994,44},11,brass);
        diamond(985,36,5,aqua);
    }else{
        DrawLineEx({967,44},{979,54},3,gold);
        DrawLineEx({974,48},{989,31},4,paper);
    }
    text(ui,f.ferrin?"Ferrin":f.hammer?"Thunderfall":f.reinforced?"Reinforced Blade":"Bellrunner's Blade",1004,46,18,paper);
    if(g.ownsHammer || g.restored())text(ui,f.ferrin?"3":f.hammer?"2":"1",1168,46,17,gold,0,1);

    int slots=4+int(g.bell)+int(powered);
    float x=640-slots*101.f;
    auto card=[&](const char* key,const char* name,const char* state,int ticks,int total,bool active=false){
        Color c=active?gold:ticks?mist:aqua;
        DrawRectangleRounded({x,638,195,53},.24f,6,Fade(deep,.95f));
        DrawRectangleRounded({x+8,648,44,31},.32f,6,Color{32,53,68,255});
        text(ui,key,x+30,664,16,c,.2f,.5f);
        text(ui,name,x+61,654,16,paper);
        text(ui,state,x+61,676,15,c,.4f);
        if(active)diamond(x+178,664,7,gold);
        else if(ticks){
            DrawRing({x+178,664},6,8,0,360,24,brass);
            if(ticks<total)DrawRing({x+178,664},6,8,-90,270-360.f*ticks/total,24,mist);
        }
        else{
            DrawLineEx({x+170,664},{x+176,670},2,c);
            DrawLineEx({x+176,670},{x+185,657},2,c);
        }
        x+=202;
    };
    auto timeText=[](int n){return n?TextFormat("%.1f s",std::ceil(n/12.f)*.1):"Ready";};
    int shield=f.shield?f.shield:f.rearm;
    card("Auto","Shield",f.shield?TextFormat("Active %.1fs",f.shield/120.f):timeText(shield),shield,f.shield?720:2400,f.shield>0);
    card("Shift","Phantom Step",f.stepWait?timeText(f.stepWait):h.grounded?"Ready":"Land first",f.stepWait?f.stepWait:int(!h.grounded),240);
    card("R","Mend (50)",f.life==MaxLife?"Full health":f.energy<50?TextFormat("Need %d",50-f.energy):"Ready",
        f.life==MaxLife?50:std::max(0,50-f.energy),50);
    card("K",f.hammer?"Lightning":"Ember Slash",timeText(f.cooldown()),f.cooldown(),f.hammer?1440:720);
    if(g.bell)card("F","Chronobell",stop?TextFormat("Frozen %.1fs",f.stopped/120.f):timeText(g.recharge),
        stop?f.stopped:g.recharge,stop?600:3600,stop);
    if(powered)card("Q","Air dash",!h.canDash?"Land to refill":h.grounded?"Jump first":"Ready",!h.canDash || h.grounded,1);
    if(isDescent(room) && g.nearby()==1 && !g.fight.sealed(room) && !g.lockCleared()){
        DrawRectangleRounded({355,123,570,148},.16f,8,Fade(deep,.96f));
        text(ui,TextFormat("PRESSURE LOCK     %d / %d",g.turns,g.required()),640,151,19,gold,2,.5f);
        DrawRectangle(390,179,500,23,Color{43,68,79,255});
        DrawRectangle(390+5*(g.target()-7),179,75,23,aqua);
        for(int i=0;i<=100;i+=5)DrawRectangle(390+5*i,196,2,6,deep);
        int x=390+5*g.needle();
        DrawRectangle(x-4,172,9,36,deep);
        DrawRectangle(x-2,172,5,36,paper);
        text(ui,g.miss?"Missed   /   Try again":g.aligned()?"E   Turn now":"Press E when the needle reaches the blue band",
             640,237,21,g.miss?gold:g.aligned()?aqua:paper,.5f,.5f);
    }
}

inline void drawDistrict(const Game& g,Font ui,Font serif){
    auto link=[&](Vector2 a,Vector2 b,Color c){DrawLineEx(a,b,3,c);};
    for(int i=0;i<5;i++)link({425,161+78.f*i},{425,239+78.f*i},i==1 && !g.stairsOpen()?mist:brass);
    link({425,551},{683,551},brass);
    for(int i=7;i<RoomCount;i++){
        auto b=g.districtBox(i);
        if(g.discovered(g.districtRooms[i]))link({278,b.y+28},{313,b.y+28},aqua);
    }
    if(g.shortcut()){
        link({537,239},{683,239},aqua);
        link({683,239},{683,523},aqua);
        text(ui,"Lamp shortcut",674,401,16,aqua,.3f,1);
    }
    if(g.discoveries&TowerBit){
        link({537,239},{561,239},brass);
        link({561,239},{561,161},brass);
        text(ui,"Bell Tower  /  Locked",578,161,18,gold);
    }
    for(int i=0;i<RoomCount;i++){
        Room r=g.districtRooms[i];
        bool known=g.discovered(r), active=g.hero.room==r, focus=i==g.districtIndex;
        auto b=g.districtBox(i);
        Color c=focus?gold:active?aqua:known?paper:mist;
        DrawRectangleRec(b,focus?Color{45,58,63,255}:deep);
        DrawRectangleLinesEx(b,focus?2:1,Fade(c,focus?1.f:.56f));
        if(auto cache=cacheFor(r);known && cache){
            diamond(b.x+211,b.y+10,6,g.claimed(*cache)?aqua:gold);
            if(!g.claimed(*cache))diamond(b.x+211,b.y+10,3,deep);
        }
        if(active)diamond(b.x+15,b.y+27,6,aqua);
        text(ui,!known && sideRoom(r)?"?   Undiscovered":names[r],b.x+115,b.y+28,19,c,.3f,.5f);
    }
    Room r=g.districtRooms[g.districtIndex];
    bool hidden=sideRoom(r) && !g.discovered(r);
    text(ui,"ROUTE GUIDE",849,157,16,gold,3);
    text(serif,hidden?"Hidden passage":names[r],849,207,30,paper);
    if(hidden){
        text(ui,"Follow the clues in each room.",849,272,19,mist);
    }else{
        auto X=[r](float x){return 850+354*x/extent(r);};
        auto Y=[](float y){return 391+(y-530)*.32f;};
        for(auto b:terrain(r))if(b.y){
            float x=X(b.x),y=Y(b.y),w=X(b.x+b.w)-x;
            DrawRectangleRec({x,y,w,b.oneWay?5.f:410-y},Fade(aqua,.21f));
            link({x,y},{x+w,y},aqua);
        }
        for(auto& d:sites[r])diamond(X(d.x),Y(d.y)-8,5,gold);
        if(auto cache=cacheFor(r)){
            bool done=g.claimed(*cache);
            Color tint=done?aqua:gold;
            diamond(X(cache->site.x),Y(cache->site.y)-9,6,tint);
            text(ui,TextFormat("%s   /   %s",cache->site.label,done?"Claimed":g.guarded(*cache)?"Guarded":"Unclaimed"),849,536,18,tint);
            if(r==Canal)text(ui,g.guarded(*cache)?"Tidejaw active":done?"Tidejaw cleared   /   Sluice open":"Tidejaw cleared",849,570,17,mist);
        }
        if(r==g.hero.room)diamond(X(g.hero.x),Y(g.hero.feet())-17,7,paper);
        text(ui,r==g.hero.room?"YOU ARE HERE":g.discovered(r)?"EXPLORED":"UNEXPLORED",849,253,16,aqua,2);
        text(ui,"ROUTE",849,458,15,gold,2);
        const char* guide=sideRoom(r)?TextFormat("Both exits to %s",names[entrance(r).parent]):
            isDescent(r)?TextFormat("Waves cleared   %d / 2",std::clamp(g.fight.pipes-2*(r-Stairs),0,2)):
            r==Court?(g.stairsOpen()?"Service Stairs open":"Visit the Gallery first"):
            r==Gallery?(g.hero.hasCore?"Dash across the span":"Inspect the broken span"):
            g.shortcut()?"Lamp shortcut open":"Reach the valve";
        text(ui,guide,849,494,19,paper);
        for(auto& b:branches)if(b.parent==r && (g.discovered(b.room)||g.branchReady(b)))
            text(ui,TextFormat("Branch    /    %s",g.discovered(b.room)?names[b.room]:b.clue),849,539,18,g.discovered(b.room)?aqua:gold);
    }
    if(g.fight.lamp){
        diamond(68,616,6,aqua);
        text(ui,g.shortcut()?"Courtyard lamp   /   Pump shortcut active":"Courtyard lamp   /   Checkpoint active",86,616,17,aqua);
    }
    text(ui,"Left / Right   Change view      Up / Down   Inspect",58,667,18,mist);
    text(ui,"L   Mira's letter",975,667,19,gold,.3f,.5f);
    text(ui,"Tab   Close",1171,667,19,paper,.3f,.5f);
}
inline void drawMaterials(const Game& g,Font ui,Font serif){
    bool forged=g.fight.reinforced, station=g.screen==Screen::Play;
    DrawRectangle(0,0,W,H,Fade(deep,.83f));
    DrawRectangleGradientV(170,102,940,516,{25,43,56,255},deep);
    DrawRectangleLinesEx({170,102,940,516},2,brass);
    text(ui,"BLACKSMITH'S RUINS",220,150,17,gold,3);
    text(serif,"Materials",220,206,39,paper);
    text(serif,"Reinforced Blade",645,206,39,forged?aqua:paper);
    DrawLineEx({598,179},{598,511},1,brass);
    auto stock=[&](int i,const char* name,int n,Color c){
        int y=276+i*51;
        diamond(231,y,8,n?c:mist);
        text(ui,name,255,y,21,n?paper:mist);
        text(ui,TextFormat("%d",n),539,y,23,n?c:mist,0,1);
    };
    stock(0,"Brass Shards",g.brassStock(),gold);
    stock(1,"Resonant Steel",g.steelStock(),aqua);
    stock(2,"Chrono Fragment",g.claimed(*cacheFor(Vault)),aqua);
    stock(3,"Emberstone",g.claimed(*cacheFor(Chapel)),ORANGE);
    stock(4,"Ancient Bell Core",g.restored(),gold);
    text(ui,"THREEFOLD SLASH",645,269,16,gold,2);
    text(ui,"1 + 1 + 3   /   5 damage",645,309,25,aqua);
    text(ui,"Only the third blade hit gains +1.",645,349,19,paper);
    if(!forged){
        auto cost=[&](int y,const char* name,int have,int need){
            text(ui,name,645,y,20,paper);
            text(ui,TextFormat("%d / %d",have,need),1048,y,20,have>=need?aqua:gold,0,1);
        };
        cost(411,"Brass Shards",g.brassStock(),BladeBrass);
        cost(452,"Resonant Steel",g.steelStock(),BladeSteel);
    }
    DrawLineEx({220,518},{1058,518},1,brass);
    const char* status=forged?"Upgrade complete":g.forgeFailed?"Save failed. Nothing spent. Enter to retry.":
        !g.restored()?(station?"Enter   Challenge Ferrin, the Hollow Smith":"Defeat the Hollow Smith to restore the forge."):
        !g.fight.ferrin?"Select Ferrin with 3 to forge Arkaeon's blade.":
        !station?"Visit the anvil in Blacksmith's Ruins.":g.canForge()?"Enter   Spend 6 brass and 1 steel to reinforce":"Gather the missing materials.";
    text(ui,status,220,566,21,forged?aqua:gold);
    text(ui,"Esc   Close",1058,566,19,paper,0,1);
}
inline void drawMap(const Game& g,Font ui,Font serif){
    DrawRectangleGradientV(0,0,W,H,{17,37,52,255},{6,14,28,255});
    text(ui,"NEVERMORE     /     DISTRICT  01",60,35,16,gold,3);
    text(serif,"Old Courtyard District",58,81,44,paper);
    text(ui,g.fight.ferrin?"FERRIN":g.fight.hammer?"THUNDERFALL":g.fight.reinforced?"REINFORCED BLADE":"BELLRUNNER'S BLADE",1215,35,17,gold,2,1);
    text(ui,TextFormat("Energy %d / 100%s%s",g.fight.energy,g.bell?"    /    Chronobell":"",g.hero.hasCore?"    /    Air dash":""),1215,76,19,mist,.5f,1);
    DrawLineEx({60,110},{1220,110},1,brass);
    if(!g.practice)text(ui,"I   Materials & recipes",636,27,18,aqua,.5f,.5f);
    DrawRectangleRounded(Game::mapToggle,.25f,6,Fade(brass,.21f));
    text(ui,g.district?"<   Floor plans   >":"<   District routes   >",636,73,20,gold,.5f,.5f);
    if(g.district){drawDistrict(g,ui,serif);return;}
    Room selected=g.rows[g.mapRow];
    auto X=[](float x){return 96+714*x/extent(Court);};
    auto GX=[](float x){return 96+714*x/extent(Gallery);};
    for(int i=0;i<3;i++){
        Room r=g.rows[i];
        if(r==Pump){
            Room parent=sideRoom(g.hero.room)?entrance(g.hero.room).parent:g.hero.room;
            if(isDescent(parent))r=parent;
            else if(!g.shortcut())r=Room(Stairs+std::min(3,g.fight.pipes/2));
        }
        Rectangle box=g.mapBox(i);
        auto X=[r](float x){return 96+714*x/extent(r);};
        bool focus=g.rows[i]==selected, known=g.discovered(r);
        Color ink=focus?gold:known?aqua:mist;
        DrawRectangleRec(box,focus?Color{27,55,68,255}:Color{14,30,45,255});
        DrawRectangleLinesEx(box,focus?2:1,focus?gold:Fade(mist,.36f));
        float top=box.y, base=top+132;
        for(int j=1;j<20;j++)DrawLineEx({58+j*40.f,top+35},{58+j*40.f,base+9},1,Fade(mist,.07f));
        auto Y=[&](float y){return base+(y-523)*.23f;};
        text(serif,names[r],79,top+23,24,ink);
        text(ui,r==g.hero.room?"CURRENT ROOM":known?"EXPLORED":"UNEXPLORED",834,top+23,15,ink,2,1);
        for(auto b:terrain(r)){
            float x=X(b.x),y=b.y?Y(b.y):top+37;
            float bottom=b.y?base+9: Y(b.h);
            float width=714*b.w/extent(r);
            if(bottom<=y)continue;
            DrawRectangleRec({x,y,width,b.oneWay?6:bottom-y},Fade(ink,.22f));
            float edge=b.y?y:bottom;
            DrawLineEx({x,edge},{x+width,edge},3,ink);
        }
        auto door=[&](int j,const char* label){
            auto p=sites[r][j];
            float x=X(r==Pump && j && g.keeper.hp?g.keeper.center:p.x),y=Y(p.y);
            DrawRectangleLinesEx({x-6,y-19,12,19},2,ink);
            text(ui,label,x+(j?-12:12),y-12,16,paper,.4f,j?1:0);
        };
        door(0,r==Court?(g.shortcut()?"Pump":g.stairsOpen()?"Stairs":"Locked"):"Court");
        door(1,r==Gallery?"Lift":r==Court?"Gallery":r==Valve?"Valve":isDescent(r)?"Next":g.keeper.hp?(g.keeper.gunner?"Ironspitter":"Keeper"):"Core");
        if(r==Court){
            diamond(X(LampX),base-9,7,g.fight.lamp?aqua:brass);
            text(ui,"Lamp",X(LampX)+12,base-10,15,paper);
        }
        if(r==Gallery){
            for(int j=1;j<12;j++)diamond(X(GapLeft+j*24),Y(451)-14*sinf(PI*j/12),2,g.hero.hasCore?aqua:brass);
            text(ui,g.hero.hasCore?"Dash":"Broken span",X(968),Y(451)-33,16,gold,.5f,.5f);
        }
        if(r==Court && g.bellVisible()){
            bellIcon({X(Game::BellX),base-17});
            text(ui,"Chronobell",X(Game::BellX)-26,base-19,15,gold,.3f,1);
        }
        if(g.workshop(r)){
            diamond(X(295),Y(r==Court?523:379)-16,8,gold);
            text(ui,"Workshop",X(295)+12,Y(r==Court?523:379)-28,15,gold);
        }
        for(auto& b:branches)if(b.parent==r && g.discovered(b.room))
            diamond(X(float(b.x)),Y(float(b.y))-9,6,aqua);
        if(r==g.hero.room){
            float x=X(g.hero.x),y=std::clamp(Y(g.hero.feet())-10,top+42,base);
            DrawCircleV({x,y},11,deep);
            diamond(x,y,9,gold);diamond(x,y,4,paper);
        }
    }
    // Paired exit routes run around the edges of the floor plans.
    for(int j=0;j<2;j++){
        float y=128+168.f*j;
        Color c=selected==Court || selected==g.rows[j*2]?gold:brass;

        Vector2 a{X(j?110:1400),y+(j?132:245)},b{j?96+714.f*135/extent(Pump):GX(135),y+(j?284:130)};
        float mid=y+161;
        if(j){
            Vector2 path[]={a,{a.x,mid},{76,mid},{76,b.y+12},{b.x,b.y+12},b};
            for(int k=1;k<6;k++)DrawLineEx(path[k-1],path[k],2,c);
            diamond(76,mid,4,c);
            continue;
        }
        for(auto p:{a,b}){
            DrawLineEx({p.x,p.y},{p.x,mid},2,Fade(c,.64f));
            diamond(p.x,p.y,4,c);
        }
        DrawLineEx({a.x,mid},{b.x,mid},2,c);
        diamond((a.x+b.x)/2,mid,5,c);
    }
    if(g.hero.hasCore){
        for(auto p:{Vector2{X(810),429},Vector2{X(595),429},Vector2{X(770),393},Vector2{X(987),374},Vector2{X(1330),374},Vector2{GX(135),257},Vector2{GX(LiftX),244}})
            diamond(p.x,p.y,5,aqua);
        DrawLineEx({X(1400),373},{X(1400),289},3,aqua);
        DrawLineEx({X(1400),289},{GX(135),289},3,aqua);
        DrawLineEx({GX(135),289},{GX(135),258},3,aqua);
    }
    if(g.shortcut()){
        DrawLineEx({X(LampX),430},{X(LampX),583},2,aqua);
        DrawLineEx({X(LampX),583},{96+714.f*1300/extent(Pump),583},2,aqua);
        diamond(96+714.f*1300/extent(Pump),583,6,aqua);
    }
    float left=889;
    text(ui,"ROOM GUIDE",left,156,16,gold,3);
    text(serif,names[selected],left,201,32,paper);
    auto line=[&](float y,const char* label,const char* value){
        text(ui,label,left,y,15,mist,2);
        text(ui,value,left,y+30,19,paper);
    };
    if(selected==Court){
        line(257,"CRAWLERS",g.fight.cleared()?"Both defeated":g.fight.second?"One remaining":"Two remaining");
        line(348,"CHECKPOINT",g.fight.lamp?"Lamp lit":"Lamp unlit");
        line(439,"ROUTE",g.bellVisible()?"Chronobell left of the lamp":g.workshop(Court)?"Workshop by the left exit":g.stairsOpen()?"Take the left exit":"Climb the steps to the Gallery.");
    }else if(selected==Gallery){
        line(257,"DEFENDERS",g.fight.span()==2?"Cleared":g.fight.span()?"Vent Wisp":"Brass Crawler and Vent Wisp");
        line(348,"BROKEN SPAN",g.hero.hasCore?"Jump, then dash with Q.":"Restore pressure at the pump.");
        line(439,"LIFT",g.completed?"Reached":"Beyond the far landing");
    }else{
        line(257,"PRESSURE CORE",g.hero.hasCore?"Online":!g.keeper.hp?"Ready to collect":"Dormant");
        line(348,"ACCESS",!g.stairsOpen()?"Inspect the Gallery span first":g.workshop(Stairs) && !g.shortcut()?"Workshop on the service stairs":g.hero.hasCore?"Lamp > Gallery > Lift":g.shortcut()?"Lamp shortcut open":"Left of the Courtyard lamp");
        line(439,"FOLLOW THE PIPES",TextFormat("%d / 8 waves cleared",std::min(g.fight.pipes,8)));
        for(int i=0;i<8;i++)diamond(left+10+i*33,504,7,i<g.fight.pipes?aqua:brass);
    }
    DrawLineEx({left,527},{1220,527},1,brass);
    diamond(left+9,560,8,gold);
    text(ui,"Arkaeon",left+31,560,18,paper);
    DrawRectangleLinesEx({left+3,588,12,18},2,aqua);
    text(ui,"Connecting door",left+31,598,18,paper);
    text(ui,"Click a room or use Up / Down to inspect",60,671,20,mist);
    text(ui,"L   Mira's letter",973,671,20,gold,1,.5f);
    text(ui,"Tab   Close",1171,671,20,paper,1,.5f);
}
