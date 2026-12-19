#pragma once
#include "../../src/mobility/mallnorth.hpp"
#include <iostream>

namespace village::mobility::mallnorth {
inline bool inspect(const World& w){
    if(!w.localBuildings)return true;
    Entry e(w);
    int errors=0,steps=0,portals=0,samples=0,lips=0;
    float pitch=0,room=10;
    auto fail=[&](const char* name,V p){
        if(errors<10)std::cout<<"Terrace A "<<name<<" s "<<e.along(p)<<" z "<<e.across(p)<<"\n";
        ++errors;
    };
    for(float dir:{-1.f,1.f})for(float d:{-.49f,0.f,.49f}){
        V p;
        for(int i=0;i<=800;i++){
            float z=dir>0?-10.f+.08f*i:54.f-.08f*i;
            float s=line(z)+3.66f+d;
            V q=e.at(s,z);
            if(!w.validSpawn(q)||(i&&(w.step(p,q-p)-q).len()>.003f))fail("walk",q);
            if(fabsf(z)<half-.39f&&w.pixel(q).asphalt<128)fail("cross",q);
            if(fabsf(z)>half+.43f&&w.pixel(q).path<128)fail("path",q);
            p=q;++steps;
        }
    }
    for(float sign:{-1.f,1.f})for(int i=0;i<=120;i++){
        float z=sign*half;
        V p=e.at(line(z)+1.94f+i*.036f,z);
        if(e.lip(p)>.009f||w.lineDistance(p,w.find(1599))>.13f)fail("kerb",p);
        ++lips;
    }
    // Test both faces at the inside corner, including the side door
    // that would silently disappear if there were too little clearance.
    int returns=0;
    float step=0;
    auto link=[&](V a,V b){
        for(int i=0;i<=160;i++){
            V p=a+(b-a)*(float(i)/160);
            if(!w.validSpawn(p)||!w.clear(p,.53f))fail("sidewalk",p);
            if(i){
                V prev=p-(b-a)*(1.f/160);
                if((w.step(prev,p-prev)-p).len()>.003f)fail("step",p);
                step=max(step,fabsf(w.ground(p)-w.ground(prev)));
            }
            ++returns;
        }
    };
    link(e.at(8.51f,-13.84f),e.at(22.65f,-13.84f));
    link(e.at(22.65f,-13.84f),e.at(22.65f,-10.37f));
    link(e.at(22.65f,-10.37f),e.at(37.55f,-10.37f));
    if(step>.04f)fail("sidewalk height",e.at(22.65f,-10.37f));
    auto& wall=w.find(95).pts;
    int leaves=0;
    // A shop without a viable approach turns into a display window.
    // Inspect the emitted doors as well as the unobstructed pavement.
    for(auto& [key,batch]:w.batches){
        if((batch.center-e.at(30)).len()>86)continue;
        for(size_t i=0;i+3<batch.vert.size();++i){
            const auto& a=batch.vert[i];
            const auto& b=batch.vert[i+1];
            if((a.color>>24)!=Shop||a.color!=b.color||a.uv.z!=0||b.uv.z!=0||
               a.uv.x<=.001f||a.uv.x>=b.uv.x||b.uv.x>=.999f)continue;
            V p=(a.p.flat()+b.p.flat())*.5f;
            if((nearest(p,wall[16],wall[17])-p).len()>.4f||e.along(p)>40)continue;
            V u=(b.p.flat()-a.p.flat()).unit();
            for(float d:{.56f,1.06f,1.56f})for(float x:{-.31f,0.f,.31f}){
                if(!w.clear(p+u*x-u.left()*d,.3f))fail("shop access",p);
            }
            ++leaves;
        }
    }
    if(leaves<2)fail("missing side entrance",wall[17]);
    float y=w.ground(e.at(lintel))+3.71f-.192f;
    for(float lane:{-3.24f,2.17f,4.96f}){
        for(int i=0;i<=300;i++){
            float s=lane<0?8.87f+i*.08f:32.87f-i*.08f;
            V p=e.at(s,lane);
            if(!w.validSpawn(p))fail("body",p);
            for(float axle:{-2.31f,-1.41f,0.f,1.41f,2.31f}){
                V at=e.at(s+axle,lane);
                if(!w.clear(at,1.018f))fail("column",at);
                for(float side:{-1.f,1.f}){
                    V q=e.at(s+axle,lane+side*.971f);
                    if(w.pixel(q).asphalt<128)fail("outside",q);
                    float g=w.ground(q);
                    float slope=fabsf(w.ground(q+e.road.u*.25f)-g)*4;
                    if(s+axle>15)pitch=max(pitch,slope);
                    if(s+axle>lintel-.28f)room=min(room,y-g);
                    ++samples;
                }
            }
            ++portals;
        }
    }
    // The median break must accommodate both outbound turns and the
    // two arrivals, including each overhang. The opposite street is
    // offset from the middle of the garage entrance.
    int turns=0;
    auto bend=[&](float start,float lane,float side,float radius){
        auto curve=[&](float a){
            return e.at(start+radius*(1-cosf(a)),lane+side*radius*(1-sinf(a)));
        };
        for(int i=0;i<=180;i++){
            float t=i*pi/360;
            V p=curve(t),u=(curve(t+.002f)-curve(t-.002f)).unit();
            for(float end:{-2.31f,-1.2f,0.f,1.2f,2.31f}){
                V q=p+u*end;
                if(!w.clear(q,1.021f))fail("turn obstacle",q);
                for(float side:{-.965f,.965f}){
                    V r=q+u.left()*side;
                    if(w.pixel(r).asphalt<128)fail("turn off road",r);
                }
            }
            ++turns;
        }
    };
    bend(2.36f,-3.24f,-1,6.94f);
    bend(-1.64f,-3.24f,1,11.04f);
    bend(2.83f,4.96f,1,6.43f);
    bend(-2.16f,2.17f,-1,11.83f);
    if(room<2.68f||pitch>.18f||pitch<.11f||w.ground(e.at(15))-w.ground(e.at(35))<2.19f)
        fail("grade or ceiling",e.at(23));
    for(float z:{-3.24f,2.17f,4.96f}){
        if(w.clear(e.at(rear,z),.1f))fail("end",e.at(rear,z));
    }
    if(w.validSpawn(e.at(post))||w.clear(e.at(23),.12f))fail("divider",e.at(post));
    if(turns!=724||steps<4800||lips<240||portals<900||samples<9000)fail("coverage",e.at(0));
    std::cout<<"Terrace A steps "<<steps<<" shop path "<<returns<<" doors "<<leaves<<" rise "<<step<<" lips "<<lips<<" turns "<<turns
             <<" vehicles "<<portals<<" wheel samples "<<samples<<" pitch "<<pitch
             <<" headroom "<<room<<" errors "<<errors<<"\n";
    return !errors;
}
}
