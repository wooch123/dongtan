#pragma once
#include "services.hpp"

namespace village::places {

// The reddish finish can be seen in summer and winter. Neither the
// maintenance labels nor the function of either line are inferred.
inline void iPlazaPipes(World& w,V corner,V along,float y){
    using namespace services;
    Wall s{w,corner,along,y};
    const Paint red(0x914c4b,Metal),dark(0x4a4037,Steel),join(0x573d36,Steel),
                zinc(0xb4afa0,Steel);
    w.select(corner,1);
    // A narrow dark return just behind the pipes covers the corner
    // of a generic display. Stop well short of the actual glass leaf.
    s.panel(.541f,.176f,-.18f,.812f,.059f,3.42f,{0x503731,Panels});
    pipe(w,{s.pt(.629f,.281f,-.146f),s.pt(.629f,.281f,3.061f),
            s.pt(.649f,.281f,3.155f),s.pt(.719f,.281f,3.222f),
            s.pt(.825f,.281f,3.241f),s.pt(3.34f,.281f,3.241f),
            s.pt(3.43f,.231f,3.241f),s.pt(3.46f,.071f,3.241f)},.063f,red,10);
    // At the lower end a second, pale branch bends back towards the corner.
    pipe(w,{s.pt(.629f,.281f,1.023f),s.pt(.502f,.281f,1.023f),
            s.pt(.212f,.281f,1.023f),s.pt(.126f,.281f,.984f),
            s.pt(.079f,.281f,.889f),s.pt(.079f,.281f,-.146f)},.061f,zinc,10);
    pipe(w,{s.pt(.343f,.263f,1.784f),s.pt(.343f,.263f,6.47f),
            s.pt(.343f,.216f,6.537f),s.pt(.343f,.049f,6.587f)},.048f,dark,8);
    pipe(w,{s.pt(.343f,.263f,1.842f),s.pt(.343f,.263f,1.74f),
            s.pt(.197f,.277f,1.604f),s.pt(.197f,.278f,1.339f),
            s.pt(.116f,.278f,1.264f),s.pt(.016f,.278f,1.247f),
            s.pt(.016f,.239f,1.207f)},.038f,zinc,8);
    w.select(corner,2);
    for(float h:{.67f,1.175f,1.29f,1.64f,1.97f,2.58f}){
        w.pole(s.pt(.629f,.281f,h),s.pt(.629f,.281f,h+.059f),.079f,join,10);
        s.panel(.629f,.218f,h+.014f,.116f,.072f,.034f,dark);
    }
    for(float h:{1.779f,2.33f,3.06f,4.51f,6.01f}){
        w.pole(s.pt(.343f,.263f,h),s.pt(.343f,.263f,h+.041f),.056f,join,8);
        s.panel(.343f,.129f,h,.072f,.202f,.039f,dark);
    }
    for(float x:{.918f,2.24f,3.251f}){
        w.pole(s.pt(x,.281f,3.241f),s.pt(x+.059f,.281f,3.241f),.071f,join,10);
        s.panel(x+.028f,.163f,3.188f,.058f,.151f,.096f,dark);
    }
    w.select(corner);
}

inline void plazaJambHardware(World& w,V face,V u,float y,float half,bool rose){
    using namespace services;
    Wall s{w,face,u,y};
    const Paint steel(0x7a7b79,Steel),pale(0xc4c0b3,Steel),dark(0x2d3033,Metal);
    w.select(face,2);
    if(rose){
        // Capped silver outlet on the pink jamb. Keep the return
        // beyond the black and yellow corner guard.
        float x=half+.525f;
        for(float side:{-1.f,1.f}){
            float a=x+side*.066f;
            w.pole(s.pt(a,-.006f,.586f),s.pt(a,.079f,.586f),.068f,{0x772f2a,Steel},10);
            w.pole(s.pt(a,.074f,.586f),s.pt(a,.142f,.586f),.047f,pale,10);
            disc(s,a,.143f,.586f,.047f,steel,10);
        }
        s.panel(x,.013f,1.362f,.272f,.028f,.15f,{0xcac2b1,Metal});
    }else{
        float x=-half-.351f;
        // Conduit is on the pier. Poles and parking controls belong to A.
        s.panel(x,.048f,2.641f,.216f,.091f,.129f,{0x818883,Steel});
        s.panel(x,.096f,2.664f,.146f,.017f,.084f,{0x5d6361,Glass});
        pipe(w,{s.pt(x-.072f,.042f,2.655f),s.pt(x-.172f,.048f,2.598f),
                s.pt(x-.172f,.048f,1.09f),s.pt(x-.14f,.052f,.865f),
                s.pt(x-.19f,.081f,.648f),s.pt(x-.16f,.131f,.559f),
                s.pt(x-.086f,.163f,.425f),s.pt(x-.083f,.154f,.306f),
                s.pt(x-.121f,.084f,.229f),s.pt(x-.127f,.005f,.192f)},.017f,pale,6);
        s.panel(x-.075f,.043f,2.394f,.115f,.074f,.125f,steel);
        w.pole(s.pt(x-.075f,.093f,2.46f),s.pt(x-.075f,.179f,2.449f),.047f,pale,8);
        disc(s,x-.075f,.185f,2.449f,.037f,dark,8);
    }
    w.select(face);
}

// Shop equipment is bounded by the existing white display cabinet.
// No boards, temporary covers, contents or names are added.
inline void fishCabinet(World& w,V cabinet,V u,float y){
    using namespace services;
    Wall s{w,cabinet,u,y};
    Paint frame(0xb2b2ad,Steel),slot(0x4c5255,Grate);
    w.select(cabinet,1);
    s.plate(.366f,.209f,.079f,.571f,.472f,slot);
    s.plate(-.318f,.209f,.079f,.644f,.472f,{0xc3c1bb,Panels});
    s.plate(.015f,.212f,.014f,.017f,.573f,frame);
    w.box(cabinet,u,1.432f,.416f,y+1.057f,.053f,{0xe6e2dd,Steel});
    w.select(cabinet,2);
    for(int j=0;j<9;j++)
        s.plate(.366f,.221f,.096f+.052f*j,.563f,.021f,frame);
    s.panel(-.318f,.227f,.441f,.157f,.017f,.025f,frame);
    w.select(cabinet,1);
    for(float x:{-.68f,0.f,.68f})s.panel(x,.201f,.666f,.024f,.025f,.344f,frame);
}
}
