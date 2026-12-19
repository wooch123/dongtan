#pragma once
#include "district.hpp"

// Dongtan JungSimsangga 1-gil, one-way from east to west.
// Retain the two junctions and the public route used for navigation.
// The observed lane has a footway on both sides of the loading bays.
namespace village::mobility::market {
using district::Axis;
struct Lane {
    Axis base;
    float passage,exitStation;
    bool active;
    explicit Lane(const World&);
    float along(V p)const{return dot(p-base.p,base.u);}
    static constexpr float half=3.73f;
    static constexpr float east=10,west=142;
    static float shift(float x){
        return 2.86f*clamp((x-east)/17,0.f,1.f)
               -.96f*clamp((x-70)/22,0.f,1.f)
               -1.90f*clamp((x-121)/(west-121),0.f,1.f);
    }
    V center(float x)const{return base.at(x,active?-shift(x):0);}
    Axis at(float x)const{return {center(x),(center(x+.6f)-center(x-.6f)).unit()};}
    district::Walkway walk()const{return {at(passage),half,4.1f,-1};}
    district::Walkway exit()const{return {at(exitStation),3.29f,3.6f,-1};}
    float lip(V p)const;
    bool blocks(V p,float reach)const;
};
void adjust(World&);
void safetyMark(World&,Axis);
void landings(World&,const Lane&);
}
