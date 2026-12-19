#pragma once
#include "district.hpp"

namespace village::mobility::whitearch {
// The white arch is between two separate buildings. It is west of
// the signed green Bandal entrance, not a second bay in that opening.
constexpr float endWall=15.43f,roofStart=7.44f,clearHeight=2.89f;
struct Passage {
    V origin{},north{},right{};
    float half=0;
    explicit Passage(const World&);
    V at(float x,float d)const{return origin+right*x+north*d;}
    float along(V p)const{return dot(p-origin,north);}
    float offset(V p)const{return dot(p-origin,right);}
    float edge(float x)const{return -3.91f-.0143f*fabsf(x+.94f);}
    float side(float d)const{return half+.0128f*d;}
    float mouth(float d)const{return side(max(0.f,d))+.95f*powf(clamp(-d/3.78f,0.f,1.f),1.86f);}
    float lip(V p)const;
    float lid(const World&)const;
};
// Shared with the wall generator. Exclude only the opposing walls of
// this driveway, never the shop doors that face the street or the plaza.
inline bool sideWall(const World& w,const Feature& f,V u,float width){
    if(!w.localBuildings||f.type!='B'||width<19.67f||width>20.45f)return false;
    if(f.id==27&&f.name=="104-9")return u.z>.94f;
    if(f.id==25&&f.name=="104-8")return u.z<-.94f;
    return false;
}
void fit(World&);
void pave(World&);
}
