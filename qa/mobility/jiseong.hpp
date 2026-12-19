#pragma once
#include "../../src/mobility/jiseong.hpp"
#include <iostream>

namespace village::mobility::jiseong {
inline bool inspect(const World& w){
    if(!w.localBuildings)return true;
    Street st(w);
    int errors=0,walk=0,kerb=0,access=0,lanes=0;
    auto fail=[&](const char* why,V p){
        float s=st.along(p);
        if(errors<7)std::cout<<"Jiseong "<<why<<" "<<s<<" left "<<(p-st.at(s)).len()<<"\n";
        ++errors;
    };
    auto& line=w.find(1592);
    for(int j=0;j<=1700;j++){
        float s=14+.08f*j;
        V p=st.edge(s);
        if(w.lineDistance(p,line)>.04f)fail("boundary",p);
        if(w.pixel(st.edge(s,-.37f)).asphalt<128||w.pixel(st.edge(s,.37f)).asphalt>=128)
            fail("asphalt",p);
    }
    for(float sign:{1.f,-1.f})for(float z:{1.48f,2.1f,2.74f}){
        float from=sign>0?14.f:150.f;
        V p=st.edge(from,z);
        for(int j=1;j<=1700;j++){
            V q=st.edge(from+.08f*j*sign,z);
            if(w.pixel(q).path<128||w.pixel(q).asphalt>127)fail("tiles",q);
            if(!w.validSpawn(q)||(w.step(p,q-p)-q).len()>.003f)fail("walk",q);
            p=q;
            ++walk;
        }
    }
    for(auto c:entries){
        for(int i=-20;i<=20;i++){
            V p=st.edge(c.center+c.half*i/20);
            if(st.lip(p)>.009f)fail("kerb",p);
            ++kerb;
        }
        int count=c.building==86?3:1;
        for(int j=0;j<count;j++){
            float s=c.center;
            if(count==3)s=j==0?31.31f:j==1?37.68f:44.73f;
            float half=count==3?1.31f:1.056f;
            for(float z=st.width(s)-2;z<c.back-half-.28f;z+=.057f){
                V p=st.at(s,z);
                if(!w.clear(p,half))fail("drive",p);
                for(float x:{-half,0.f,half}){
                    auto mask=w.pixel(st.at(s+x,z));
                    if(z<st.width(s)+4.4f&&mask.path<128&&mask.asphalt<128)fail("drive surface",p);
                    ++access;
                }
            }
        }
    }
    auto lane=[&](float s,float z){
        V p=st.at(s,z);
        if(!w.clear(p,.96f)||w.pixel(p).asphalt<128)fail("traffic",p);
        ++lanes;
    };
    for(float s=14;s<226;s+=.16f){
        if(s>150&&s<172)continue;
        lane(s,-1.5f);lane(s,-3.59f);
        if(s>=26&&s<78){
            lane(s,1.54f);lane(s,4.41f);lane(s,7.19f);
        }else{
            lane(s,s>115&&s<147?2.25f:1.53f);
            lane(s,st.width(s)-1.45f);
        }
    }
    for(float s:{71.f,101.f,117.f,133.f,185.f,212.f}){
        V p=st.at(s);
        if(w.clear(p,.22f))fail("divider",p);
    }
    if(kerb!=205||access<2760||lanes<4700||walk!=10200)fail("coverage",st.at(20));
    std::cout<<"Jiseong walk "<<walk<<" drive "<<access<<" lip "<<kerb
             <<" traffic "<<lanes<<" errors "<<errors<<"\n";
    return !errors;
}
}
