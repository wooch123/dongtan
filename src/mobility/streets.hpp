#pragma once
#include "../world.hpp"
#include "daeun.hpp"
#include "district.hpp"

namespace village::mobility {
// Distances are signed metres on the left axis of the outbound road.
// The two edges and (optional) refuge are intersections with the C polylines.
struct Crossing {
    V p,u;
    float width,lo,hi,islandLo=0,islandHi=0;
    V at(float x)const{return p+u.left()*x;}
    V stop()const{return p+u*(width*.5f+.92f);}
};
inline constexpr Crossing crossings[]={
    {{-24.8f,7.15f},{-1,0},6.1f,-8.86f,8.86f},
    {{3.7f,6.9f},{1,0},5.7f,-8.87f,8.74f},
    {{-10,20},{0,1},5.66f,-8.3f,8.29f},
    {{-9,-4.15f},{0,-1},3.17f,-4.52f,4.26f},
    {{58.1f,6.17f},{-1,0},5.15f,-8.78f,8.82f},
    {{77,-10.9f},{0,-1},5.13f,-12.55f,13.35f,-1.63f,2.43f},
    {{77,22.1f},{0,1},5.13f,-13.79f,12.31f,-2.91f,1.39f},
    {{-157,8},{1,0},5.66f,-8.89f,8.71f},
    {{-187,8},{-1,0},5.66f,-8.1f,7.9f},
    {{-171,21},{0,1},5.8f,-9.28f,10.13f},
    {{-171.3f,-5},{0,-1},5.8f,-9.89f,9.53f}
};
// The parked bus faces south. Use these same positions for the mesh, the
// boarding strips, tree pits, fence openings and collision checks.
namespace busBay {
inline constexpr V center{66.97f,-32.f};
inline constexpr float doors[]={.44f,4.33f};
inline constexpr float halfClearance=.9f;
inline constexpr float guideX=61.34f;
inline constexpr float doorZ(float offset){return center.z-offset;}
}
inline float curbHeight(V p,bool local=true){
    float h=district::lip(p,local);
    V q=daeun::local(p);
    if(daeun::walkEdge(q))
        h=min(h,.008f+.114f*clamp((fabsf(q.z-daeun::walk)-2.02f)/1.2f,0.f,1.f));
    for(auto& c:crossings){
        V d=p-c.p;
        if(fabsf(cross(c.u,d))>max(-c.lo,c.hi)+.7f)continue;
        float t=clamp((fabsf(dot(d,c.u))-c.width*.5f-.48f)/1.3f,0.f,1.f);
        h=min(h,.008f+.114f*t*t*(3-2*t));
    }
    // Pedestrian connection from the transfer aisle into the commercial sidewalk.
    if(fabsf(p.z+7)<.5f)h=min(h,.008f+.114f*clamp((fabsf(p.x+23.46f)-1.1f)/1.22f,0.f,1.f));
    return h;
}
void curbs(World& w);
void alleys(World& w);
void laneDetails(World& w);
void arrow(World& w,V p,V u,int turn=0,bool straight=true,float scale=1);
void parkingLot(World& w);
void accessible(World& w,V p,V transfer={1,0},V along={0,1},float width=3.762f,uint32_t blue=0x326590);
void civicBaySigns(World& w,V post,V threshold,V right);
void wheelStop(World& w,V p,V axis={1,0});
}
