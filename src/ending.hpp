inline void sevenBells(float x,float y,float radius,float reveal){
    Vector2 center{x,y};
    DrawCircleGradient(center,radius*1.65f,Fade(aqua,.28f*reveal),Fade(aqua,0));
    for(float scale:{.69f,1.19f,1.24f})
        DrawRing(center,radius*scale,radius*scale+2,0,360*reveal,96,Fade(brass,reveal));
    for(int i=0;i<7;i++){
        float a=i*2*PI/7-PI/2;
        float bx=x+radius*cosf(a),by=y+radius*sinf(a);
        float alpha=std::clamp(reveal*9-i,0.f,1.f);
        Color c=Fade(gold,alpha);
        DrawLineEx(center,{bx,by},2,Fade(brass,alpha*.45f));
        DrawCircleV({bx,by},20,Fade(deep,alpha));
        DrawRing({bx,by},18,19,0,360,32,Fade(brass,alpha));
        DrawCircleV({bx,by-9},2,c);
        DrawRectangleRounded({bx-7,by-8,14,15},.88f,8,c);
        DrawRectangle(int(bx)-7,int(by),14,6,c);
        DrawRectangle(int(bx)-10,int(by)+5,20,2,c);
        DrawCircleV({bx,by+10},2,c);
    }
    diamond(x,y,23,Fade(deep,reveal));
    diamond(x,y,17,Fade(gold,reveal));
    diamond(x,y,12,Fade(deep,reveal));
    diamond(x,y,6,Fade(aqua,reveal));
}

inline void ending(const Game& g,const Texture2D (&beasts)[4],Texture2D city,Texture2D sheet,Font ui,Font serif){
    bool end=g.screen==Screen::Finale;
    float t=g.liftTime;
    float travel=g.options.reduced?0:std::min(1.f,t/6);
    travel=travel*travel*(3-2*travel);
    DrawTexturePro(city,{0,0,float(city.width),float(city.height)},{0,-170+170*travel,W,890},{},0,WHITE);
    DrawRectangle(0,0,W,H,Fade(deep,end?.88f:.53f));
    DrawRectangleGradientV(0,280,W,440,Fade(deep,0),deep);
    if(!end){
        for(int side:{-1,1}){
            int x=640+side*296;
            DrawRectangle(x-20,0,40,H,deep);
            DrawRectangle(x-14,0,4,H,brass);
            DrawRectangle(x+8,0,3,H,brass);
            for(int j=-1;j<8;j++){
                int y=int(fmodf(960*travel,108))+j*108;
                DrawRectangle(x-25,y,50,13,deep);
                DrawCircle(x,y+6,4,brass);
            }
            DrawRectangle(x-side*50,0,5,499,deep);
            DrawCircleV({float(x),485},26,deep);
            diamond(x,485,12,aqua);
        }
        masonry({324,496,632,45},true);
        DrawRectangle(350,542,580,3,brass);
        if(g.fight.ferrin)drawFerrin(beasts,0,640,496,1);
        else drawPose(sheet,640,496,0,1,WHITE);
        float reveal=std::clamp((t-9)/3,0.f,1.f);
        if(reveal>0)sevenBells(640,225,116,reveal);
        if(t<3.7f){
            text(ui,"COURTYARD LIFT",640,118,21,gold,4,.5f);
            text(ui,"Local pressure online",640,154,20,paper,1,.5f);
        }else{
            DrawRectangleRounded({206,565,868,119},.13f,8,Fade(deep,.95f));
            text(ui,"MIRA",640,594,19,aqua,4,.5f);
            text(serif,t<6.9f?"Arkaeon?":t<9.9f?"If that's you...":"Don't restart the Furnace.",640,640,36,paper,1,.5f);
        }
        return;
    }
    sevenBells(640,188,102,1);
    text(ui,"CHAPTER  I     /     COMPLETE",640,355,20,gold,4,.5f);
    text(serif,"The City That Fell Silent",640,421,55,paper,1,.5f);
    text(ui,"Heart Furnace   /   Dormant",640,486,21,aqua,1,.5f);
    for(int i=0;i<2;i++){
        Rectangle b=i?Game::titleButton:Game::replayButton;
        bool focus=g.selected==i;
        DrawRectangleRec(b,focus?gold:deep);
        DrawRectangleLinesEx(b,2,brass);
        text(ui,i?"Return to Title":"Replay Message",b.x+b.width/2,b.y+27,22,focus?deep:paper,.6f,.5f);
    }
    text(ui,g.practice?"Practice session   /   No campaign save":g.toastTime>0?g.toast.c_str():"Continue returns to the lift landing",640,654,18,mist,.5f,.5f);
}
