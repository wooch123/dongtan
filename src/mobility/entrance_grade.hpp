#pragma once
#include "../world.hpp"

namespace village::mobility {
// Refit both the terrain grid used by collision and the existing ground
// vertices before creating street furniture. Used for short, central
// approaches whose graded area is within 16 m of the supplied midpoint.
template<class Margin,class Height>
void gradeEntrance(World& w,V mid,Margin margin,Height height){
    auto ground=[&](int x,int z)->float&{return w.terrain[(320+z/2)*641+320+x/2];};
    int x0=int(mid.x/2)*2,z0=int(mid.z/2)*2;
    for(int z=z0-18;z<=z0+18;z+=2)for(int x=x0-18;x<=x0+18;x+=2){
        V p{float(x),float(z)};
        float t=clamp(margin(p),0.f,1.f);
        if(t<=0)continue;
        float target=height(p);
        float& h=ground(x,z);
        h+=(target-h)*t*t*(3-2*t);
    }
    for(auto& [key,b]:w.batches){
        if(b.detail||(b.center-mid).len()>80)continue;
        for(auto& a:b.vert){
            if((a.color>>24)!=Ground||margin(a.p.flat())< -1.08f)continue;
            int x=int(a.p.x),z=int(a.p.z);
            a.p.y=ground(x,z);
            a.n=P{ground(x-2,z)-ground(x+2,z),4,ground(x,z-2)-ground(x,z+2)}.unit();
        }
    }
}
}
