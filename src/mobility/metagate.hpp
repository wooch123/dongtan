#pragma once
#include "district.hpp"

namespace village::mobility::metagate {
// A local frame along the existing connector, positive z to the north.
// The crossing spans the drive, not the frontage road.
struct Entry {
    district::Axis axis;
    explicit Entry(const World&);
    V at(float s,float z=0)const{return axis.at(s,z);}
    float along(V p)const{return dot(p-axis.p,axis.u);}
    float north(V p)const{return cross(axis.u,p-axis.p);}
    float lip(V)const;
    bool replaces(V)const;
};
inline constexpr float half=9.52f;
inline constexpr float beamDepth=.48f;
float soffit(const World&,const Entry&);
float edge(float z);
float walk(float z);
float cycle(float z);
void fit(World&);
void paint(World&);
}
