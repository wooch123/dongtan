#pragma once
#include "district.hpp"

namespace village::mobility::platinum {
using district::Axis;
// The surveyed drive is at the bend between the south side of the
// plaza and the one-way hotel lane. Both walk-in lobbies are elsewhere.
struct Site {
    Axis axis;
    float north;
    explicit Site(const Feature& f){
        auto& p=f.pts;
        axis=district::line(p[1],p[2]);
        axis.p=(p[0]+p[1]+p[2]+p[3])*.25f;
        north=z((p[3]+p[0])*.5f);
    }
    V at(float x,float z)const{return axis.at(x,z);}
    float x(V p)const{return dot(p-axis.p,axis.u);}
    float z(V p)const{return dot(p-axis.p,axis.u.left());}
    float drop(V p)const;
    V gate(float d=0,float side=0)const;
};
inline constexpr float centre=-6.27f,half=3.67f;
inline constexpr float west=-28.55f,south=-29.84f,east=27.57f;
inline constexpr float westDoor=4.66f,southDoor=1.75f;
void pave(World&);
void build(World&,const Feature&,float y,float base);
}
