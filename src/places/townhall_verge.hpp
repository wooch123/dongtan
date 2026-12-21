#pragma once
#if __has_include("../mobility/civic_gate.hpp")
#include "../mobility/civic_gate.hpp"
#include "townhall.hpp"

namespace village::places::townhall {
using mobility::northshops::CivicGate;

inline void island(World& w,const CivicGate& r){
    V p=r.at(12.34f,6.83f),a=dir(2.14f);
    Pose tree;
    tree.x={a*9.55f,0}; tree.y={0,9.321f,0}; tree.z={a.left()*8.79f,0};
    tree.p={p,w.ground(p)-.051f}; tree.shade=.91f; tree.tint=1.f;
    w.grove.push_back({tree,2});
    w.block(p,p,.235f);
    w.block(r.at(11.24f,6.216f),r.at(13.772f,6.216f),.262f);
    for(int i=0;i<12;++i){
        V b=r.at(11.24f+.23f*i,6.216f+.071f*cosf(i*2.f));
        w.select(b,1);
        station::sprayFan(w,{b,w.ground(b)-.016f},.71f+.11f*sinf(float(i)),.428f,18,i+9,false);
    }
}

inline void trees(World& w){
    if(!w.localBuildings||!matches(w,w.find(148)))return;
    const mobility::northshops::Lane lane(w);
    const mobility::northshops::TaxiRank rank(lane);
    island(w,CivicGate(rank));
}
}
#endif
