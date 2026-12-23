#pragma once
#include "taxi_rank.hpp"

namespace village::mobility::northshops {
// The southern enclosure straddles the playable disc. The four-panel
// return faces the other booth, the round fitting faces the taxi queue.
inline void southPlazaBooth(World& w,const TaxiRank& rank){
    constexpr float t=39.36f,x=5.74f;
    const V c=rank.at(t,x),u=rank.line.u,v=-u.left();
    const float y=w.ground(c);
    w.solid(c,u,2.10f,2.98f);
    w.select(c,1);
    auto box=[&](float a,float b,float h,float width,float depth,float height,Paint m){
        w.box(c+u*a+v*b,u,width,depth,y+h,height,m);
    };
    constexpr Paint trim(0xbab29d,Metal),grime(0x665f56,Steel),lip(0xdad4bc,Metal);
    constexpr Paint panel(0x837966,Steel),closed(0x685f4d,Cladding);
    box(0,0,-.106f,2.10f,2.98f,.242f,{0x55524c,Steel});
    box(0,0,.136f,2.022f,2.90f,2.018f,panel);
    box(0,0,2.154f,2.185f,3.044f,.094f,grime);
    box(0,0,2.248f,2.235f,3.114f,.075f,lip);
    box(0,0,2.323f,2.142f,2.969f,.041f,{0x938c7a,Metal});
    for(float a:{-1.f,1.f}){
        for(float s:{-1.f,1.f})box(a*1.009f,s*1.45f,.084f,.078f,.076f,2.082f,trim);
        box(a*1.022f,0,.13f,.039f,2.86f,.071f,grime);
    }
    // Shallow folded sheet seams on the plain returns. Vary the dirty
    // kick strip, not the solid footprint, where it meets the sloping walk.
    for(float a:{-.53f,0.f,.53f})box(a,1.454f,.14f,.024f,.027f,2.01f,grime);
    for(float d:{-.71f,0.f,.71f})box(-1.016f,d,.156f,.027f,.024f,1.976f,grime);
    for(int i=0;i<7;++i){
        float a=.286f*(i-3);
        box(a,1.451f,.125f,.276f,.019f,.041f+.015f*((i*5)%4),{0x60584d,Steel});
    }
    box(0,1.463f,2.117f,2.025f,.03f,.034f,trim);
    box(-1.022f,0,2.117f,.029f,2.866f,.034f,trim);
    // Recessed, opaque panels. Keep the faded strip below the glass
    // unlettered. There is no evidence for an accessible shop interior.
    for(int i=0;i<4;++i){
        const float d=(i-1.5f)*.722f;
        box(1.019f,d,1.222f,.017f,.681f,.88f,closed);
        box(1.02f,d,.258f,.02f,.681f,.415f,{0x706759,Steel});
        box(1.021f,d,.718f,.019f,.679f,.481f,{0xada080,Cloth});
        box(1.033f,d,1.105f,.009f,.68f,.091f,{0x925e46,Cloth});
    }
    for(float d:{-.722f,0.f,.722f})box(1.031f,d,.142f,.037f,.044f,2.021f,trim);
    for(float h:{.202f,.669f,1.195f,2.098f})box(1.032f,0,h,.034f,2.839f,.049f,trim);
    // Broad cream side panel and dark, concentric metal rim. Its function
    // and the partly obscured printed details are not inferred.
    box(0,-1.46f,.245f,.86f,.029f,1.913f,{0xd4c69a,Metal});
    box(.714f,-1.462f,1.216f,.55f,.023f,.882f,closed);
    for(float a:{-.449f,.449f})box(a,-1.469f,.146f,.043f,.039f,2.013f,trim);
    box(.26f,-1.477f,.647f,1.44f,.016f,.537f,{0xb3a88d,Cloth});
    box(.26f,-1.486f,1.091f,1.44f,.006f,.091f,{0x905c42,Cloth});
    box(-.012f,-1.485f,1.336f,.436f,.031f,.462f,grime);
    const P ring{c-u*.012f-v*1.5f,y+1.566f};
    auto disc=[&](float lo,float hi,float r,Paint m){
        w.pole(ring-P{v*lo,0},ring-P{v*hi,0},r,m,16);
    };
    disc(0,.037f,.208f,trim);
    w.pole(ring-P{v*.037f,0},ring-P{v*.054f,0},.208f,trim,16,.875f);
    disc(.054f,.099f,.182f,grime);
    w.pole(ring-P{v*.099f,0},ring-P{v*.109f,0},.182f,grime,16,.76f);
    disc(.109f,.115f,.138f,{0x373939,Metal});
    w.pole(ring-P{v*.115f,0},ring-P{v*.118f,0},.138f,{0x514c45,Grate},16,0.f);
    box(-.012f,-1.502f,1.977f,.235f,.062f,.189f,trim);
    box(-.012f,-1.546f,2.145f,1.051f,.196f,.031f,grime);
}
}
