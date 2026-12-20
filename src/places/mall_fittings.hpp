#pragma once
#include "services.hpp"
#if __has_include("../mobility/mallnorth.hpp")
#include "../mobility/mallnorth.hpp"
#include "../mobility/mallramp.hpp"

namespace village::places {

// Use the road team's two frames, never build a second portal. These
// fittings need the existing deck, retaining walls and planted bed.
inline void gardenEquipment(World& w,const mobility::mallnorth::Entry& e,float deck){
    using namespace services;
    V n=e.road.u,right=-n.left();
    V base=e.at(17.83f,-7.932f);
    const float g=w.ground(base);
    const Paint iron(0x34363a,Steel),tube(0x98968f,Steel),shadow(0x262827,Metal);
    Wall s{w,base,right,g};

    // Dark case and the slender upright are both inside the existing bed.
    w.select(base,1);
    w.box(base,right,.783f,.557f,g-.024f,.977f,iron);
    w.box(base,right,.819f,.59f,g+.953f,.049f,{0x595a5b,Metal});
    w.pole(s.pt(.021f,0,1),s.pt(.021f,0,3.752f),.056f,tube,10);
    pipe(w,{s.pt(.021f,0,3.713f),s.pt(.004f,0,3.764f),s.pt(-.056f,0,3.788f),
            s.pt(-.329f,0,3.788f)},.039f,tube,8);
    w.box(s.at(-.292f,.043f),right,.141f,.325f,g+3.638f,.135f,iron);
    w.select(base,2);
    s.plate(0,.288f,.187f,.675f,.706f,{0x404348,Metal});
    s.panel(.273f,.302f,.473f,.028f,.025f,.124f,tube);
    for(int j=0;j<5;++j)s.plate(-.18f,.296f,.691f+j*.033f,.218f,.017f,shadow);
    for(float h:{1.078f,3.58f})w.pole(s.pt(.021f,0,h),s.pt(.021f,0,h+.072f),.067f,iron,8);
    w.box(s.at(-.292f,.055f),right,.174f,.374f,g+3.772f,.032f,tube);
    disc(s,-.292f,.217f,3.708f,.053f,shadow,12);
    // Return loop and boot. No surveillance or light behaviour.
    pipe(w,{s.pt(-.291f,-.11f,3.686f),s.pt(-.352f,-.131f,3.558f),
            s.pt(-.451f,-.081f,3.542f),s.pt(-.496f,-.017f,3.611f),
            s.pt(-.466f,.002f,3.727f),s.pt(-.318f,.003f,3.791f)},.012f,shadow,5);

    // Only the joints and small dark plates on the two round supports.
    // Keep the square pier, post bodies and all collision in mobility.
    for(float t:{21.12f,23.78f}){
        V c=e.at(t);
        w.select(c,2);
        for(float h=deck-.76f;h>w.ground(c)+.19f;h-=.913f)
            w.pole({c,h},{c,h+.016f},.479f,{0x777978,Metal},16);
        mounted(w,c-n*.482f,right,.131f,.052f,deck-3.73f,.301f,iron);
    }
}

inline void exhaustEquipment(World& w,const mobility::mallramp::Mouth& e,float ceiling){
    using namespace services;
    const V n=e.north,right=-n.left();
    const Paint casework(0x797b7c,Steel),lip(0xb1b4b5,Steel),dark(0x484c51,Metal);
    const float face=mobility::mallramp::entrance-5.025f;
    V edge=e.at(face,mobility::mallramp::half+.417f);
    Wall box{w,edge,right,w.ground(edge)};
    w.select(edge,1);
    // Set the two-footed cabinet on the street side of the exit wall.
    // Its body stays inside the end cap of the existing barrier.
    box.panel(-.038f,.083f,.115f,.457f,.18f,.967f,casework);
    box.panel(-.038f,.091f,1.082f,.48f,.208f,.041f,lip);
    for(float x:{-.213f,.137f})
        w.box(box.at(x,.084f),right,.048f,.155f,box.level-.041f,.164f,dark);
    box.panel(.242f,.09f,.037f,.074f,.191f,1.25f,dark);
    w.select(edge,2);
    box.plate(-.038f,.182f,.163f,.415f,.88f,{0x686c70,Steel});
    box.plate(-.038f,.191f,.183f,.383f,.84f,casework);
    box.panel(.102f,.2f,.56f,.026f,.029f,.106f,dark);
    for(int j=0;j<3;++j)box.panel(-.249f,.186f,.24f+.333f*j,.022f,.021f,.081f,lip);
    pipe(w,{box.pt(.117f,.141f,.15f),box.pt(.117f,.141f,.08f),
            box.pt(.152f,.141f,.054f),box.pt(.234f,.141f,.054f)},.019f,dark,6);

    // Two groups high on the left. The long low grilles opposite
    // and the small illuminated panels on both sides belong to A.
    Wall side{w,e.at(face,mobility::mallramp::half+.039f),n,ceiling};
    w.select(edge,1);
    for(float x:{1.18f,3.15f}){
        side.panel(x,.036f,-1.644f,1.472f,.084f,1.273f,lip);
        side.plate(x,.091f,-1.61f,1.393f,1.204f,{0x393f44,Grate});
        for(float h:{-1.645f,-.41f})
            side.panel(x,.105f,h,1.493f,.064f,.039f,casework);
        w.select(edge,2);
        for(int i=0;i<15;++i){
            float h=-1.556f+.076f*i;
            w.quad(side.pt(x-.695f,.134f,h),side.pt(x+.695f,.134f,h),
                   side.pt(x+.695f,.098f,h+.036f),side.pt(x-.695f,.098f,h+.036f),casework);
        }
        for(float dx:{-.707f,-.237f,.237f,.707f})
            side.panel(x+dx,.124f,-1.601f,.03f,.044f,1.187f,lip);
        w.select(edge,1);
    }
}
}
#endif
