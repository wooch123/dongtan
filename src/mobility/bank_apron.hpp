#pragma once
#include "northshops.hpp"
#include "../places/storefront.hpp"

namespace village::mobility::northshops {
// Exterior approach to the self-service door, in the second bay of
// the four-bay west wall. The storefront is drawn after the pavement,
// so use its left-offset door layout and check the finished sill in QA.
struct BankApron {
    V origin,u,v;
    float half=0,mat=0;
    static constexpr float sill=.236f,breakAt=.93f,toe=1.56f,overhang=.005f;
    explicit BankApron(const World& w){
        if(!w.localBuildings)return;
        const auto& f=w.find(116);
        if(f.id!=116||f.pts.size()!=5)return;
        V wall=f.pts[2]-f.pts[1];
        u=wall.unit();v=-u.left();
        V bay=f.pts[1]+wall*.375f;
        auto leaf=places::layout(wall.len()*.25f,-1,false,0);
        origin=bay+u*leaf.centre;
        // Clear both side walls of the existing mat at oblique angles.
        half=(leaf.width+.13f)*.5f+overhang;
        mat=w.ground(bay)+.036f+.005f;
    }
    V at(float x,float depth)const{return origin+u*x+v*depth;}
    P surface(const World& w,float x,float depth)const{
        // Hold above the old mat and drain, then take up the crossfall
        // to the staggered pavement without a lip at the outside edge.
        float t=clamp((depth-breakAt)/(toe-breakAt),0.f,1.f);
        float h=mat+.012f+.014f*max(0.f,(breakAt-depth)/(breakAt-sill));
        return {at(x,depth),h+(w.ground(at(x,toe))+.016f-h)*t};
    }
    void draw(World& w)const{
        if(!half)return;
        w.select(origin,1);
        constexpr Paint grey{0xbac1c5,Granite},dark{0x4a566b,Granite},trim{0x828b92,Granite};
        constexpr float depth[]={sill,.346f,.496f,.646f,.778f,breakAt,1.18f,1.34f,toe};
        for(int j=0;j<8;++j){
            float a=depth[j],b=depth[j+1];
            auto slab=[&](float l,float r,Paint m){
                w.quad(surface(w,l,a),surface(w,r,a),surface(w,r,b),surface(w,l,b),m,r-l,b-a);
            };
            Paint paint=(j==2||j==4||j==6)?dark:grey;
            if(j==1||j==2){
                slab(-half,-.78f,paint);
                slab(-.18f,half,paint);
            }else slab(-half,half,paint);
            for(float s:{-half,half}){
                P p=surface(w,s,a),q=surface(w,s,b);
                w.quad(p,q,{q.flat(),w.ground(q.flat())+.012f},
                       {p.flat(),w.ground(p.flat())+.012f},trim);
            }
        }
        // Two dotted tiles on the left leaf. The anti-slip bands stop at
        // the pad, so the two materials never occupy the same surface.
        for(float x:{-.78f,-.48f})
            w.quad(surface(w,x,.346f),surface(w,x+.30f,.346f),surface(w,x+.30f,.646f),
                   surface(w,x,.646f),{0xd9ae47,Tactile},.30f,.30f);
    }
};
}
