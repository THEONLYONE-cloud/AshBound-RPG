// Frame origins follow the torso, so a reaching hammer does not slide the feet.
inline void drawFerrin(const Texture2D (&atlas)[4],int pose,float x,float y,int facing,Color tint=WHITE,float scale=1){
    struct Frame{Rectangle source;float pivot,height;};
    static constexpr Frame frames[]={
        {{165,73,353,486},183,68},{{651,129,496,430},295,60},
        {{162,643,342,546},162,77},{{622,786,526,411},343,57},
        {{57,27,332,347},160,65},{{470,27,307,365},130,68},{{886,27,321,365},149,68},
        {{92,412,269,325},115,61},{{443,429,336,334},166,63},{{878,443,313,369},165,69},
        {{72,836,291,361},133,67},{{444,842,338,362},190,68},{{818,875,424,324},203,60}
    };
    auto frame=frames[pose];
    float ratio=frame.height*scale/frame.source.height;
    float w=frame.source.width*ratio,h=frame.height*scale;
    float origin=frame.pivot*ratio;
    if(facing>0){frame.source.width*=-1;origin=w-origin;}
    DrawTexturePro(atlas[pose<4?2:3],frame.source,{x,y,w,h},{origin,h},0,tint);
}
inline int ferrinPose(const Combat& f,const Runner& h){
    if(f.hurt)return 11;
    if(h.dashTicks || f.step)return 12;
    if(f.guard || f.counter)return 10;
    if(f.attack){
        if(f.dive)return h.grounded?3:9;
        if(f.attack>40)return 2;
        return f.combo==2 || f.charged?3:1;
    }
    if(!h.grounded)return h.vy>0?7:8;
    constexpr int gait[]={4,5,6,5};
    return std::abs(h.vx)>12?gait[int(h.stride/10)%4]:0;
}
inline void drawSmith(const Texture2D (&atlas)[4],const Combat& f,float t){
    auto& b=f.worker;
    float x=b.x,d=b.direction;
    bool lock=b.action==Action::Locked, fire=b.action==Action::Charging;
    int pose=lock?f.pattern+1:fire?(f.pattern?3:1):b.action==Action::Tracking?4+int(t*10)%3:0;
    if(lock || fire){
        float left=f.pattern==1?x-148:std::min(x,x+d*136);
        float width=f.pattern==1?296:136;
        if(f.pattern==2){
            if(fire){
                for(int i=0;i<7;i++)DrawCircleV({f.smithSparkX()-d*i*4,408},10-i, i?ORANGE:paper);
            }else for(int i=0;i<430;i+=20)diamond(x+d*i,408,3,gold);
        }else{
            DrawRectangle(int(left),fire?394:418,int(width),fire?31:7,Fade(ORANGE,fire?.58f:.9f));
            for(int i=0;i<width;i+=14)DrawLineEx({left+i,424},{left+i+7,418},3,deep);
        }
    }
    DrawEllipse(int(x),425,31,6,Fade(deep,.7f));
    drawFerrin(atlas,pose,x+(fire && !f.pattern?d*65:0),425,b.direction,f.flash?Color{255,160,120,255}:WHITE,1.16f);
}
inline void drawBeast(const Texture2D (&atlas)[4],const Combat& f,Combat::Kind k,float t){
    // Tight source bounds for the four resting poses and their action keys.
    constexpr Rectangle poses[2][4]={
        {{10,221,604,324},{630,4,615,577},{12,668,606,555},{631,624,610,621}},
        {{10,149,611,438},{708,0,525,608},{5,630,610,584},{620,626,634,619}}
    };
    const auto& b=f.worker;
    bool spore=k==Combat::Gloamspore, big=k==Combat::Kilnback, wet=k==Combat::Tidejaw;
    bool lock=spore?f.cycle>0 && f.cycle<120:b.action==Action::Locked;
    bool fire=spore?f.cycle>=120 && f.cycle<190:b.action==Action::Charging;
    float x=spore?f.SporeX:b.x,y=wet?430:451,d=spore?f.aim:b.direction;
    float charge=lock?(spore?f.cycle/120.f:1-b.remaining/(big?144.f:wet?120.f:88.f)):0;
    bool snap=fire && (b.remaining>54 || b.remaining<=12);
    bool key=big?charge>.27f:spore?charge>.36f:wet?f.jet && (charge>.52f || fire):snap;
    Color glow=wet?aqua:big?Color{255,125,37,255}:spore?Color{249,113,255,255}:Color{255,189,85,255};
    float reach=wet?(f.jet?375:164):119;
    float line=y-(wet && f.jet?12:23);
    float end=spore?std::clamp(x+640*d,446.f,1090.f):x+d*reach;
    DrawEllipse(int(x),int(y),big?60:35,6,Fade(deep,.78f));
    if(big && (lock || fire)){
        DrawRectangle(int(x)-151,int(y)-5,302,5,glow);
        for(int i=-150;i<150;i+=15){
            float a=x+i, height=fire?20+16*cosf(i*4.f):4+charge*9;
            DrawTriangle({a,y},{a+14,y},{a+6,y-height},glow);
            if(fire)DrawCircleV({a,y-46+b.remaining+10*sinf(i)},2,gold);
        }
    }else if(lock){
        DrawLineEx({x,line},{end,line},5,deep);
        DrawLineEx({x,line},{end,line},1+charge*2,glow);
        diamond(end,line,4+charge*3,paper);
    }
    float beat=sinf(4*t),stride=(!spore && b.action==Action::Tracking)?fabsf(sinf(14*t)):0;
    float lift=spore?9+5*beat:wet?4+3*beat:stride*(big?3:5);
    // Aim from the eye or snout into the damage lane. Ease back after impact.
    float follow=(!spore && b.action==Action::Turning)?std::clamp((b.remaining-111)/24.f,0.f,1.f):0;
    float strike=fire?1.f:follow;
    float thrust=wet?((fire?f.jet:!f.jet)?12:91)*strike:spore && fire?-10:snap?59:-charge*7;
    float width=big?(key?126:142):spore?82:wet?(key?126:104):110;
    Rectangle src=poses[key][int(k)-1];
    float height=width*src.height/src.width;
    float tilt=spore?5*beat:wet?3*beat:big?0:stride*4;
    if(wet){
        // A forward pitch puts the long snout level with the thrust.
        float pitch=lock?charge*charge:strike;
        tilt+=pitch*(key?22:39);
        thrust-=pitch*30;
    }
    if(spore){
        tilt+=charge*25;
        lift-=charge*7;
    }
    if(!spore && b.action==Action::Stunned)tilt=-12;
    if(big && fire)height-=16*b.remaining/22.f;
    if(d>0)src.width*=-1;
    Vector2 foot{x+d*thrust,y-lift};
    if(lock)DrawCircleGradient({foot.x,foot.y-height*.45f},width*.72f,Fade(glow,.53f*charge),Fade(glow,0));
    DrawTexturePro(atlas[key],src,{foot.x,foot.y,width,height},{width*.5f,height},tilt*d,WHITE);
    if(spore && lock){
        Vector2 eye{x+d*34,y-54+charge*24};
        DrawLineEx(eye,{x+d*53,line},2+charge*3,glow);
        DrawCircleGradient(eye,8+charge*17,paper,Fade(glow,0));
    }
    if(spore && fire){
        for(int i=5;i>=0;--i)DrawCircleV({f.sporeShot-i*d*5,line},9-i,Fade(glow,1-i*.15f));
        DrawCircleV({f.sporeShot,line},5,paper);
    }else if(wet && fire && f.jet){
        DrawLineEx({x+d*54,line-26},{x+d*90,line},13,aqua);
        DrawLineEx({x+d*90,line},{end,line},14,aqua);
        for(int i=90;i<370;i+=10)DrawCircleV({x+d*i,line+5*sinf(i+t*32)},4,paper);
    }else if(!big && !spore && (wet?fire:snap)){
        DrawLineEx({x+d*66,line},{end,line},4,glow);
        diamond(end,line,6,paper);
    }
    int hp=spore?f.spirit:b.hp,maxHp=spore?7:wet?14:f.workerLife();
    int bar=int(y)-(big?163:wet?124:spore?103:93);
    DrawRectangle(int(x)-38,bar,76,9,deep);
    DrawRectangle(int(x)-36,bar+2,72*hp/maxHp,5,glow);
}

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
    int armor=pair?f.workerLife():gallery?Combat::GalleryArmor:Armor;
    if(b.braced() && (pair || gallery || f.trained)){
        float start=b.direction>0?-60:120;
        DrawRing({x,y},28,31,start,start+120,20,gold);
    }
    if(b.resist && !stunned)diamond(x,y-26,4,brass);
    int spacing=armor>8?6:armor>4?8:12;
    for(int i=0;i<armor;i++){
        DrawRectangle(int(x)-armor*spacing/2+i*spacing,floorY-59,spacing,7,deep);
        if(i<b.hp)DrawRectangle(int(x)-armor*spacing/2+i*spacing+1,floorY-58,spacing-2,5,gold);
    }
    if(locked){
        float amount=1-b.remaining/lockTime;
        float end=std::clamp(b.x+270*b.direction,pair?465.f:gallery?379.f:40.f,
                             pair?1080.f:gallery?519.f:extent(Court)-40);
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

inline void drawWisp(const Combat& f,float t,bool pair,bool reduced){
    float wx=pair?f.spiritX():575.f;
    int n=f.cycle;
    bool firing=n>=102 && n<142;
    float charge=n<102?n/102.f:0.f;
    float kick=firing && !reduced?1-(n-102)/40.f:0.f;
    if(n && n<142){
        float x=f.vent;
        Color warn=n<102?gold:paper;
        DrawRectangle(int(x)-38,213,76,238,Fade(deep,.32f));
        for(int i=-3;i<=3;i++)
            DrawLineEx({x+i*10-4,449},{x+i*10+4,436},5,warn);
        for(int s:{-1,1})DrawLineEx({x+s*38,451},{x+s*38,213},2,warn);
        if(!firing){
            // The rails fill just as the vent opens.
            float top=451-238*charge;
            for(int side:{-1,1}){
                float edge=x+side*35;
                DrawLineEx({edge,451},{edge,top},3,paper);
                if(!reduced)diamond(edge,top,5,paper);
            }
            if(!reduced)for(int i=0;i<3;i++){
                float u=fmodf(charge*charge*1.5f+i/3.f,1.f);
                float cy=433-211*u;
                for(int side:{-1,1})
                    DrawLineEx({x+side*13,cy+7},{x,cy},3,Fade(gold,.85f*(1-u)));
            }
        }
        if(firing)for(int i=0;i<26;i++){
            float u=fmodf((n-102)*.065f+i*.17f,1.f);
            DrawCircleV({x+15*sinf(i*4+t*9),445-228*u},13+11*u,Fade(paper,.72f*(1-u)));
        }
    }
    float drop=f.wispDrop(pair);
    float windup=reduced?0.f:charge*charge;
    float y=304+116*drop+(1-drop)*6*sinf(t*5)+8*windup-10*kick;
    float pulse=windup+kick;
    float radius=55+17*pulse+4*sinf(t*6);
    Color c=f.cooling()?aqua:gold;
    DrawCircleGradient({wx,y},radius,Fade(c,.85f),Fade(c,0));
    if(kick>0)DrawRing({wx,y},48-26*kick,50-26*kick,0,360,40,Fade(paper,kick));
    int count=pair?f.spiritLife():Combat::GalleryWisp;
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
        float spread=side*(30+4*sinf(t*7)-9*windup+12*kick);
        float tip=y-10+7*cosf(t*7)-17*windup+24*kick+29*drop;
        DrawLineBezier({wx,y},{wx+spread,tip},6,deep);
        diamond(wx+spread,tip,6,firing?paper:c);
    }
    DrawCircleV({wx,y},21,deep);
    float turn=t*75+360*windup;
    DrawRing({wx,y},16,19,turn,turn+275+85*charge,32,firing?paper:c);
    float core=10+4*pulse+1.5f*sinf(t*8);
    diamond(wx,y,core,c);
    diamond(wx,y,core*.5f+3*pulse,paper);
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
    if(f.charge || (f.charged && f.attack>40)){
        auto head=f.hammerHead(h);
        float u=f.charged?1.f:f.charge/float(Combat::FullCharge);
        DrawCircleGradient(head,31,Fade(aqua,.45f*u),Fade(BLUE,0));
        DrawRing(head,19,21,-90,-90+360*u,36,u>=1?gold:aqua);
        if(!reduced)for(int i=0;i<4;i++){
            float a=i*PI*.5f+u*6;
            DrawLineEx({head.x+14*cosf(a),head.y+14*sinf(a)},
                {head.x+27*cosf(a+.2f),head.y+27*sinf(a+.2f)},2,Fade(paper,u));
        }
    }
    if(f.charged && f.attack<=40 && f.attack>10){
        float u=(40-f.attack)/30.f;
        DrawEllipseLines(int(h.x+34*h.facing),int(h.feet()),reduced?75:15+65*u,8,Fade(aqua,1-u));
    }
    if(f.dive){
        float y=h.feet();
        if(f.attack==33){
            if(!reduced)for(int s:{-1,1})DrawLineEx({h.x+17*s,y-42},{h.x+22*s,y-78},2,Fade(aqua,.72f));
        }else{
            float u=1-f.attack/32.f;
            float r=(f.hammer?94:58)*(reduced?1:std::min(1.f,u*3));
            DrawEllipseLines(int(h.x),int(y),r,8,Fade(f.hammer?gold:aqua,1-u));
        }
    }
    if(f.inArc() && !f.casting() && !f.dive){
        float arc=f.hammer?(40-f.attack)*4.f:(30-f.attack)*6.f;
        bool rising=f.combo==2 && !f.hammer;
        if(rising)arc=102-arc;
        if(reduced)arc=40;
        float start=h.facing>0?-86+arc:206-arc;
        Vector2 center={h.x+12*h.facing,h.feet()-25};
        if(f.combo==3){
            float reach=reduced?60:40+32*sinf((30-f.attack)*PI/18);
            DrawTriangle({center.x,center.y-6*h.facing},{center.x,center.y+6*h.facing},
                         {center.x+reach*h.facing,center.y},Fade(gold,.65f));
            if(f.reinforced){
                DrawLineEx(center,{center.x+reach*h.facing,center.y},7,aqua);
                diamond(center.x+reach*h.facing,center.y,7,aqua);
            }
            DrawLineEx(center,{center.x+reach*h.facing,center.y},2,paper);
        }else{
        if(f.special){
            for(int i=0;i<8;i++){
                float edge=62-18*sinf((i+.5f)*PI/8);
                DrawRing(center,edge,72,start-10+i*11,start+1+i*11,5,Fade(ORANGE,.44f));
            }
            DrawRing(center,64,73,start-10,start+78,32,gold);
            DrawRing(center,71,74,start,start+68,32,paper);
        }
        Color trail=f.hammer?gold:rising?SKYBLUE:aqua;
        if(!reduced){
            float direction=(rising?-1.f:1.f)*h.facing;
            for(int i=1;i<=3;i++){
                float a=start-i*12*direction;
                DrawRing(center,43,51,a,a+60,16,Fade(trail,.21f/i));
            }
        }
        DrawRing(center,35,53,start,start+60,22,Fade(trail,reduced?.24f:.38f));
        DrawRing(center,50,53,start,start+60,22,paper);
        }
    }
    if(f.combo && (f.window || f.attack)){
        int n=f.chainLimit();
        for(int i=0;i<n;i++){
            float x=h.x+(i-(n-1)*.5f)*10;
            diamond(x,h.feet()-76,5,deep);
            diamond(x,h.feet()-76,3,i<f.combo?(f.hammer?gold:aqua):mist);
        }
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
    if(g.hero.room==Pump || (sideRoom(g.hero.room) && g.hero.room!=Canal))return;
    bool gallery=g.hero.room==Gallery;
    bool canal=g.hero.room==Canal,pair=isDescent(g.hero.room)||canal;
    auto& enemy=pair?f.worker:gallery?f.sentry:f.bug;
    if(f.fallen){
        DrawRectangle(0,0,W,H,Fade(deep,std::min(.78f,f.fallen*.008f)));
        text(serif,f.lamp?"Returning to the lamp":"Returning to the gate",640,320,36,paper,1,.5f);
        return;
    }
    if(!g.help || g.toastTime>0)return;
    const char* cue=nullptr;
    if(pair && !canal && (!f.sealed(g.hero.room) || f.delay))return;
    if(canal && !enemy.hp)return;
    if(canal)cue=f.jet?"Water jet   /   Jump":"Snout thrust   /   Guard or dodge";
    else if(pair && f.hasSpore() && f.spirit && f.cycle && f.cycle<190)cue="Spore   /   Guard or jump";
    else if(pair && enemy.hp && f.kind()==Combat::Kilnback && f.committed())cue="Slam   /   Leave the cracks or jump";
    else if(pair && enemy.hp && f.kind()==Combat::Razorclack && f.committed())cue="Guard the first bite   /   Parry the second";
    else if(enemy.action==Action::Locked || enemy.action==Action::Charging)cue="Charge   /   Jump or time your guard";
    else if(enemy.action==Action::Stunned && enemy.riposte)cue=f.hammer?"Parried   /   Strike with J":f.trained?"Parried   /   J for 3 damage":"Parried   /   J for double damage";
    else if(pair && f.hasSpore() && !enemy.hp)cue="Close in and strike";
    else if(pair && !f.hasSpore() && f.spirit && f.cycle>=330)cue="Track the Wisp   /   Dodge the next vent";
    else if(pair && f.spirit && f.cycle && f.cycle<142)cue="Step clear of the stripes";
    else if(pair && !f.hasSpore() && f.spirit && f.cooling() && enemy.action!=Action::Locked)cue="Wisp cooling   /   Strike with J";
    else if(gallery && f.span()==1)cue=f.cooling()?"Cooling   /   Strike with J":"Move off the stripes!";
    else if(enemy.action==Action::Stunned)cue="Staggered   /   Strike with J";
    else if(enemy.action==Action::Turning)cue="Strike while it turns";
    else if(f.atLamp(g.hero))cue=g.shortcut()?"E   Rest and enter Pump Chamber":f.lamp?"E   Rest at lamp":"E   Light checkpoint";
    else if(enemy.hp)cue="J   Strike      S   Guard";
    if(cue){
        float w=MeasureTextEx(ui,cue,23,0).x+52;
        DrawRectangleRounded({640-w/2,592,w,39},.35f,6,Fade(deep,.9f));
        text(ui,cue,640,611,23,gold,0,.5f);
    }
}
