#pragma once
#include "../../src/mobility/west_apron.hpp"
#include <iostream>

namespace village::mobility {
// Two turns against the median where the rail meets the map's circle.
// A point can be inside the circle but too close to the rail after clipping.
inline int checkMapEdge(const World& w){
    if(!w.localBuildings)return 0;
    northshops::Lane lane(w);
    northshops::TaxiRank rank(lane);
    northshops::WestApron side(rank);
    int failures=0,contacts=0;
    for(int i:{0,1}){
        Player p;
        p.reset(7+i);
        p.p=side.at(i?26.f:23.f,-5);
        V ray=side.at(i?28.f:18.f,i?7.f:6.f)-p.p;
        p.yaw=atan2f(ray.x,ray.z);
        int hits=0;
        for(int j=0;j<600;j++){
            p.yaw+=2*pi/600;
            p.move(w,1.f/60,1,0,j>=180&&j<420);
            if(!w.validSpawn(p.p))++failures;
            if(p.p.len()>radius-.02f&&!w.clear(p.p,.32f))++hits;
        }
        if(!hits||p.p.len()>radius-.5f)++failures;
        contacts+=hits;
    }
    std::cout<<"Median edge 1200 steps, contacts "<<contacts<<", errors "<<failures<<"\n";
    return failures;
}

// Turning into the corner beside the bins can touch both a round bin
// and a straight wall. The player must also be able to turn back out.
inline int checkPlazaTurns(const World& w){
    if(!w.localBuildings)return 0;
    int turns=0,invalid=0,trapped=0;
    northshops::Lane lane(w);
    for(const auto& cut:lane.cuts)if(cut.id==116){
        float s=northshops::plazaJoin(cut);
        auto start=[&](float t){return lane.kerb(s+t,1,northshops::plazaInset);};
        // The centre run replicates stop 1009. Start the other runs
        // a few centimetres either side to cover slightly different hits.
        for(int offset=-4;offset<=4;++offset){
            Player p;
            p.reset(0);
            p.p=start(7.f+offset*.05f);
            V ray=start(-4)-p.p;
            p.yaw=atan2f(ray.x,ray.z);
            V exitStart;
            for(int i=0;i<600;++i){
                if(i==480)exitStart=p.p;
                p.yaw+=2*pi/600;
                p.move(w,1.f/60.f,1,0,i>=180&&i<420);
                if(!w.validSpawn(p.p)){
                    if(!invalid)std::cout<<"Invalid plaza offset "<<offset<<" frame "<<i<<"\n";
                    ++invalid;
                }
            }
            if((p.p-exitStart).len()<.5f)++trapped;
            ++turns;
        }
    }
    std::cout<<"Plaza turns "<<turns<<" invalid "<<invalid<<" trapped "<<trapped<<"\n";
    return turns!=9||invalid||trapped;
}
}
