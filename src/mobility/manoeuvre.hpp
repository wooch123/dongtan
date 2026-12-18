#pragma once
#include "autos.hpp"

namespace village::mobility {
// Metres along the rear axle path. Keep heading separate from the
// direction of travel so changing gear cannot flip the vehicle.
struct Axle {
    V rear,forward;
    float curvature=0;
    V centre(float overhang)const{return rear+forward*overhang;}
};
struct Path {
    struct Node { Axle pose;float s; };
    vector<Node> nodes;
    int gear=1;
    float length()const{return nodes.back().s;}
    Axle at(float s)const;
    void straight(V rear,V forward);
    void bend(V corner,V incoming,V outgoing,float radius);
};
namespace lot2 {
inline constexpr int lane=4;
inline constexpr float walkX=-22.77f;
inline constexpr float inZ=-17.35f,outZ=-21.52f;
inline constexpr float stallX=-37.4f+3.5f*2.66f;
inline constexpr float spareX=stallX-2.66f;
inline constexpr V visitorView{stallX-3.526f,-25.597f};
inline constexpr float wheelStop=-29.9f+.78f;
inline constexpr float secondPit=16.4f;
}
struct ParkingPlan {
    Path enter,reverse,depart;
    void build(const Lane&,float stallX=lot2::stallX);
};
// Signed separation along the best separating axis of two full bodies.
// Positive values are a lower bound on free space, zero is contact.
inline float bodyGap(V p,V u,V q,V v,float pad=0){
    auto span=[](V d,V a){return 2.345f*fabsf(dot(d,a))+.96f*fabsf(cross(d,a));};
    float gap=-100;
    for(V a:{u,u.left(),v,v.left()})
        gap=max(gap,fabsf(dot(q-p,a))-span(u,a)-span(v,a));
    return gap-pad;
}
}
