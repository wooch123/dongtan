#pragma once
#include "services.hpp"

namespace village::places::services {
struct BinFinish {
    Paint body,shadow,lip,lid,top;
};
inline void wheelBin(const Wall& s,const BinFinish& finish,float shorten=0){
    auto& w=s.w;
    constexpr Paint rubber(0x25252a,Plain);
    const auto& [body,shadow,lip,lid,topCoat]=finish;
    w.select(s.base,1);
    auto corner=[&](int i,bool top){
        return s.pt((i==0||i==3?-1:1)*(top?.267f:.202f),
                    (i<2?1:-1)*(top?.26f:.197f),top?.91f-shorten:.124f);
    };
    for(int i=0;i<4;++i){
        int j=(i+1)%4;
        w.quad(corner(i,false),corner(j,false),corner(j,true),corner(i,true),i%2?shadow:body);
    }
    auto box=[&](float h,float span,float depth,float height,Paint m){
        w.box(s.base,s.along,span,depth,s.level+h-shorten,height,m);
    };
    box(.896f,.576f,.579f,.067f,lip);
    box(.963f,.551f,.56f,.052f,lid);
    box(1.015f,.477f,.486f,.026f,topCoat);
    for(float sign:{-1.f,1.f}){
        V wheel=s.at(sign*.229f,.141f);
        float h=w.ground(wheel)+.128f;
        V axis=s.along*sign;
        w.pole({wheel-axis*.034f,h},{wheel+axis*.034f,h},.108f,rubber,10);
        Wall hub{w,wheel,axis.left(),h};
        services::disc(hub,0,.034f,0,.108f,rubber,10);
        services::disc(hub,0,.036f,0,.044f,lip,8);
    }
    w.select(s.base,2);
    const Wall edge{w,s.base,s.along,s.level-shorten};
    edge.panel(0,.294f,.933f,.447f,.03f,.048f,shadow);
    for(float side:{-1.f,1.f}){
        edge.panel(.172f*side,.286f,.94f,.049f,.069f,.064f,lid);
        edge.plate(.17f*side,.325f,.941f,.019f,.009f,lip);
    }
    // A worn sticker, without the small address or any identifying text.
    w.quad(edge.pt(-.141f,.242f,.651f),edge.pt(.103f,.242f,.651f),
           edge.pt(.103f,.256f,.815f),edge.pt(-.141f,.256f,.815f),{0xb9bab8,Panels});
}
}
