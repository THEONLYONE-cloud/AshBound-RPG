inline void drawKeeper(const Keeper& k,float t){
    float x=k.center, y=387;
    bool vent=k.active && k.steam && !k.open();
    float wind=k.active && !k.open()?std::min(1.f,k.time/155.f):0;
    float squeeze=vent?0:wind;
    float rise=vent?45*wind:0;
    Color cue=k.open()?aqua:vent?gold:Color{255,117,57,255};
    DrawEllipse(int(x),387,130,12,Fade(BLACK,.55f));
    for(int side:{-1,1}){
        float d=float(side);
        // Alternate planted feet over four steps while the pistons compress.
        float step=k.stride()*4;
        float planted=k.start,lift=0;
        for(int j=0;j<4;j++)if((j%2?1:-1)==side){
            float u=std::clamp(step-j,0.f,1.f);
            float end=j>=2?k.goal:k.start+(k.goal-k.start)*(j+1.5f)/4;
            planted+=(end-planted)*u*u*(3-2*u);
            lift+=18*sinf(PI*u);
        }
        Vector2 foot{planted+105*d,y-8-lift};
        Vector2 knee{(x+foot.x)*.5f+42*d,y-80+12*squeeze-lift*.7f};
        for(auto col:{deep,brass}){
            float w=col.r==deep.r?27.f:16.f;
            DrawLineEx({x+45*d,y-123},knee,w,col);
            DrawLineEx(knee,foot,w,col);
        }
        DrawCircleV(knee,20,deep);
        DrawRing(knee,10,15,0,360,24,brass);
        diamond(knee.x,knee.y,6,cue);
        DrawRectangle(int(foot.x)-26,int(foot.y)-9,52,17,deep);
        DrawRectangle(int(foot.x)-20,int(foot.y)-4,40,5,brass);
        DrawLineBezier({x+58*d,254},{x+78*d,186-rise},14,deep);
        DrawLineBezier({x+58*d,254},{x+78*d,186-rise},6,gold);
    }
    float lid=182+55*squeeze-rise;
    DrawRectangleRounded({x-64,lid,128,303-lid},.3f,9,deep);
    DrawRectangleGradientV(int(x)-48,int(lid),96,int(300-lid),{21,54,68,255},cue);
    for(int i=0;i<6;i++){
        float v=fmodf(i*.18f+t*.35f,1.f);
        DrawCircleV({x-34+13.f*i,295-v*(285-lid)},3,Fade(paper,.7f));
    }
    for(int j=0;j<5;j++)DrawRectangle(int(x)-60,int(lid+j*(298-lid)/5),120,6,deep);
    DrawRectangle(int(x)-41,int(lid),5,int(292-lid),Fade(paper,.48f));
    DrawEllipse(int(x),int(lid),96,35,deep);
    DrawEllipse(int(x),int(lid-4),89,29,brass);
    DrawEllipse(int(x),int(lid-10),72,20,deep);
    DrawRectangle(int(x)-97,int(lid+4),194,10,deep);
    DrawRectangle(int(x)-91,int(lid+6),182,3,gold);
    for(int i=-2;i<=2;i++)diamond(x+i*23,lid-9,7,i==0?paper:cue);
    DrawCircleV({x,310},63,deep);
    DrawRing({x,310},51,57,0,360,40,brass);
    for(int j=0;j<12;j++){
        float a=j*PI/6+t*.3f;
        diamond(x+44*cosf(a),310+44*sinf(a),4,cue);
    }
    for(int j=0;j<3;j++){
        float a=220.f+j*38;
        DrawRing({x,310},53,59,a,a+32,14,k.hp>j*Keeper::Seal?gold:deep);
    }
    float aperture=k.open()&&!k.struck?32:12;
    DrawCircleGradient({x,310},aperture*2,Fade(cue,.95f),Fade(cue,0));
    diamond(x,310,aperture,cue);diamond(x,310,aperture*.52f,paper);
    if(!k.active || k.open())return;
    if(vent && k.time<233){
        float a=k.target,w=float(k.width());
        DrawRectangle(int(a-w),141,int(2*w),246,Fade(deep,.52f));
        for(int side:{-1,1})DrawLineEx({a+w*side,141},{a+w*side,387},3,gold);
        for(float dx=-w;dx<w-9;dx+=13)DrawLineEx({a+dx,386},{a+dx+10,369},6,gold);
        if(k.time>=155)for(int j=0;j<46;j++){
            float u=fmodf(j*.211f+t*2,1.f);
            DrawCircleV({a+(w-17)*sinf(j*3.6f+t),383-u*235},15+13*u,Fade(paper,.84f-u*.55f));
        }
    }else if(!vent && !k.resolved){
        float p=std::min(x-40,k.wave());
        DrawEllipse(int(p),382,28,6,cue);
        DrawRing({p,384},20*wind,28*wind,180,360,28,cue);
        for(int j=1;j<5;j++)DrawLineEx({p+8,383-j*4.f},{p+12+8.f*j,383-j*4.f},3,Fade(gold,.8f-j*.14f));
    }
}
inline void keeperHUD(const Game& g,Font ui){
    auto& k=g.keeper;
    if(!k.active)return;
    DrawRectangleRounded({370,17,540,74},.22f,6,Fade(deep,.94f));
    text(ui,TextFormat("THE BELLOWS KEEPER    /    %d",k.phase()),640,40,21,paper,2,.5f);
    for(int i=0;i<Keeper::Max;i++)DrawRectangle(394+i*18+(i/9)*4,62,15,11,i<k.hp?gold:Color{56,66,74,255});
    float progress=k.open()?1-(k.time-k.opening())/float(Keeper::Recovery):std::min(1.f,k.time/155.f);
    DrawRectangle(378,84,int(524*progress),4,k.open()?aqua:gold);
    const char* tip=g.fight.fallen?"Returning to the lamp":k.open()?(k.struck?"Brace for the next cycle":"Core exposed   /   Strike from the left"):
        k.steam?(k.time>=233?"Vent clear   /   Prepare for the next move":
        k.target-Keeper::Left<k.width()+35?"Steam   /   Move right":
        k.goal-70-k.target<k.width()+35?"Steam   /   Move left":"Steam   /   Leave the stripes"):
        k.resolved?"Pulse clear   /   Prepare for the next move":"Compression   /   Jump or parry the ripple";
    if(!k.open() && !g.fight.fallen)
        tip=TextFormat("%d/%d    %s",k.chain+1,k.phase(),tip);
    DrawRectangleRounded({362,568,556,44},.3f,6,Fade(deep,.92f));
    text(ui,tip,640,590,22,k.open()?aqua:gold,.5f,.5f);
#ifdef TEST_BUILD
    if(k.mode)text(ui,TextFormat("Seed 731   vent %d%%   %d / %d   hits %d   %.1fs",k.odds,k.vents,k.decisions,k.hits,k.ticks/120.f),640,111,18,paper,0,.5f);
#endif
}
