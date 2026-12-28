#pragma once

// Back to front: painted distance, hanging machinery, room fixtures, then collision art.
namespace scenery {
constexpr Color iron{13,26,42,255}, bronze{131,84,54,255}, rim{201,150,86,255};
inline Color light(Room room){
    switch(room){
    case Chapel:return {195,171,255,255};
    case Gallery:case Stairs:return {175,218,255,255};
    case Flues:return {243,182,198,255};
    case Forge:case Boilers:return {255,136,55,255};
    case Canal:case Pump:case Valve:return aqua;
    default:return gold;
    }
}
inline void lantern(float x,float y,Color c,float t){
    float strength=.33f+.03f*sinf(t*3+x)+.02f*sinf(t*5);
    DrawCircleGradient({x,y},86,Fade(c,strength),Fade(c,0));
    DrawCircleGradient({x,y},35,Fade(c,.54f),Fade(c,0));
    DrawPoly({x,y},4,17,0,iron);
    DrawRectangle(int(x)-11,int(y)-14,22,30,iron);
    DrawRectangle(int(x)-8,int(y)-11,16,23,c);
    DrawRectangle(int(x)-4,int(y)-9,8,19,paper);
    for(int s:{-1,1}){
        DrawRectangle(int(x)-13,int(y)+s*13,26,3,rim);
        DrawRectangle(int(x)+s*6,int(y)-11,2,23,bronze);
    }
    diamond(x,y+19,4,rim);
}
inline void wheel(Vector2 p,float r,float angle){
    for(int i=0;i<16;i++){
        float a=angle+i*PI/8;
        Vector2 d{cosf(a),sinf(a)};
        DrawRectanglePro({p.x+d.x*r,p.y+d.y*r,15,12},{7,6},a*RAD2DEG,iron);
        if(i%2==0)DrawLineEx(p,{p.x+d.x*r,p.y+d.y*r},6,iron);
    }
    DrawRing(p,r-11,r+1,0,360,48,iron);
    DrawRing(p,r-7,r-5,0,360,48,bronze);
    DrawCircleV(p,14,iron);
    DrawCircleV(p,8,bronze);
    diamond(p.x,p.y,5,iron);
}
inline void steam(float x,float y,float t,float scale){
    for(int j=0;j<6;j++){
        float u=fmodf(t*.38f+j/6.f,1.f);
        Vector2 p{x+scale*(u*19+8*sinf(9*u)),y-scale*160*u};
        DrawCircleGradient(p,(12+53*u)*scale,Fade(mist,.31f*(1-u)),Fade(mist,0));
    }
}
inline void banner(float x,float y,float t){
    DrawRectangle(int(x)-31,int(y)-2,62,6,bronze);
    for(int i=0;i<24;i++){
        float u=i/23.f;
        float shift=14*u*sinf(4*u-t*1.8f);
        float edge=i>19?(i-19)*4.f:0.f;
        DrawRectangleRec({x-22+shift,y+i*5.f,44-edge,5.5f},i==2||i==18?rim:Color{103,42,56,255});
        DrawRectangleRec({x-19+shift,y+i*5.f,2,5},rim);
    }
    diamond(x+5*sinf(1.6f-t*1.8f),y+49,12,rim);
    diamond(x+5*sinf(1.6f-t*1.8f),y+49,7,iron);
}
inline void background(const Game& g,Texture2D texture,float t){
    Room r=g.hero.room;
    bool sheet=sideRoom(r)||isDescent(r);
    int cell=sideRoom(r)?r-Vault:isDescent(r)?r-Stairs:0;
    float w=texture.width/(sheet?2.f:1.f), h=texture.height/(sheet?2.f:1.f);
    float scroll=g.options.reduced?0:g.cameraX-extent(r)*.5f;
    float rise=g.options.reduced?0:g.cameraY-320;
    // Limit the crop to the inside of each painting, including the mipmap footprint.
    float sx=.06f+std::clamp(scroll*.000075f,-.052f,.052f);
    float sy=sheet?.052f+std::clamp(rise*.00017f,-.04f,.04f):0;
    Rectangle src{(cell%2+sx)*w,(cell/2+sy)*h,.88f*w,h*(sheet?.89f:r==Court?.702f:.91f)};
    DrawTexturePro(texture,src,{0,0,W,H},{},0,r==Gallery?Color{149,188,222,255}:WHITE);
    Color c=light(r);
    DrawRectangleGradientV(0,0,W,H,Fade(deep,.08f),Fade(deep,r==Court?.41f:.72f));
    DrawRectangleGradientH(0,0,184,H,Fade(deep,.38f),Fade(deep,0));
    DrawRectangleGradientH(W-184,0,184,H,Fade(deep,0),Fade(deep,.38f));
    if(r==Forge || r==Boilers)
        DrawCircleGradient({(r==Forge?622.f:829.f)-scroll*.09f,415},258,Fade(ORANGE,.20f+.04f*sinf(t*3)),Fade(ORANGE,0));
    if(r==Chapel || r==Gallery || r==Flues || r==Canal || r==Vault){
        float x=730-scroll*.16f;
        for(int i=0;i<4;i++){
            float a=x+i*66;
            DrawTriangle({a,0},{a-368,583},{a-268,583},Fade(c,.047f+.012f*sinf(t+i)));
        }
    }
    // Suspended fittings travel faster than the painted distance but slower than terrain.
    for(int i=-1;i<5;i++){
        float x=128+i*412-scroll*.47f;
        if(x<-110 || x>1390)continue;
        float y=100+48*(i&1)-rise*.22f;
        if(r==Court || r==Gallery){
            DrawLineEx({x,0},{x,y},3,iron);
            banner(x,y,t+i);
        }else if(r==Stairs || r==Forge || r==Pump || r==Valve){
            float angle=t*(i%2?-.28f:.28f);
            y+=42;
            wheel({x,y-75},54,angle);
            float lift=22*sinf(t*.7f+i);
            for(int s:{-1,1}){
                float cy=y+59+s*lift;
                float cx=x+49*s;
                DrawLineEx({cx,y-75},{cx,cy},4,iron);
                for(int j=0;j<11;j++){
                    float py=cy-9-j*12;
                    if(py>y-75)DrawRectangleLinesEx({cx-4,py,8,10},2,bronze);
                }
                if(s<0)lantern(cx,cy,gold,t);
                else{
                    DrawRectangle(int(cx)-9,int(cy),18,38,iron);
                    for(int k:{3,30})DrawRectangle(int(cx)-10,int(cy)+k,20,4,bronze);
                }
            }
        }else if(r!=Chapel && r!=Vault){
            x+=5*sinf(t*.8f+i);
            DrawLineEx({x-5*sinf(t*.8f+i),0},{x,y+47},3,iron);
            lantern(x,y+47,r==Canal?gold:c,t);
        }
    }
    if(g.options.reduced)return;
    bool rain=r==Court || r==Gallery;
    for(int i=0;i<(rain?105:60);i++){
        float seed=i*73.57f;
        float speed=(rain?345.f:-25.f)*(1+(i%4)*.16f);
        float y=fmodf(seed+t*speed,760);
        if(y<0)y+=760;
        float x=fmodf(1700+seed*2.63f+sinf(i+t)*(rain?3:18)-scroll*(.31f+i%4*.16f),W);
        if(rain)DrawLineV({x,y},{x-3,y+11},{229,246,255,93});
        else DrawCircleV({x,y},i%3==0?1.7f:1,Fade(c,.48f+.19f*sinf(i+t*2)));
    }
}
inline void fixtures(const Game& g,float t){
    Room r=g.hero.room;
    Color c=light(r);
    if(r==Canal){
        // The surface is below the lowest landing. Short broken streaks mirror the lamps.
        DrawRectangleGradientV(0,525,1800,300,{24,106,115,232},deep);
        for(int i=0;i<90;i++){
            float x=i*20.f,y=524+3*sinf(i*.5f+t*2);
            DrawRectangleRec({x,y,20,5},Fade(aqua,.5f));
            DrawRectangleRec({x+6*sinf(t+i),y+12+(i*31)%54,18,2},Fade(aqua,.26f));
        }
        for(float x:{351.f,720.f,1074.f,1377.f}){
            DrawLineEx({x,12},{x,327},2,iron);
            lantern(x,338,gold,t);
            for(int j=0;j<13;j++){
                float width=23+15*sinf(j*1.8f-t*2);
                DrawRectangleRec({x-width/2+7*sinf(j+t),531+6.f*j,width,3},Fade(gold,.61f-j*.042f));
            }
        }
    }
    if(r==Forge){
        DrawCircleGradient({852,370},145,Fade(ORANGE,.48f+.06f*sinf(t*4)),Fade(ORANGE,0));
        DrawRectangle(807,350,88,62,iron);
        for(int i=0;i<6;i++){
            float u=fmodf(t*.85f+i*.17f,1.f);
            DrawLineEx({825+42*u,322-46*u},{825+42*u,319-46*u},2,Fade(gold,1-u));
        }
        DrawRectangle(786,333,132,23,bronze);
        DrawTriangle({918,333},{918,356},{964,333},bronze);
        DrawRectangle(786,330,132,4,gold);
        DrawRectangle(793,401,116,11,bronze);
        steam(873,335,t,.63f);
    }
    if(isDescent(r)){
        for(int x=205;x<extent(r);x+=486){
            if(std::abs(x-g.cameraX)>788)continue;
            DrawCircleV({float(x),207},26,iron);
            DrawCircleV({float(x),207},23,bronze);
            DrawCircleV({float(x),207},19,deep);
            for(int j=0;j<7;j++){
                float a=PI*(1+j/6.f);
                DrawCircleV({x+15*cosf(a),207+15*sinf(a)},1.6f,c);
            }
            float a=4.48f+.51f*sinf(t*1.53f+x);
            DrawLineEx({float(x),207},{x+14*cosf(a),207+14*sinf(a)},2,gold);
            diamond(x,207,3,paper);
            if(r==Flues || r==Boilers)steam(x+85,186,t+x,.9f);
        }
    }
    if(r==Pump){
        for(int x:{312,1044,1316,2550}){
            if(std::abs(g.cameraX-x)>910)continue;
            float y=110+35*cosf(t*1.5f+x);
            DrawRectangle(x-11,-170,22,int(y)+170,iron);
            DrawRectangle(x-6,-170,6,int(y)+170,bronze);
            DrawRectangleRec({float(x-34),y,68,25},iron);
            DrawRectangleRec({float(x-32),y+5,64,5},rim);
            steam(x+32,y+6,t+x,.62f);
        }
    }
    if(r==Vault || r==Chapel){
        for(auto b:terrain(r))if(b.oneWay){
            float x=b.x+b.w*.5f;
            DrawCircleGradient({x,b.y-8},65,Fade(c,.26f),Fade(c,0));
            for(int j=-1;j<2;j++){
                int y=int(b.y)-14+(j?5:0);
                DrawRectangle(int(x)+j*8-2,y,4,int(b.y)-y,bronze);
                DrawEllipse(int(x)+j*8,y-3,2,4+.7f*sinf(t*4+x+j),gold);
            }
        }
    }
    for(auto b:branches)if(r==b.parent && g.branchReady(b)){
        for(int s:{-1,1}){
            float x=float(b.x+36*s),y=float(b.y);
            if(r==Court || r==Valve){
                for(int i=0;i<4;i++)DrawRectangle(int(x)+s*i*7,int(y)-7,4,7,bronze);
            }else if(r==Boilers){
                DrawLineEx({x,y-6},{x+9*s,y-24},3,rim);
                DrawLineEx({x+3*s,y-28},{x+16*s,y-21},6,rim);
            }else if(r==Gallery){
                DrawRing({x,y-28},9,12,180,360,12,rim);
                DrawRectangle(int(x)-12,int(y)-28,24,5,rim);
            }
        }
        Color glow=g.discovered(b.room)?aqua:gold;
        if(r==Court && g.voice.current==Dialogue::Draft && !g.options.reduced && !g.fight.stopped){
            for(int i=0;i<16;i++){
                float u=fmodf(t*.68f+i*.317f,1.f);
                DrawCircleV({b.x-105*u,b.y-15-35*u+8*sinf(i+u*5)},2,Fade(paper,1-u));
            }
        }
        DrawCircleGradient({float(b.x),b.y-31.f},82,Fade(glow,.34f),Fade(glow,0));
        if(!g.options.reduced)for(int i=0;i<9;i++){
            float u=fmodf(i*.37f+t*.46f,1.f);
            DrawCircleV({b.x+34*sinf(i+u*3),b.y-8-47*u},1.6f,Fade(glow,1-u));
        }
    }
}
} // namespace scenery
