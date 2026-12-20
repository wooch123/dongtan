#pragma once
#include "district.hpp"

namespace village::mobility {
// Land already exists when streets are laid out. Edit the 2 m height grid
// before constructing any road, then refresh the matching vertices on both
// sides of batch seams, including the one-ring normals just outside the edit.
template<class Adjust>
void gradeLand(World& w,V mid,int reach,Adjust adjust){
    auto height=[&](int x,int z)->float&{return w.terrain[641*(320+z/2)+320+x/2];};
    int cx=int(mid.x/2)*2,cz=int(mid.z/2)*2;
    int x0=max(cx-reach,-636),x1=min(cx+reach,636);
    int z0=max(cz-reach,-636),z1=min(cz+reach,636);
    for(int j=z0;j<=z1;j+=2)for(int i=x0;i<=x1;i+=2)
        adjust(V{float(i),float(j)},height(i,j));
    for(auto& [key,b]:w.batches)if(!b.detail&&fabsf(b.center.x-cx)<reach+64&&fabsf(b.center.z-cz)<reach+64){
        for(auto& v:b.vert)if((v.color>>24)==Ground){
            int i=int(v.p.x),j=int(v.p.z);
            if(i<x0||i>x1||j<z0||j>z1)continue;
            v.p.y=height(i,j);
            v.n=P{height(i-2,j)-height(i+2,j),4,height(i,j-2)-height(i,j+2)}.unit();
        }
    }
}
}
