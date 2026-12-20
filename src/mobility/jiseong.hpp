#pragma once
#include "district.hpp"

namespace village::mobility::jiseong {
// Distance from the west junction, positive offset to the shop fronts.
struct Approach {
    int building;
    float center,half,back;
};
inline constexpr Approach entries[]={
    {86,38.23f,10.30f,27.34f},
    {79,61.86f,3.35f,13.94f},
    {77,75.50f,2.51f,15.14f},
    {0,96.74f,2.04f,17.80f},
    {72,124.20f,2.29f,15.39f}
};
// Two double openings and a single opening. Keep a distinct guide and
// straight approach for each vehicle, even when two share one shutter.
inline constexpr float fireLanes[]={30.15f,33.65f,37.95f,41.45f,46.05f};
inline constexpr float fireChannel=3.55f;
inline constexpr float crossingCenter=14.85f,crossingWidth=district::stationWidth;
struct Street {
    district::Axis part[4];
    float join[5]={};
    explicit Street(const World&);
    V at(float s,float offset=0)const;
    float along(V p)const;
    float width(float s)const;
    V edge(float s,float out=0)const{return at(s,width(s)+out);}
    float lip(V p)const;
};
void gradeStreet(World&);
void fit(World&);
void paint(World&);
}
