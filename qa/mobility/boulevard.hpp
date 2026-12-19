#pragma once
#include "../../src/mobility/boulevard.hpp"
#include <iostream>

namespace village::mobility::boulevard {
inline bool inspect(const World& w){
    if(!w.localBuildings)return true;
    Row r(w);
    int errors=0,steps=0,road=0;
    auto fail=[&](const char* what,V p){
        if(errors<5)std::cout<<"Boulevard "<<what<<" "<<r.along(p)<<" offset "<<r.across(p)<<"\n";
        ++errors;
    };
    if(r.end-r.start<90||r.breakAt-r.red<25||r.finish-r.resume<10||
       !(r.breakAt<r.dnc&&r.dnc<r.cheon&&r.cheon<r.resume))fail("layout",r.kerb.p);
    for(float offset:{2.75f,r.guide,3.98f})for(float direction:{1.f,-1.f}){
        float s=direction>0?r.start:r.end;
        V prev=r.kerb.at(s,offset);
        for(int i=1;i*.08f<r.end-r.start;i++){
            V p=r.kerb.at(s+i*.08f*direction,offset);
            if(!w.validSpawn(p)||(w.step(prev,p-prev)-p).len()>.003f||
               w.pixel(p).asphalt>127)fail("walk",p);
            prev=p;
            ++steps;
        }
    }
    for(float s=r.red;s<r.finish;s+=.10f){
        for(float offset:{-2.9f,-1.7f,-.6f}){
            V p=r.kerb.at(s,offset);
            if(w.pixel(p).asphalt<128||!w.clear(p,.44f))fail("road",p);
            ++road;
        }
        if((fabsf(s-r.dnc)<4||fabsf(s-r.cheon)<4)&&r.painted(s))fail("gap",r.kerb.at(s));
    }
    for(auto& [id,b]:w.batches)if(b.parked){
        float s=r.along(b.center),x=r.across(b.center);
        if(x> -4.f&&x<.5f&&s>r.start-2.6f&&s<r.end+2.6f)fail("parked",b.center);
    }
    std::cout<<"Boulevard walk steps "<<steps<<" road samples "<<road
             <<" red gap "<<r.resume-r.breakAt<<" m, errors "<<errors<<"\n";
    return !errors;
}
}
