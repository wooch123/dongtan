#pragma once
#include "../../src/mobility/daeun.hpp"
#include "../../src/mobility/autos.hpp"
#include "../../src/mobility/streets.hpp"
#include <iostream>

namespace village::mobility::daeun {
inline int check(World& w){
    int errors=0,bays=0,blue=0,parked=0;
    auto fail=[&](const char* label,V p){
        V q=local(p);
        std::cout<<"Daeun "<<label<<" at "<<q.x<<","<<q.z<<"\n";
        for(auto& b:w.barriers)if((p-nearest(p,b.a,b.b)).len()<b.r+.41f){
            V a=local(b.a),c=local(b.b);
            std::cout<<"  barrier "<<a.x<<","<<a.z<<" to "<<c.x<<","<<c.z<<" radius "<<b.r<<"\n";
        }
        ++errors;
    };
    auto lane=[&](V a,V b,float r){
        int steps=int(ceilf((b-a).len()/.1f));
        for(int j=0;j<=steps;j++){
            V p=a+(b-a)*(float(j)/steps);
            if(!w.clear(p,r)||!w.validSpawn(p)){fail("blocked",p);return;}
        }
    };
    for(float s:{-1.f,1.f}){
        lane(at(s*1.49f,-37),at(s*1.49f,37),1.17f);
        lane(at(-13,gate+s*2.48f),at(0,gate+s*2.48f),1.19f);
    }
    lane(at(-21,walk),at(21,walk),.68f);
    if(w.localBuildings){
        auto path=passage(w);
        for(float z:{-2.76f,-.92f,.92f,2.76f})
            if(w.validSpawn(at(20.68f,walk+z)))fail("missing post",at(20.68f,walk+z));
        for(float d:trees)if(w.clear(path.at(d,0),.22f))fail("tree bed",path.at(d,0));
        lane(at(19,walk),path.at(2,0),.63f);
        lane(at(9.43f,streetEnd-.5f),at(9.43f,walk),.59f);
        lane(at(18.05f,streetEnd-1),at(18.05f,walk),1.13f);
        int count=0;
        for(int i=0;i<streetCount;i++){
            float z=streetStart-(i+.5f)*streetPitch;
            V p=streetBay(i);
            for(float x=.4f;x<streetDepth;x+=.48f)
                if(w.pixel(at(streetBack+x,z)).asphalt<222)fail("street surfacing",p);
            if(i==2||i==3)lane(at(streetBack+1.83f,z),at(17,z),.98f);
            else if(w.validSpawn(p))fail("street vehicle",p);
            else count++;
        }
        if(count!=4)fail("street count",origin);
        for(float side:{-1.f,1.f}){
            V turn=path.at(6,side*1.94f),end=path.at(path.length-.52f,side*1.94f);
            lane(path.at(2,0),turn,.58f);
            lane(turn,end,.58f);
            for(int dir:{-1,1}){
                V p=dir==1?turn:end,q=dir==1?end:turn;
                int steps=int(ceilf((q-p).len()/.1f));
                V increment=(q-p)*(1.f/steps);
                for(int step=0;step<steps;step++)p=w.step(p,increment);
                if((p-q).len()>.005f)fail("east passage",p);
            }
        }
    }
    lane(at(-9.6f,-37),at(-9.6f,37),.30f);
    for(float x:{-20.1f,-11.49f,-8.49f,8.49f,13.32f,19.95f})
        for(float z:{walk-1.5f,walk,walk+1.5f})
            if(curbHeight(at(x,z))>.01f)fail("crossing lip",at(x,z));
    const auto& outline=w.find(1594).pts;
    for(size_t j=1;j<outline.size();++j){
        V q=nearest(origin,outline[j-1],outline[j]);
        if((q-origin).len()<front)fail("old service curb",q);
    }
    if(!w.validSpawn({10.29f,-85.26f}))fail("original viewpoint",{10.29f,-85.26f});
    for(V p:{at(-5.84f,gate),at(-8.45f,gate-4.71f),at(6.97f,-10.43f),at(-8.62f,6.8f)})
        if(w.validSpawn(p))fail("fixture collision",p);
    for(auto row:rows){
        bays+=row.count;
        if(row.accessible)blue+=row.count;
        for(int i=0;i<row.count;i++){
            float z=row.start+(i+.5f)*row.pitch;
            V p=at(row.side*(front+back)*.5f,z);
            if(w.pixel(p).asphalt<240)fail("unpaved stall",p);
            if(row.accessible){
                lane(at(row.side*front,z),at(row.side*7.9f,z),.5f);
                lane(at(row.side*front,z+1.24f),at(row.side*7.9f,z+1.24f),.38f);
            }
        }
    }
    // A rotated car must fit entirely inside one ordinary stall. The common
    // estate checks also validate the tyre contacts and physical hull.
    for(auto& [key,b]:w.batches)if(b.parked){
        V q=local(b.center);
        if(fabsf(q.x)>back||fabsf(q.z)>40)continue;
        int model=int(b.vert[0].color>>24)-48;
        if(model<0||model>=int(std::size(cars)))continue;
        ++parked;
        auto body=cars[model];
        auto hull=std::find_if(w.interiors.begin(),w.interiors.end(),[&](auto& a){return (a.p-b.center).len()<.001f;});
        if(hull==w.interiors.end()){fail("missing hull",b.center);continue;}
        float c=fabsf(dot(hull->u,east)),s=fabsf(dot(hull->u,north));
        float dx=(c*body.length+s*body.width)*.5f,dz=(s*body.length+c*body.width)*.5f;
        bool fits=false;
        for(auto row:rows)if(!row.accessible&&row.side*q.x>0){
            float pos=(q.z-row.start)/row.pitch;
            if(pos>=0&&pos<row.count&&fabsf(pos-floorf(pos)-.5f)*row.pitch+dz<row.pitch*.5f
                &&fabsf(q.x)-dx>front&&fabsf(q.x)+dx<back)fits=true;
        }
        if(!fits)fail("stall overrun",b.center);
    }
    if(bays!=52||blue!=3||parked<30||parked>bays-blue)++errors;
    std::cout<<"Daeun bays "<<bays<<", accessible "<<blue<<", parked "<<parked<<", errors "<<errors<<"\n";
    return errors;
}
}
