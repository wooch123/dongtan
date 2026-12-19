#pragma once
#include "../../src/mobility/platinum.hpp"
#include <iostream>

namespace village::mobility::platinum {
inline bool inspect(const World& w){
    if(!w.localBuildings)return true;
    Site s(w.find(70));
    int bad=0,trips=0,steps=0,tests=0;
    auto fail=[&](const char* why,V p){
        if(++bad<18)std::cout<<"Platinum "<<why<<" x "<<s.x(p)<<" z "<<s.z(p)<<"\n";
    };
    auto walk=[&](V a,V b){
        int n=int(ceilf((b-a).len()/.061f));
        for(float side:{-1.f,1.f}){
            V p=side>0?a:b;
            for(int i=0;i<n;i++){
                V q=p+(b-a)*(side/n);
                if(!w.validSpawn(q)||(w.step(p,q-p)-q).len()>.002f)fail("walk",q);
                if(w.pixel(q).path<128||w.pixel(q).asphalt>=128)fail("path",q);
                p=q;
                steps++;
            }
            trips++;
        }
    };
    for(float d:{-.64f,0.f,.64f}){
        walk(s.at(-32.26f+d,19.61f),s.at(-32.26f+d,-33.8f));
        walk(s.at(-32.2f,-33.03f+d),s.at(31.84f,-33.03f+d));
        walk(s.at(31.84f+d,-33),s.at(31.84f+d,18));
        walk(s.at(-32.31f,westDoor+d),s.at(west+.87f,westDoor+d));
        walk(s.at(southDoor+d,-33.08f),s.at(southDoor+d,south+4.84f));
        walk(s.at(-31.95f,20.34f+d),s.at(-14.09f,20.34f+d));
        walk(s.at(-1.84f,20.34f+d),s.at(31.84f,20.34f+d));
    }
    walk(s.at(-32.28f,westDoor+2.77f),s.at(west+.54f,westDoor+2.77f));
    for(V p:{s.at(west+2,0),s.at(22,-22),s.at(east-1,0),s.at(-14,south+2)})
        if(w.validSpawn(p))fail("wall interior",p);
    for(float side:{-1.f,1.f}){
        for(float d=1.24f;d<=5.72f;d+=.044f){
            V p=s.gate(d,side*1.86f);
            if(!w.clear(p,1.05f))fail("lane",p);
            for(float k:{-1.05f,0.f,1.05f}){
                V q=p+s.axis.u*k;
                if(w.pixel(q).asphalt<128)fail("paving",q);
                ++tests;
            }
        }
        if(w.clear(s.gate(0,side*1.86f),.11f))fail("boundary",s.gate(0));
    }
    int lips=0;
    // This curb also runs along the hotel row hundreds of metres north.
    // Sample the continuous return at the actual vehicle approach.
    const auto& line=w.find(1582).pts;
    for(size_t i=1;i<line.size();i++){
        V a=line[i-1],b=line[i];
        if((nearest(s.gate(2.6f),a,b)-s.gate(2.6f)).len()>5.5f)continue;
        int n=int(ceilf((b-a).len()/.062f));
        for(int j=0;j<n;j++){
            V p=a+(b-a)*((j+.5f)/n);
            if(fabsf(s.x(p)-centre)>half||s.z(p)<s.north||s.z(p)>s.north+5.5f)continue;
            if(s.drop(p)>.009f)fail("lip",p);
            ++lips;
        }
    }
    std::cout<<"Platinum foot "<<trips<<" steps "<<steps<<" drive "<<tests
             <<" lips "<<lips<<" errors "<<bad<<"\n";
    return bad==0&&trips==44&&steps>20000&&tests>600&&lips>=108;
}
}
