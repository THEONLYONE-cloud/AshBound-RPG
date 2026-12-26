inline void drawCrawler(const Combat& f, float t,bool gallery=false,bool pair=false) {
    auto& b=pair?f.worker:gallery?f.sentry:f.bug;
    float floorY=gallery?451.f:Ground;
    if(!b.hp && !f.flash)return;
    float x=b.x;
    float lockTime=pair?Crawler::PairLock:Crawler::SoloLock;
    float coil=b.action==Action::Locked?1-b.remaining/lockTime:0;
    float roll=b.action==Action::Turning?std::max(0.f,(b.remaining-80)/48.f):0;
    float entry=gallery?0:f.arrival/84.f;
    x+=entry*entry*240-b.direction*coil*7+coil*coil*2*sinf(61*t);
    bool locked=b.action==Action::Locked;
    bool rushing=b.action==Action::Charging;
    bool stunned=b.action==Action::Stunned;
    bool walking=b.action==Action::Tracking;
    float y=floorY-(locked?17:rushing?19:stunned?15:23)+(walking?2.6f*sinf(t*18):rushing?1.8f*sinf(t*44):2*sinf(t*4))
        +coil*4-9*sinf(PI*roll)-5*entry*std::abs(sinf(t*14));
    if(rushing || entry>0)for(int i=0;i<7;i++){
        float u=fmodf(t*3+i*.143f,1.f);
        DrawCircleV({x-b.direction*(25+u*73),floorY-4-17*sinf(u*PI)},2+6*u,Fade(mist,.65f*(1-u)));
    }
    Color shell=f.flash && !entry?paper:Color{213,122,41,255};
    Color lens=locked || rushing ? Color{255,78,35,255}:aqua;
    DrawEllipse(int(x),floorY-1,41,5,Fade(deep,.58f));
    for(int side:{-1,1})for(int j=0;j<2;j++){
        float step=(walking || rushing || entry>0)?sinf((walking?17:36)*t+j*PI+side*PI/2):0;
        Vector2 hip{x+side*(8+7.f*j),y};
        Vector2 knee{x+side*(18+10.f*j+coil*6),y-5+step*5};
        Vector2 toe{x+side*(22+13.f*j+step*5),floorY-4-std::max(0.f,step*6)};
        DrawLineEx(hip,knee,7,deep);
        DrawLineEx(knee,toe,6,deep);
        DrawLineEx(knee,toe,2,brass);
        DrawCircleV(knee,4,deep);DrawCircleV(knee,2,gold);
        DrawRectanglePro({toe.x,toe.y,12,6},{6,2},0,deep);
        if(locked)DrawRectangle(int(toe.x)-6,floorY-4,12,3,lens);
    }
    DrawEllipse(int(x),int(y-2),28,21,deep);
    DrawEllipse(int(x),int(y-4),25,17,shell);
    DrawEllipse(int(x),int(y-9),21,10,gold);
    DrawEllipse(int(x),int(y-6),22,10,shell);
    for(int s:{-1,1}) {
        DrawLineEx({x+s*6,y-20},{x+s*12,y+8},3,deep);
        DrawCircleV({x+s*14,y-10},2,paper);
    }
    DrawRectangleRounded({x-27,y-6,54,14},.8f,8,deep);
    float eye=x+15*b.direction;
    DrawCircleV({eye,y},10,deep);
    for(int j=0;j<3;j++){
        float dx=(j-1)*9.f;
        DrawLineEx({x+dx-2,y-20},{x+dx+1,y-11},3,brass);
        if(locked || rushing)DrawLineEx({x+dx-2,y-20},{x+dx+1,y-20+9*(rushing?1:coil)},2,lens);
    }
    DrawCircleV({eye,y},8,brass);
    DrawCircleV({eye,y},6,deep);
    DrawCircleV({eye,y},locked?3+coil*2:4,lens);
    DrawCircleGradient({eye,y},14,Fade(lens,.65f),Fade(lens,0));
    for(int i=0;i<Armor;i++){
        DrawRectangle(int(x)-24+i*12,floorY-59,12,7,deep);
        if(i<b.hp)DrawRectangle(int(x)-23+i*12,floorY-58,10,5,gold);
    }
    if(locked){
        float amount=1-b.remaining/lockTime;
        float end=std::clamp(b.x+270*b.direction,pair?465.f:gallery?379.f:40.f,
                             pair?1080.f:gallery?519.f:Right-40);
        DrawLineEx({b.x,floorY-2},{end,floorY-2},5,deep);
        DrawLineEx({b.x,floorY-2},{end,floorY-2},3,Fade(lens,.45f));
        DrawLineEx({b.x,floorY-2},{b.x+(end-b.x)*amount,floorY-2},3,lens);
        diamond(end,floorY-3,5,lens);
        DrawRectangle(int(x)-23,floorY-64,int(46*amount),3,lens);
        for(int i=0;i<3;i++){
            float dx=x+(39+i*14)*b.direction;
            Vector2 tip={dx+b.direction*6,y};
            DrawLineEx({dx,y-6},tip,3,deep);
            DrawLineEx({dx,y+6},tip,3,deep);
        }
    }
    if(stunned)for(int i=0;i<3;i++)diamond(x+16*sinf(t*6+i*2.1f),y-36+4*cosf(t*6+i*2.1f),4,aqua);
    if(rushing)for(int i=0;i<3;i++)DrawLineEx({x-23*b.direction,y+i*6},{x-(48+10*i)*b.direction,y+i*6},2,gold);
}

