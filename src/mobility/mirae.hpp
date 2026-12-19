#pragma once
#include "market.hpp"
#include "manoeuvre.hpp"

namespace village::mobility::mirae {
// Use the measured roadside of lot 2. The two rows of parking and
// the tree grilles stay fixed. Distances increase along the southbound lane.
constexpr float start=6.23f,finish=31.78f;
constexpr float enter=-lot2::inZ-5.62f,leave=-lot2::outZ+3.47f;
struct Edge {
    V corner{},u{};
    explicit Edge(const World&);
    V at(float s,float inset=0)const{
        return corner+u*((-s-corner.z)/u.z)-u.left()*inset;
    }
    float depth(V p)const{return dot(p-corner,-u.left());}
    float guide(float s)const;
    float lip(V p)const;
    bool local(V p)const;
};
struct Rear {
    market::Lane road;
    V east,mid,west;
    float first=0,second=0;
    explicit Rear(const World&);
    V point(float station,float d)const;
};
void fit(World&);
void pave(World&);
}
