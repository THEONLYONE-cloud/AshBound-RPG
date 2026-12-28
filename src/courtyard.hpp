#pragma once
#include "rooms.hpp"
#include "raylib.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

const unsigned char* resource(int id, int* size);

namespace chapter {
constexpr float Tick = 1.f / 120;
constexpr float Ground = 523.f;
constexpr float Speed = 300.f;
constexpr float Gravity = 1800.f;
constexpr float Jump = 650.f;
constexpr float DashSpeed = 900.f;


Texture2D readTexture(int id) {
    int size = 0;
    auto bytes = resource(id, &size);
    if (!bytes) return {};
    Image data = LoadImageFromMemory(".png", bytes, size);
    if (!data.data) return {};
    auto result = LoadTextureFromImage(data);
    UnloadImage(data);
    if (result.id) {
        GenTextureMipmaps(&result);
        SetTextureFilter(result, TEXTURE_FILTER_TRILINEAR);
    }
    return result;
}

struct Echo {
    float x = 0, height = 0, life = 0;
    int frame = 0, facing = 1;
};

struct Runner {
    float x = 280, height = 0, vx = 0, vy = 0;
    float stride = 0, idle = 0, landing = 0, airTime = 0;
    int facing = 1, dashTicks = 0, buffer = 0;
    bool hasCore = false, canDash = true;
    Echo echoes[6]{};

    int pose() const {
        if (dashTicks) return dashTicks > 13 ? 21 : dashTicks > 4 ? 22 : 23;
        if (!grounded) {
            if (airTime < .034f) return airTime < .017f ? 13 : 12;
            if (vy > 400) return 14;
            if (vy > 135) return 15;
            if (vy > -135) return 16;
            return vy > -395 ? 17 : 18;
        }
        if (landing > 0) {
            if (std::abs(vx) < 12) return landing > .064f ? 19 : 20;
            if (landing > .085f) return 20;
        }
        if (std::abs(vx) > 12) {
            int step=int(stride/5)%16;
            return (step%2 ? 42 : 4)+step/2;
        }
        float breath = std::fmod(idle, 2.4f);
        if (breath > 2.31f) return 3;
        constexpr int idleFrames[] = {0,1,0,2};
        return idleFrames[int(breath / .3f + .5f) % 4];
    }

    Room room=Court;
    bool grounded=true;
    int grace=0;
    float feet() const {return Ground-height;}
    void place(Room where,float px,float py) {
        bool core=hasCore;
        *this=Runner{};
        room=where;
        x=px;
        height=Ground-py;
        hasCore=core;
        grounded=supported(room,x,py);
    }
    void update(int move, bool jumpPressed, bool dashPressed, bool held, int step=0) {
        for(auto& e:echoes) e.life=std::max(0.f,e.life-Tick);
        landing=std::max(0.f,landing-Tick);
        if(jumpPressed) buffer=15;
        if(step){
            vx=0;buffer=0;
            if(step%3==0)echoes[step/3-1]={x,height,.16f,22,facing};
        }else if(!dashTicks){
            if(move) facing=move;
            float change=(grounded?4100.f:2400.f)*Tick;
            vx+=std::clamp(move*Speed-vx,-change,change);
            if(buffer && (grounded || grace>0)){
                vy=Jump;
                grounded=false;
                grace=buffer=0;
                airTime=landing=0;
            }
            if(hasCore && dashPressed && canDash && !grounded){
                dashTicks=18;
                canDash=false;
                grace=0;
                // Suspend vertical velocity for the burst, then resume the jump arc.
            }
        }
        if(buffer) --buffer;
        if(grace) --grace;
        float oldX=x, y=feet();
        bool burst=dashTicks>0;
        if(burst){
            if(dashTicks%3==0) echoes[dashTicks/3-1]={x,height,.16f,pose(),facing};
            --dashTicks;
        }
        float nx=std::clamp(x+(step?facing*780.f:burst?facing*DashSpeed:vx)*Tick,Radius,extent(room)-Radius);
        for(auto b:terrain(room)){
            if(b.oneWay || y<=b.y || y-Body>=b.y+b.h) continue;
            if(x+Radius<=b.x && nx+Radius>b.x) nx=b.x-Radius;
            if(x-Radius>=b.x+b.w && nx-Radius<b.x+b.w) nx=b.x+b.w+Radius;
        }
        if(step && !supported(room,nx,y))nx=x;
        x=nx;
        if(oldX==x) vx=0;
        if(!burst){
            if(!held && vy>270) vy=270;
            float ny=y-vy*Tick+.5f*Gravity*Tick*Tick;
            vy-=Gravity*Tick;
            bool landed=false;
            for(auto b:terrain(room)){
                if(!spans(b,x)) continue;
                if(y<=b.y && ny>=b.y){
                    ny=b.y; landed=true; vy=0;
                } else if(!b.oneWay && y-Body>=b.y+b.h && ny-Body<b.y+b.h){
                    ny=b.y+b.h+Body; vy=0;
                }
            }
            if(room==Pump && hasCore && spans(practiceStep,x) && y<=practiceStep.y && ny>=practiceStep.y){
                ny=practiceStep.y;landed=true;vy=0;
            }
            if(landed){
                if(!grounded){landing=.125f; stride=0;}
                canDash=true;
                grace=0;
            } else {
                if(grounded){grace=12;airTime=0;}
                airTime+=Tick;
            }
            grounded=landed;
            height=Ground-ny;
        }
        if(grounded) stride=std::fmod(stride+std::abs(x-oldX),80.f);
        if(std::abs(vx)>12 || !grounded) idle=0;
        else idle+=Tick;
    }
};

void drawPose(Texture2D sheet, float x, float y, int frame, int facing, Color tint) {
    float cell = sheet.width / 8.f;
    Rectangle src = {cell*(frame%8),cell*(frame/8),cell*facing,cell};
    DrawTexturePro(sheet,src,{x,y,128,128},{64,100},0,tint);
}

} // namespace chapter
