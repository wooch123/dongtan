#pragma once
#include "services.hpp"
#include "storefront.hpp"

namespace village::places::city {
// Keep the two entrance leaves and the directory on their existing axes.
// Only the fixed panels to either side of each door change.
inline void darkWindows(const services::Wall& s,const Front& f){
    auto& w=s.w;
    const Paint frame(0x8d8075,Steel),black(0x151820,Steel);
    for(float side:{-1.f,1.f}){
        float l=side<0?f.left:f.jamb(1),r=side<0?f.jamb(-1):f.right;
        float width=r-l,x=(l+r)*.5f;
        w.select(s.base);
        s.plate(x,.165f,0,width,3.11f,{0x263140,Glass});
        s.panel(x,.114f,-.064f,width,.21f,.195f,frame);
        s.panel(x,.176f,1.954f,width,.074f,.301f,black);
        s.panel(x,.19f,2.88f,width,.038f,.094f,black);
        w.select(s.base,1);
        s.plate(x,.224f,2.19f,width-.11f,.022f,{0xb39967,Steel});
        s.panel(x,.173f,.34f,width,.072f,.032f,frame);
        int n=side<0?3:1;
        float pitch=width/n;
        for(int i=0;i<n;i++){
            float a=l+(i+.5f)*pitch;
            s.plate(a,.186f,2.759f,pitch-.21f,.031f,{0x4e6bda,Plain});
            if(i)s.panel(l+i*pitch,.189f,.13f,.049f,.077f,2.91f,frame);
        }
    }
    // The smoked film leaves a sight strip between the pulls and the
    // transom. Keep it off the centre stile and the two horizontal rails.
    w.select(s.base);
    s.plate(f.centre,.098f,2.675f,f.width-.08f,.36f,{0x293042,Glass});
    s.plate(f.centre,.112f,2.759f,f.width-.25f,.031f,{0x4e6bda,Plain});
    for(float side:{-1.f,1.f}){
        float x=f.centre+side*f.width*.25f;
        s.plate(x,.055f,.13f,f.width*.5f-.08f,.33f,black);
        s.plate(x,.055f,.46f,f.width*.5f-.08f,.649f,{0x242538,Glass});
        s.plate(x,.055f,1.24f,f.width*.5f-.08f,.62f,{0x292738,Glass});
        s.plate(x,.055f,2.01f,f.width*.5f-.08f,.383f,{0x293042,Glass});
    }
    w.select(s.base);
}

// The existing door occupies the middle of this bay. The crate backing
// and the hatch therefore stop at opposite jambs, never over the opening.
inline void serviceWall(const services::Wall& s,const Front& f){
    using namespace services;
    auto& w=s.w;
    const Paint ivory(0xf3f1eb,Plain),edge(0x47312b,Steel),rail(0x605049,Steel);
    for(float side:{-1.f,1.f}){
        float l=side<0?f.left:f.jamb(1),r=side<0?f.jamb(-1):f.right;
        float width=r-l,x=(l+r)*.5f;
        w.select(s.base);
        s.panel(x,.095f,-.093f,width,.129f,3.19f,ivory);
        s.plate(x,.169f,-.05f,width,.175f,{0xc1bcb4,Plain});
        w.select(s.base,2);
        for(int i=0;i<9;i++){
            float h=.022f+.034f*(i*5%4);
            s.plate(l+width*(i+.5f)/9,.171f,.122f,width*(.036f+.01f*(i%3)),h,
                    {i%2?0xd6d1c8u:0xe4dfd9u,Plain});
        }
    }
    w.select(s.base);
    const float hatch=(f.jamb(1)+f.right)*.5f;
    s.panel(hatch,.18f,1.042f,1.39f,.079f,.89f,edge);
    s.plate(hatch,.23f,1.101f,1.284f,.77f,{0x493633,Glass});
    s.panel(hatch,.223f,1.001f,1.48f,.131f,.057f,rail);
    w.select(s.base,1);
    for(float side:{-1.f,1.f})
        s.panel(hatch+side*.217f,.237f,1.09f,.044f,.044f,.807f,edge);
    s.panel(hatch,.233f,1.452f,1.325f,.037f,.04f,edge);
    s.plate(hatch,.263f,1.845f,1.28f,.012f,{0x9d8271,Steel});
    // Short inspection cover on the left. A owns the plank deck and stacks.
    const float cap=f.left+.495f;
    s.plate(cap,.17f,.208f,.801f,1.85f,{0x948f8a,Steel});
    s.plate(cap,.18f,.22f,.774f,1.825f,{0xebe9e2,Plain});
    s.panel(cap+.345f,.196f,.923f,.033f,.04f,.128f,rail);
    // Number 7 on the narrow stone edge, clear of all directory tiles.
    float pier=f.left-1.681f;
    s.panel(pier,.135f,-.05f,.26f,.237f,3.143f,{0x795956,Granite});
    s.panel(pier,.27f,1.643f,.244f,.05f,.18f,{0xd4cebb,Steel});
    s.plate(pier,.304f,1.655f,.223f,.156f,{0x224c90,Plain});
    w.select(s.base,2);
    const Paint enamel(0xe6e2cf,Plain);
    s.plate(pier,.311f,1.756f,.072f,.018f,enamel);
    w.quad(s.pt(pier-.026f,.311f,1.683f),s.pt(pier-.006f,.311f,1.683f),
           s.pt(pier+.036f,.311f,1.756f),s.pt(pier+.016f,.311f,1.756f),enamel);
    s.panel(pier,.268f,1.229f,.164f,.052f,.223f,{0x77736c,Steel});
    s.plate(pier,.301f,1.31f,.112f,.109f,{0x34363b,Glass});
    disc(s,pier,.303f,1.265f,.019f,enamel,8);
    s.plate(pier,.262f,1.063f,.151f,.067f,enamel);
    w.pole(s.pt(pier,.246f,.887f),s.pt(pier,.293f,.887f),.079f,rail,12);
    for(float side:{-1.f,1.f}){
        float x=pier+side*.038f;
        disc(s,x,.301f,.874f,.036f,{0xa1a19c,Steel},10);
        disc(s,x,.311f,.874f,.023f,{side<0?0x302f30u:0x8f4940u,Steel},10);
    }
    w.select(s.base);
}
}
