#pragma once
#include "services.hpp"

namespace village::places::departure {
using services::Wall;

// Four vertical syllables on the two visible faces of an exit warning.
// The strokes have no background quad, atlas slot or emissive material.
inline void warningText(const Wall& s,float h){
    auto line=[&](float x,float y,float a,float b){
        V delta=(V{a,b}-V{x,y}).unit().left()*.61f;
        auto pos=[&](float px,float py){return s.pt((px-5)*.014f,0,h-py*.014f);};
        s.w.quad(pos(x+delta.x,y+delta.z),pos(a+delta.x,b+delta.z),
                 pos(a-delta.x,b-delta.z),pos(x-delta.x,y-delta.z),{0xf5f1df,Plain});
    };
    // 출
    line(3.2f,0,6.8f,0);line(1.4f,1.75f,8.6f,1.75f);
    line(5,1.9f,1.3f,3.65f);line(5,1.9f,8.7f,3.65f);
    line(.35f,5.1f,9.65f,5.1f);line(5,5.5f,5,6.7f);
    line(1.7f,7,8.3f,7);line(7.7f,7,7.7f,8.9f);
    line(1.7f,8.9f,8.3f,8.9f);line(2.3f,8.9f,2.3f,10.8f);line(1.7f,10.8f,8.6f,10.8f);
    // 차
    h-=.18f;
    line(1.7f,1,4.6f,1);line(.25f,3,6.f,3);
    line(3.15f,3,3.15f,5.5f);line(3.15f,5.35f,.3f,9.1f);line(3.15f,5.35f,6,8.5f);
    line(7.55f,.38f,7.55f,10.7f);line(8,5.3f,10,5.3f);
    // 주
    h-=.18f;
    line(1,1,9,1);line(5,1.4f,1,5.25f);line(5,1.4f,9,5.25f);
    line(.24f,7,9.76f,7);line(5,7.4f,5,10.7f);
    // 의
    h-=.18f;
    for(int i=0;i<10;++i){
        float a=2*pi*i/10,b=2*pi*(i+1)/10;
        line(3.52f+2.56f*cosf(a),4+2.58f*sinf(a),3.52f+2.56f*cosf(b),4+2.58f*sinf(b));
    }
    line(.08f,8.75f,7.3f,8.5f);line(8.75f,.32f,8.75f,10.6f);
}

// The lens is a red casing. Neither its operating state nor a flash rate
// can be inferred from the panorama. The post stays against the wall.
inline void warning(const Wall& s,float x,float h,bool round){
    auto& w=s.w;
    const Paint rim(round?0xd7d5cbu:0x878783u,Steel),dark(0x464347,Steel);
    V u=s.along,v=-u.left(),p=s.at(x,.146f);
    float y=s.level+h;
    w.select(s.base,1);
    w.box(p,u,.253f,.245f,y,.772f,rim);
    w.box(p,u,.221f,.216f,y+.769f,.042f,dark);
    float foot=w.ground(s.at(x,.123f))-s.level;
    w.pole(s.pt(x,.123f,foot-.037f),s.pt(x,.123f,h),.029f,dark,7);
    s.panel(x,.085f,h-.198f,.062f,.145f,.055f,rim);
    for(V axis:{u,-v}){
        V origin=p-axis.left()*(dot(axis,u)>.5f?.132f:.136f);
        Wall print{w,origin,axis,y};
        print.plate(0,0,.021f,.218f,.728f,{0x172f69,Plain});
        w.select(s.base,2);
        warningText({w,print.at(0,.008f),axis,y},.731f);
        w.select(s.base,1);
    }
    P start={p,y+.809f};
    w.pole(start,{p,y+.918f},.076f,{0x9d1827,CarPaint},10);
    if(round)w.oval({p,y+.917f},.075f,.056f,.075f,{0xbe2832,CarPaint},10,4);
    else w.pole({p,y+.914f},{p,y+.935f},.076f,{0xb72f36,Steel},10);
    w.select(s.base,2);
    w.pole({p,y+.812f},{p,y+.828f},.084f,rim,10);
    s.panel(x,.083f,foot-.02f,.118f,.151f,.06f,dark);
    services::pipe(w,{s.pt(x+.084f,.024f,h+.058f),s.pt(x+.084f,.038f,h-.09f),
                      s.pt(x+.063f,.039f,h-.165f),s.pt(x,.108f,h-.165f)},.01f,dark,5);
}
}
