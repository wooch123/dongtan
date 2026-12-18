#pragma once
#include "estate.hpp"
#include "manoeuvre.hpp"
namespace village::mobility {
struct Boom {
    V base,across;
    Pose indicator;
    float y=0,angle=0,delay=0;
    static constexpr float length=3.04f;
    void move(float dt,bool request,V player);
    bool push(V& p)const;
    float rotation()const;
    Pose pose(bool live)const;
    V end()const;
};
struct Portal {
    static constexpr int id=1274,route=0,model=10,stop=11,go=12;
    Entrance road;
    Boom in,out;
    float gateIn=0,gateOut=0,stopOut=0;
    V stall;
    void build(const World&,ParkingPlan&);
    V frontView()const{return road.at(-10.5f);}
    float along(V p)const{return dot(p-road.start,road.axis);}
    float side(V p)const{return cross(road.axis,p-road.start);}
    bool strip(V p)const{return fabsf(side(p))<4.01f;}
    void move(float dt,V player,const Driver* car);
    bool push(V& p)const;
    void reset();
};
void boomMesh(World&);
}
