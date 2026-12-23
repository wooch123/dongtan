#pragma once
#include "district.hpp"

namespace village::mobility::district {
// The side street beyond the northbound stop is skewed to the main
// road. Use its own tangent for both the crossing and the kerb returns.
struct NorthMouth {
    Axis side;
    explicit NorthMouth(const World& w){
        auto& path=w.find(1395).pts;
        side=line(path.at(1),path.at(0));
    }
    float along(V p)const{return dot(p-side.p,side.u);}
    float across(V p)const{return dot(p-side.p,side.u.left());}
    bool touches(V a,V b)const{
        // Keep the full-length kerb slabs on the arterial intact.
        if((b-a).len()>8&&fabsf(dot((b-a).unit(),side.u))<.4f)return false;
        if(max(along(a),along(b))<9.85f||min(along(a),along(b))>16.8f)return false;
        return (nearest(side.at(12.75f),a,b)-side.at(12.75f)).len()<5.95f;
    }
    float lip(V p)const{
        float t=clamp(max(fabsf(along(p)-12.75f)-2.71f,fabsf(across(p))-3.56f)/1.17f,0.f,1.f);
        return .012f+.11f*t*t*(3-2*t);
    }
    void paint(World& w)const{
        if(side.at(12.75f).len()<=radius+10.f)return;
        for(int i=-5;i<=5;++i){
            float d=.568f*i;
            surface(w,side.at(10.52f,d),side.at(14.98f,d),.293f,0xe9e7d9,.026f);
        }
        // Short stop line only on the lane that exits the side street.
        surface(w,side.at(16.04f,.14f),side.at(16.04f,3.01f),.276f,0xdddacf,.024f);
        w.roadMask(side.at(14.54f,-24.34f),side.at(15.83f,-6.32f),2.43f,3,.34f);
        for(float s:{-1.f,1.f}){
            w.roadMask(side.at(11.8f,s*6.19f),side.at(22.4f,s*6.19f),2.78f,3,.28f);
            for(int i=0;i<10;++i){
                float z=10.75f+i*.415f;
                V a=side.at(z,s*3.473f),b=side.at(z+.415f,s*3.473f);
                V c=side.at(z,s*5.46f),d=side.at(z+.415f,s*5.46f);
                w.select(a,1);
                auto pt=[&](V p){return P{p,w.ground(p)+.015f};};
                w.quad(pt(a),pt(b),pt(d),pt(c),{i%3?0x98918bu:0xaca6a0u,BrickGrey},
                       .415f,1.987f,z,0);
            }
            for(int i=-1;i<=1;++i){
                V p=side.at(12.78f+i*1.58f,s*3.96f);
                float y=w.ground(p);
                w.select(p,1);
                auto part=[&](float lo,float hi,float r,Paint c){
                    w.pole({p,y+lo},{p,y+hi},r,c,8);
                };
                part(.008f,.053f,.091f,{0x464342,Steel});
                part(.053f,.714f,.059f,{0x28282a,Steel});
                part(.714f,.792f,.060f,{0xd3ab48,CarPaint});
                part(.792f,.883f,.059f,{0x343334,Steel});
                w.oval({p,y+.883f},.059f,.017f,.059f,{0x49494a,Steel},8,2);
            }
        }
        // Reflective flexible posts along the shop side, past the stop
        // bar. Leave the mouth and the pedestrian approach open.
        for(int i=0;i<4;++i){
            V p=side.at(16.82f+1.61f*i,3.04f);
            float y=w.ground(p);
            w.select(p,1);
            w.pole({p,y+.008f},{p,y+.063f},.126f,{0x68382d,Steel},10,.76f);
            w.pole({p,y+.056f},{p,y+.754f},.047f,{0xcc5739,CarPaint},8,.94f);
            for(float h:{.35f,.535f,.672f})
                w.pole({p,y+h},{p,y+h+.057f},.048f,{0xf1e2c8,CarPaint},8);
        }
    }
};
}
