#pragma once
#include "../../src/mobility/hanbitarch.hpp"
#include <iostream>

namespace village::mobility::hanbitarch {
inline bool inspect(const World& w){
    if(!w.localBuildings)return true;
    Entry e(w);
    int steps=0,probes=0,blocks=0,bad=0;
    auto fail=[&](const char* why,V p){
        if(++bad<19)std::cout<<"Arch "<<why<<" "<<e.along(p)<<" across "<<e.across(p)<<"\n";
    };
    auto check=[&](V a,V b,bool path){
        int n=int(ceilf((b-a).len()/.07f));
        for(float d:{1.f,-1.f}){
            V p=d>0?a:b;
            for(int i=1;i<=n;i++){
                V q=p+(b-a)*(d/n);
                if(!w.validSpawn(q)||(w.step(p,q-p)-q).len()>.003f)fail("walk",q);
                if(path&&(w.pixel(q).asphalt>=128||w.pixel(q).path<128))fail("paving",q);
                ++steps;
                p=q;
            }
        }
    };
    for(float inset:{-.72f,0.f,.72f}){
        check(e.road.at(7.65f,8+inset),e.road.at(46,8+inset),true);
        check(e.road.at(7.65f,-13.42f+inset),e.road.at(46,-13.42f+inset),true);
        check(e.road.at(5.09f+inset*.69f,-12.4f),e.road.at(5.09f+inset*.69f,8),false);
    }
    for(float side:{-1.f,1.f}){
        for(float s=3.95f;s<=railEnd-.81f;s+=.053f){
            float z=side*(.58f+e.half(s))*.5f;
            V p=e.at(s,z);
            if(fabsf(s-barrier(side))>1.27f&&!w.clear(p,1.05f))fail("lane",p);
            for(float offset:{-1.05f,0.f,1.05f}){
                V q=e.at(s,z+offset);
                if(w.pixel(q).asphalt<128)fail("asphalt",q);
                ++probes;
            }
        }
        auto stop=[&](V p){
            if(w.clear(p,.15f))fail("barrier missing",p);
            ++blocks;
        };
        for(float s=railStart;s<=railEnd;s+=.16f)stop(e.at(s,(e.half(s)+.171f)*side));
        for(float d=.81f;d<3.28f;d+=.08f)stop(e.at(barrier(side),d*side));
    }
    // A closed building outline includes the last-to-first segment.
    const auto& vault=w.find(114);
    auto& p=vault.pts;
    V end=e.at(e.end);
    if(min(w.lineDistance(end,vault),(nearest(end,p.back(),p.front())-end).len())>.03f)
        fail("vault edge",end);
    float vaultHeight=0,minHeight=99;
    for(V v:p)vaultHeight+=w.ground(v)/p.size();
    for(int i=0;i<=40;i++){
        V v=p.front()+(p.back()-p.front())*(i/40.f);
        float x=i/20.f-1;
        float clearance=vaultHeight+2.66f+1.68f*(1-x*x)-w.ground(v);
        minHeight=min(minHeight,clearance);
        if(clearance<2.04f)fail("canopy clearance",v);
    }
    std::cout<<"Hanbit arch headroom "<<minHeight<<" m\n";
    std::cout<<"Hanbit arch steps "<<steps<<" drive "<<probes<<" barriers "<<blocks<<" errors "<<bad<<"\n";
    return bad==0&&steps>8100&&probes>1850&&blocks>220;
}
}
