#pragma once
#include "storefront.hpp"
#include "trim.hpp"
#include "portals.hpp"
#include "north_fittings.hpp"

namespace village::places {
// From the street looking south: Lohas, its parking sign, the gap,
// then Einstein's white portal and the angled pedestrian vestibule.
struct EinsteinGlass {
    V heel,knee,post;
    static constexpr float offset=.49f;
    EinsteinGlass(V q,V u,float bay){
        const V v=-u.left(),start=q-u*(bay*.5f);
        heel=start+u*.29f+v*.18f;
        knee=start+u*1.28f+v*(offset+.165f);
        post=start+u*3.53f+v*(offset+.165f);
    }
    static Front layout(float bay){
        float start=-bay*.5f;
        return {start+1.28f,start+3.53f,start+2.64f,1.26f,2.56f,false};
    }
    void block(World& w)const{
        w.block(heel,knee,.093f);
        w.block(knee,post,.093f);
    }
};

// The white lintel and the parking fascia belong to separate structures.
// Do not place a barrier arm, a ticket machine or a driveway marking here.
inline void northLintel(World& w,V p,V u,float y,float head,bool tower,float half){
    const V v=-u.left(),face=p+v*.245f;
    if(tower){
        V column=face-u*(half+.39f);
        mounted(w,column+v*.047f,u,.65f,.068f,y+.44f,1.52f,{0xdcd9ce,Steel});
        w.face(column+v*.099f,u,.61f,y+1.56f,.36f,{0xc67725,Steel});
        w.face(column+v*.099f,u,.55f,y+1.23f,.054f,{0x2f5478,Steel});
        w.face(column+v*.099f,u,.55f,y+.72f,.042f,{0xa1342a,Steel});
        w.face(column+v*.118f-u*.18f,u,.036f,y+1.608f,.258f,{0xf8efda,Steel});
        for(float h:{1.716f,1.84f})
            w.face(column+v*.118f-u*.113f,u,.112f,y+h,.027f,{0xf8efda,Steel});
        w.face(column+v*.118f-u*.04f,u,.032f,y+1.716f,.151f,{0xf8efda,Steel});
    }else{
        plaque(w,face+v*.026f,u,3.14f,head+.294f,.61f,LohasGarage);
        for(float h:{.13f,1.08f})
            w.face(face+v*.012f,u,2*half+.29f,head+h,.016f,{0x9a8776,Plain});
        V jamb=face+u*(half+.28f);
        mounted(w,jamb+v*.042f,u,.34f,.06f,y+.88f,.75f,{0x234873,Steel});
    }
}

inline void einsteinEntry(World& w,V q,V u,float bay,float y,const Front& f,unsigned room){
    const V v=-u.left(),a=q-u*(bay*.5f);
    const EinsteinGlass g(q,u,bay);
    const Paint frame(0x9d9e9b,Steel),stone(0xe1ded5,Panels),smoke(0x405556,Glass);
    w.select(q);
    // The surveyed red cover is immediately outside the door.
    // Suppress the generic projecting mat across this strip.
    storefront(w,f,q+v*g.offset,u,y,-1,(room&~255u)|9u,0x656e70,false,0,false,true);
    V bend=(g.heel+g.knee)*.5f,dir=(g.knee-g.heel).unit();
    float length=(g.knee-g.heel).len();
    // Extend the sill down to the sloping pavement, without inserting
    // a raised step in the pedestrian path or moving its collision line.
    w.face(bend,dir,length,y-.65f,.65f,{0x776f67,Granite});
    w.face((g.knee+g.post)*.5f,u,(g.post-g.knee).len(),y-.65f,.65f,{0x776f67,Granite});
    mounted(w,q+u*f.centre+v*.619f,u,f.width+.11f,.252f,y-.34f,.34f,{0x706e6b,Granite});
    w.face(bend,dir,length,y,3.14f,smoke);
    w.face((g.knee+g.post)*.5f+v*.014f,u,(g.post-g.knee).len(),y+2.65f,.49f,smoke);
    for(V post:{g.heel,g.knee,g.post})
        w.box(post,u,.068f,.074f,y-.04f,3.24f,frame);
    for(float h:{.04f,2.56f,3.11f})
        w.box(bend,dir,length,.066f,y+h,.063f,frame);
    w.box((g.knee+g.post)*.5f,u,(g.post-g.knee).len(),.087f,y+3.11f,.067f,frame);
    V hinge=a+u*4.02f;
    mounted(w,hinge+v*.29f,u,.91f,.79f,y-.24f,4.83f,stone);
    w.face(hinge+v*.703f,u,.42f,y+1.39f,.278f,{0x244473,Steel});
    mounted(w,a+u*2.35f+v*.292f,u,4.25f,.84f,y+3.18f,1.414f,stone);
    // Dark return with the small building identification sign. No
    // second pedestrian door is assigned to the shuttered side bay.
    const float side=bay-4.49f;
    V back=a+u*(4.47f+.5f*side);
    mounted(w,back+v*.153f,u,side,.262f,y-.24f,4.84f,{0x21232a,Panels});
    mounted(w,back+v*.318f,u,side-.23f,.052f,y+.03f,2.82f,{0x17191e,Grate});
    for(float h=y+.42f;h<y+2.85f;h+=.45f)
        w.face(back+v*.364f,u,side-.26f,h,.029f,{0x48474b,Steel});
    V title=a+u*5.53f+v*.38f;
    mounted(w,title,u,2.04f,.14f,y+3.22f,1.14f,{0x262738,Steel});
    plaque(w,title+v*.094f,u,1.97f,y+3.46f,.60f,EinsteinTitle);
    towerFittings(w,a,u,y);
}

inline void lohasShop(World& w,V q,V u,float bay,float y){
    const V v=-u.left(),mid=q+u*.08f;
    const V wall=mid+v*.36f,lip=mid+v*1.35f,d=u*(bay*.5f-.19f);
    const Paint red(0xc43b34,Sunshade),wood(0x5b3026,Wood);
    w.select(q);
    mounted(w,mid+v*.173f,u,bay-.33f,.318f,y+3.109f,1.344f,wood);
    plaque(w,mid+v*.358f,u,4.58f,y+3.28f,.973f,LohasFood);
    w.quad({wall-d,y+3.12f},{lip-d,y+2.736f},{lip+d,y+2.736f},{wall+d,y+3.12f},red);
    // One continuous edge, with darker fabric at the fold and hem.
    w.face(lip,u,2*d.len(),y+2.59f,.026f,{0x772426,Sunshade});
    w.face(lip,u,2*d.len(),y+2.616f,.096f,{0x9e302c,Sunshade});
    w.face(lip,u,2*d.len(),y+2.712f,.024f,{0x862a28,Sunshade});
    for(float sign:{-1.f,1.f}){
        V end=lip+d*sign,root=wall+d*sign;
        w.tri({root,y+3.12f},{root,y+2.736f},{end,y+2.736f},red);
        w.pole({root,y+2.53f},{end,y+2.70f},.022f,{0x575048,Steel},5);
        mounted(w,mid+u*(sign*(d.len()-.099f))+v*.206f,u,.173f,.12f,y-.108f,3.232f,wood);
    }
    lohasTrim(w,mid,u,y,d.len());
}
}
