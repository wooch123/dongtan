#pragma once
#include "district.hpp"

namespace village::mobility::platinum {
using district::Axis;
// The surveyed drive is at the bend between the south side of the
// plaza and the one-way hotel lane. Both walk-in lobbies are elsewhere.
struct Site {
    Axis axis;
    float north;
    explicit Site(const Feature& f){
        auto& p=f.pts;
        axis=district::line(p[1],p[2]);
        axis.p=(p[0]+p[1]+p[2]+p[3])*.25f;
        north=z((p[3]+p[0])*.5f);
    }
    V at(float x,float z)const{return axis.at(x,z);}
    float x(V p)const{return dot(p-axis.p,axis.u);}
    float z(V p)const{return dot(p-axis.p,axis.u.left());}
    float drop(V p)const;
    V gate(float d=0,float side=0)const;
};
inline constexpr float centre=-6.27f,half=3.67f;
inline constexpr float west=-28.55f,south=-29.84f,east=27.57f;
inline constexpr float westDoor=4.66f,southDoor=1.75f;
// Low granite stairs to the shop immediately west of the north drive.
// Unlike the vehicle lane the steps follow the wall, with no skew.
struct ShopStairs {
    static constexpr float left=4.55f,right=7.46f,nose=1.63f;
    static constexpr float rise=.137f,run=.279f;
    static constexpr int count=4;
    V base{},u{};
    ShopStairs()=default;
    explicit ShopStairs(const Site& s):base(s.gate()),u(s.axis.u){}
    V at(float x,float d)const{return base-u*x+u.left()*d;}
    float height(const World& w,V p)const{
        V v=p-base;
        float x=-dot(v,u),d=dot(v,u.left());
        if(x<left||x>right||d<0||d>=nose+.139f)return 0;
        float total=0;
        for(int i=0;i<count;i++)
            total+=clamp(.5f+(nose-i*run-d)/.276f,0.f,1.f);
        float pavement=w.ground(at((left+right)*.5f,nose))+.019f;
        return max(0.f,(pavement-w.ground(p))*min(total,1.f)+total*rise);
    }
};
void pave(World&);
void build(World&,const Feature&,float y,float base);
}
