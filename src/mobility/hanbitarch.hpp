#pragma once
#include "district.hpp"

namespace village::mobility::hanbitarch {
// Follow the short spur on the western side of the surface lot.
// Positive cross distances face the southern shops.
struct Entry {
    district::Axis road;
    float end=23,offset=-3;
    explicit Entry(const World&);
    float along(V p)const{return dot(p-road.p,road.u);}
    float across(V p)const{return dot(p-road.p,road.u.left());}
    float centre(float s)const;
    float half(float s)const;
    V at(float s,float side=0)const{return road.at(s,centre(s)+side);}
    V kerb(float s,float sign)const{return at(s,sign*half(s));}
};
inline constexpr float island=8.21f,railStart=7.96f,roofStart=10.25f,railEnd=22.16f;
inline float barrier(float side){return side>0?9.34f:14.21f;}
void fit(World&);
void furnish(World&);
}
