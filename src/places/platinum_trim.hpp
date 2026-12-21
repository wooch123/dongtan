#pragma once
#include "services.hpp"
#include "../mobility/platinum.hpp"

namespace village::places {

// Match the four-corner datum used by the residential base. The
// garage floor below the ceiling is graded independently.
inline float platinumHead(const World& w,const Feature& f){
    float y=0;
    for(V p:f.pts)y+=w.ground(p);
    return y*.25f+5.91f;
}

inline void platinumSoffit(World& w,const mobility::platinum::Site& s,float h,float floor){
    namespace pt=mobility::platinum;
    const V origin=s.gate(),u=s.axis.u,v=u.left();
    auto point=[&](float x,float d,float y){return P{origin+u*x+v*d,y};};
    w.select(origin,1);

    // Two banks of shallow square panels. Break the rows at the six
    // existing light strips, keeping the bevels above the lamp faces.
    constexpr float rows[]={-.48f,-1.39f,-1.95f,-2.51f,-3.07f,-3.90f,-4.41f,-4.92f,-5.43f};
    constexpr unsigned shades[]={0xa69f93,0x8e897f,0x706e69};
    for(float d:rows)for(float side:{-1.f,1.f})for(int i=0;i<4;++i){
        float x=side*(1.89f+(i-1.5f)*.586f);
        auto corner=[&](int j,float r,float y){
            return point(x+(j==1||j==2?r:-r),d+(j<2?r:-r),y);
        };
        auto inset=[&](int j){return corner(j,.201f,h-.183f);};
        for(int j=0;j<4;++j){
            int k=(j+1)%4;
            w.quad(corner(j,.235f,h-.15f),corner(k,.235f,h-.15f),inset(k),inset(j),
                   {j==0?0xb6afa1u:0x4a4947u,Plain});
        }
        w.quad(inset(0),inset(1),inset(2),inset(3),
               {shades[d< -3.6f?2:d< -1.2f?1:0],Plain});
    }

    // A narrow stone course below the name. Its lower return closes
    // against the leading edge of the original ceiling slab.
    constexpr float edge=pt::half-.078f,span=edge*2,course=span/7;
    w.face(origin+v*.308f,-u,span,h-.332f,.272f,{0x393534,Plain});
    w.quad(point(-edge,.308f,h-.332f),point(edge,.308f,h-.332f),
           point(edge,.035f,h-.332f),point(-edge,.035f,h-.332f),{0x575655,Granite});
    w.face(origin+v*.035f,u,span,h-.332f,.182f,{0x494640,Granite});
    for(int j=0;j<7;++j){
        V p=origin+u*((j-3)*course)+v*.318f;
        w.face(p,-u,course-.018f,h-.287f,.216f,{j%2?0xaaa59eu:0xb4aea8u,Granite});
    }
    w.face(origin+v*.318f,-u,span,h-.311f,.014f,{0x958263,Metal});

    // Begin beyond the B42 notice. The narrow teal strip is a finish
    // on the right wall, with no luminous surface or implied doorway.
    const float rise=(h-floor-.30f)/8;
    for(float side:{-1.f,1.f}){
        services::Wall wall{w,s.gate(0,side*(pt::half-.077f)),-v*side,floor};
        constexpr float ends[]={1.62f,2.55f,3.48f,3.82f,4.65f,5.48f,6.31f};
        constexpr unsigned tint[]={0x797470,0x696664,0x595756,0x434348,0x33343a,0x222329};
        for(int i=0;i<6;++i){
            float x=side*(ends[i]+ends[i+1])*.5f;
            if(i==2&&side<0){
                wall.plate(x,.012f,.15f,.34f,8*rise,{0x1e252b,Plain});
                wall.plate(x,.022f,.32f,.196f,8*rise-.39f,{0x336568,Metal});
                wall.plate(x+.062f,.029f,.35f,.031f,8*rise-.45f,{0x6a9c98,Steel});
                continue;
            }
            for(int j=0;j<8;++j)
                wall.plate(x,.012f,.15f+j*rise,ends[i+1]-ends[i]-.012f,rise-.015f,
                           {tint[i],Granite});
        }
    }
}

// Looking into the north portal, positive side is on the viewer's left.
// Use the masonry axes at depth zero, not the splayed approach lane.
inline void platinumTrim(World& w){
    namespace pt=mobility::platinum;
    const Feature& f=w.find(70);
    if(f.pts.size()!=4)return;
    const pt::Site s(f);
    const V u=s.axis.u,v=u.left();
    const float base=w.ground(s.gate());
    platinumSoffit(w,s,platinumHead(w,f),base);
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
