#pragma once
#include "district.hpp"

namespace village::mobility::northshops {
// Distance along Dongtan JungSimsangga 2-gil, west to east.
// Cross sections are fitted between the two surveyed corner radii.
struct Section { float s,centre,half; };
struct Lane {
    district::Axis base;
    explicit Lane(const World& w):base(district::line(w.find(1082).pts.front(),w.find(1082).pts[1])){}
    float along(V p)const{return dot(p-base.p,base.u);}
    float across(V p)const{return dot(p-base.p,base.u.left());}
    Section section(float s)const;
    V center(float s)const{return base.at(s,section(s).centre);}
    V kerb(float s,float side,float inset=0)const{
        auto k=section(s);
        return base.at(s,k.centre+side*(k.half+inset));
    }
    district::Axis frame(float s)const{return district::line(center(s),center(s+.35f));}
};
struct Crossing {float station,half;};
inline constexpr Crossing crossings[]={{15.65f,1.92f},{92.46f,3.28f},{153.4f,1.97f}};
float lip(const Lane&,V p);
void fit(World&);
void paint(World&);
void bays(World&);
}
