#pragma once
#include "services.hpp"
#include <tuple>

namespace village::places {

inline float samhyunMullion(float bay,float left){
    return (-bay*.5f+.36f+left-.94f)*.5f;
}

// The menus and seasonal banners are omitted. Only the narrow eave,
// opaque upper infill and dark fixed lights frame the registered shop.
inline void samhyunFrame(const services::Wall& s,float bay,float left,float right){
    const Paint black(0x241f20,Steel),edge(0x4c3430,Metal);
    auto& w=s.w;
    w.select(s.base);
    for(auto [lo,hi]:{std::pair{-.5f*bay+.29f,left},std::pair{right,.5f*bay-.12f}}){
        const float x=(lo+hi)*.5f,width=hi-lo;
        s.plate(x,.165f,0,width,3.08f,{0x403a38,Glass});
        s.panel(x,.176f,-.125f,width,.082f,.289f,black);
        s.panel(x,.182f,2.137f,width,.089f,.862f,black);
        s.plate(x,.238f,2.208f,width-.148f,.692f,lo<left?Paint(0xbca990,Panels):edge);
        for(float t:{lo+.069f,hi-.069f})s.panel(t,.19f,.142f,.057f,.089f,2.88f,black);
    }
    // Split the pane on the far side of the curved pier.
    float bar=samhyunMullion(bay,left);
    s.panel(bar,.19f,.139f,.051f,.092f,1.997f,black);
    s.panel(0,.419f,3.123f,bay-.29f,.234f,.070f,edge);
    w.select(s.base,1);
    s.plate(0,.546f,3.141f,bay-.32f,.018f,{0x906b55,Steel});
}

// The fixed lights are hardware, not extra light sources. The old tenant
// in the winter view is not a second sign on this facade.
inline void samhyunShop(const services::Wall& s,float bay,float leafLeft,float leafRight){
    auto& w=s.w;
    auto* prev=w.active;
    const Paint cream(0xd5d3c8,Steel),aluminium(0x9f9e97,Steel),dark(0x3a3231,Metal);
    w.select(s.base,1);
    const float pitch=(bay-1.12f)/7;
    for(int i=0;i<8;++i){
        float x=(i-3.5f)*pitch;
        w.pole(s.pt(x,.288f,4.45f),s.pt(x,.663f,4.61f),.022f,aluminium,6);
        w.box(s.at(x,.675f),s.along,.282f,.133f,s.level+4.57f,.082f,cream);
    }
    // Red safety bands belong on fixed panes only. Leave the column
    // beside the leaf exposed, without seasonal decals or menu boards.
    float a0=-.5f*bay+.398f,a1=leafLeft-.94f,split=samhyunMullion(bay,leafLeft);
    for(auto [l,r]:{std::pair{a0,split-.028f},std::pair{split+.028f,a1},
                    std::pair{leafRight+.103f,.5f*bay-.223f}})
        s.plate(.5f*(l+r),.183f,.732f,r-l,.122f,{0x8c2529,Panels});
    float drum=leafLeft-.48f;
    for(int i=0;i<10;++i){
        float a=(i-5)*pi/10,b=(i-4)*pi/10;
        auto curve=[&](float t,float r,float h){
            return s.pt(drum+sinf(t)*r,.158f+r*cosf(t),h);
        };
        for(auto [h,top,r]:{std::tuple{.03f,.145f,.424f},std::tuple{.145f,3.12f,.398f}}){
            w.quad(curve(a,r,h),curve(b,r,h),curve(b,r,top),curve(a,r,top),
                   h<.1f?Paint(0x454448,Steel):Paint(0x252427,Panels));
        }
        w.quad(curve(a,.398f,.145f),curve(a,.424f,.145f),
               curve(b,.424f,.145f),curve(b,.398f,.145f),aluminium);
    }
    w.select(s.base,2);
    s.panel(0,.28f,3.06f,bay-.46f,.076f,.05f,dark);
    for(int i=0;i<6;++i){
        float x=(i-2.5f)*(bay-.98f)/6;
        P pivot=s.pt(x,.378f,2.99f),lens=s.pt(x,.467f,2.874f);
        w.pole(s.pt(x,.282f,3.104f),pivot,.021f,aluminium,6);
        w.pole(pivot,lens,.061f,cream,8);
        w.pole(lens,s.pt(x,.476f,2.862f),.065f,dark,8);
        w.pole(s.pt(x,.476f,2.862f),s.pt(x,.481f,2.855f),.06f,cream,8,.08f);
    }
    w.active=prev;
}

// The upright sign is already part of the garage. The dark dome hangs
// from a separate arm, in front of the pipe along the left edge.
inline void geumjeongFittings(const services::Wall& s,float half){
    using namespace services;
    auto& w=s.w;
    const Paint zinc(0x84888b,Steel),dark(0x2b2c30,Metal),ivory(0xd6d4cb,Steel);
    float x=-half-1.08f;
    w.select(s.base,1);
    pipe(w,{s.pt(x,.30f,.06f),s.pt(x,.30f,3.96f),s.pt(x,.27f,4.02f),
            s.pt(x,.197f,4.06f)},.061f,zinc);
    for(float h:{.34f,1.86f,3.24f,3.86f})
        s.panel(x,.289f,h,.17f,.174f,.053f,{0x696360,Metal});
    s.panel(x,.367f,2.45f,.236f,.18f,.338f,zinc);
    s.plate(x,.465f,2.47f,.19f,.30f,{0x66686a,Steel});
    float cap=x+.546f;
    pipe(w,{s.pt(x,.318f,3.246f),s.pt(x,.526f,3.323f),
            s.pt(x+.089f,.567f,3.394f),s.pt(cap,.567f,3.46f)},.032f,dark,6);
    w.pole(s.pt(cap,.567f,3.406f),s.pt(cap,.567f,3.635f),.045f,zinc,8);
    w.pole(s.pt(cap,.567f,3.347f),s.pt(cap,.567f,3.449f),.118f,dark,10);
    w.pole(s.pt(cap,.567f,3.347f),s.pt(cap,.567f,3.29f),.118f,dark,10,.15f);
    w.pole(s.pt(cap,.567f,3.445f),s.pt(cap,.567f,3.565f),.134f,ivory,10,.66f);
    w.select(s.base,2);
    w.pole(s.pt(cap,.567f,3.565f),s.pt(cap,.567f,3.59f),.08844f,ivory,10,.50f);
    // A light-coloured line turns twice just below the upper windows.
    pipe(w,{s.pt(x+.37f,.26f,4.50f),s.pt(x+.37f,.26f,4.206f),
            s.pt(x+.42f,.26f,4.158f),s.pt(half+.326f,.26f,4.158f),
            s.pt(half+.39f,.26f,4.085f),s.pt(half+.39f,.26f,3.52f)},.019f,ivory,6);
    for(int i=0;i<6;++i)s.panel(x+.61f+i*.907f,.244f,4.12f,.034f,.095f,.079f,zinc);
}

// The grid and the recessed rows are only visible on the underside
// of the hospital entrance. They end before the back of the reveal.
inline void kmFittings(const services::Wall& s,float half,float head){
    auto& w=s.w;
    const Paint rim(0x9b9285,Steel),silver(0xb3afaa,Steel),dark(0x373538,Steel);
    w.select(s.base,1);
    auto lid=[&](float x,float z,float h,float width,float depth,Paint m){
        float r=width*.5f,t=depth*.5f;
        w.quad(s.pt(x-r,z+t,h),s.pt(x+r,z+t,h),s.pt(x+r,z-t,h),s.pt(x-r,z-t,h),m);
    };
    for(float x:{-half*.61f,half*.61f})for(int i=0;i<4;++i){
        float z=-.253f-.888f*i;
        s.panel(x,z,head-.059f,.656f,.281f,.064f,dark);
        lid(x,z,head-.069f,.572f,.224f,{0xb9c5bf,Steel});
    }
    s.panel(0,.223f,head-.064f,2*half,.052f,.072f,rim);
    w.select(s.base,2);
    // Keep the grille behind the metal lip. Separate the two layers
    // in depth even where a transverse web passes under a long web.
    for(int i=-16;i<=16;++i){
        float x=i*half/17;
        if(fabsf(fabsf(x)-half*.61f)>.346f)
            lid(x,-1.57f,head-.016f,.021f,3.51f,rim);
    }
    for(int i=0;i<16;++i)lid(0,.152f-i*.224f,head-.027f,half*2-.034f,.023f,silver);
    // A small red indicator beside the jamb. Neither the parking arm
    // nor the striped guards are free-standing props on the footway.
    float x=half+.067f;
    s.panel(x,.248f,1.254f,.092f,.081f,.186f,dark);
    s.plate(x,.298f,1.288f,.065f,.115f,{0xb1493c,Panels});
    // Striped face on the existing right jamb. No post in the driveway.
    s.panel(half+.096f,.239f,.056f,.154f,.06f,1.111f,{0x211f23,Metal});
    for(int i=0;i<8;++i){
        float h=.076f+.127f*i;
        w.quad(s.pt(half+.025f,.279f,h),s.pt(half+.167f,.279f,h+.093f),
               s.pt(half+.167f,.279f,h+.147f),s.pt(half+.025f,.279f,h+.054f),
               {0xddd8c5,Plain});
    }
}

inline void jisHardware(World& w,V p,V u,int id,float half,float head){
    auto* prev=w.active;
    services::Wall s{w,p,u,w.ground(p)};
    if(id==77)geumjeongFittings(s,half);
    if(id==79)kmFittings(s,half,head-s.level);
    if(id==72){
        w.select(p,2);
        float x=half+.26f;
        s.panel(x,.256f,1.094f,.136f,.086f,.572f,{0x978f83,Steel});
        s.plate(x,.308f,1.133f,.09f,.509f,{0x343334,Metal});
        for(int i=0;i<4;++i)
            s.plate(x,.318f,1.194f+.107f*i,.055f,.032f,{0xc1bcb1,Steel});
        services::disc(s,x,.322f,1.716f,.068f,{0x8f3533,Panels},10);
    }
    w.active=prev;
}
}
