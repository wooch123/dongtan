#pragma once
#include "../../src/mobility/culture.hpp"
#include <iostream>

namespace village::mobility::culture {
inline bool inspect(const World& w){
    if(!w.localBuildings)return true;
    Street road(w);
    int errors=0,walks=0,bodies=0;
    float minWidth=20,margin=20;
    auto fail=[&](const char* what,V p){
        if(errors<4)std::cout<<"Culture "<<what<<" "<<road.along(p)<<" offset "<<road.across(p)<<"\n";
        ++errors;
    };
    auto& left=w.find(1595);
    auto& right=w.find(1590);
    for(float s=12;s<89;s+=.12f){
        auto k=road.section(s);
        V west=road.at(s,k.west),east=road.at(s,k.east);
        if(w.lineDistance(west,left)>.025f||w.lineDistance(east,right)>.025f)fail("kerb alignment",west);
        minWidth=min(minWidth,k.east-k.west);
        if(k.east-k.west<6.5f)fail("width",west);
        for(float side:{-1.f,1.f}){
            float x=side<0?k.west:k.east;
            V p=road.at(s,x+side*.46f);
            if(w.pixel(p).asphalt>127||w.pixel(p).path<128||
               w.pixel(road.at(s,x-side*.46f)).asphalt<128)fail("paving",p);
        }
    }
    for(float sign:{-1.f,1.f}){
        for(float offset:{.59f,1.36f,2.19f}){
            auto point=[&](float s){return road.at(s,road.section(s).west-offset);};
            V p=point(sign>0?12.f:88.f);
            for(int i=1;i<=950;i++){
                V q=point((sign>0?12.f:88.f)+sign*.08f*i);
                if(!w.validSpawn(q)||(w.step(p,q-p)-q).len()>.003f||
                   w.pixel(q).path<128||w.pixel(q).asphalt>127)fail("walk",q);
                p=q;
                ++walks;
            }
        }
        // Follow the rounded motor-pool lanes, including the nose, tail
        // and centre of a 4.9 m long, 2.06 m wide body in each direction.
        auto& lane=w.lanes.at(sign>0?2:4);
        int count=0;
        for(float t=.2f;t<lane.arc.back()-.2f;t+=.09f){
            V p=lane.point(t);
            float s=road.along(p);
            if(s<10||s>87.5f)continue;
            V u=(lane.point(t+.2f)-lane.point(t-.2f)).unit();
            for(float z:{-2.45f,0.f,2.45f}){
                V base=p+u*z;
                if(!w.clear(base,1.03f))fail("body",base);
                for(float x:{-1.03f,1.03f}){
                    V q=base+u.left()*x;
                    auto k=road.section(road.along(q));
                    float lateral=road.across(q);
                    float gap=min(lateral-k.west,k.east-lateral);
                    margin=min(margin,gap);
                    if(gap<.15f||w.pixel(q).asphalt<128||sign*(lateral-k.middle())<.10f)
                        fail("vehicle edge",q);
                }
            }
            ++count;
        }
        if(count<800)fail("short track",road.axis.p);
        bodies+=count;
    }
    std::cout<<"Culture walk steps "<<walks<<" vehicles sampled "<<bodies
             <<" road width "<<minWidth<<" m, kerb margin "<<margin<<" m, errors "<<errors<<"\n";
    return !errors;
}
}
