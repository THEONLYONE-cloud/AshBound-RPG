#pragma once
#include <vector>
#include "raylib.h"

namespace chapter {
enum Room { Court, Gallery, Pump, Stairs, Boilers, Flues, Valve };
constexpr float Right=1680;
inline float extent(Room r){return r==Pump?2750.f:Right;}
constexpr float Radius=14, Body=56;
constexpr float GapLeft=824, GapRight=GapLeft+288;
constexpr const char* names[]={"Old Courtyard","Gallery","Pump Chamber","Service Stairs","Boiler Walk","Steam Flues","Valve Hall"};
struct Block { float x,y,w,h; bool oneWay=false; };
inline const std::vector<Block>& terrain(Room room){
    static const std::vector<Block> levels[]={
        {{0,523,1680,450},{510,443,150,15,true},{720,363,138,15,true},
         {915,283,155,15,true},{1110,283,570,24,true}},
        {{0,515,340,480},{340,451,GapLeft-340,540},{GapRight,451,568,540},
         {0,0,265,300}},
        {{0,455,420,500},{535,509,315,500},{955,455,235,500},{1190,387,1560,600},
         {600,0,210,365}}
        ,{{0,307,218,640},{218,379,162,580},{380,451,770,520},{1260,505,420,500}}
        ,{{0,387,310,580},{405,451,750,520},{1260,385,420,580}}
        ,{{0,315,205,660},{205,382,185,580},{390,451,740,520},{1235,405,128,560},{1465,465,215,500}}
        ,{{0,390,320,580},{420,451,750,520},{1280,377,400,600}}
    };
    return levels[room];
}
constexpr Block practiceStep{1540,329,175,14,true};
struct Landmark { float x,y; const char* label; };
inline const Landmark sites[][2]={
    {{110,523,"Pump Chamber"},{1400,283,"Gallery"}},
    {{135,515,"Old Courtyard"},{1510,451,"Courtyard lift"}},
    {{135,455,"Old Courtyard"},{2010,387,"Pressure core"}},
    {{110,307,"Courtyard"},{1530,505,"Boiler Walk"}},
    {{110,387,"Courtyard"},{1530,385,"Steam Flues"}},
    {{110,315,"Courtyard"},{1550,465,"Valve Hall"}},
    {{110,390,"Courtyard"},{1530,377,"Turn valve"}}
};
inline bool spans(const Block& b,float x){
    return x+Radius>b.x && x-Radius<b.x+b.w;
}
inline bool supported(Room room,float x,float y){
    for(auto b:terrain(room)) if(b.y==y && spans(b,x))return true;
    return false;
}

inline bool stable(Room room,int x,int y){
    if(x<Radius || x>extent(room)-Radius)return false;
    for(auto b:terrain(room)){
        if(!b.oneWay && spans(b,float(x)) && y>b.y && y-Body<b.y+b.h)return false;
    }
    return supported(room,float(x)-18,y) && supported(room,float(x)+18,y);
}
}
