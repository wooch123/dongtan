#pragma once
#include "../world.hpp"

namespace village::mobility::frontage {
// Measure along an actual edge of the loaded building. Mouth width is
// estimated from the photograph, pavement depth from the mapped curb.
enum class Style { Avenue, Lane, Hotel, Icon, Anycall, Blue, Paragon, Star, Stay, Passage, Lift, Pharmacy,
                   Spes, Triumph, STown, HyperionOut, HyperionWest, Gwell, City, Bandal, Boulevard, Stars, ParagonIn, ParagonOut, Gold,
                   Magellan, WeaverSide, WeaverFront, HotelRow, Bend, CultureAccess };
inline constexpr float hotelExit=-31.f;
inline bool northSide(Style s){
    return s==Style::Spes||s==Style::Triumph||s==Style::STown||s==Style::HyperionOut||
           s==Style::HyperionWest||s==Style::Gwell||s==Style::City||
           s==Style::ParagonIn||s==Style::ParagonOut||s==Style::Gold||
           s==Style::Magellan||s==Style::WeaverSide||s==Style::WeaverFront;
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
void serviceAccess(World&,const Drive&);
void hotelCourt(World&,const Drive&);
void edgeLine(World&,const vector<Drive>&,V a,V b,float width,uint32_t color,
              vector<std::pair<float,float>> cuts={});
void serviceCorner(World&);
void fitBandal(World&);
void bandal(World&,const Drive&);
void boulevardMouth(World&,const Drive&);
void northApproach(World&,const Drive&);
vector<Drive> locate(const World&);
void pave(World&,const vector<Drive>&);
}
