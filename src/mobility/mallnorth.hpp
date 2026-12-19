#pragma once
#include "district.hpp"

namespace village::mobility::mallnorth {
// The inbound ramp is on the right when viewed from Jiseong-ro.
// The centre island lies east of the old, narrow service lane.
constexpr float shift=10.15f,half=6.55f,post=12.62f,lintel=24.72f,rear=36.64f;
struct Entry {
    district::Axis road{};
    explicit Entry(const World& w){
        if(!w.localBuildings)return;
        auto& path=w.find(1123).pts;
        road=district::line(path.front(),path.back());
        road.p=road.at(0,shift);
    }
    V at(float s,float z=0)const{return road.at(s,z);}
    float along(V p)const{return dot(p-road.p,road.u);}
    float across(V p)const{return cross(road.u,p-road.p);}
    float lip(V p)const;
};
float line(float z);
void fit(World&);
void paint(World&);
}
