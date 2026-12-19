#pragma once
#include "../world.hpp"

namespace village::mobility {
// Common blue parking meter with a striped steel guard. The caller
// supplies the curb tangent and the side facing the parked vehicles.
inline void parkingMeter(World& w,V p,V u,V v){
    if(!w.clear(p,.61f)||w.pixel(p).asphalt>127)return;
    w.select(p,1);
    float h=w.ground(p);
    Paint blue(0x24539b,Metal),trim(0xb7babb,Steel),dark(0x191d24,Steel);
    auto block=[&](float t,float depth,float b,float width,float top,Paint mat){
        w.box(p+v*t,u,width,depth,h+b,top,mat);
    };
    block(0,.41f,.009f,.45f,.10f,trim);
    block(0,.24f,.10f,.27f,1.16f,blue);
    block(0,.291f,.78f,.34f,.57f,blue);
    block(.149f,.023f,.806f,.25f,.458f,trim);
    block(.163f,.014f,1.056f,.193f,.124f,dark);
    block(.162f,.021f,.932f,.111f,.026f,dark);
    block(.03f,.35f,1.331f,.385f,.036f,blue);
    block(-.126f,.021f,.164f,.168f,.792f,trim);
    for(float sign:{-1.f,1.f}){
        V q=p+u*(.285f*sign);
        w.pole({q,h},{q,h+.625f},.039f,dark,7);
        for(float y:{.20f,.42f})w.pole({q,h+y},{q,h+y+.13f},.041f,{0xf6bd36,Metal},7);
        w.pole({q,h+.619f},{q-u*(sign*.27f),h+.619f},.042f,dark,7);
    }
    w.block(p-u*.277f,p+u*.277f,.16f);
}
}
