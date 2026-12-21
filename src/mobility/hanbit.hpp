#pragma once
#include "district.hpp"

namespace village::mobility::hanbit {
using district::Axis;
struct Arm {
    Axis road;
    float start,finish,half;
    int left,right;
    V at(float s,float side,float depth=0)const{return road.at(s,side*(half+depth));}
    float along(V p)const{return dot(p-road.p,road.u);}
    float across(V p)const{return dot(p-road.p,road.u.left());}
};
struct Zebra {
    int arm;
    float station,half;
    int stop; // approach along (+) or against (-) the road, zero for the outgoing one-way arm
};
inline constexpr Zebra zebras[]={
    {0,8.68f,1.93f,-1},{0,62.32f,1.84f,1},{1,7.45f,1.92f,-1},
    {3,7.94f,1.89f,0},{2,8.36f,3.38f,-1}
};
struct Street {
    // The three south-to-north links plus the east exit towards the surface lot.
    Arm arms[4];
    float hotel=0;
    // The side walls are both about 1.7 degrees off the street normal.
    float throat(float depth)const{return hotel+.030f*depth;}
    float walkDepth(int arm,float side,float s,float inset)const{
        // Wrap the southern landing behind the mature tree at the corner.
        if(arm==0&&side<0)inset+=1.34f*clamp((8.64f-s)/1.81f,0.f,1.f);
        // Between the skew kerb and the shop steps the pavement narrows
        // to 1.14 m. Keep three walking lines on the level part, tapering
        // back out before the garage. The guide follows the middle line.
        if(arm==3&&side<0){
            const float t=clamp(min(s-22.55f,33.f-s)/3.f,0.f,1.f);
            const float middle=.572f+.054f*clamp(29.58f-s,0.f,3.4f);
            inset+=(middle+.326f*(inset-1.93f)-inset)*t;
        }
        return inset;
    }
    explicit Street(const World&);
    float lip(V p,int curb)const;
};
void pave(World&);
}
