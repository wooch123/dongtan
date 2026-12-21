#pragma once
#include "services.hpp"
#include "../mobility/platinum.hpp"

namespace village::places {

// Looking into the north portal, positive side is on the viewer's left.
// Use the masonry axes at depth zero, not the splayed approach lane.
inline void platinumTrim(World& w){
    namespace pt=mobility::platinum;
    const Feature& f=w.find(70);
    if(f.pts.size()!=4)return;
    const pt::Site s(f);
    const V u=s.axis.u,v=u.left();
    const float base=w.ground(s.gate());
    constexpr Paint seam{0x20242b,Plain},rim{0x686d74,Steel};
    constexpr Paint slabs[]={{0x434953,Granite},{0x404550,Granite},
                             {0x464b54,Granite},{0x3e444f,Granite}};
    w.select(s.gate(),1);
    for(float side:{-1.f,1.f}){
        const V pier=s.gate(0,side*(pt::half+.42f));
        const services::Wall front{w,pier,-u,base};
        const services::Wall reveal{w,pier,-v*side,base};
        // Front and short return meet at the arris. The interior wall
        // starts 4 cm ahead of the building line. Leave the two lights.
        for(int i=0;i<10;++i){
            const float h=.05f+i*.515f;
            const Paint stone=slabs[(i+(side>0?0:1))%4];
            front.plate(0,.444f,h,.852f,.503f,stone);
            reveal.plate(-side*.244f,.427f,h,.400f,.503f,stone);
            if(i==0)continue;
            front.plate(0,.444f,h-.012f,.852f,.012f,seam);
            reveal.plate(-side*.244f,.427f,h-.012f,.400f,.012f,seam);
        }
    }

    // Recessed blue and white notice on the west liner. Colour fields
    // only, separate from the freestanding board on the island.
    const services::Wall inside{w,s.gate(-.94f,-pt::half+.077f),v,base};
    inside.panel(0,.016f,1.107f,1.264f,.032f,.924f,{0x22304c,Metal});
    inside.plate(0,.039f,1.312f,1.214f,.585f,{0xc1c8cd,Plain});
    inside.plate(0,.043f,1.793f,1.214f,.032f,{0x7286a3,Plain});
    inside.plate(0,.043f,1.349f,1.214f,.018f,{0x8695a2,Plain});
    inside.plate(0,.043f,1.395f,.012f,.352f,{0x8b969e,Plain});
    const services::Wall outside{w,s.gate(0,-pt::half-.42f),-u,base};
    outside.panel(0,.455f,1.106f,.238f,.028f,.249f,rim);
    outside.plate(0,.476f,1.137f,.178f,.187f,{0x266283,Metal});
    outside.plate(0,.481f,1.281f,.136f,.019f,{0x91b3c7,Plain});

    // Small light-coloured fitting on the east return. The panorama
    // does not resolve its function or any printed legend.
    const services::Wall device{w,s.gate(0,pt::half),-v,base};
    device.panel(-.274f,.022f,2.247f,.144f,.036f,.206f,{0xaaaead,Steel});
    device.panel(-.274f,.095f,2.313f,.087f,.118f,.038f,rim);
    w.box(device.at(-.274f,.141f),v,.207f,.084f,base+2.284f,.114f,{0xe2e0d7,Metal});
    w.select(s.gate(),2);
    w.box(device.at(-.274f,.141f),v,.235f,.098f,base+2.398f,.021f,{0xc3c8cb,Steel});
    w.face(device.at(-.384f,.141f),-u,.059f,base+2.299f,.054f,{0x33383b,Plain});
}
}
