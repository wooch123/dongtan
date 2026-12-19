#pragma once
#include "district.hpp"
#include <string_view>

// The southern crossing on Metapolis-ro is the open end of the
// existing road 1105. Only reserve the local entrance, never the
// preview garden or the passage at the other side of the block.
namespace village::mobility::mallramp {
struct Mouth {
    V origin{},north{};
    explicit Mouth(const World& w){
        if(!w.localBuildings)return;
        auto& p=w.find(1105).pts;
        origin=p.front();north=(p.back()-origin).unit();
    }
    V at(float s,float z=0)const{return origin+north*s+north.left()*z;}
    float into(V p)const{return dot(p-origin,north);}
    float west(V p)const{return cross(north,p-origin);}
    V setback(V p,bool lamp)const{
        if(!covers(p))return p;
        float z=west(p);
        float target=lamp?8.83f:z>0?11.38f:-9.84f;
        // Slide the existing pit or lighting column along its own
        // row. No extra random draws, new facilities or map anchors.
        return at(into(p)-.047f*(target-z),target);
    }
    bool covers(V p)const{
        float s=into(p);
        return s>6.6f&&s<12.16f&&fabsf(west(p))<8.51f;
    }
};

constexpr float half=6.55f;
constexpr float post=16.84f;
constexpr float entrance=25.4f;
constexpr float rear=45.16f;
float curb(float z);
float track(float z);
float lip(const Mouth&,V);
float roof(const World&,const Mouth&);
void descend(World&,district::Axis,float start,float length,float edge);
void lettering(World&,V mid,V right,float top,float size,std::wstring_view,Paint);
void parkingPost(World&,V p,V direction,std::wstring_view block);
void fit(World&);
void paint(World&);
}
