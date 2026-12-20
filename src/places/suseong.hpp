#pragma once
#include "jiseong.hpp"

namespace village::places {
// The road-facing drive ends at this wall. It is not a second driveway
// for 94 or a new connection to the underground driving simulation.
inline ApronRow apronRow(const World& w,const Feature& f,V u,float span){
    if(w.localBuildings&&f.type=='B'&&f.id==92&&f.name=="88-8"&&record(f)&&
       u.x>.90f&&u.z<-.30f&&span>20.6f&&span<21.f)
        return {92,.205f*span,3.12f};
    return jiseong(w,f,u,span);
}

// Red lettering flanks a yellow notice. The number on that sign does
// not define a slab height or an underground clearance model.
inline void suseongBoard(World& w,V p,V u,float head){
    const V v=-u.left(),face=p+v*.46f;
    constexpr Paint black{0x161821,Steel},edge{0x343641,Steel};
    mounted(w,face-v*.14f,u,6.72f,.28f,head+.025f,2.17f,black);
    // The top rises slightly between the two outer corners.
    for(float side:{-1.f,1.f}){
        V a=face+u*(side*3.36f),b=face+u*(side*1.32f);
        if(side<0)w.tri({a,head+2.195f},{b,head+2.195f},{b,head+2.45f},black);
        else w.tri({b,head+2.195f},{a,head+2.195f},{b,head+2.45f},black);
    }
    w.face(face,u,2.64f,head+2.195f,.255f,black);
    plaque(w,face+v*.024f,u,4.02f,head+1.925f,.49f,SuseongTitle);
    plaque(w,face+v*.024f,u,6.19f,head+.07f,.56f,SuseongLanes);
    w.face(face+v*.013f,u,.028f,head+.68f,1.19f,edge);
    // Preserve the two-column layout without filling in unseen listings.
    w.select(p,1);
    for(float side:{-1.f,1.f})for(int i=0;i<5;++i){
        V column=face+u*(side*1.62f);
        float h=head+.68f+.235f*i;
        w.face(column+v*.013f,u,3.01f,h,.016f,edge);
        w.face(column-u*1.31f+v*.018f,u,.20f,h+.064f,.105f,{0x545868,Steel});
        for(int j=0;j<3;j++){
            float width=.43f+.082f*((i+2*j)%4);
            w.face(column+u*(.83f*j-.75f)+v*.019f,u,width,h+.095f,.053f,{0x85848a,Steel});
        }
    }
}

inline void suseongReveal(World& w,ApronRow row,V a,V u,float span,float bottom,float top){
    const V v=-u.left(),p=a+u*row.centre;
    const float half=row.half,head=w.ground(p)+3.22f;
    constexpr float lip=.216f,depth=3.35f;
    const V front=p+v*lip,back=p-v*depth;
    float cell=row.edge(1,span);
    w.select(p);
    w.face(back,u,half*2,bottom,head-bottom,{0x12151a,Plain});
    w.quad({front-u*half,head},{front+u*half,head},{back+u*half,head},{back-u*half,head},
           {0x494745,Panels});
    w.face(a+u*(cell*.5f)+v*lip,u,cell,head,top-head,{0x706661,Granite});
    for(float side:{-1.f,1.f}){
        float width=(side>0?cell-row.centre:row.centre)-half;
        V jamb=front+u*(side*half);
        w.face(jamb+u*(side*width*.5f),u,width,bottom,head-bottom,
               {side<0?0xb0a699u:0x59383bu,Granite});
        for(int j=0;j<3;j++){
            constexpr uint32_t wall[]={0x938b80,0x564f4c,0x29282a};
            float d=(depth+lip)/3;
            w.face(jamb-v*(d*(j+.5f)),v*side,d,bottom,head-bottom,{wall[j],Panels});
        }
    }
    suseongBoard(w,p,u,head);
    // Drains, centre strip, curb markings and roadside posts belong to A.
}

inline void suseongShade(World& w,V q,V u,float width,float y){
    const V v=-u.left(),rear=q+v*.34f,lip=q+v*1.43f;
    const V d=u*(width*.5f-.29f);
    constexpr Paint red{0x9e2632,Sunshade},hem{0x731f2e,Sunshade};
    w.select(q);
    mounted(w,q+v*.175f,u,width-.18f,.30f,y+3.12f,1.32f,{0x2c2427,Panels});
    w.quad({rear-d,y+3.47f},{lip-d,y+2.99f},{lip+d,y+2.99f},{rear+d,y+3.47f},red);
    w.face(lip,u,width-.58f,y+2.82f,.17f,hem);
    w.face(lip+v*.012f,u,width-.58f,y+2.966f,.024f,{0xcf4c54,Steel});
    for(float side:{-1.f,1.f}){
        V end=lip+d*side,wall=rear+d*side;
        w.pole({wall,y+3.44f},{end,y+2.96f},.024f,{0x706664,Steel},5);
        w.pole({wall,y+2.77f},{end,y+2.96f},.022f,{0x736866,Steel},5);
    }
}
}
