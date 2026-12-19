#pragma once
#include "../../src/mobility/hanbitlot.hpp"
#include "../../src/mobility/autos.hpp"
#include <iostream>

namespace village::mobility::hanbitlot {
inline bool inspect(const World& w){
    if(!w.localBuildings)return true;
    Site lot(w);
    int steps=0,cars=0,failed=0,drive=0,paid=0,edge=0,blue=0,paidCars=0;
    auto fail=[&](const char* what,V p){
        if(failed++<18)std::cout<<"Surface lot "<<what<<" "<<lot.along(p)<<" across "<<lot.across(p)<<"\n";
    };
    auto walkTo=[&](V p,V q,bool path){
        if(!w.validSpawn(q)||(w.step(p,q-p)-q).len()>.002f)fail("pedestrian",q);
        if(path&&(w.pixel(q).path<128||w.pixel(q).asphalt>=128))fail("walk surface",q);
        ++steps;
    };
    auto foot=[&](V start,V end){
        for(float d:{1.f,-1.f}){
            V p=d>0?start:end,q=d>0?end:start;
            int n=int(ceilf((q-p).len()/.071f));
            for(int j=0;j<n;j++){
                V a=p+(q-p)*(1.f/(n-j));
                walkTo(p,a,false);p=a;
            }
        }
    };
    for(float direction:{1.f,-1.f})for(float inset:{.79f,1.24f,1.72f}){
        auto at=[&](float s){return lot.at(s,lot.kerb(s)-inset);};
        float s=direction>0?5.f:101.f;
        V p=at(s);
        for(int j=1;j<=1200;j++){
            V q=at(s+.08f*j*direction);
            walkTo(p,q,true);p=q;
        }
    }
    for(float offset:{-.59f,0.f,.59f}){
        foot(lot.at(shopwalk+offset,-6.1f),lot.at(shopwalk+offset,19.37f));
        foot(lot.at(walk+offset,19.37f),lot.at(walk+offset,33.45f));
        foot(lot.at(shopwalk+offset,19.37f),lot.at(walk+offset,19.37f));
    }
    auto testDrive=[&](V p,V normal){
        ++drive;
        if(!w.clear(p,1.06f))fail("drive",p);
        for(float side:{-1.06f,1.06f})if(w.pixel(p+normal*side).asphalt<128)fail("paving",p);
    };
    auto u=lot.r.u,v=u.left();
    for(float s=5;s<101;s+=.067f){
        float z=(lot.kerb(s)+3.3f)*.5f;
        testDrive(lot.at(s,z),v);
        if(s<7||s>100)continue;
        for(float k:{-1.f,1.f})testDrive(lot.at(s,19.5f+k*1.48f),v);
    }
    for(float sign:{-1.f,1.f}){
        float stop=27.81f-1.979f*sign;
        for(float z=29.4f;z<32.5f;z+=.1f){
            V p=lot.at(throat+sign*4.62f,z);
            auto surface=w.pixel(p);
            if(surface.path<128&&surface.asphalt<128)fail("gate shoulder",p);
        }
        for(float z=19;z<35;z+=.07f)
            if(fabsf(z-stop)>1.18f)testDrive(lot.at(throat+sign*2.56f,z),u);
        if(w.clear(lot.at(throat+sign*2.56f,stop),.22f))fail("closed gate",lot.at(throat,stop));
    }
    for(float s:{18.73f,27.17f,49.8f,shopwalk,101.37f}){
        V p=lot.at(s,lot.kerb(s));
        if(w.lineDistance(p,w.find(1582))>.08f||lot.lip(p,1582)>.009f)fail("kerb",p);
    }
    auto slots=layout();
    vector<V> occupied;
    for(auto b:slots){
        if(b.group)++paid;else ++edge;
        if(b.accessible)++blue;
        for(float x:{-1.f,1.f})for(float z:{-2.28f,2.28f}){
            V p=lot.at(b.s+x,b.z+z);
            if(w.pixel(p).asphalt<128)fail("bay surface",p);
        }
    }
    for(const auto& [key,b]:w.batches)if(b.parked){
        float s=lot.along(b.center),z=lot.across(b.center);
        if(s<5||s>101||z<2.1f||z>29)continue;
        int matches=0;
        for(auto a:slots)if(fabsf(a.s-s)<.155f&&fabsf(a.z-z)<.144f){
            ++matches;
            if(a.group)++paidCars;
            if(a.accessible)fail("blocked transfer",b.center);
        }
        for(V other:occupied)if((other-b.center).len()<2.17f)fail("parked overlap",b.center);
        if(matches!=1)fail("off stall",b.center);
        occupied.push_back(b.center);++cars;
    }
    if(paid!=60||edge!=32||blue!=3||paidCars<42||cars<68)fail("counts",lot.at(21));
    std::cout<<"Surface lot "<<paid<<" + "<<edge<<" accessible "<<blue<<" parked "<<cars
             <<" inside "<<paidCars<<" steps "<<steps<<" through "<<drive<<" errors "<<failed<<"\n";
    return !failed;
}
}
