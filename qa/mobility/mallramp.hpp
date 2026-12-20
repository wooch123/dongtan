#pragma once
#include "../../src/mobility/mallramp.hpp"
#include <iostream>

namespace village::mobility::mallramp {
inline bool inspect(const World& w){
    if(!w.localBuildings)return true;
    Mouth e(w);
    int errors=0,steps=0,wheels=0,portals=0,samples=0,lips=0;
    float pitch=0,room=10;
    auto fail=[&](const char* name,V p){
        if(errors<10)std::cout<<"Terrace B "<<name<<" s "<<e.into(p)<<" z "<<e.west(p)<<"\n";
        ++errors;
    };
    for(float dir:{-1.f,1.f})for(float d:{-.49f,0.f,.49f}){
        V p;
        for(int i=0;i<=1260;i++){
            float z=dir>0?-65.5f+.08f*i:35.3f-.08f*i;
            float s=curb(z)+3.47f+d;
            V q=e.at(s,z);
            if(!w.validSpawn(q)||(i&&(w.step(p,q-p)-q).len()>.003f))fail("walk",q);
            if(fabsf(z)<half-.39f&&w.pixel(q).asphalt<128)fail("cross",q);
            if(fabsf(z)>half+.43f&&w.pixel(q).path<128)fail("path",q);
            p=q;++steps;
            V bike=e.at(track(z)+d,z);
            if(!w.clear(bike,.34f))fail("cycle",bike);
            ++wheels;
        }
    }
    for(float sign:{-1.f,1.f})for(int i=0;i<=120;i++){
        float z=sign*half;
        V p=e.at(curb(z)+1.94f+i*.044f,z);
        if(lip(e,p)>.009f||w.lineDistance(p,w.find(1599))>.13f)fail("kerb",p);
        ++lips;
    }
    float y=roof(w,e)-.21f;
    for(float lane:{-3.48f,2.02f,4.99f}){
        for(int i=0;i<387;i++){
            float s=lane<0?10.43f+i*.08f:41.31f-i*.08f;
            V p=e.at(s,lane);
            if(!w.validSpawn(p))fail("body",p);
            for(float axle:{-2.31f,-1.41f,0.f,1.41f,2.31f}){
                V at=e.at(s+axle,lane);
                if(!w.clear(at,1.018f))fail("column",at);
                for(float side:{-1.f,1.f}){
                    V q=e.at(s+axle,lane+side*.971f);
                    if(w.pixel(q).asphalt<128)fail("outside",q);
                    float g=w.ground(q);
                    float slope=fabsf(w.ground(q+e.north*.25f)-g)*4;
                    if(s+axle>18)pitch=max(pitch,slope);
                    if(s+axle>entrance-.28f)room=min(room,y-g);
                    ++samples;
                }
            }
            ++portals;
        }
    }
    // The median break must accommodate both outbound turns and the
    // two arrivals, including each overhang. The opposite street is
    // offset from the middle of the garage entrance.
    int turns=0;
    auto bend=[&](float start,float lane,float side,float radius){
        auto curve=[&](float a){
            return e.at(start+radius*(1-cosf(a)),lane+side*radius*(1-sinf(a)));
        };
        for(int i=0;i<=180;i++){
            float t=i*pi/360;
            V p=curve(t),u=(curve(t+.002f)-curve(t-.002f)).unit();
            for(float end:{-2.31f,-1.2f,0.f,1.2f,2.31f}){
                V q=p+u*end;
                if(!w.clear(q,1.021f))fail("turn obstacle",q);
                for(float side:{-.965f,.965f}){
                    V r=q+u.left()*side;
                    if(w.pixel(r).asphalt<128)fail("turn off road",r);
                }
            }
            ++turns;
        }
    };
    bend(5.28f,-3.48f,-1,6.07f);
    bend(-2.48f,-3.48f,1,12.74f);
    bend(3.62f,4.99f,1,5.93f);
    bend(-2.03f,2.02f,-1,12.81f);
    if(room<2.68f||pitch>.18f||pitch<.11f||w.ground(e.at(18))-w.ground(e.at(42))<2.95f)
        fail("grade or ceiling",e.at(23));
    for(float z:{-3.48f,2.02f,4.99f}){
        if(w.clear(e.at(rear,z),.1f))fail("end",e.at(rear,z));
    }
    if(w.validSpawn(e.at(post))||w.clear(e.at(23),.12f))fail("divider",e.at(post));
    // Approach the eight bays from the cycle track. Leave the existing
    // tree pits between routes, testing the same ground on the way back.
    int paved=0;
    float grade=0;
    const auto& wall=w.find(69).pts;
    if(wall.size()!=13)return false;
    for(float r:{16.f,19.f,23.f,26.f,33.f,39.f,47.f,54.f,61.f}){
        float u=(r+e.west(wall[7]))/(e.west(wall[7])-e.west(wall[8]));
        float to=e.into(wall[7]+(wall[8]-wall[7])*u)-.9f;
        float from=track(-r)+1.2f;
        int n=int(ceilf((to-from)/.08f));
        V prev=e.at(from,-r);
        for(int i=1;i<=2*n;++i){
            V p=e.at(from+(to-from)*(float(n-abs(n-i))/n),-r);
            if(w.pixel(p).path<128||w.pixel(p).asphalt>127)fail("plaza surface",p);
            if(!w.validSpawn(p)||!w.clear(p,.30f)||(w.step(prev,p-prev)-p).len()>.003f)fail("plaza walk",p);
            grade=max(grade,fabsf(w.ground(prev)-w.ground(p))/(p-prev).len());
            prev=p;++paved;
        }
    }
    std::cout<<"Terrace B plaza samples "<<paved<<" max grade "<<grade<<"\n";
    if(paved<5200||grade>.065f)fail("plaza grade or sample count",e.at(32,-20));
    if(steps<7500||lips<240||portals<1150||samples<11600)fail("coverage",e.at(0));
    std::cout<<"Terrace B steps "<<steps<<" bikes "<<wheels<<" lips "<<lips
             <<" turns "<<turns<<" vehicles "<<portals<<" wheel samples "<<samples<<" pitch "<<pitch
             <<" headroom "<<room<<" errors "<<errors<<"\n";
    return !errors;
}
}
