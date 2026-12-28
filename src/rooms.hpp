#pragma once
#include <vector>
#include "raylib.h"

namespace chapter {
// IDs 0..6 are used by existing chapter saves. Append new rooms only.
enum Room { Court, Gallery, Pump, Stairs, Boilers, Flues, Valve, Vault, Chapel, Forge, Canal, RoomCount };
constexpr bool isDescent(Room r){return r>=Stairs && r<=Valve;}
constexpr bool sideRoom(Room r){return r>=Vault && r<RoomCount;}
constexpr int discoveryBit(Room r){return sideRoom(r)?1<<(r-Vault):0;}
constexpr int TowerBit=16, TidejawBit=32;
constexpr float LiftX=2010;
constexpr int LandingX=1970;
constexpr float widths[]={2100,2200,2750,2300,2500,2400,2400,1400,1450,1720,1800};
static_assert(sizeof(widths)/sizeof(*widths)==RoomCount);
constexpr float extent(Room r){return widths[r];}
constexpr float Radius=14, Body=56;
constexpr float GapLeft=824, GapRight=GapLeft+288;
constexpr const char* names[]={"Old Courtyard","Gallery","Pump Chamber","Service Stairs","Boiler Walk","Steam Flues","Valve Hall",
    "Forgotten Vault","Abandoned Chapel","Blacksmith's Ruins","Underground Canal"};
struct Block { float x,y,w,h; bool oneWay=false; };
inline const std::vector<Block>& terrain(Room room){
    static const std::vector<Block> levels[]={
        {{0,523,2100,450},{510,443,150,15,true},{720,363,138,15,true},
         {915,283,155,15,true},{1110,283,990,24,true},{1680,200,420,18,true}},
        {{0,515,340,480},{340,451,GapLeft-340,540},{GapRight,451,1088,540},{631,355,150,16,true},{1370,370,180,15,true},{1605,295,252,15,true},
         {0,0,265,300}},
        {{0,455,420,500},{535,509,315,500},{955,455,235,500},{1190,387,1560,600},
         {600,0,210,365}}
        ,{{0,307,218,640},{218,379,162,580},{380,451,770,520},{1260,505,1040,500},{1490,420,230,15,true},{1770,341,252,15,true}}
        ,{{0,387,310,580},{405,451,750,520},{1260,385,1240,580},{1460,295,290,16,true},{1750,295,298,16,true}}
        ,{{0,315,205,660},{205,382,185,580},{390,451,740,520},{1235,405,128,560},{1465,465,935,500},{1590,380,190,16,true},{1830,300,230,16,true}}
        ,{{0,390,320,580},{420,451,750,520},{1280,377,1120,600},{1450,294,300,16,true},{1750,294,245,16,true}}
        ,{{0,515,1400,510},{300,429,197,16,true},{550,345,205,16,true},
          {814,263,172,16,true},{1050,263,350,20,true}}
        ,{{0,530,1450,470},{298,445,175,16,true},{535,363,183,16,true},
          {768,279,195,16,true},{1015,201,435,20,true}}
        ,{{0,459,490,480},{592,503,520,460},{1210,425,510,530},{747,412,200,16,true}}
        ,{{0,440,300,550},{400,482,280,480},{775,421,250,560},
          {1120,493,208,480},{1424,430,376,540}}
    };
    static_assert(sizeof(levels)/sizeof(*levels)==RoomCount);
    return levels[room];
}
constexpr Block practiceStep{1540,329,175,14,true};
struct Landmark { float x,y; const char* label; };
inline const Landmark sites[][2]={
    {{110,523,"Pump Chamber"},{1400,283,"Gallery"}},
    {{135,515,"Old Courtyard"},{LiftX,451,"Courtyard lift"}},
    {{135,455,"Old Courtyard"},{2010,387,"Pressure core"}},
    {{110,307,"Courtyard"},{2140,505,"Boiler Walk"}},
    {{110,387,"Courtyard"},{2340,385,"Steam Flues"}},
    {{110,315,"Courtyard"},{2240,465,"Valve Hall"}},
    {{110,390,"Courtyard"},{2240,377,"Turn valve"}},
    {{116,515,"Courtyard"},{1250,263,"Return to Courtyard"}},
    {{116,530,"Gallery"},{1290,201,"Return to Gallery"}},
    {{116,459,"Boiler Walk"},{1560,425,"Return to Boiler Walk"}},
    {{116,440,"Valve Hall"},{1640,430,"Return to Valve Hall"}}
};
static_assert(sizeof(sites)/sizeof(*sites)==RoomCount);
struct Branch {Room parent,room;int x,y;const char* clue;};
constexpr Branch branches[]={
    {Court,Vault,1840,523,"Loose brass plate"},
    {Gallery,Chapel,700,355,"Cracked arch"},
    {Boilers,Forge,1830,385,"Hammer marks"},
    {Valve,Canal,1800,377,"Drainage grate"}
};
struct Cache {Room room;int bit;Landmark site;const char* note;};
constexpr Cache caches[]={
    {Vault,64,{1100,263,"Chrono Fragment"},"Maker's stamp   /   A bell split by a spark."},
    {Chapel,128,{1070,201,"Emberstone"},"Repair note   /   Follow the split bell to the Boiler Walk forge."},
    {Canal,256,{1492,430,"Resonant Steel"},"The sluice leads back to the Canal entrance."}
};
constexpr const Cache* cacheFor(Room r){
    for(auto& c:caches)if(c.room==r)return &c;
    return nullptr;
}
constexpr int SmithBit=512, ReinforcedBit=1024, FerrinBit=2048;
constexpr Landmark anvil{1390,425,"Inspect forge"};
constexpr int BladeBrass=6, BladeSteel=1;
constexpr Landmark tower{1910,200,"Bell Tower stair"};
constexpr Landmark revisit{460,523,"Revisit stairs"};
constexpr const Branch& entrance(Room r){return branches[r-Vault];}
constexpr Room region(Room r){
    if(sideRoom(r))r=entrance(r).parent;
    return isDescent(r)?Pump:r;
}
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
