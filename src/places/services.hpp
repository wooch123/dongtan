#pragma once
#include "trim.hpp"
#include <initializer_list>

namespace village::places::services {

// Coordinates on a service wall: along the wall, out from it, above
// the local datum. Do not register cosmetic fittings as new obstacles.
struct Wall {
    World& w;
    V base,along;
    float level;

    V at(float x,float out)const{return base+along*x-along.left()*out;}
    P pt(float x,float out,float h)const{return {at(x,out),level+h};}
    void plate(float x,float out,float h,float width,float rise,Paint m)const{
        w.face(at(x,out),along,width,level+h,rise,m);
    }
    void panel(float x,float out,float h,float width,float depth,float rise,Paint m)const{
        mounted(w,at(x,out),along,width,depth,level+h,rise,m);
    }
};

// Share the ring across a bend. The paths have short chords at elbows
// so the swept pipe has no open ends between adjacent straight runs.
inline void pipe(World& w,std::initializer_list<P> points,float radius,Paint m,int sides=8){
    auto& b=*w.active;
    const P* first=points.begin(),*last=points.end()-1;
    P tangent=(*(first+1)-*first).unit();
    P side=cross(tangent,fabsf(tangent.y)>.9f?P{0,0,1}:P{0,1,0}).unit();
    float length=0;
    for(const P* p=first;p<=last;++p){
        if(p!=first){
            P before=*p-*(p-1);
            tangent=p==last?before.unit():(before.unit()+(*(p+1)-*p).unit()).unit();
            length+=before.len();
        }
        P up=cross(tangent,side).unit();
        side=cross(up,tangent);
        auto start=uint32_t(b.vert.size());
        for(int j=0;j<=sides;++j){
            float t=2*pi*j/sides;
            P n=side*cosf(t)+up*sinf(t);
            b.vert.push_back({*p+n*radius,n,{radius*t,length},m.code()});
            if(p!=first&&j){
                uint32_t r=start+j,l=r-uint32_t(sides+1);
                b.idx.insert(b.idx.end(),{l-1,l,r,l-1,r,r-1});
            }
        }
    }
}

// Front-facing circles need a closed centre. World::pole alone would
// show the light cabinet through the grille at normal incidence.
inline void disc(const Wall& s,float x,float z,float h,float r,Paint m,int count){
    auto& b=*s.w.active;
    uint32_t i=uint32_t(b.vert.size());
    P n(s.along.left(),0); // Match the winding and normals of World::face.
    b.vert.push_back({s.pt(x,z,h),n,{r,r},m.code()});
    for(int j=0;j<count;++j){
        float t=2*pi*j/count,dx=r*cosf(t),dy=r*sinf(t);
        b.vert.push_back({s.pt(x+dx,z,h+dy),n,{r+dx,r+dy},m.code()});
        b.idx.insert(b.idx.end(),{i,i+1+j,i+1+(j+1)%count});
    }
}

// The dark backing and hub remain when the fine guard drops away.
inline void fan(const Wall& s,float x,float front,float h,float radius,bool pale){
    auto& w=s.w;
    const Paint rim(pale?0xd6d6ca:0x777874,Steel);
    disc(s,x,front+.008f,h,radius,{pale?0x565954u:0x272c2du,Steel},20);
    disc(s,x,front+.045f,h,radius*.166f,rim,10);
    auto* prev=w.active;
    w.select(s.base,2);
    auto at=[&](float a,float r,float d){
        return s.pt(x+radius*r*cosf(a),front+d,h+radius*r*sinf(a));
    };
    for(int i=0;i<5;++i){
        float a=2*pi*i/5;
        w.quad(at(a,.14f,.018f),at(a+.24f,.83f,.018f),at(a+.82f,.89f,.018f),
               at(a+.76f,.37f,.018f),{pale?0x8a8b83u:0x424746u,Metal});
    }
    for(int i=0;i<16;++i){
        float a=2*pi*i/16,b=2*pi*(i+1)/16;
        w.quad(at(a,.94f,.026f),at(a,1.02f,.026f),at(b,1.02f,.026f),at(b,.94f,.026f),rim);
        for(float r:{.48f,.77f})
            w.quad(at(a,r,.028f),at(a,r+.023f,.028f),at(b,r+.023f,.028f),at(b,r,.028f),rim);
        w.quad(at(a-.095f,.15f,.037f),at(a-.017f,.983f,.037f),
               at(a+.017f,.983f,.037f),at(a+.095f,.15f,.037f),rim);
    }
    w.active=prev;
}

// The visible sides of the cases have dark slatted intakes. No brand
// decals, service text or assumptions about the installation inside.
inline void cooler(const Wall& s,float x,float z,float sill,float width,float height,
                   int fans,bool pale=false){
    auto& w=s.w;
    Paint body(pale?0xd5d5cdu:0xc7c5b8u,Steel),vent(0x393e40,Grate);
    float bottom=sill+.079f,front=z+.385f;
    for(float d:{-.31f,.31f})
        w.box(s.at(x+width*d,z+.19f),s.along,.09f,.36f,s.level+sill,.08f,{0x575957,Steel});
    // Both ends and the rear are visible between the cases and through the rail.
    w.box(s.at(x,z+.194f),s.along,width,.382f,s.level+bottom,height,body);
    if(fans){
        float r=min(width*.34f,height*.433f/fans);
        for(int j=0;j<fans;++j)
            fan(s,x-width*.085f,front,bottom+(j+.5f)*height/fans,r,pale);
        s.plate(x+width*.335f,front+.009f,bottom+.04f,.015f,height-.08f,{0x8d8d82,Steel});
    }else{
        s.plate(x,front+.009f,bottom+.044f,width-.119f,height-.088f,vent);
        s.plate(x,front+.019f,bottom+height*.5f-.017f,width-.103f,.034f,body);
    }
    auto* prev=w.active;
    w.select(s.base,2);
    for(float sign:{-1.f,1.f}){
        Wall side{w,s.at(x+sign*(width*.5f+.008f),z+.193f),s.along.left()*sign,s.level};
        side.plate(0,0,bottom+.062f,.293f,height-.124f,vent);
        for(int i=1;i<6;++i)
            side.plate(0,.009f,bottom+.062f+i*(height-.124f)/6,.30f,.012f,body);
        side.plate(.068f,.012f,bottom+.06f,.014f,height-.12f,body);
    }
    if(fans==2)s.plate(x-width*.06f,front+.015f,bottom+height*.5f-.012f,width*.77f,.024f,{0x989a92,Metal});
    w.active=prev;
}

inline void rail(const Wall& s,float length,float depth,float foot,float rise){
    auto& w=s.w;
    const Paint satin(0xa7a8a1,Steel),dark(0x55595b,Steel);
    float x=.055f,end=length-x;
    for(float h:{foot+.14f,foot+rise-.13f,foot+rise})
        pipe(w,{s.pt(x,.03f,h),s.pt(x,depth-.055f,h),s.pt(x+.045f,depth,h),
                s.pt(end-.045f,depth,h),s.pt(end,depth-.055f,h),s.pt(end,.03f,h)},
             h==foot+rise?.029f:.017f,satin,6);
    for(int j=0;j<=4;++j){
        float a=x+(end-x)*j/4;
        w.pole(s.pt(a,depth,foot),s.pt(a,depth,foot+rise),.024f,dark,6);
    }
    auto* prev=w.active;
    w.select(s.base,2);
    for(int j=1;j<40;++j)if(j%10){
        float a=x+(end-x)*j/40;
        w.pole(s.pt(a,depth,foot+.14f),s.pt(a,depth,foot+rise-.13f),.012f,dark,4);
    }
    for(float a:{x,end})for(int j=1;j<=3;++j){
        float z=depth*j/4;
        w.pole(s.pt(a,z,foot+.14f),s.pt(a,z,foot+rise-.13f),.012f,dark,4);
    }
    w.active=prev;
}
}
