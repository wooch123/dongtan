#pragma once
#include "portals.hpp"
#include "trim.hpp"

namespace village::places {
// The red cord and dark window next to the west ramp are not a second lane.
inline void ropedWindow(World& w,V p,V u,float bay,float y){
    V v=-u.left();
    w.face(p+v*.096f,u,bay-.2f,y-.26f,4.94f,{0x36363b,Cladding});
    w.face(p+v*.115f,u,bay-.76f,y+.23f,2.95f,{0x1b2228,CarPaint});
    for(int j=-2;j<=2;++j){
        V post=p+u*((bay-.98f)*j*.25f);
        w.face(post+v*.132f,u,.069f,y+.23f,2.95f,{0x2e363a,Steel});
        w.box(post+v*.277f,u,.059f,.059f,y-.07f,.83f,{0xc3bab3,Steel});
        if(j==2)continue;
        V mid=post+v*.277f+u*((bay-.98f)*.125f);
        for(float s:{-1.f,1.f})
            w.pole({mid,y+.61f},{mid+u*(s*(bay-.98f)*.125f),y+.72f},.019f,{0xad362e,Cloth},5);
    }
    mounted(w,p+v*.19f,u,bay-.16f,.27f,y+3.18f,1.41f,{0x2e292b,Panels});
}

inline void northAxisTrim(World& w,Mouth m,V front,V u,float y,float head,float top){
    const V v=-u.left();
    const float half=m.width*.5f;
    switch(m.form){
    case Reveal::Spes:
        w.face(front+v*.021f,u,m.width+.74f,head+.09f,.74f,{0x141820,Steel});
        plaque(w,front+v*.054f,u,3.36f,head+.16f,.55f,SpesName);
        w.face(front+v*.024f,u,m.width+.74f,head+.88f,.055f,{0x616067,Steel});
        break;
    case Reveal::STown:
        plaque(w,front+v*.035f,u,4.23f,head+.26f,.53f,TownP);
        // Banded round piers frame the broad opening, clear of both
        // vehicle lines. Leave the glass shop beyond them independent.
        for(float s:{-1.f,1.f}){
            V p=front+u*(s*(half+.44f));
            w.pole({p,y-.32f},{p,head},.38f,{0x83584a,Granite},12);
            for(int j=0;j<4;++j)
                w.pole({p,y+.42f+j*.83f},{p,y+.51f+j*.83f},.394f,{0x352f31,Steel},12);
        }
        break;
    case Reveal::HyperExit:
        plaque(w,front+v*.036f,u,3.45f,head+.065f,.44f,HyperOut);
        w.face(front+v*.018f,u,m.width+.52f,head+.57f,top-head-.59f,{0x354850,CarPaint});
        for(int i=-1;i<=1;++i)
            w.face(front+v*.043f+u*(i*1.14f),u,.048f,head+.57f,top-head-.59f,{0x778184,Steel});
        // A pair of condenser louvres stands beside the blue optical fascia.
        for(float x:{-.56f,-1.36f}){
            V grille=front+u*(x-half);
            mounted(w,grille,u,.76f,.45f,y-.12f,1.84f,{0xb9b7b1,Steel});
            w.face(grille+v*.247f,u,.64f,y+.16f,1.39f,{0x706c6a,Grate});
        }
        break;
    case Reveal::HyperEntry:
        // P / IN on the west, OUT by the optical shop on the south.
        plaque(w,front+v*.045f,u,m.width,head+.045f,.59f,HyperIn);
        w.face(front+v*.021f,u,m.width,head+.67f,.09f,{0x999692,Steel});
        for(int i=0;i<14;++i)
            w.face(front-v*.13f+u*((i-6.5f)*m.width/14),u,m.width/14,head-.12f,.12f,
                   {i%2?0x24262cu:0xdcd5beu,Steel});
        mounted(w,front+u*2.75f+v*.05f,u,9.95f,.22f,top+.26f,.98f,{0x55555b,Cladding});
        plaque(w,front+u*2.75f+v*.19f,u,7.84f,top+.36f,.76f,WillSign);
        break;
    case Reveal::GWell:
        // The shop entrance and the first arcade column are north of
        // the two lanes. This second pier splits OUT and IN.
        w.box(front-v*.49f,u,.74f,1.04f,y-.44f,head-y+.44f,{0x94665b,Granite});
        for(float h=y+.7f;h<head;h+=.79f)
            w.face(front+v*.046f,u,.74f,h,.029f,{0x483837,Steel});
        plaque(w,front-v*2.61f,u,m.width-.22f,head-.81f,.55f,GWellP);
        w.face(front-v*2.644f,u,m.width,head-.97f,.97f,{0x25232a,Steel});
        break;
    case Reveal::CentralCity:
        for(int j=0;j<5;++j)
            w.face(front+v*.021f,u,m.width+.26f,head+.04f+j*.147f,.074f,{0xc59780,Cladding});
        plaque(w,front+v*.054f,u,3.14f,head+.19f,.48f,CityP);
        plaque(w,front+v*.044f,u,3.85f,head+.88f,.53f,CityName);
        break;
    default:return;
    }
    // Recessed lintel and progressively darker lining. No simulated
    // driveway grade, vehicle hardware, or extra light emitters here.
    for(float s:{-1.f,1.f}){
        V wall=front+u*(s*(half-.026f));
        for(int i=0;i<3;++i)
            w.face(wall-v*((i+.5f)*1.18f),v*s,1.18f,y-.58f,head-y+.57f,
                   {i==0?0x565558u:i==1?0x373537u:0x242326u,Panels});
        if(m.form==Reveal::STown||m.form==Reveal::HyperExit)
            for(int j=0;j<10;++j)
                w.face(wall-u*(s*.023f)-v*((j+.5f)*.35f),v*s,.35f,y+.035f,.174f,
                       {j%2?0xd6ac3cu:0x22252au,Steel});
    }
}
}
