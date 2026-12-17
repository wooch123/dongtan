#include "streets.hpp"

namespace village::mobility {
namespace {
constexpr V east={1,0},north={0,1};
void accessible(World& w,V p){
    // A blue transfer aisle, hatch marks and the wheelchair pictogram.
    auto field=[&](V c,float width,float depth){
        V u=east*(width*.5f),v=north*(depth*.5f);
        w.select(c,1);
        auto at=[&](V t){return P{t,w.ground(t)+.009f};};
        w.quad(at(c-u-v),at(c+u-v),at(c+u+v),at(c-u+v),{0x326590,RoadPaint});
    };
    for(int j=-1;j<=1;j++){
        field(p+north*(1.68f*j),2.52f,1.68f);
        field(p+east*1.952f+north*(1.68f*j),1.1f,1.68f);
    }
    for(int i=0;i<8;i++){
        V a=p+east*1.41f+north*(i*.621f-2.42f);
        w.marking(a,a+east*1.071f+north*.52f,.114f);
    }
    auto line=[&](V a,V b){w.marking(p+a,p+b,.137f);};
    auto arc=[&](V o,float radius,float begin,float end,int n){
        V a=o+dir(begin)*radius;
        for(int j=1;j<=n;j++){
            V b=o+dir(begin+(end-begin)*j/n)*radius;
            line(a,b);a=b;
        }
    };
    arc({-.217f,-.462f},.548f,.62f*pi,1.856f*pi,20);
    V head=p+V{-.28f,.774f};
    w.select(head,1);
    auto point=[&](V a){return P{a,w.ground(a)+.021f};};
    for(int j=0;j<16;j++)w.tri(point(head),point(head+dir(j*pi/8)*.156f),
                               point(head+dir((j+1)*pi/8)*.156f),{0xfffdf1,RoadPaint});
    line({-.27f,.525f},{-.164f,-.133f});
    line({-.239f,.235f},{.259f,.235f});
    line({-.228f,-.111f},{.349f,-.111f});
    line({.3f,-.067f},{.592f,-.73f});
    line({.53f,-.693f},{.853f,-.58f});
}
void wheelStop(World& w,V p){
    w.select(p,2);
    float y=w.ground(p);
    // Low rubber wedge, sloped shoulders and two inset retroreflective bands.
    auto at=[&](float x,float z,float h){return P{p+V{x,z},y+h};};
    Paint rubber(0x292929);
    for(float s:{1.f,-1.f}){
        w.quad(at(-.331f,.089f*s,0),at(.331f,.089f*s,0),
               at(.288f,.052f*s,.103f),at(-.288f,.052f*s,.103f),rubber);
        w.quad(at(.331f*s,.089f,0),at(.331f*s,-.089f,0),
               at(.288f*s,-.052f,.103f),at(.288f*s,.052f,.103f),rubber);
        for(float k:{-1.f,1.f}){
            float x=.183f*k;
            w.quad(at(x-.054f,.086f*s,.02f),at(x+.054f,.086f*s,.02f),
                   at(x+.054f,.053f*s,.103f),at(x-.054f,.053f*s,.103f),{0xf1b434,CarPaint});
        }
        w.box(p+east*(s*.183f),east,.11f,.104f,y+.101f,.006f,{0xf1b434,CarPaint});
    }
    w.quad(at(-.288f,-.052f,.103f),at(.288f,-.052f,.103f),
           at(.288f,.052f,.103f),at(-.288f,.052f,.103f),rubber);
    w.box(p,east,.04f,.04f,y+.1f,.008f,{0x8c8170,Steel});
    w.roadMask(p-east*.28f,p+east*.28f,.114f,2,.57f);
}
}

void parkingLot(World& w){
    // The bay is on the west (southbound) side. Taper into the regular lane
    // without painting through the crosswalk or the median opening.
    V busEdge=busBay::center+east*1.489f;
    for(float s:{-1.f,1.f}){
        V end=busEdge+north*(s*6.83f);
        w.marking(busEdge,end,.124f,0xf4ead9,2.2f);
        w.marking(end,end-east*2.71f+north*(s*2.68f),.136f);
    }
    // A short cycle corral on the shop side, away from the tactile strip.
    V bicycle={-34.62f,18.03f};
    for(float s:{-1.f,1.f}){
        V edge=bicycle+V{-1.411f,s*1.053f};
        w.marking(edge-east*2.077f,edge+east*2.077f,.064f);
        V wheel=bicycle+east*(s*.327f)-north*.148f;
        for(int j=0;j<16;j++)
            w.marking(wheel+dir(j*pi/8)*.213f,wheel+dir((j+1)*pi/8)*.213f,.036f);
    }
    auto bar=[&](V a,V b){w.marking(bicycle+a,bicycle+b,.041f);};
    bar({-.327f,-.148f},{.014f,-.148f});
    bar({-.327f,-.148f},{-.12f,.163f});
    bar({.014f,-.148f},{-.14f,.236f});
    bar({-.12f,.163f},{.238f,.163f});
    bar({.014f,-.148f},{.238f,.163f});
    bar({.327f,-.148f},{.194f,.298f});
    bar({.177f,.298f},{.325f,.298f});
    bar({-.217f,.236f},{-.064f,.236f});
    for(float x:{-38.08f,-35.67f,-33.97f})w.marking({x,16.98f},{x,19.08f},.064f);
    for(float side:{1.f,-1.f}){
        V axis=north*side;
        V origin={-37.4f,side>0?-8.1f:-29.9f};
        w.marking(origin,origin+east*21.28f,.092f);
        for(int i=0;i<=8;i++){
            V a=origin+east*(2.66f*i),end=a-axis*5.21f;
            w.marking(a,end,.101f);
            w.marking(end-east*(i?.34f:0),end+east*(i<8?.34f:0),.116f);
            if(i==8)continue;
            if(side>0&&i==4)accessible(w,a+east*1.33f-axis*2.605f);
            if(side>0&&i==5){
                w.marking(a+east*1.23f,a+east*1.23f-axis*5.21f,.105f);
                for(int j=0;j<7;j++){
                    V q=a+east*1.3f-axis*(.76f*j+.66f);
                    w.marking(q,q+east*1.31f+axis*.573f,.103f,0xebbd4a);
                }
                continue;
            }
            for(float x:{.585f,2.075f})wheelStop(w,a+east*x-axis*.78f);
        }
    }
    arrow(w,{-20.4f,-17.25f},-east,0,true,.78f);
    arrow(w,{-21.6f,-21.91f},east,0,true,.78f);
    for(float z:{-17.16f,-21.73f})for(float s:{-1.f,1.f}){
        V p={-15.16f,z+s*.77f};
        w.roadMask(p,p-east*16,-.335f,2,.955f);
    }
    // Keep the middle of the driveway open. Edge the two existing tree pits
    // in the asphalt with raised stone and a radial cast-iron frame.
    for(int i=0;i<2;i++){
        V u=V{.9f,-40}.unit(),v=u.left();
        V p=V{-14.11f,-10}+u*(i*11.f);
        w.select(p,2);
        float y=w.ground(p);
        for(float s:{-1.f,1.f}){
            w.box(p+u*(s*.76f),v,1.23f,.123f,y-.025f,.132f,{0xa29a8a,Granite});
            w.box(p+v*(s*.55f),u,1.432f,.121f,y-.025f,.132f,{0xa29a8a,Granite});
        }
        w.box(p,u,1.43f,.997f,y,.054f,{0x504331,Grate});
        for(int j=0;j<20;j++){
            V d=dir(j*pi*.1f);
            w.box(p+d*.356f,d,.24f,.021f,y+.053f,.012f,{0x6c6656,Steel});
        }
    }
}
}
