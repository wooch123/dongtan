#pragma once
#include "../../src/mobility/mirae.hpp"
#include "../../src/mobility/market.hpp"
#include <iostream>

namespace village::mobility::mirae {
inline bool inspect(const World& w){
    if(!w.localBuildings)return true;
    Edge edge(w);
    Rear rearWalk(w);
    int errors=0,walk=0,checks=0,meters=0,tyres=0;
    auto fail=[&](const char* name,V p){
        if(errors<10)std::cout<<"Mirae "<<name<<" "<<p.x<<","<<p.z<<"\n";
        ++errors;
    };
    if(rearWalk.first<=0||rearWalk.second<=rearWalk.first)fail("curb",rearWalk.road.center(10));
    auto route=[&](auto path,int count){
        for(float shift:{-.36f,0.f,.36f})for(bool back:{false,true}){
            V prev{};
            for(int i=0;i<=count;i++){
                float t=float(back?count-i:i)/count;
                V p=path(t,shift);
                if(!w.validSpawn(p)||(i&&(w.step(prev,p-prev)-p).len()>.003f))fail("walk",p);
                prev=p;++walk;
            }
        }
    };
    route([&](float t,float x){
        float s=4.15f+49.53f*t;
        return edge.at(s,edge.guide(s)+x);
    },840);
    route([&](float t,float x){
        float s=7.18f+t*22.77f;
        return rearWalk.point(s,2.46f+x);
    },400);
    auto segment=[&](V a,V b){
        V u=(b-a).unit().left();
        route([&](float t,float x){return a+(b-a)*t+u*x;},71);
    };
    V lead=edge.at(4.15f,edge.guide(4.15f)),turn=lead+V{-1.86f,-1.88f};
    segment(lead,turn);
    segment(turn,turn+V{-4.414f,0});
    segment(turn+V{-4.414f,0},{-23.46f,-4.67f});
    for(int i=0;i<=310;i++){
        float s=7.14f+i*.073f;
        V q=edge.at(s,edge.guide(s));
        if(s<enter-.32f||s>leave+.32f){
            if(w.pixel(q).path<128||w.pixel(q).asphalt>127)fail("path",q);
        }else if(s>enter+.32f&&s<leave-.32f&&w.pixel(q).asphalt<128)fail("lane",q);
        ++checks;
    }
    for(float s:{enter,leave}){
        for(int i=0;i<=26;i++){
            V p=edge.at(s,1.92f+.025f*i);
            if(w.lineDistance(p,w.find(1597))>.049f||edge.lip(p)>.009f)fail("lip",p);
        }
    }
    for(float x:{11.36f,23.64f,29.46f}){
        V p=rearWalk.point(x,.774f);
        if(!w.clear(p,.054f))++meters;
    }
    if(meters<2)fail("post",rearWalk.road.center(22));
    // Both working bays use the same driveway. Sweep the tyre tracks at
    // all four axle offsets, including the ends of the steered sections.
    for(float x:{lot2::stallX,lot2::spareX}){
        ParkingPlan plan;
        plan.build(w.lanes[lot2::lane],x);
        for(auto path:{&plan.enter,&plan.reverse,&plan.depart}){
            int n=int(ceilf(path->length()/.025f));
            for(int j=0;j<=n;j++){
                Axle a=path->at(path->length()*j/n);
                for(int m:{0,1,2,5})for(float side:{-.74f,.74f}){
                    V rear=a.rear+a.forward.left()*side;
                    V front=rear+a.forward*(cars[m].rear+cars[m].front);
                    for(V q:{rear,front})if(edge.local(q)){
                        if(w.pixel(q).asphalt<120)fail("wheel",q);
                        ++tyres;
                    }
                }
            }
        }
    }
    if(tyres<3000)fail("coverage",edge.at(17));
    std::cout<<"Mirae walk "<<walk<<" samples "<<checks<<" lips 54 meters "<<meters
             <<" wheel samples "<<tyres<<" errors "<<errors<<"\n";
    return !errors;
}
}