inline void drawWisp(const Combat& f,float t,bool pair=false){
    float wx=pair?f.spiritX():575.f;
    int n=f.cycle;
    if(n && n<142){
        float x=f.vent;
        Color warn=n<102?gold:paper;
        DrawRectangle(int(x)-38,213,76,238,Fade(deep,.32f));
        for(int i=-3;i<=3;i++)
            DrawLineEx({x+i*10-4,449},{x+i*10+4,436},5,warn);
        for(int s:{-1,1})DrawLineEx({x+s*38,451},{x+s*38,213},2,warn);
        if(n>=102)for(int i=0;i<26;i++){
            float u=fmodf((n-102)*.065f+i*.17f,1.f);
            DrawCircleV({x+15*sinf(i*4+t*9),445-228*u},13+11*u,Fade(paper,.72f*(1-u)));
        }
    }
    float drop=f.wispDrop(pair);
    float y=304+116*drop+4*sinf(t*5);
    Color c=f.cooling()?aqua:gold;
    DrawCircleGradient({wx,y},55,Fade(c,.85f),Fade(c,0));
    int count=pair?f.spiritLife():3;
    for(int i=0;i<count;i++){
        float x=wx+12*(i-(count-1)*.5f);
        DrawLineBezier({x,y-12},{x+10*sinf(t*6+i),y-36-8*cosf(t*4+i)},4,paper);
        diamond(x,y-56,6,deep);
        if(i<(pair?f.spirit:f.wisp))diamond(x,y-56,4,c);
    }
    for(int i=0;i<9;i++){
        float a=i*2.4f+t*(f.cooling()?1:3);
        float u=fmodf(t*.73f+i*.11f,1.f);
        DrawCircleV({wx+cosf(a)*(20+u*16),y+12*sinf(a)-45*u},3*(1-u),Fade(c,1-u));
    }
    for(int side:{-1,1}){
        float spread=side*(26+5*sinf(t*7)-drop*8);
        DrawLineBezier({wx,y},{wx+spread,y-12+20*drop},6,deep);
        diamond(wx+spread,y-12+20*drop,6,c);
    }
    DrawCircleV({wx,y},21,deep);
    DrawRing({wx,y},16,19,t*75,t*75+275,32,c);
    diamond(wx,y,10,c);
    diamond(wx,y,5,paper);
}
inline void pipeMark(float x,float y,bool powered){
    Color c=powered?aqua:gold;
    DrawCircleV({x,y},19,deep);
    DrawRing({x,y},16,18,0,360,32,c);
    DrawLineEx({x-11,y-4},{x+4,y-4},6,c);
    DrawLineEx({x+4,y-7},{x+4,y+10},6,c);
    DrawLineEx({x,y+9},{x+8,y+9},3,paper);
}
inline void drawStrike(const Combat& f,const Runner& h,bool reduced){
    if(f.casting() && f.attack>=40){
        Vector2 p=f.hammerHead(h);
        float u=(80-f.attack)/40.f;
        DrawCircleGradient(p,18+u*29,Fade(aqua,.9f),Fade(SKYBLUE,0));
        DrawRing(p,7+u*6,9+u*6,0,360,24,WHITE);
        if(!reduced)for(int i=0;i<7;i++){
            float a=i*2*PI/7+u*4;
            DrawLineEx({p.x+12*cosf(a),p.y+12*sinf(a)},{p.x+28*cosf(a+.3f),p.y+28*sinf(a+.3f)},2,aqua);
        }
    }
    if(f.flying || f.arcTicks){
        float phase=reduced?0:float(f.flying?f.flight/4:f.arcTicks/5);
        float glow=f.flying?1.f:f.arcTicks/30.f;
        for(int j=0;j<(f.flying?1:f.arcs);j++){
            Vector2 a=f.flying?f.origin:f.bolts[j],b=f.flying?f.bolt:f.bolts[j+1];
            float dx=b.x-a.x,dy=b.y-a.y,len=std::max(1.f,std::hypot(dx,dy));
            float tail=j?1.f:std::min(1.f,185/len);
            Vector2 last{b.x-dx*tail,b.y-dy*tail};
            int count=std::max(2,int(len*tail/12));
            for(int i=1;i<=count;i++){
                float u=float(i)/count;
                float noise=i==count?0:std::min(12.f,len*.15f)*sinf(i*4.2f+phase*2);
                Vector2 p{b.x-dx*tail*(1-u)-dy/len*noise,b.y-dy*tail*(1-u)+dx/len*noise};
                float alpha=glow*(j?1.f:.24f+.76f*u);
                DrawLineEx(last,p,14,Fade(BLUE,.33f*alpha));
                DrawLineEx(last,p,7,Fade(aqua,alpha));
                DrawLineEx(last,p,3,Fade(WHITE,alpha));
                if(i%4==2 && !reduced){
                    Vector2 fork{p.x-dx/len*16,p.y+noise*2};
                    DrawLineEx(p,fork,2,Fade(aqua,alpha));
                    DrawLineEx(fork,{fork.x-14*f.dir,fork.y+noise},1,Fade(WHITE,alpha));
                }
                last=p;
            }
            DrawCircleGradient(b,36,Fade(aqua,.65f*glow),Fade(SKYBLUE,0));
            diamond(b.x,b.y,10,Fade(WHITE,glow));
            if(!f.flying)DrawRing(b,32*(1-glow),35*(1-glow)+2,0,360,28,Fade(aqua,glow));
        }
    }
    if(f.inArc() && !f.casting()){
        float arc=f.hammer?(40-f.attack)*4.f:(30-f.attack)*6.f;
        float start=h.facing>0?-86+arc:206-arc;
        Vector2 center={h.x+12*h.facing,h.feet()-25};
        if(f.special){
            for(int i=0;i<8;i++){
                float edge=62-18*sinf((i+.5f)*PI/8);
                DrawRing(center,edge,72,start-10+i*11,start+1+i*11,5,Fade(ORANGE,.44f));
            }
            DrawRing(center,64,73,start-10,start+78,32,gold);
            DrawRing(center,71,74,start,start+68,32,paper);
        }
        DrawRing(center,35,53,start,start+60,22,Fade(f.hammer?gold:aqua,.42f));
        DrawRing(center,50,53,start,start+60,22,paper);
    }
    if(f.guard || f.counter){
        int start=h.facing==1?-55:125;
        DrawRing({h.x,h.feet()-28},33,36,float(start),float(start+110),24,f.counter?paper:f.guard<=28?aqua:gold);
    }
    if(f.spark){
        float u=1-f.spark/29.f;
        for(int i=0;i<(reduced?5:14);i++){
            float a=i*2.4f;
            Vector2 dir{cosf(a),sinf(a)};
            float d=reduced?12:6+u*(26+(i%4)*10);
            Vector2 p{f.sparkX+dir.x*d,(h.room==Pump?387.f:h.room!=Court?451.f:Ground)-27+dir.y*d+19*u*u};
            DrawLineEx(p,{p.x+dir.x*10,p.y+dir.y*10},2,Fade(f.cool?aqua:gold,1-u));
        }
    }
}

