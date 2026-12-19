#pragma once
#include "../world.hpp"

namespace village::mobility::frontage {
// Measure along an actual edge of the loaded building. Mouth width is
// estimated from the photograph, pavement depth from the mapped curb.
enum class Style { Avenue, Lane, Hotel, Icon, Anycall, Blue, Paragon, Star, Stay, Passage, Lift, Pharmacy,
                   Spes, Triumph, STown, HyperionOut, HyperionWest, Gwell, City, Bandal, Boulevard };
inline bool northSide(Style s){
    return s==Style::Spes||s==Style::Triumph||s==Style::STown||s==Style::HyperionOut||
           s==Style::HyperionWest||s==Style::Gwell||s==Style::City;
}
inline constexpr float blueSide=-14.f;
struct Drive {
    int id;
    V door,u,out;
    float half,depth,lo,hi;
    Style style;
    vector<std::pair<V,V>> segments;
    float distance(float x)const;
    V at(float x,float fromCurb)const{return door+u*x+out*(distance(x)-fromCurb);}
    bool covers(V p)const;
    bool blocksBay(V p,float reach)const;
    float lip(V p)const;
};
void serviceCorner(World&);
void fitBandal(World&);
void bandal(World&,const Drive&);
void boulevardMouth(World&,const Drive&);
void northApproach(World&,const Drive&);
vector<Drive> locate(const World&);
void pave(World&,const vector<Drive>&);
}
