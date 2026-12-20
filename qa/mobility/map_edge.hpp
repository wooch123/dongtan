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
}
