#pragma once
#include "district.hpp"
#include "daeun.hpp"
#include "levels.hpp"

namespace village::mobility::levels {
using district::footbridge;
constexpr float span=45.54f, deckHalf=2.18f, rail=1.145f;
constexpr int steps=20;
constexpr float tread=.293f, rest=1.41f, flight=steps*tread, bottom=deckHalf+2*flight+rest;
inline V bridgePoint(float x,float z){return footbridge.at(x,z);}
inline V bridgeLocal(V p){
    V d=p-footbridge.p;
    return {dot(d,footbridge.u),cross(footbridge.u,d)};
}
inline float deck(const World& w){
    float high=-1e5f;
    for(int i=0;i<=16;i++)high=max(high,w.ground(bridgePoint(span*i/16,0)));
    return high+6.33f;
}
inline V stair(float side,float d,float across=0){
    return bridgePoint((side+1)*span*.5f+across,side*d);
}
inline float descent(float d){
    float r=d-deckHalf;
    return (clamp(r,0.f,flight)+clamp(r-flight-rest,0.f,flight))/(2*flight);
}
inline float stairHeight(const World& w,float side,float d,float across){
    float a=descent(d);
    return deck(w)*(1-a)+w.ground(stair(side,bottom,across))*a;
}

// The east mouth faces the surface lot. +x descends to the west, +z south.
inline V ramp(float x,float z){return daeun::at(-23.5f-x,7.85f-z);}
inline V garageLocal(V p){V q=daeun::local(p);return {-23.5f-q.x,7.85f-q.z};}
constexpr float half=3.39f, cut=24.6f, run=29.f, back=126.f, farWall=19.6f;
constexpr float room=run+.06f, divider=.214f;
inline float apron(V p){
    V q=garageLocal(p);
    if(q.x< -6.6f||q.x>.1f)return .122f;
    return .008f+.114f*clamp((fabsf(q.z)-4.48f)/1.12f,0.f,1.f);
}
inline float slab(const World& w){return w.ground(ramp(0,0))-4.85f;}
inline float rampHeight(const World& w,float x,float z){
    // Smooth the two grade breaks with a 2m vertical curve.
    auto ease=[](float t){return t<=0?0.f:t<2?t*t*.25f:t-1;};
    float r=x<run*.5f?ease(x)/(run-2):1-ease(run-x)/(run-2);
    return (1-r)*w.ground(ramp(0,z))+r*slab(w);
}
struct Bay {float x,z;int row,col;};
inline bool occupied(int r,int i){return (i*11+r*7)%17<6&&i!=0;}
template<class F> void spaces(F f){
    for(int j=0;j<2;j++)for(int i=0;i<30;i++)
        f(Bay{39.3f+i*2.65f,j?10.79f:5.57f,j,i});
}
inline bool column(int i){return i%3==0;}
void indoorCar(World&,V,V,float,int);
}
