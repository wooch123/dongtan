#pragma once
#include "services.hpp"

namespace village::places {

// Seen in the gap from the west, well above the striped retaining wall.
// Only the dark backs and side grilles of the tall cases are visible.
inline void suseongPlant(World& w,V q,V u,float bay,float y){
    using namespace services;
    Wall s{w,q,u,y};
    const Paint silver(0x949794,Steel),shadow(0x25292c,Steel);
    constexpr float deck=2.87f;
    float end=bay*.5f-.38f;
    w.select(q,1);
    s.panel(-.07f,.315f,deck-.22f,bay-.62f,.58f,.22f,{0x958b80,Granite});
    s.panel(-.07f,.59f,deck-.30f,bay-.62f,.104f,.60f,{0xb4a898,Granite});
    s.panel(-.07f,.59f,deck+.30f,bay-.58f,.143f,.049f,{0xd1c5ac,Granite});
    for(float x:{-.73f,.39f})
        cooler(s,x,.098f,deck,.968f,1.51f,0,true);
    // Round outlet next to the cases, oriented towards the street.
    Wall mouth{w,s.at(1.39f,.304f),u.left(),y};
    pipe(w,{s.pt(.94f,.304f,3.04f),s.pt(1.07f,.304f,3.04f),s.pt(1.155f,.304f,3.10f),
            s.pt(1.181f,.304f,3.246f),s.pt(1.243f,.304f,3.343f),s.pt(1.39f,.304f,3.36f)},
         .145f,silver,12);
    w.pole(mouth.pt(0,-.063f,3.36f),mouth.pt(0,.019f,3.36f),.164f,silver,14);
    disc(mouth,0,.022f,3.36f,.141f,shadow,14);
    // The upper bend is separate. Stop at the visible return.
    pipe(w,{s.pt(end,.026f,4.04f),s.pt(end,.157f,4.04f),s.pt(end-.073f,.21f,4.04f),
            s.pt(end-.76f,.21f,4.04f),
            s.pt(end-.865f,.21f,4.09f),s.pt(end-.929f,.21f,4.215f),
            s.pt(end-.929f,.21f,6.17f),s.pt(end-.929f,.171f,6.256f),
            s.pt(end-.929f,.023f,6.29f)},.119f,silver,10);
    w.select(q,2);
    for(float x:{-.73f,.39f}){
        for(int j=1;j<12;++j)if(j!=6)
            s.plate(x,.504f,deck+.115f+.119f*j,.85f,.016f,{0x858986,Steel});
        s.plate(x,.513f,deck+.125f,.041f,1.42f,{0xd7d5cb,Steel});
        Wall endCap{w,s.at(x+.504f,.287f),u.left(),y};
        for(int j:{-1,1})endCap.plate(j*.054f,.004f,deck+.144f,.014f,1.39f,silver);
    }
    for(float h:{4.63f,5.67f}){
        w.pole(s.pt(end-.929f,.21f,h),s.pt(end-.929f,.21f,h+.05f),.132f,shadow,10);
        s.panel(end-.929f,.068f,h,.086f,.091f,.05f,shadow);
    }
    w.select(q);
}

// Two runs of slim steel balusters with a gap. Fit the small unlabelled
// enclosure to the top of the existing divider, inside the coping edges.
inline void suseongDivider(World& w,V start,V axis,float top){
    using namespace services;
    Wall s{w,start,axis,top};
    const Paint zinc(0x9a9d96,Steel),metal(0x656866,Steel);
    w.select(start,1);
    w.box(s.at(.524f,0),axis,.858f,.355f,top,.845f,metal);
    w.box(s.at(.524f,0),axis,.901f,.388f,top+.845f,.042f,zinc);
    for(float a:{1.03f,3.18f}){
        float b=a+1.61f;
        for(float x:{a,b}){
            w.pole(s.pt(x,.112f,.0f),s.pt(x,.112f,.956f),.037f,zinc,8);
            w.box(s.at(x,.112f),axis,.128f,.127f,top,.038f,metal);
        }
        for(float h:{.135f,.761f,.91f})
            w.pole(s.pt(a,.112f,h),s.pt(b,.112f,h),h>.85f?.028f:.017f,zinc,6);
        w.select(start,2);
        for(int i=1;i<12;++i){
            float x=a+(b-a)*i/12;
            w.pole(s.pt(x,.112f,.135f),s.pt(x,.112f,.761f),.014f,metal,4);
        }
        w.select(start,1);
    }
    w.select(start,2);
    s.plate(.524f,.187f,.042f,.776f,.742f,{0x858687,Steel});
    s.panel(.29f,.189f,.38f,.041f,.020f,.146f,metal);
    Wall front{w,s.at(.086f,0),-axis.left(),top};
    for(int i=0;i<6;i++)front.plate(0,0,.48f+i*.039f,.255f,.016f,{0x414341,Steel});
    w.select(start);
}

// Small hoods above the board. They do not light the wall or alter the
// observed height-limit lettering. The sign has two sloped shoulders.
inline void suseongHoods(World& w,V p,V u,float head){
    using namespace services;
    Wall s{w,p,u,head};
    w.select(p,2);
    for(float x:{-2.68f,-.94f,.94f,2.68f}){
        float h=2.45f-max(0.f,fabsf(x)-1.32f)*.125f;
        w.pole(s.pt(x,.29f,h-.036f),s.pt(x,.29f,h+.126f),.016f,{0x565b5d,Steel},6);
        w.pole(s.pt(x,.29f,h+.122f),s.pt(x,.604f,h+.086f),.016f,{0x565b5d,Steel},6);
        w.box(s.at(x,.652f),u,.274f,.158f,head+h+.037f,.073f,{0xc4c5bd,Steel});
        w.box(s.at(x,.652f),u,.231f,.135f,head+h+.017f,.021f,{0x747e7c,Steel});
    }
    w.select(p);
}

inline void suseongRoller(World& w,V q,V u,float width,float y){
    using namespace services;
    Wall s{w,q,u,y};
    const Paint zinc(0xadaea5,Steel),tube(0xc5c2b7,Metal);
    float x=width*.5f-.29f;
    w.select(q,1);
    w.pole(s.pt(-x,1.43f,2.816f),s.pt(x,1.43f,2.816f),.022f,zinc,8);
    w.select(q,2);
    for(float t:{-x,x}){
        s.panel(t,.349f,3.32f,.06f,.05f,.21f,zinc);
        s.panel(t,1.433f,2.792f,.049f,.064f,.214f,zinc);
    }
    // The light run turns down the dark pier next to the shop.
    pipe(w,{s.pt(x,.343f,3.555f),s.pt(.28f,.36f,3.506f),
            s.pt(-x-.055f,.356f,3.57f),s.pt(-x-.13f,.329f,3.515f),
            s.pt(-x-.145f,.23f,3.41f),s.pt(-x-.145f,.225f,1.008f),
            s.pt(-x-.107f,.179f,.96f)},.016f,tube,6);
    w.select(q);
}
}