inline void combatHUD(const Game& g,Font ui, Font serif){
    const Combat& f=g.fight;
    DrawRectangleRounded({26,148,214,78},.2f,6,Fade(deep,.93f));
    for(int i=0;i<MaxLife;i++){
        float x=49+30*i;
        diamond(x,168,14,brass);
        diamond(x,168,11,i<f.life?gold:deep);
        if(i<f.life)diamond(x,168,4,paper);
    }
    text(ui,TextFormat("%d / 5",f.life),227,168,16,paper,.3f,1);
    for(int j=0;j<2;j++){
        int x=39+97*j;
        DrawRectangle(x,188,92,6,Color{48,72,84,255});
        DrawRectangle(x,188,92*std::clamp(f.energy-50*j,0,50)/50,6,aqua);
    }
    text(ui,"ENERGY",39,210,14,mist,2);
    text(ui,TextFormat("%d / 100",f.energy),227,210,16,paper,.4f,1);
    if(g.hero.room==Pump)return;
    bool gallery=g.hero.room==Gallery;
    bool pair=g.hero.room>=Stairs;
    auto& enemy=pair?f.worker:gallery?f.sentry:f.bug;
    if(f.fallen){
        DrawRectangle(0,0,W,H,Fade(deep,std::min(.78f,f.fallen*.008f)));
        text(serif,f.lamp?"Returning to the lamp":"Returning to the gate",640,320,36,paper,1,.5f);
        return;
    }
    if(!g.help || g.toastTime>0)return;
    const char* cue=nullptr;
    if(pair && (!f.sealed(g.hero.room) || f.delay))return;
    if(enemy.action==Action::Locked || enemy.action==Action::Charging)cue="Charge   /   Jump or time your guard";
    else if(enemy.action==Action::Stunned && enemy.riposte)cue=f.hammer?"Parried   /   Strike with J":"Parried   /   J for double damage";
    else if(pair && f.spirit && f.cycle>=330)cue="Track the Wisp   /   Dodge the next vent";
    else if(pair && f.spirit && f.cycle && f.cycle<142)cue="Step clear of the stripes";
    else if(pair && f.spirit && f.cooling() && enemy.action!=Action::Locked)cue="Wisp cooling   /   Strike with J";
    else if(gallery && f.span()==1)cue=f.cooling()?"Cooling   /   Strike with J":"Move off the stripes!";
    else if(enemy.action==Action::Stunned)cue="Parried!   Strike with J";
    else if(enemy.action==Action::Turning)cue="Strike while it turns";
    else if(f.atLamp(g.hero))cue=g.shortcut()?"E   Rest and enter Pump Chamber":f.lamp?"E   Rest at lamp":"E   Light checkpoint";
    else if(enemy.hp)cue="J   Strike      S   Guard";
    if(cue){
        float w=MeasureTextEx(ui,cue,23,0).x+52;
        DrawRectangleRounded({640-w/2,592,w,39},.35f,6,Fade(deep,.9f));
        text(ui,cue,640,611,23,gold,0,.5f);
    }
}
