#pragma once
#include "elevations.hpp"
#include "portals.hpp"
#include "trim.hpp"

namespace village::places {
// The green cover is in the gap *west* of no. 34. The red apron of
// Wonyoung (no. 36) already has a separate, measured mouth.
inline bool strikeFront(const World& w,const Feature& f,V u,int count){
    return w.localBuildings&&f.id==13&&f.name=="103-9"&&u.x>.98f&&count==4;
}
inline void greenCover(World& w,V corner,V u,float floor){
    const auto& west=w.find(20);
    if(west.name!="103-10"||west.pts.size()!=4)return;
    const V v=-u.left();
    const float width=dot(corner-west.pts.front(),u);
    if(width<2.65f||width>3.4f)return;
    // A short, bracketed fabric return, without posts, gates or an
    // inferred driveway. Keep the front behind the projecting store sign.
    const V start=corner-u*width+v*.14f;
    constexpr Paint cloth(0x224d3d,Cloth),lip(0x3b5648,Steel),rim(0x8a9085,Steel);
    constexpr int folds=10;
    auto rib=[&](int i){
        float t=float(i)/folds;
        return P{start+u*(width*t),floor+2.51f+.34f*4*t*(1-t)};
    };
    w.select(corner);
    for(int i=0;i<folds;++i){
        P a=rib(i),b=rib(i+1);
        const P drop{V{},.036f},back{v*3.3f,0};
        w.quad(a,b,b-back,a-back,cloth);
        w.quad(b-drop,a-drop,a-drop-back,b-drop-back,cloth);
        w.quad(a-P{V{},.093f},b-P{V{},.093f},b,a,lip);
        const P inset{v*.03f,0};
        w.quad(b-inset,a-inset,a-inset-P{V{},.093f},b-inset-P{V{},.093f},rim);
    }
    w.select(corner,1);
    for(int i:{0,2,5,8,10}){
        const P rail=rib(i)+P{V{},.012f};
        w.pole(rail,rail-P{v*3.30f,0},.016f,rim,5);
    }
}

// Cover only the ends of the fixed panes under the fabric. The two
// neighbouring leaves remain in the same modules, beyond the returns.
inline bool coveredReturn(World& w,const Feature& f,Front front,V q,V u,float bay,float y,
                          int j,int n,unsigned room){
    if(!w.localBuildings)return false;
    const bool left=f.id==20&&f.name=="103-10"&&j==0&&u.z>.98f;
    const bool right=f.id==13&&f.name=="103-9"&&j==n-1&&u.z<-.98f;
    if(!left&&!right)return false;
    float lo=front.left,hi=front.right;
    if(left)front.left=hi=2.12f-bay*.5f;
    else front.right=lo=bay*.5f-3.14f;
    if(hi<=lo||front.jamb(-1)<front.left+.17f||front.jamb(1)>front.right-.17f)return false;
    storefront(w,front,q,u,y,-1,room,0x36383a,false,0,false,false);
    w.select(q);
    V v=-u.left(),c=q+u*((lo+hi)*.5f);
    mounted(w,q+v*.14f,u,bay-.30f,.22f,y+3.14f,1.43f,{0x747676,Granite});
    mounted(w,c+v*.091f,u,hi-lo,.216f,y-.16f,3.30f,{0x355247,Panels});
    mounted(w,c+v*.214f,u,hi-lo,.037f,y+2.24f,.079f,{0x88928b,Steel});
    for(int k=-1;k<=1;k++)
        mounted(w,c+u*((hi-lo)*k*.45f)+v*.211f,u,.038f,.037f,y+.08f,2.14f,{0x64756f,Steel});
    return true;
}

// A printed board beside the pedestrian entry. This wayfinding graphic
// does not assign the business above it an independent street door.
inline void strikeWall(World& w,V q,V u,float bay,float y){
    const V v=-u.left(),edge=q-u*(bay*.5f);
    greenCover(w,edge,u,y);
    w.select(q);
    constexpr Paint timber(0x57382e,Wood),cream(0xe0d8c6,Plain),ink(0x352c2c,Plain);
    auto at=[&](float x,float z){return edge+u*x+v*z;};
    mounted(w,at(1.635f,.118f),u,2.69f,.217f,y-.12f,3.25f,timber);
    mounted(w,at(1.635f,.253f),u,2.60f,.048f,y+.76f,2.09f,cream);
    plaque(w,at(2.095f,.301f),u,1.53f,y+1.72f,.42f,StrikeBoard);
    plaque(w,at(1.24f,.251f),u,1.78f,y+.15f,.48f,GrillGuide);
    // Flat, unlit batter pictogram. All pieces are in the sign plane.
    auto stroke=[&](float x,float h,float dx,float dh,float width,float tip){
        V side=V{-dh,dx}.unit();
        auto point=[&](float t,float offset){
            return P{at(x+t*dx+side.x*offset,.303f),y+h+t*dh+side.z*offset};
        };
        w.quad(point(0,-width),point(1,-tip),point(1,tip),point(0,width),ink);
    };
    stroke(.83f,1.53f,-.24f,-.64f,.104f,.049f);
    stroke(.85f,1.53f,.36f,-.57f,.116f,.045f);
    stroke(.84f,1.45f,-.09f,.61f,.145f,.124f);
    stroke(.74f,2.04f,-.29f,-.054f,.10f,.05f);
    stroke(.46f,1.98f,.25f,.67f,.019f,.038f);
    stroke(.76f,2.105f,-.013f,.145f,.070f,.115f);
    stroke(.747f,2.25f,-.002f,.078f,.115f,.070f);
    stroke(.755f,2.24f,.167f,-.009f,.024f,.014f);
    stroke(.60f,.905f,-.128f,-.043f,.051f,.021f);
    stroke(1.195f,.98f,.037f,-.101f,.047f,.029f);
    w.select(q,1);
    for(float x:{.39f,2.87f}){
        w.box(at(x,.31f),u,.048f,.12f,y+.77f,.049f,{0x534e42,Steel});
        w.box(at(x,.31f),u,.048f,.12f,y+2.791f,.049f,{0x534e42,Steel});
    }
}
}
