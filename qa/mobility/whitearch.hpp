#pragma once
#include "../../src/mobility/whitearch.hpp"
#include <iostream>

namespace village::mobility::whitearch {
inline bool inspect(const World& w){
    if(!w.localBuildings)return true;
    Passage r(w);
    if(!r.half)return false;
    int errors=0,walk=0,body=0,kerb=0,paths=0;
    float pitch=0,head=20;
    auto check=[&](bool ok,const char* what,V p){
        if(ok)return;
        if(++errors<10)std::cout<<"SM "<<what<<" "<<r.offset(p)<<","<<r.along(p)<<"\n";
    };
    for(float shift:{-.34f,0.f,.34f})for(float dir:{-1.f,1.f}){
        V last{};
        for(int i=0;i<=500;++i){
            float x=-6.74f+dir*(i-250)*.052f;
            V p=r.at(x,-1.68f+shift);
            check(w.validSpawn(p)&&(!i||(w.step(last,p-last)-p).len()<.003f),"walk",p);
            if(fabsf(x)>2.23f)
                check(w.pixel(p).path>127&&w.pixel(p).asphalt<128,"path",p);
            if(fabsf(x)<1.12f)check(w.pixel(p).asphalt>127,"apron",p);
            last=p;++walk;
        }
    }
    for(int i=-38;i<=38;++i){
        float x=i*.05f;
        V p=r.at(x,r.edge(x));
        check(w.lineDistance(p,w.find(1596))<.054f&&r.lip(p)<.012f,"curb",p);
        ++kerb;
    }
    for(bool out:{false,true}){
        V prev{};
        for(int i=0;i<=400;i++){
            float d=(out?400-i:i)*.04f-3.88f;
            V p=r.at(0,d);
            check(w.validSpawn(p)&&(!i||(w.step(prev,p-prev)-p).len()<.003f),"centre",p);
            if(i)pitch=max(pitch,fabsf(w.ground(p)-w.ground(prev))/.04f);
            if(d>roofStart-.167f)head=min(head,r.lid(w)-w.ground(p));
            for(float x:{-.968f,0.f,.968f})for(int j=-10;j<=10;j++){
                V q=r.at(x,d+j*.233f);
                check(w.clear(q,.05f),"body",q);
                if(r.along(q)>-.25f)check(w.pixel(q).asphalt>127,"drive",q);
                ++body;
            }
            ++paths;prev=p;
        }
    }
    check(pitch<.18f&&head>2.35f,"clearance",r.at(0,roofStart));
    check(w.ground(r.at(0,0))-w.ground(r.at(0,14))>1.57f,"descent",r.at(0,14));
    check(!w.clear(r.at(0,endWall),.19f)&&!w.clear(r.at(1.446f,-.409f),.07f),"end",r.at(0,endWall));
    std::cout<<"SM walk "<<walk<<" lips "<<kerb<<" centre "<<paths<<" shell "<<body
             <<" pitch "<<pitch<<" head "<<head<<" errors "<<errors<<"\n";
    return errors==0;
}
}
