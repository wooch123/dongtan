#pragma once
#include "../world.hpp"

// Daeun surface lot. Axes follow the public road grid, not magnetic north.
// Local x runs from the western entrance towards the shops, z up the aisle.
namespace village::mobility::daeun {
inline constexpr V origin{12.55f,-105.25f},east{.99503719f,.09950372f},north{-.09950372f,.99503719f};
inline V at(float x,float z){return origin+east*x+north*z;}
inline V local(V p){return {dot(p-origin,east),dot(p-origin,north)};}
inline constexpr float back=8.38f,front=3.18f,walk=-13.52f,gate=.55f;
inline bool internalRoad(int id){return id>=1457&&id<=1459;}
inline bool walkEdge(V q){return (q.x>-21&&q.x<-8.1f)||(q.x>8.1f&&q.x<20.6f);}
inline bool crossing(V p){
    V q=local(p);
    return fabsf(q.z-walk)<1.98f&&walkEdge(q);
}
struct Passage {
    V p,u;
    float length;
    // Fan away from the south shop corner before the first tree.
    V at(float x,float z)const{
        float t=clamp((x-1.f)/8.f,0.f,1.f);
        return p+u*x+u.left()*(z+1.46f*t*t*(3.f-2.f*t));
    }
};
inline Passage passage(const World& w){
    V p=at(20.33f,walk),d=w.find(1460).pts.back()-p;
    return {p,d.unit(),d.len()-1.1f};
}
inline constexpr float trees[]={11.7f,22.84f};
inline constexpr int streetCount=6;
inline constexpr float streetBack=10.34f,streetDepth=5.65f,streetStart=-17.49f,streetPitch=2.58f;
inline constexpr float streetEnd=streetStart-streetCount*streetPitch;
inline V streetBay(int i){return at(streetBack+streetDepth*.5f,streetStart-(i+.5f)*streetPitch);}
struct Row {
    int side;
    float start,pitch;
    int count;
    bool accessible;
};
inline constexpr Row rows[]={
    {-1,5.55f,2.50f,13,false},{1,-9.f,2.50f,19,false},
    {-1,-11.65f,3.60f,2,true},{1,-19.05f,3.60f,1,true},
    {-1,-37.95f,2.50f,9,false},{1,-39.05f,2.50f,8,false}
};
void pave(World& w);
void furnish(World& w);
void control(World& w);
}
