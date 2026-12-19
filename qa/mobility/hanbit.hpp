#pragma once
#include "../../src/mobility/hanbit.hpp"
#include <iostream>

namespace village::mobility::hanbit {
inline bool inspect(const World& w){
    if(!w.localBuildings)return true;
    Street street(w);
    int failed=0,steps=0,probes=0,drive=0,close=0;
    auto fail=[&](const char* issue,int i,V p){
        auto& a=street.arms[i];
        if(failed++<12)std::cout<<"Hanbit "<<issue<<" link "<<i<<" at "<<a.along(p)<<" side "<<a.across(p)<<"\n";
    };
    auto walk=[&](int i,V p,V q,bool foot){
        if(!w.validSpawn(q)||(w.step(p,q-p)-q).len()>.003f)fail("walk",i,q);
        if(foot&&(w.pixel(q).asphalt>127||w.pixel(q).path<128))fail("path",i,q);
        ++steps;
    };
    for(int i=0;i<4;i++){
        auto& a=street.arms[i];
        for(float side:{-1.f,1.f}){
            for(float inset:{1.46f,1.93f,2.40f})for(float dir:{-1.f,1.f}){
                float start=dir>0?a.start+.22f:a.finish-.22f;
                auto path=[&](float s){return a.at(s,side,street.walkDepth(i,side,s,inset));};
                V p=path(start);
                for(float s=start+dir*.08f;s>a.start+.20f&&s<a.finish-.2f;s+=dir*.08f){
                    V q=path(s);
                    walk(i,p,q,true);p=q;
                }
            }
            for(float s=a.start;s<=a.finish;s+=.08f){
                if(w.lineDistance(a.at(s,side),w.find(side>0?a.left:a.right))>.174f)
                    fail("edge",i,a.at(s,side));
                V p=a.road.at(s,i==3?0.f:side*1.63f);
                if(!w.clear(p,1.04f))fail("traffic",i,p);
                for(float gap:{1.04f,-1.04f})if(w.pixel(p+a.road.u.left()*gap).asphalt<128)fail("lane",i,p);
                ++probes;
            }
        }
    }
    auto& approach=street.arms[0];
    float spare=10;
    for(float x:{-1.04f,0.f,1.04f}){
        float s=street.hotel+x;
        for(float z=-2.4f;z<7.6f;z+=.06f){
            V p=approach.at(street.throat(z)+x,1,z);
            // Check the actual 2.08 m body and record the remaining distance
            // to the pillars and side walls on either side of the throat.
            float gap=10;
            for(const auto& b:w.barriers)gap=min(gap,(p-nearest(p,b.a,b.b)).len()-b.r);
            spare=min(spare,gap);
            if(gap<.132f)++close;
            if(gap<.10f)fail("hotel",0,p);
            ++drive;
        }
        if(street.lip(approach.at(s,1),approach.left)>.009f||
           street.lip(approach.at(s,-1),approach.right)<.121f)
            fail("hotel kerb",0,approach.at(s,1));
    }
    for(auto c:zebras){
        auto& a=street.arms[c.arm];
        for(float d:{-1.f,1.f})for(float delta:{-.85f,0.f,.85f}){
            float s=c.station+delta;
            V p=a.at(s,d,2.43f),end=a.at(s,-d,2.43f);
            if(street.lip(a.at(s,d),d>0?a.left:a.right)>.009f)fail("lip",c.arm,p);
            for(int j=1;j<=160;j++){
                V q=p+(end-p)*(1.f/(161-j));
                walk(c.arm,p,q,false);p=q;
            }
        }
    }
    std::cout<<"Hanbit steps "<<steps<<" through "<<probes<<" hotel "<<drive<<" margin "<<spare<<" m, below 132 mm "<<close<<", errors "<<failed<<"\n";
    return failed==0;
}
}
