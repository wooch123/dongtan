#pragma once
#include "storefront.hpp"
#include "trim.hpp"
#include "portals.hpp"
#include "north_fittings.hpp"
#include "tower_grille.hpp"
#include "exit_alert.hpp"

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
namespace departure {
// The first inner panel sits in a shallow rebate. Its labels and edge
// trims stay behind the original sloping plane of the open driveway.
inline void northReveal(World& w,V jamb,V run,float y,float bottom,float head,bool tower){
    V t=run.unit();
    float length=run.len()*.25f;
    Wall s{w,jamb,t,y};
    w.select(jamb);
    // The full-width course above the recess still runs from the exact
    // corner of the portal along the surveyed return.
    constexpr float cap=2.21f;
    s.plate(length*.5f,0,cap,length,head-y-cap,{0x9c9284,Panels});
    w.quad(s.pt(0,0,cap),s.pt(length,0,cap),s.pt(length,-.032f,cap),s.pt(0,-.032f,cap),
           {0x585451,Metal});
    s.plate(length*.5f,-.032f,bottom-y,length,y+cap-bottom,{tower?0x898783u:0x635e5bu,Panels});
    for(float x:{.014f,length-.014f})
        mounted(w,s.at(x,-.018f),t,.028f,.036f,bottom,y+cap-bottom,{0x555054,Metal},Fit::BetweenRails);
    if(tower){
        s.plate(.388f,-.023f,.615f,.657f,1.39f,{0x2f2e31,Plain});
        s.plate(.388f,-.014f,.686f,.557f,1.247f,{0xc5bab0,Plain});
        s.plate(.388f,-.005f,1.69f,.556f,.238f,{0x80242e,Steel});
        w.select(jamb,1);
        for(int i=0;i<3;++i)
            s.plate(.388f,-.005f,1.45f-i*.26f,.421f,.05f,{0x5b514e,Plain});
        s.plate(.195f,-.014f,.33f,.18f,.208f,{0xab8822,Steel});
        s.plate(.423f,-.014f,.33f,.233f,.208f,{0xafaba4,Steel});
    }else{
        // Colour blocks on the shadowed return. No tenant or floor assignment.
        for(int i=0;i<4;++i){
            constexpr uint32_t inks[]={0x594361,0x2c4160,0x233048,0x212637};
            s.plate(.395f,-.018f,.624f+i*.382f,.624f,.36f,{inks[i],Plain});
        }
        s.plate(.465f,-.018f,.234f,.764f,.317f,{0x652737,Steel});
        w.select(jamb,1);
        s.plate(.408f,-.008f,1.13f,.378f,.05f,{0xb69d51,Plain});
    }
}

inline void northAlert(World& w,V face,V u,float y,bool tower,float half){
    auto* prev=w.active;
    Wall s{w,face,u,y};
    float side=tower?-1.f:1.f;
    float x=side*(half+(tower?1.255f:.285f));
    warning(s,x,tower?.405f:.895f,tower);
    w.select(face,1);
    float corner=side*(half+.037f);
    s.panel(corner,.019f,.038f,.053f,.048f,2.929f,{0x807b72,Steel});
    s.plate(corner,.051f,.29f,.017f,2.635f,{0xb4afa0,Metal});
    if(tower){
        // Keep the original P clear. A shallow service cover below it
        // leaves the projecting warning and the painted kerb separate.
        s.panel(-half-.425f,.034f,.077f,.259f,.082f,.287f,{0x696364,Steel});
        s.plate(-half-.425f,.084f,.098f,.217f,.241f,{0x9a8f84,Steel});
        s.panel(-half-.494f,.093f,.164f,.019f,.024f,.096f,{0x41403d,Steel});
    }else{
        // Small blue enamel plate above the warning, house number 8.
        s.panel(x,.029f,1.966f,.233f,.04f,.216f,{0xe2ddd1,Steel});
        s.plate(x,.057f,1.981f,.205f,.187f,{0x284077,Plain});
        for(float h:{2.056f,2.107f}){
            services::disc(s,x,.064f,h,.033f,{0xd4dae3,Plain},10);
            services::disc(s,x,.071f,h,.016f,{0x284077,Plain},8);
        }
    }
    // The scuffs differ from the course joints. Do not repeat a rust
    // texture up the column or run a cable into the adjacent building.
    w.select(face,2);
    s.plate(side*(half+(tower?.82f:1.04f)),.009f,.09f,.012f,2.88f,{0x968f87,Plain});
    auto toe=[&](int i,float height){
        V foot=s.at(side*(half+.07f)+i*.15f,.017f);
        return P(foot,w.ground(foot)+height);
    };
    constexpr float edge[]={.115f,.085f,.078f,.062f,.071f,.051f,.042f,.06f,.044f,.035f};
    for(int i=0;i<9;++i){
        int l=tower?-1-i:i,r=l+1;
        w.quad(toe(l,-.026f),toe(r,-.026f),toe(r,edge[tower?i:i+1]),toe(l,edge[tower?i+1:i]),
               {tower?0xb4b0aau:0xafa79bu,Plain});
    }
    w.active=prev;
}
}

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
    }
    departure::northAlert(w,face,u,y,tower,half);
}

