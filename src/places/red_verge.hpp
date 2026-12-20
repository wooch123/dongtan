#pragma once
#if __has_include("../mobility/west_apron.hpp")
#include "../mobility/west_apron.hpp"
#include "red_corner.hpp"
#include "station_west.hpp"

namespace village::places::redcorner {
using mobility::northshops::WestApron;
inline constexpr float boxAlong=-5.46f,boxSetback=6.046f;
inline constexpr float trunks[]={-9.055f,-16.836f};

inline void controlBox(const Wall& s){
    auto& w=s.w;
    constexpr Paint aged(0x9c9b91,Steel),door(0xaeaea3,Steel),rim(0xbfbeb4,Metal);
    w.select(s.base);
    w.box(s.base,s.along,1.557f,.872f,s.level-.155f,.321f,{0x877e71,Granite});
    w.box(s.base,s.along,1.498f,.797f,s.level+.161f,1.157f,aged);
    w.box(s.base,s.along,1.551f,.852f,s.level+1.318f,.076f,rim);
    w.select(s.base,1);
    for(float sign:{-1.f,1.f}){
        float x=.361f*sign;
        s.panel(x,.409f,.221f,.705f,.049f,1.066f,door);
        s.panel(sign*.051f,.457f,.881f,.033f,.052f,.102f,dark);
        for(float h:{.394f,1.102f})s.panel(.728f*sign,.427f,h,.031f,.029f,.081f,aged);
        Wall side{w,s.at(.75f*sign,0),s.along.left()*sign,s.level};
        for(float a:{-.168f,.168f}){
            side.panel(a,.009f,.521f,.262f,.013f,.692f,{0x63655e,Steel});
            w.select(s.base,2);
            for(int i=0;i<12;++i){
                float y=.541f+.055f*i;
                w.quad(side.pt(a-.132f,.042f,y),side.pt(a+.132f,.042f,y),
                       side.pt(a+.132f,.017f,y+.043f),side.pt(a-.132f,.017f,y+.043f),aged);
            }
            w.select(s.base,1);
        }
    }
    s.plate(.507f,.45f,1.162f,.284f,.097f,{0x3c5775,Panels});
    for(int i=0;i<11;++i)
        s.plate(-.661f+.132f*i,.441f,.034f,.121f,.038f+.013f*(i%5),dust);
}

// Stay in the strip behind the shared walk. Leave the crossing, both
// kerb returns and the gap facing the centre of the red glazing open.
inline void verge(World& w,const WestApron& r){
    V u=r.edge.u;
    V p=r.at(boxAlong,boxSetback);
    controlBox({w,p,u,w.ground(p)});
    w.solid(p,u,1.56f,.88f);
    int id=0;
    for(float t:trunks){
        V root=r.at(t,6.018f),a=dir(.932f+id*2.17f);
        Pose m;
        m.x={a*7.74f,0};m.y={0,8.01f+.489f*id,0};m.z={a.left()*7.272f,0};
        m.p={root,w.ground(root)-.027f};m.shade=.948f;m.tint=.977f;
        w.grove.push_back({m,id*2});
        w.block(root,root,.198f);
        ++id;
    }
    struct Bed {float a,b,h; int count;};
    const Bed shrubs[]={{-4.313f,-4.19f,.756f,3},{-6.607f,-6.573f,.736f,3},
                        {-9.712f,-8.66f,.552f,5},{-17.714f,-16.071f,.618f,7}};
    for(auto [a,b,height,n]:shrubs){
        w.block(r.at(a,6.025f),r.at(b,6.025f),.242f);
        for(int i=0;i<n;++i){
            float t=a+(b-a)*i/(n-1);
            V root=r.at(t,6.025f+.039f*sinf(i*2.34f));
            w.select(root,1);
            P foot(root,w.ground(root)-.016f);
            station::sprayFan(w,foot,height,.324f,21,i+id++,false);
            if(n==3)station::sprayFan(w,foot+P{0,.317f,0},height*.57f,.319f,19,i+23,false);
        }
    }
}

inline void street(World& w){
    if(!w.localBuildings||!matches(w,w.find(124)))return;
    const mobility::northshops::Lane lane(w);
    const mobility::northshops::TaxiRank rank(lane);
    verge(w,WestApron(rank));
}
}
#endif
