#pragma once
#include "elevations.hpp"
#include "portals.hpp"
#include "trim.hpp"
#if __has_include("../mobility/frontage.hpp")
#include "../mobility/frontage.hpp"
#endif

namespace village::places {
// Street-facing glass only. A owns both the white cover in the gap and
// the black Bandal arch further east. Neither is an SM Plaza garage bay.
inline void smFront(World& w,const Block& b,V q,V u,float bay,float y,const Front& front,
                    unsigned params,bool lobbyBay){
    const V v=-u.left();
    constexpr Paint stone(0x926e5f,Granite),wood(0x73422c,Wood),metal(0x737272,Steel);
    w.select(q);
    mounted(w,q+v*.129f,u,bay-.015f,.224f,y+3.12f,1.49f,stone);
    if(!lobbyBay){
        Front game=front;
        game.right=bay*.153f;
        storefront(w,game,q,u,y,-1,params,0x283f84,false,0,false,false);
        w.select(q);
        float width=game.right-game.left;
        V p=q+u*((game.left+game.right)*.5f);
        mounted(w,p+v*.23f,u,width,.21f,y+2.69f,.58f,{0x27358a,Panels});
        mounted(w,p+v*.25f,u,width,.24f,y+3.27f,.88f,{0xbe8728,Panels});
        plaque(w,p+v*.392f,u,width-.12f,y+3.31f,.80f,GameLand);
        return;
    }

    // Keep the original common leaf. Split off the occupied wood shop
    // on its left and the unsigned fixed pane at the downpipe on its right.
    Front entry=front;
    entry.left=entry.centre-1.44f;
    entry.right=entry.centre+1.44f;
    float a=-bay*.847f+.18f,z=entry.left-1.60f;
    Front food{a,z,z-1.43f,1.47f,2.51f,false};
    storefront(w,food,q,u,y,-1,3u|(unsigned((z-a)*16)<<8),0x73311f,false,0,false,false);
    storefront(w,entry,q,u,y,-1,params,0x343338,false,0,false,false);
    lobby(w,q,u,y,entry,b);
    w.select(q);
    const V mid=q+u*((a+z)*.5f),half=u*((z-a)*.5f);
    mounted(w,mid+v*.163f,u,z-a+.10f,.26f,y+2.68f,1.82f,wood);
    for(float s:{-1.f,1.f})
        mounted(w,mid+half*s+v*.158f,u,.14f,.282f,y-.1f,2.78f,wood);
    mounted(w,mid+v*.313f,u,z-a-.18f,.083f,y+3.33f,1.05f,{0xf8efe4,Panels});
    plaque(w,mid+v*.377f,u,z-a-.29f,y+3.39f,.93f,Daegu);
    const V lip=mid+v*.936f,root=mid+v*.29f;
    constexpr Paint cloth(0x683333,Cloth);
    w.quad({lip-half,y+2.75f},{lip+half,y+2.75f},{root+half,y+3.06f},{root-half,y+3.06f},cloth);
    w.box(lip,u,z-a,.045f,y+2.613f,.141f,cloth);
    float l=entry.right+.09f,r=front.right-.34f;
    V panel=q+u*((l+r)*.5f);
    mounted(w,panel+v*.105f,u,r-l,.216f,y-.08f,3.20f,stone);
    w.face(panel+v*.23f,u,r-l-.15f,y+.24f,2.48f,{0x28363c,CarPaint});
    for(float h:{.19f,2.08f,2.72f})
        mounted(w,panel+v*.237f,u,r-l-.12f,.054f,y+h,.05f,metal);
    V pipe=q+u*(front.right-.145f)+v*.283f;
    w.pole({pipe,y+.12f},{pipe,y+4.5f},.065f,metal,8);
    w.select(q,1);
    for(float h:{.34f,1.98f,3.82f})
        w.box(pipe-v*.076f,u,.164f,.31f,y+h,.042f,metal);
}

// Between the two ramps a green screen and pale cladding are visible,
// not a continuous shop awning. Leave the current pedestrian leaf alone.
inline void cityScreen(World& w,V q,V u,float y,const Front& f,unsigned params){
    const V v=-u.left();
    constexpr Paint pale(0xb5b3a8,Panels),rim(0x526e60,Steel);
    Front entry=f;
    entry.left=f.jamb(-1)-.22f;
    entry.right=f.jamb(1)+.22f;
    storefront(w,entry,q,u,y,-1,params,0x444b46,false,0,false,false);
    w.select(q);
    const float span=f.right-f.left;
    mounted(w,q+u*((f.left+f.right)*.5f)+v*.122f,u,span,.208f,y+3.12f,1.53f,pale);
    for(float sign:{-1.f,1.f}){
        float a=sign<0?f.left:entry.right+.05f,b=sign<0?entry.left-.05f:f.right;
        if(b-a<.1f)continue;
        V mid=q+u*((a+b)*.5f);
        mounted(w,mid+v*.116f,u,b-a,.209f,y-.15f,3.27f,pale);
        w.face(mid+v*.232f,u,b-a,y+1.01f,1.98f,{0x3d5945,Grate});
        for(float h:{.98f,2.98f})mounted(w,mid+v*.237f,u,b-a,.063f,y+h,.046f,rim);
        int count=int(ceilf((b-a)/.93f));
        for(int i=1;i<count;++i)
            mounted(w,q+u*(a+(b-a)*i/count)+v*.237f,u,.037f,.063f,y+1.026f,1.954f,rim);
    }
}

// Raised oval lettering at the north steps and a separate, bronze copy
// mounted OUTSIDE the existing side-drive rail. No new curb, post or gate.
inline void highvillBadge(World& w,V p,V u,float base,bool bronze){
    V v=-u.left();
    const float width=bronze?2.38f:1.86f;
    auto rim=[&](int j){
        float a=j*(360.f/24)*rad;
        return P{p+u*(width*.5f*cosf(a)),base+.40f*sinf(a)};
    };
    Paint metal(bronze?0xa47d36:0xcbd0d1,Steel);
    for(int j=0;j<24;++j)w.pole(rim(j),rim(j+1),.024f,metal,5);
    plaque(w,p+v*.018f,u,width*.84f,base-.192f,.384f,bronze?HighvillBronze:HighvillSilver);
}

inline void sideBadge(World& w){
#if __has_include("../mobility/frontage.hpp")
    using namespace mobility::frontage;
    if(!w.localBuildings)return;
    for(const auto& d:locate(w))if(d.id==44&&d.style==Style::Blue){
        V p=d.at(blueSide+3.54f,6.86f),u=d.out,v=-d.u;
        float y=w.ground(p);
        w.select(p);
        w.box(p,u,3.28f,.25f,y+.26f,1.65f,{0xa59e95,Granite});
        for(float s:{-1.f,1.f})
            w.face(p+u*(s*1.42f)+v*.137f,u,.326f,y+.27f,1.63f,{0x55545d,Panels});
        w.box(p,u,3.31f,.304f,y+1.91f,.064f,{0x55565b,Granite});
        highvillBadge(w,p+v*.164f,u,y+1.28f,true);
    }
#endif
}
}
