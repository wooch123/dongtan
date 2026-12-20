#pragma once
#include "station_street.hpp"

#if __has_include("../mobility/jiseong.hpp")
namespace village::places::station {
// Intersect the current kerb with the street's cross-section. Normalising
// the section matters near the mitre, where stations are not one metre apart.
inline V westPoint(const Feature& kerb,const Street& road,float z,float setback){
    V p=road.at(0,z),u=(road.at(1,z)-p).unit();
    for(size_t j=1;j<kerb.pts.size();++j){
        V a=kerb.pts[j-1],d=kerb.pts[j]-a;
        float den=cross(d,u);
        if(fabsf(den)<.01f)continue;
        float t=cross(p-a,u)/den;
        if(t<0||t>1)continue;
        V q=a+d*t;
        float s=road.along(q);
        if(s>9&&s<12)return q+u*setback;
    }
    return {};
}

inline constexpr float cabinet=18.62f,standard=19.53f,sapling=25.72f;
struct WestPad {float z,d,r;};
inline constexpr WestPad westPads[]={{cabinet,.482f,.357f},{standard,.482f,.379f},{sapling,4.328f,.09f}};

inline void fieldBox(const Wall& a,const Wall& pole){
    auto& w=a.w;
    constexpr Paint edge(0x515458,Metal),shell(0x92989e,Steel),black(0x383435,Steel);
    w.select(a.base,1);
    w.box(a.base,a.along,.591f,.396f,a.level-.083f,.437f,{0x997730,Granite});
    a.plate(0,.201f,.018f,.565f,.305f,{0xd6a532,Steel});
    auto slash=[&](float x,float bottom,float width,float h,Paint colour){
        float y=bottom+h,r=x+.49f*h;
        w.quad(a.pt(x,.21f,bottom),a.pt(x+width,.21f,bottom),
               a.pt(r+width,.21f,y),a.pt(r,.21f,y),colour);
    };
    slash(-.269f,.024f,.071f,.294f,black);
    slash(.039f,.122f,.104f,.18f,black);
    slash(-.01f,.022f,.066f,.085f,black);
    w.box(a.base,a.along,.542f,.323f,a.level+.354f,.068f,edge);
    w.box(a.base,a.along,.488f,.283f,a.level+.422f,1.19f,{0x696e76,Steel});
    a.panel(0,.147f,.454f,.466f,.026f,1.14f,shell);
    w.box(a.base,a.along,.568f,.395f,a.level+1.612f,.044f,edge);
    w.select(a.base,2);
    w.box(a.base,a.along,.55f,.382f,a.level+1.656f,.014f,shell);
    a.panel(-.216f,.178f,.699f,.047f,.038f,.041f,black);
    for(float y:{.573f,1.402f})a.panel(.235f,.144f,y,.025f,.059f,.062f,zinc);
    // Interrupt the stripes with short, irregular patches of exposed aggregate.
    for(int j=0;j<17;++j){
        float x=-.253f+.458f*fmodf(j*.212f,1.f),y=.045f+.245f*fmodf(j*.568f,1.f);
        float dx=.011f+.013f*(1+cosf(j*1.64f)),dy=.014f+.009f*sinf(11.f*j);
        w.tri(a.pt(x-dx,.214f,y),a.pt(x+dx,.214f,y-.007f),a.pt(x,.214f,y+dy),
              {j%2==1?0x9f8763u:0x766648u,Granite});
    }
    for(int j=0;j<4;++j)
        a.plate(.059f*j-.134f,.163f,.538f+.022f*(j%2),.05f,.022f,{0x80858a,Steel});
    w.select(pole.base,1);
    auto ring=[&](float base,float top,float r,Paint m){
        w.pole(pole.pt(0,0,base),pole.pt(0,0,top),r,m,12);
    };
    w.box(pole.base,pole.along,.554f,.512f,pole.level-.074f,.129f,{0x837d75,Granite});
    ring(.055f,.124f,.246f,edge);
    ring(.124f,2.13f,.166f,{0x3f3133,Steel});
    ring(2.13f,6.78f,.147f,{0x786e61,Steel});
    w.select(pole.base,2);
    for(float y:{.15f,1.829f,2.12f,2.21f})ring(y,y+.025f,.172f,zinc);
    for(int j=0;j<18;++j){
        V q=pole.base+dir(j*(2*pi/18))*.166f;
        w.pole({q,pole.level+.185f},{q,pole.level+1.815f},.008f,{0x302428,Steel},4);
    }
    for(float x:{-.192f,.192f})for(float d:{-.186f,.186f})
        w.pole(pole.pt(x,d,.055f),pole.pt(x,d,.087f),.018f,edge,6);
}

// Small sprays are local to the bed. Do not advance the global tree RNG.
inline void sprayFan(World& w,P root,float height,float width,int count,int seed,bool red,V normal={}){
    for(int j=0;j<count;++j){
        float a=seed*.73f+j*2.4f;
        V u=dir(a);
        float reach=width*(.54f+.42f*sinf(j*1.59f+seed));
        float h=height*(.963f-.331f*reach/width+.092f*cosf(j*.91f+seed));
        // The little tree spreads primarily along the narrow earth strip.
        V sideDir=u.left();
        if(red){
            u=u-normal*(.59f*dot(u,normal));
            sideDir=sideDir-normal*(.59f*dot(sideDir,normal));
        }
        P foot=root+P(u*(reach*(red?.19f:.58f)),0);
        P tip=root+P(u*reach,h);
        P side(sideDir*(width*.468f),h*.124f*sinf(j*1.412f));
        unsigned tint=red?(j%3==0?0xff657du:j%3==1?0xdb4165u:0xf6877cu):
                          (j%3==0?0xb5c384u:j%3==1?0x91af6bu:0xbac87bu);
        w.quad(tip-side,tip+side,foot+side,foot-side,{tint,red?Sprig:Twig},1,1);
    }
}

inline void redLeaves(World& w,V base,V normal){
    w.select(base,1);
    float y=w.ground(base);
    Paint bark(0x645341,Bark);
    P root(base,y-.053f),fork(base+V{.03f,.04f},y+1.18f);
    w.pole(root,fork,.059f,bark,7,.72f);
    for(int j=0;j<8;++j){
        V branch=dir(j*2.4f);
        branch=branch-normal*(.59f*dot(branch,normal));
        P arm=fork+P(branch*(j%2?.39f:.27f),.26f+.159f*j);
        P tip=arm+P(branch*(.736f-.081f*j),.22f+.094f*j);
        w.pole(fork,arm,.028f,bark,6,.68f);
        w.pole(arm,tip,.021f,bark,5,.38f);
        sprayFan(w,arm,.55f,.56f,16,j+6,true,normal);
        sprayFan(w,tip,.62f,.681f,23,j,true,normal);
    }
}

inline void westDetails(World& w,const Street& road,const Feature& kerb){
    auto* prev=w.active;
    auto at=[&](float z,float d){return westPoint(kerb,road,z,d);};
    auto pad=[&](float z){
        V p=at(z,.482f);
        return Wall{w,p,(at(z-.08f,.482f)-at(z+.08f,.482f)).unit(),w.ground(p)};
    };
    fieldBox(pad(cabinet),pad(standard));
    V base=at(sapling,4.328f);
    redLeaves(w,base,(at(sapling,1)-at(sapling,0)).unit());
    // The curb-side pair of covers and the tactile route are in front
    // of this strip. Leave the wall vent and the gap at the trunk open.
    for(int j=0;j<12;++j){
        float z=j<5?23.09f+j*.413f:j<10?26.71f+(j-5)*.416f:30.04f+(j-10)*.63f;
        V p=at(z,4.064f+.124f*cosf(j*1.63f));
        w.select(p,1);
        sprayFan(w,{p,w.ground(p)-.05f},1.16f+.14f*sinf(j*1.731f),.546f,31,j,false);
    }
    w.active=prev;
}

inline void westWalk(World& w,const Street& road){
    const auto& kerb=w.find(1592);
    if(!westPoint(kerb,road,17.f,0).len()||!westPoint(kerb,road,31.f,0).len())return;
    westDetails(w,road,kerb);
    for(auto [z,d,r]:westPads){
        V p=westPoint(kerb,road,z,d);
        w.block(p,p,r);
    }
}
}
#endif
