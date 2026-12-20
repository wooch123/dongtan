#pragma once
#include "elevations.hpp"
#include "jiseong.hpp"
#include "storefront.hpp"

namespace village::places {
// Hotel J is the text over the gap, not a parking assignment. The apron,
// grate, turn and colliders are unchanged. Both walls and the name board
// use the same two end corners as the integrated Hanbit street.
inline bool hotelPair(const World& w){
    if(!w.localBuildings)return false;
    const auto& a=w.find(71);
    const auto& b=w.find(78);
    if(a.name!="91-7"||b.name!="91-6"||a.pts.size()!=7||b.pts.size()!=5||
       !record(a)||!record(b))return false;
    V d=b.pts.back()-a.pts[4];
    return d.len()>2.78f&&d.len()<2.88f&&d.unit().z>.91f;
}

inline void hotelHeader(World& w){
    if(!hotelPair(w))return;
    const V a=w.find(71).pts[4],b=w.find(78).pts.back();
    V mid=(a+b)*.5f,u=(b-a).unit(),v=-u.left();
    float y=max(w.ground(a),w.ground(b)),span=(b-a).len();
    const Paint casing(0x262732,Steel),edge(0x8d7a61,Steel);
    w.select(mid);
    // No posts in the lane. The fascia overlaps the two existing jambs.
    w.box(mid+v*.129f,u,span+.93f,.44f,y+3.57f,1.07f,casing);
    w.box(mid+v*.155f,u,span+1.05f,.52f,y+4.64f,.07f,{0x393a3d,Steel});
    w.face(mid+v*.368f,u,span+.89f,y+3.594f,.037f,edge);
    plaque(w,mid+v*.381f,u,span+.80f,y+3.714f,.81f,HotelJ);
    V disk=mid-u*1.09f;
    w.pole({disk+v*.36f,y+4.11f},{disk+v*.415f,y+4.11f},.282f,edge,16);
    w.pole({disk+v*.415f,y+4.11f},{disk+v*.436f,y+4.11f},.253f,casing,16);
    w.face(disk+v*.447f,u,.041f,y+4.005f,.238f,edge);
    w.face(disk-u*.065f+v*.447f,u,.118f,y+3.965f,.040f,edge);
    w.face(disk-u*.11f+v*.447f,u,.039f,y+4.005f,.055f,edge);
    w.box(mid-v*.18f,u,span,.24f,y+3.29f,.28f,{0x282628,Grate});
    V run=(-v+u*.030f).unit()*3.84f;
    w.box(mid+run*.5f,u,span+.12f,3.84f,y+3.57f,.093f,{0x28272a,Panels});
    w.select(mid,1);
    for(int i=0;i<4;i++)
        w.face(mid-v*.043f,u,span-.085f,y+3.335f+.061f*i,.014f,{0x474342,Steel});
}

// Cladding replaces the glass in just the two side modules nearest the
// throat. Even the warning stripes fit inside the existing wall envelope.
inline void hotelReturn(World& w,V q,V u,float bay,float y,bool left){
    V v=-u.left(),corner=q+u*((left?-1.f:1.f)*bay*.5f),in=left?u:-u;
    w.select(corner);
    w.face(q+v*.119f,u,bay,y-1.5f,5.98f,{0x373536,Panels});
    V wall=corner+in*1.89f;
    w.face(wall+v*.141f,u,3.48f,y-.22f,3.39f,{left?0x97928au:0x6c6057u,Granite});
    w.face(wall+v*.155f,u,3.48f,y+.905f,1.95f,{left?0xbcbab1u:0x363940u,Panels});
    for(int i=0;i<4;i++){
        V panel=corner+in*(left?.41f+.935f*i:1.61f)+v*.17f;
        const uint32_t color[]={0xa48b4c,0xc2bca9,0x714343,0x373842};
        if(!left)w.face(panel,u,1.80f,y+1.04f+i*.437f,.404f,{color[i],Panels});
        else w.face(panel,u,.022f,y+.905f,1.95f,{0x343434,Steel});
    }
    // Diagonal black/yellow reveal on the wall, above the existing drain.
    for(int j=0;j<10;j++){
        V p=corner+in*(.37f+j*.286f)+v*.181f,z=p+in*.286f;
        const float h=w.ground(p)+.055f,t=w.ground(z)+.055f;
        w.quad({p,h},{z,t},{z-in*.142f,t+.222f},{p-in*.142f,h+.222f},
               {j%2?0xd79a35u:0x292729u,Steel});
    }
}

inline void hotelRestaurant(World& w,V q,V u,float bay,float y,const Front& f,
                            unsigned room,const Block& b,bool left){
    const V v=-u.left(),mid=q+u*((f.left+f.right)*.5f);
    const float span=f.right-f.left;
    const Paint ink(0x28272a,Steel),red(0x97222b,Panels),paper(0xe6dcd4,Panels);
    storefront(w,f,q,u,y,-1,(room&~255u)|2u,0x292629,false,0,false,false);
    // Split both bands at the real leaf; neither strip crosses the doorway.
    for(float s:{-1.f,1.f}){
        float start=s<0?f.left:f.jamb(1),end=s<0?f.jamb(-1):f.right;
        if(end-start>.18f)
            w.face(q+u*((start+end)*.5f)+v*.238f,u,end-start-.16f,y+.89f,.123f,left?paper:red);
    }
    if(left){
        // Keep the directory and the street-facing leaf. The glass below
        // the white sign serves the shop, not a full-width lobby.
        lobby(w,q,u,y,f,b,true);
        w.select(q);
        V fascia=mid-u*.21f;
        mounted(w,fascia+v*.18f,u,span-.42f,.35f,y+3.18f,1.35f,paper);
        plaque(w,fascia+v*.383f,u,span-.58f,y+3.32f,.93f,Jeongcheol);
        w.box(mid+v*1.078f,u,span,.09f,y+2.958f,.21f,ink);
        V end=q+u*(f.right-.19f)+v*.45f;
        w.box(end,u,.38f,.50f,y+2.05f,.53f,paper);
        w.face(end+v*.265f,u,.31f,y+2.12f,.36f,red);
        w.select(q,1);
        for(int i=0;i<5;i++){
            V r=fascia+u*((i-2)*span*.21f);
            w.pole({r+v*.35f,y+4.52f},{r+v*.62f,y+4.52f},.026f,ink,6);
            w.pole({r+v*.62f,y+4.348f},{r+v*.62f,y+4.51f},.101f,paper,10);
        }
        return;
    }
    // The corner blade is on the shop side. The opposite side of the
    // passage has its own finish. No lettering attributed to other shops.
    const V panel=q+u*(f.left+.44f)+v*.414f;
    mounted(w,panel,u,.56f,.30f,y+.41f,2.11f,red);
    for(int i=0;i<4;i++)
        jisCrop(w,panel+v*.175f,u,y+1.97f-.48f*i,.47f,.47f,EelTown,51+32*i,26);
    V face=mid-u*.62f;
    mounted(w,face+v*.205f,u,4.38f,.30f,y+2.435f,.752f,red);
    plaque(w,face+v*.379f,u,4.29f,y+2.502f,.634f,EelTown);
    w.face(face+v*.355f,u,4.32f,y+2.293f,.118f,{0xd2a134,Panels});
    const Paint tile(0x32333b,Cladding);
    V ridge=mid+v*.225f,lip=mid+v*1.04f,wing=u*(span*.5f);
    w.quad({ridge-wing,y+4.53f},{lip-wing,y+3.226f},{lip+wing,y+3.226f},{ridge+wing,y+4.53f},tile);
    w.box(lip,u,span,.091f,y+3.153f,.098f,ink);
    w.select(q,1);
    for(int i=-18;i<=18;i++){
        V dx=wing*(i/18.f);
        w.pole({ridge+dx,y+4.55f},{lip+dx,y+3.25f},.051f,tile,6);
    }
    for(int i=0;i<10;i++){
        V cap=lip+u*((i-4.5f)*span*.095f);
        w.pole({cap,y+3.056f},{cap,y+3.153f},.054f,paper,6);
    }
}
}
