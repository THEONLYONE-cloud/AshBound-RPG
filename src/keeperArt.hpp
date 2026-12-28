inline void drawIronspitter(const Keeper& k,float t,Color cue){
    float x=k.center;
    float gait=k.stride()*PI*4;
    float y=306+4*cosf(gait*2)+2*sinf(t*5);
    DrawEllipse(int(x),386,115,10,Fade(BLACK,.55f));
    for(int i=0;i<6;i++){
        float side=i<3?-1.f:1.f;
        float a=gait+(i%2)*PI;
        float reach=49+28.f*(i%3);
        Vector2 foot{x+side*reach+15*sinf(a),383-19*std::max(0.f,sinf(a))};
        Vector2 knee{x+side*(reach-9),y+13+7*(i%3)-8*cosf(a)};
        for(int layer=0;layer<2;layer++){
            Color metal=layer?brass:deep;
            DrawLineEx({x+side*29,y+20},knee,layer?9.f:18.f,metal);
            DrawLineEx(knee,foot,layer?7.f:15.f,metal);
        }
        DrawCircleV(knee,9,deep);diamond(knee.x,knee.y,7,cue);
        DrawLineEx({foot.x-7,foot.y},foot,8,deep);
    }
    // Overlapping boiler plates and a belt-fed cannon.
    for(int i=3;i>=0;i--){
        int px=int(x+i*20),py=int(y-6*sinf(i*.9f));
        DrawEllipse(px,py,47,49-i*4,deep);
        DrawEllipse(px,py,41,43-i*4,i%2?brass:Color{52,83,91,255});
        DrawEllipse(px,py+6,41,37-i*4,deep);
        diamond(px+28,py,6,cue);
    }
    float age=float(k.time-k.release());
    bool flash=k.active && k.bullets() && age>=0 && age<12*k.shots() && fmodf(age,12)<7;
    float recoil=flash?12-1.7f*fmodf(age,12):0;
    float gy=k.bullets()&&!k.open()?365.f:k.pattern==Keeper::Beam?303.f:256.f;
    float muzzle=x-40+recoil;
    DrawLineEx({x+52,y},{x+43,gy},24,deep);
    DrawRectangleRounded({muzzle,gy-14,119,28},.4f,6,deep);
    DrawRectangle(int(muzzle),int(gy)-7,103,14,brass);
    DrawRectangle(int(muzzle),int(gy)-4,92,7,deep);
    for(int j=0;j<5;j++)DrawRectangle(int(muzzle)+10+j*17,int(gy)-11,5,22,gold);
    DrawRectangle(int(muzzle)-5,int(gy)-12,9,24,deep);
    DrawRectangle(int(muzzle)-5,int(gy)-7,5,14,cue);
    if(flash){
        DrawCircleGradient({muzzle,gy},38,Fade(gold,.95f),Fade(gold,0));
        DrawLineEx({muzzle,gy},{muzzle-24,gy},7,paper);
    }
    DrawCircleV({x,y},40,deep);
    DrawRing({x,y},32,36,0,360,32,brass);
    for(int j=0;j<8;j++)diamond(x+28*cosf(t+j*PI/4),y+28*sinf(t+j*PI/4),4,cue);
    float aperture=k.open()&&!k.struck?22.f:10.f;
    DrawCircleGradient({x,y},aperture*2,Fade(cue,.9f),Fade(cue,0));
    diamond(x,y,aperture,cue);diamond(x,y,aperture*.5f,paper);
}
inline void drawKeeper(const Keeper& k,float t){
    float x=k.center, y=387;
    bool vent=k.active && k.pattern==Keeper::Plume && !k.open();
    float wind=k.active && !k.open()?std::min(1.f,float(k.time)/k.release()):0;
    float squeeze=vent?0:wind;
    float rise=vent?45*wind:0;
    Color cue=k.open()?aqua:vent?gold:Color{255,117,57,255};
    if(k.gunner){
        drawIronspitter(k,t,cue);
        if(k.time<k.arrival()){
            float u=k.time/float(k.arrival());
            for(int j=0;j<14;j++){
                float a=PI*(j+1)/15;
                float px=x+164*cosf(a)*u,py=336-(46+88*sinf(a))*4*u*(1-u);
                DrawCircleV({px,py},(12+14*u),Fade(paper,.7f*(1-u)));
                diamond(px,py,10*(1-u),brass);
            }
        }
    }
    else {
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
    }
    if(!k.active || k.open())return;
    int age=k.time-k.release();
    if(k.pattern==Keeper::Beam){
        if(age>=k.duration())return;
        Vector2 end{Keeper::Left,303},start{x-40,303};
        DrawLineEx(start,end,age<0?2.f:18.f,Fade(cue,age<0?.55f:.9f));
        if(age>=0)DrawLineEx(start,end,6,paper);
        else for(float p=end.x;p<start.x;p+=45)diamond(p,303,4+5*wind,gold);
        return;
    }
    if(k.aimed() && !vent){
        if(age>=k.duration())return;
        float a=k.target,w=float(k.width());
        DrawRectangle(int(a-w),363,int(w*2),24,Fade(cue,.35f));
        for(float dx=-w;dx<w-9;dx+=13)DrawLineEx({a+dx,386},{a+dx+10,369},5,cue);
        if(k.pattern==Keeper::Piston){
            float bottom=137+245*std::pow(std::clamp(1+age/38.f,0.f,1.f),3.f);
            DrawLineEx({a,84},{a,bottom},44,deep);
            DrawLineEx({a,84},{a,bottom},23,brass);
            DrawRectangle(int(a-w),int(bottom)-32,int(2*w),32,deep);
            DrawRectangle(int(a-w),int(bottom)-13,int(2*w),10,gold);
        }else{
            float u=std::min(1.f,k.time/float(k.release()));
            Vector2 shell{k.start-40+(a-k.start+40)*u,256+112*u-166*sinf(PI*u)};
            DrawCircleGradient(shell,34,Fade(cue,.9f),Fade(cue,0));
            DrawCircleV(shell,12,deep);diamond(shell.x,shell.y,15,gold);
        }
        if(age>=0)for(int i=0;i<13;i++)
            DrawLineEx({a,384},{a+w*cosf(i*PI/12),384-74*sinf(i*PI/12)*(1-age/32.f)},5,gold);
        return;
    }
    if(k.bullets()){
        if(age<0)DrawLineEx({Keeper::Left,365},{x-40,365},2,Fade(cue,.35f+.45f*wind));
        for(int i=k.passed;i<k.shots() && age>=12*i;i++){
            float p=k.wave()+(i-k.passed)*12*k.speed();
            DrawCircleGradient({p,365},21,Fade(cue,.9f),Fade(cue,0));
            DrawLineEx({p,365},{p+28,365},5,cue);
            DrawCircleV({p,365},7,paper);
        }
        return;
    }
    if(k.pattern==Keeper::Saw){
        if(k.resolved)return;
        float p=std::min(x-40,k.wave());
        for(int i=0;i<10;i++){
            float a=i*PI/5-t*12;
            diamond(p+20*cosf(a),365+20*sinf(a),10,brass);
        }
        DrawCircleV({p,365},21,deep);
        DrawRing({p,365},14,18,0,360,24,cue);diamond(p,365,9,paper);
        return;
    }
    if(vent && age<k.duration()){
        float a=k.target,w=float(k.width());
        DrawRectangle(int(a-w),141,int(2*w),246,Fade(deep,.52f));
        for(int side:{-1,1})DrawLineEx({a+w*side,141},{a+w*side,387},3,gold);
        for(float dx=-w;dx<w-9;dx+=13)DrawLineEx({a+dx,386},{a+dx+10,369},6,gold);
        if(age>=0)for(int j=0;j<46;j++){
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
    text(ui,TextFormat("%s    /    %d",k.gunner?"IRONSPITTER":"THE BELLOWS KEEPER",k.phase()),640,40,21,paper,2,.5f);
    int step=504/k.maximum();
    for(int i=0;i<k.maximum();i++)DrawRectangle(384+i*step+(i/k.seal())*5,62,step-2,11,i<k.hp?gold:Color{56,66,74,255});
    float progress=k.open()?1-(k.time-k.opening())/float(Keeper::Recovery):std::min(1.f,float(k.time)/k.release());
    DrawRectangle(378,84,int(524*progress),4,k.open()?aqua:gold);
    const char* tip=g.fight.fallen?"Returning to the lamp":k.open()?(k.struck?"Brace for the next cycle":k.openingDamage?"Keep striking   /   Finish the combo":"Core exposed   /   Strike from the left"):
        k.time<k.arrival()?"Ironspitter   /   Watch the cannon":
        k.resolved || ((k.aimed() || k.pattern==Keeper::Beam) && k.time>=k.release()+k.duration())?"Clear   /   Close the distance":
        k.pattern==Keeper::Beam?"Heat beam   /   Stay on the ground":
        k.pattern==Keeper::Piston?"Piston   /   Leave the stripes":
        k.pattern==Keeper::Mortar?"Mortar   /   Leave the stripes":
        k.pattern==Keeper::Shot?"Rifle   /   Jump or parry":
        k.pattern==Keeper::Burst?"Triple burst   /   Hold jump":
        k.pattern==Keeper::Saw?"Saw wheel   /   Jump or parry":
        k.pattern==Keeper::Plume?"Steam   /   Leave the stripes":
        "Compression   /   Jump or parry the ripple";
    if(!k.open() && !g.fight.fallen)
        tip=TextFormat("%d/%d    %s",k.chain+1,k.phase(),tip);
    DrawRectangleRounded({362,568,556,44},.3f,6,Fade(deep,.92f));
    text(ui,tip,640,590,22,k.open()?aqua:gold,.5f,.5f);
#ifdef TEST_BUILD
    if(k.mode)text(ui,TextFormat("Seed 731   vent %d%%   %d / %d   hits %d   %.1fs",k.odds,k.vents,k.decisions,k.hits,k.ticks/120.f),640,111,18,paper,0,.5f);
#endif
}