// The north vestibule has a single recessed leaf. positionDoor and
// EinsteinGlass::block still own the opening and the two collision lines.
inline void einsteinPanels(World& w,V q,V u,float y,const Front& f){
    const services::Wall s{w,q,u,y};
    const float fixed=EinsteinGlass::offset+.165f,leaf=EinsteinGlass::offset+leafOffset;
    const float l=f.jamb(-1),r=f.jamb(1);
    const Paint satin(0xa49f99,Steel),reveal(0x575556,Steel),seal(0x252729,Metal);
    w.select(q);
    // No panoramic shop behind the glass. Keep the side lights forward
    // of the leaf and close both reveals, even beyond the trim LOD.
    s.plate((f.left+l)*.5f,fixed,0,l-f.left,f.head,{0x374752,Glass});
    s.plate(f.centre,leaf,0,f.width,f.head,{0x303d47,Glass});
    s.plate((r+f.right)*.5f,fixed,0,f.right-r,f.head,{0x374752,Glass});
    s.plate((f.left+f.right)*.5f,fixed,f.head,f.right-f.left,3.14f-f.head,{0x475763,Glass});
    for(float x:{l,r})
        s.panel(x,.619f,-.012f,.073f,.204f,3.135f,reveal);
    s.panel(f.centre,.62f,f.head-.088f,f.width,.214f,.153f,reveal);
    s.panel((f.left+l)*.5f,fixed,f.head,l-f.left,.079f,.065f,satin);
    s.panel((r+f.right)*.5f,fixed,f.head,f.right-r,.079f,.065f,satin);
    // The kick rail steps back with the door. Its rolled top catches
    // the light without extending a second threshold onto the red cover.
    auto rail=[&](float a,float b,float out,float base){
        s.panel((a+b)*.5f,out+.009f,base,b-a,.044f,.105f-base,satin);
        w.quad(s.pt(a,out+.031f,.105f),s.pt(b,out+.031f,.105f),
               s.pt(b,out,.121f),s.pt(a,out,.121f),{0xd7d3c9,Steel});
    };
    rail(f.left,l,fixed,-.013f);
    rail(l,r,leaf,.015f);
    rail(r,f.right,fixed,-.013f);
    s.plate(f.centre,leaf+.018f,0,f.width,.015f,seal);
    s.plate(f.right+.031f,.697f,0,.018f,3.115f,seal);

    // One pull on the left stile, clear of the small jamb control.
    w.select(q,1);
    const float x=l+.173f;
    for(float h:{.79f,1.58f})
        s.panel(x,leaf+.055f,h-.019f,.044f,.114f,.038f,satin);
    w.pole(s.pt(x,leaf+.112f,.763f),s.pt(x,leaf+.112f,1.607f),
           .022f,{0xd8d5ce,Steel},8);
    w.select(q);
}

inline void einsteinEntry(World& w,V q,V u,float bay,float y,const Front& f,unsigned){
    const V v=-u.left(),a=q-u*(bay*.5f);
    const EinsteinGlass g(q,u,bay);
    const Paint frame(0x9d9e9b,Steel),stone(0xe1ded5,Panels),smoke(0x394b55,Glass);
    einsteinPanels(w,q,u,y,f);
    V bend=(g.heel+g.knee)*.5f,dir=(g.knee-g.heel).unit();
    float length=(g.knee-g.heel).len();
    // Extend the sill down to the sloping pavement, without inserting
    // a raised step in the pedestrian path or moving its collision line.
    w.face(bend,dir,length,y-.65f,.65f,{0x776f67,Granite});
    w.face((g.knee+g.post)*.5f,u,(g.post-g.knee).len(),y-.65f,.65f,{0x776f67,Granite});
    mounted(w,q+u*f.centre+v*.619f,u,f.width+.11f,.252f,y-.34f,.34f,{0x706e6b,Granite});
    w.face(bend,dir,length,y,3.14f,smoke);
    for(V post:{g.heel,g.knee,g.post})
        w.box(post,u,.068f,.074f,y-.04f,3.24f,frame);
    w.box(bend,dir,length,.066f,y-.012f,.127f,frame);
    for(float h:{2.56f,3.11f})
        w.box(bend,dir,length,.066f,y+h,.063f,frame);
    w.box((g.knee+g.post)*.5f,u,(g.post-g.knee).len(),.087f,y+3.11f,.067f,frame);
    V hinge=a+u*4.02f;
    mounted(w,hinge+v*.29f,u,.91f,.79f,y-.24f,4.83f,stone);
    w.face(hinge+v*.703f,u,.42f,y+1.39f,.278f,{0x244473,Steel});
    mounted(w,a+u*2.35f+v*.292f,u,4.25f,.84f,y+3.18f,1.414f,stone);
    tower::grille({w,a,u,y},bay);
#if __has_include("../mobility/northshops.hpp")
    tower::grilleStreet(w);
#endif
    w.select(q);
    towerFittings(w,a,u,y);
    towerPlinth(w,a,u);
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
