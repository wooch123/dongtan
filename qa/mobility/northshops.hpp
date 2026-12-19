#pragma once
#include "../../src/mobility/northshops.hpp"
#include <iostream>

namespace village::mobility::northshops {
inline bool inspect(const World& w){
    if(!w.localBuildings)return true;
    Lane lane(w);
    int failed=0,steps=0,through=0,parked=0;
    auto fail=[&](const char* issue,V p){
        if(failed<7)std::cout<<"North shops "<<issue<<" "<<lane.along(p)<<" offset "<<lane.across(p)<<"\n";
        ++failed;
    };
    auto walk=[&](V p,V q){
        if(!w.validSpawn(q)||(w.step(p,q-p)-q).len()>.003f)fail("walk",q);
        ++steps;
    };
    for(float side:{-1.f,1.f}){
        const auto& line=w.find(side>0?1585:1592);
        for(float s=14;s<=154;s+=.08f){
            V p=lane.kerb(s,side);
            if(w.lineDistance(p,line)>.036f)fail("edge",p);
            if(w.pixel(lane.kerb(s,side,-.38f)).asphalt<128||
               w.pixel(lane.kerb(s,side,.38f)).asphalt>=128)fail("asphalt",p);
        }
        for(float direction:{1.f,-1.f})for(float inset:{1.5f,2.12f,2.58f}){
            float s=direction>0?14.f:154.f;
            V p=lane.kerb(s,side,inset);
            for(int j=1;j<=1750;j++){
                V q=lane.kerb(s+.08f*j*direction,side,inset);
                if(w.pixel(q).path<128||w.pixel(q).asphalt>127)fail("pavement",q);
                walk(p,q);p=q;
            }
        }
    }
    for(auto c:crossings)for(float direction:{1.f,-1.f}){
        for(float offset:{-.74f,0.f,.74f}){
            float s=c.station+offset;
            V p=lane.kerb(s,-direction,2.43f),end=lane.kerb(s,direction,2.43f);
            if(lip(lane,lane.kerb(s,direction))>.009f)fail("kerb drop",p);
            for(int j=1;j<=160;j++){
                V q=p+(end-p)*(1.f/(161-j));
                walk(p,q);p=q;
            }
        }
    }
    auto& plaza=w.find(1191).pts;
    for(float side:{-1.f,1.f}){
        V v=(plaza[side>0?1:3]-plaza[2]).unit();
        for(float x:{-2.f,0.f,2.f}){
            V p=lane.kerb(crossings[1].station+x,side,2.f);
            for(int i=0;i<360;i++){
                V q=p+v*.08f;
                if(w.pixel(q).path<128||w.pixel(q).asphalt>127)fail("plaza surface",q);
                walk(p,q);p=q;
            }
        }
    }
    for(auto& [id,b]:w.batches)if(b.parked){
        float s=lane.along(b.center);
        if(s<13||s>154||fabsf(lane.across(b.center)-lane.section(s).centre)>4)continue;
        ++parked;
        for(auto c:crossings)if(fabsf(s-c.station)<c.half+3.2f)fail("parked across zebra",b.center);
    }
    if(parked<10)fail("missing bays",lane.center(65));
    // Follow the single running lane with a 4.9 x 2.06 m test body.
    for(float s=15;s<=153;s+=.08f){
        auto r=lane.frame(s);
        for(float x:{-2.45f,0.f,2.45f}){
            V p=r.at(x);
            if(!w.clear(p,1.03f))fail("running lane",p);
            for(float y:{-1.03f,1.03f})
                if(w.pixel(r.at(x,y)).asphalt<128)fail("off road",p);
            ++through;
        }
    }
    std::cout<<"North shops steps "<<steps<<" through "<<through<<" parked "<<parked<<" errors "<<failed<<"\n";
    return !failed;
}
}
