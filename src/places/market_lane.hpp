#pragma once
#include "portals.hpp"
#include "trim.hpp"
#include "../mobility/whitearch.hpp"

namespace village::places {
// The sign and arm belong to the alley between two buildings. Neither
// building has a fourth garage bay facing the street here.
inline bool alleyBay(const World& w,const Feature& f,V u,float span,int j,int n){
    if(!w.localBuildings||!record(f))return false;
    if(mobility::whitearch::sideWall(w,f,u,span))return true;
    if(f.id==25&&f.name=="104-8"&&fabsf(u.z)>.96f&&span>3.55f&&span<4.41f)return true;
    return (f.name=="104-3"&&u.z<-.94f&&span>29&&span<31&&j<2)||
           (f.name=="104-2"&&u.z>.94f&&span>26&&span<28&&j+2>=n);
}
inline void alleyFinish(World& w,V q,V u,float bay,float y,float top){
    V v=-u.left();
    bool wood=u.z<0;
    w.face(q+v*.044f,u,bay,y-1.f,top-y+1.f,{wood?0x553931u:0xa6aaa6u,Panels});
    if(wood){
        w.face(q+v*.068f,u,bay-.5f,y+1.13f,1.49f,{0x1d2b30,CarPaint});
        for(int i=-3;i<=3;++i)
            w.face(q+v*.09f+u*(i*bay/8),u,.056f,y+1.13f,1.49f,{0x372e2a,Steel});
        mounted(w,q+v*.13f,u,bay,.20f,y+2.7f,.18f,{0x2f2724,Steel});
        V pipe=q-u*(bay*.5f-.16f)+v*.11f;
        w.pole({pipe,y-.2f},{pipe,top},.055f,{0x858684,Steel},7);
    }else{
        for(int i=-2;i<=2;++i)
            w.face(q+v*.071f+u*(i*bay/5),u,.036f,y-.3f,top-y+.3f,{0x596069,Steel});
        w.face(q+v*.09f,u,bay-.55f,y+2.31f,.61f,{0x434648,Grate});
    }
}
inline void miraeGate(World& w,V p,V u){
    V v=-u.left();
    // Measured from the north-west corner of the eastern building. The
    // western return starts further back. Leave the approach free to it.
    V box=p+u*2.58f-v*3.32f,post=p+u*1.86f-v*4.44f;
    float y=w.ground(post);
    w.select(post);
    w.box(box,u,1.08f,.49f,y-.32f,2.64f,{0x693c35,Panels});
    w.box(box,u,1.18f,.65f,y+2.32f,.08f,{0xa3a3a3,Steel});
    w.block(box-u*.32f,box+u*.32f,.24f);
    w.face(box+v*.26f,u,1.01f,y+1.31f,.86f,{0xefd291,Panels});
    plaque(w,box+v*.282f,u,.98f,y+1.77f,.35f,MiraeTop);
    plaque(w,box+v*.282f,u,.98f,y+1.36f,.36f,MiraeLower);
    w.box(post,u,.24f,.32f,y-.24f,1.62f,{0xd4cfc3,Steel});
    w.face(post+v*.176f,u,.21f,y+.77f,.53f,{0x16171a,Steel});
    V tip=post-u*3.42f;
    w.box((post+tip)*.5f,u,3.42f,.074f,y+1.07f,.081f,{0xe1dfe3,Steel});
    V tag=post-u*1.91f+v*.056f;
    w.face(tag,u,.72f,y+.83f,.23f,{0xa23137,Panels});
    w.block(post,tip,.098f);
    // P on the rear lintel seen below the condensers. No ramp or entry
    // into either building is cut into this gap.
    V beam=p-v*8.56f;
    w.box(beam,u,4.04f,.23f,y+2.87f,.66f,{0x514744,Granite});
    V letter=beam+v*.14f;
    w.face(letter,u,.52f,y+2.94f,.52f,{0x29375a,Steel});
    for(float h:{3.20f,3.36f})w.face(letter+v*.015f,u,.23f,y+h,.05f,{0xf3eee3,Steel});
    for(float s:{-1.f,1.f}){
        w.face(letter+v*.015f+u*(s*.093f),u,.05f,y+(s<0?3.01f:3.25f),s<0?.35f:.11f,{0xf3eee3,Steel});
        V vent=beam+u*(s*1.32f);
        w.box(vent,u,.87f,.48f,y+3.53f,.76f,{0xa7aaa9,Cladding});
        w.face(vent+v*.256f,u,.72f,y+3.64f,.53f,{0x3c4445,Grate});
    }
}
inline void westTrim(World& w,Mouth m,V front,V u,float y,float head,float top,float start){
    const V v=-u.left();
    const float half=m.width*.5f;
    if(m.form==Reveal::Hansol){
        // Mechanical lift in its photographed closed position. The outside
        // turntable is separate pavement, not a tunnel through this wall.
        V door=front-v*.65f;
        w.face(door,u,m.width,y-.6f,head-y+.6f,{0xbcbabb,Steel});
        for(int j=1;j<9;++j)
            w.face(door+v*.015f,u,m.width,y+j*.29f,.021f,{0x787a80,Steel});
        w.face(door+v*.031f,u,.47f,y+1.81f,.256f,{0x20272b,CarPaint});
        for(float side:{-1.f,1.f}){
            w.face(door+u*(side*.9f)+v*.036f,u,.9f,y+2.23f,.21f,{0xbc9537,Steel});
            w.face(door+u*(side*(half-.062f))+v*.044f,u,.123f,y-.21f,head-y+.21f,{0x424547,Steel});
        }
        plaque(w,front+v*.031f,u,m.width+.41f,head+.21f,.55f,HansolP);
        mounted(w,front+v*.15f,u,m.width+.65f,.38f,head+.8f,.13f,{0x1f397d,Steel});
    }else if(m.form==Reveal::EnterPrime){
        plaque(w,front+v*.036f,u,m.width+.27f,head+.11f,.58f,EnterP);
        w.face(front+u*(half+.35f)+v*.033f,u,.34f,y+1.18f,1.94f,{0xedc731,Panels});
        // The narrow blue frame west of the opening surrounds glass.
        V shop=front+u*((start-half)*.5f);
        float width=-start-half-.48f;
        w.face(shop+v*.022f,u,width,y-.24f,head-y+.24f,{0x302565,Cladding});
        w.face(shop+v*.045f,u,width-.84f,y+.09f,head-y-.97f,{0x31414a,CarPaint});
        for(float side:{-1.f,1.f}){
            w.face(shop+u*(side*(width*.5f-.43f))+v*.066f,u,.066f,y+.1f,head-y-.98f,{0xb6b4af,Steel});
            w.face(front+u*(side*(half-.03f))-v*1.76f,v*side,3.53f,y-.3f,1.64f,{0x345733,Panels});
        }
    }else{
        // H-One. OUT and IN share a single lintel over the paired lanes.
        w.face(front+v*.029f,u,m.width+.57f,head+.05f,.70f,{0x863037,Panels});
        plaque(w,front+v*.052f,u,m.width-.32f,head+.13f,.53f,HOneP);
        for(float side:{-1.f,1.f}){
            V q=front+u*(side*(half+.42f))+v*.024f;
            for(float h=y+.29f;h+.29f<top;h+=.58f)
                w.face(q,u,.75f,h,.29f,{0x484748,Granite});
            w.face(front+u*(side*(half-.026f))-v*1.75f,v*side,3.51f,y-.36f,head-y+.35f,{0x686668,Panels});
        }
    }
}
}
