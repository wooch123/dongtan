#pragma once
#include "../world.hpp"

namespace village::mobility::frontage {
// Measure along an actual edge of the loaded building. Mouth width is
// estimated from the photograph, pavement depth from the mapped curb.
struct Drive {
    int id;
    V door,u,out;
    float half,depth,slope,lo,hi;
    float distance(float x) const{return depth+x*slope;}
    V at(float x,float fromCurb)const{return door+u*x+out*(distance(x)-fromCurb);}
    bool covers(V p)const;
    bool blocksBay(V p,float reach)const;
    bool alley()const{return depth<6.8f;}
    float lip(V p)const;
};
vector<Drive> locate(const World&);
void pave(World&,const vector<Drive>&);
}
