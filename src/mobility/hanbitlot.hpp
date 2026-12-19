#pragma once
#include "district.hpp"

namespace village::mobility::hanbitlot {
// Coordinates run up the hotel service street and west into the lot.
// Separate the curbside stalls from the two rows served by the booth.
struct Site {
    district::Axis r;
    explicit Site(const World& w):r(district::line(w.find(1082).pts[1],w.find(1082).pts[2])){}
    V at(float s,float left=0)const{return r.at(s,left);}
    float along(V p)const{return dot(p-r.p,r.u);}
    float across(V p)const{return dot(p-r.p,r.u.left());}
    float kerb(float s)const;
    float left(float s)const;
    bool opening(V p)const;
    float lip(V p,int curb)const;
};
inline constexpr float throat=52.27f,walk=60.78f,shopwalk=69.47f;
struct Bay {
    float s,z,pitch;
    int front,group;
    bool accessible;
};
vector<Bay> layout();
void fit(World&);
void park(World&);
}
