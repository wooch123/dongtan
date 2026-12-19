#pragma once
#include "district.hpp"

namespace village::mobility::culture {
// Side offsets are measured looking south along the road centre chord.
// Interpolate the two kerbs separately, including the flared junctions.
struct Section {
    float s,west,east;
    float middle()const{return .5f*(west+east);}
    float track(float side)const{return middle()+side*.25f*(east-west);}
};
struct Street {
    district::Axis axis;
    float length;
    explicit Street(const World& w);
    float along(V p)const{return dot(p-axis.p,axis.u);}
    float across(V p)const{return dot(p-axis.p,axis.u.left());}
    V at(float s,float side)const{return axis.at(s,side);}
    Section section(float s)const;
    void lanes(vector<V>& route,float sign)const;
};
void align(World&);
void paving(World&);
}
