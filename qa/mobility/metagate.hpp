#pragma once
#include "../../src/mobility/metagate.hpp"
#include <iostream>

namespace village::mobility::metagate {
inline bool inspect(const World& w){
    if(!w.localBuildings)return true;
    Entry e(w);
    int steps=0,cyclePoints=0,lanes=0,bends=0,ring=0,lips=0,errors=0;
    auto fail=[&](const char* reason,V p){
        if(errors<13)std::cout<<"Metapolis "<<reason<<" s "<<e.along(p)<<" z "<<e.north(p)<<"\n";
        ++errors;
    };
    for(float side:{-1.f,1.f})for(float d:{-.56f,0.f,.56f}){
        V p;
        for(int i=0;i<=1136;i++){
            float z=side*(i*.08f-45.44f);
            float s=walk(z)+d;
            if(fabsf(z)<metagate::half)s=6.26f+d+.034f*z;
            V q=e.at(s,z);
            if(!w.validSpawn(q)||(i&&(w.step(p,q-p)-q).len()>.003f))fail("foot",q);
            if(fabsf(z)<half-.35f&&w.pixel(q).asphalt<128)fail("crossing",q);
            if(fabsf(z)>half+.48f&&w.pixel(q).path<128)fail("path",q);
            V c=e.at(cycle(z)+d*.7f,z);
            if(!w.clear(c,.36f)||(fabsf(z)>half+.48f&&w.pixel(c).path<128))fail("cycle",c);
            p=q;++steps;++cyclePoints;
        }
    }
    for(float side:{-1.f,1.f})for(int j=0;j<=111;j++){
        V p=e.at(5.84f+j*.04f,half*side);
        if(e.lip(p)>.009f||w.lineDistance(p,w.find(1599))>.06f)fail("lip",p);
        ++lips;
    }
    // Sweep a 4.8 by 2.04 m car through each gap. The outer lanes
    // and inner lanes have separate turning radii and merge points.
    float height=soffit(w,e)-beamDepth,minClearance=100;
    auto car=[&](V p,V u){
        for(float s:{-2.4f,-1.2f,0.f,1.2f,2.4f}){
            V q=p+u*s;
            if(!w.clear(q,1.025f))fail("pier or rail",q);
            for(float d:{-.988f,0.f,.988f}){
                V x=q+u.left()*d;
                if(w.pixel(x).asphalt<128)fail("paving",x);
                if(e.along(x)>13&&e.along(x)<29){
                    float room=height-w.ground(x)-.026f;
                    minClearance=min(minClearance,room);
                    if(room<3.2f)fail("headroom",x);
                }
            }
        }
    };
    for(float side:{-1.f,1.f})for(float d:{2.79f,6.97f}){
        for(int i=0;i<=257;i++){
            float s=8.16f+i*.1f;
            car(e.at(s,side*d),e.axis.u);++lanes;
        }
        auto turn=[&](float angle){
            // Stay in the near lane until past the corner return.
            float r=d>5?5.24f:9.42f;
            return e.at((side>0?2.23f:1.55f)+r*(1-cosf(angle)),side*(d+r*(1-sinf(angle))));
        };
        for(int i=0;i<=180;i++){
            float a=i*pi/360.f;
            car(turn(a),(turn(a+.001f)-turn(a-.001f)).unit());++bends;
        }
        auto merge=[&](float t){
            float f=1-t;
            return e.at(30.2f*f*f+2*37.6f*f*t+42.95f*t*t,side*(d*f*f+2*d*f*t+11.2f*t*t));
        };
        for(int i=0;i<=155;i++){
            float t=i/155.f;
            car(merge(t),(merge(t+.002f)-merge(t-.002f)).unit());++bends;
        }
    }
    auto& loop=w.find(1195).pts;
    for(size_t i=1;i<loop.size();i++)for(int j=0;j<80;j++){
        V p=loop[i-1]+(loop[i]-loop[i-1])*(j/80.f);
        car(p,(loop[i]-loop[i-1]).unit());++ring;
    }
    for(float s:{17.6f,26.7f})for(float z:{-10.54f,-5.11f,5.11f,10.54f}){
        if(w.validSpawn(e.at(s,z))||w.clear(e.at(s-.63f,z),.09f))fail("unblocked pier",e.at(s,z));
    }
    for(float s=11.2f;s<25;s+=.06f)if(w.clear(e.at(s),.106f))fail("missed median",e.at(s));
    if(w.validSpawn(e.at(edge(-12.45f)+1.03f,-12.45f)))fail("parking sign",e.at(4.6f,-12.45f));
    if(lips<220||ring<950||lanes<1000||bends<1300||steps<6800)fail("coverage",e.at(0));
    std::cout<<"Metapolis steps "<<steps<<" cycling "<<cyclePoints<<" lips "<<lips
             <<" lanes "<<lanes<<" bends "<<bends<<" roundabout "<<ring<<" clearance "<<minClearance<<" errors "<<errors<<"\n";
    return !errors;
}
}
