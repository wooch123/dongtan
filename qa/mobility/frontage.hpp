#pragma once
#include "../../src/mobility/frontage.hpp"
#include <iostream>

namespace village::mobility::frontage {
inline bool inspect(const World& w,bool vehicle){
    auto drives=locate(w);
    bool ok=int(drives.size())==(w.localBuildings?8:0);
    for(auto& d:drives){
        int failed=0,obstacles=0;
        for(auto& [id,mesh]:w.batches)
            if(mesh.parked&&d.blocksBay(mesh.center,2.43f))++failed;
        float lowest=1,highest=0;
        for(float x=-d.half;x<=d.half;x+=.1f){
            V edge=d.at(x,0);
            highest=max(highest,d.lip(edge));
            if(!w.pixel(edge+d.out*.7f).asphalt||w.pixel(edge-d.out*.7f).asphalt)++failed;
        }
        for(float side:{-1.f,1.f}){
            lowest=min(lowest,d.lip(d.at(side*(d.half+1.84f),0)));
            for(float inset:{1.94f,2.7f,3.44f}){
                V p=d.at(-side*(d.half+.78f),inset);
                for(float t=.08f;t<2*(d.half+.78f);t+=.08f){
                    V q=d.at(side*(t-d.half-.78f),inset);
                    if(!w.validSpawn(q)||(w.step(p,q-p)-q).len()>.003f)++failed;
                    p=q;
                }
            }
        }
        // Check both vehicle tracks all the way to the threshold and
        // the entire lowered mouth including the gore between the cars.
        if(vehicle)for(float x=.16f-d.half;x<d.half-.1f;x+=.12f){
            for(float s=1.1f;s<d.distance(x)+.5f;s+=.12f){
                if(s<3.f&&((d.half>2&&fabsf(x)<.36f)||fabsf(x)>d.half-.32f))continue;
                V p=d.door+d.u*x+d.out*s;
                if(!w.clear(p,.09f))++obstacles;
            }
        }
        std::cout<<"Frontage "<<d.id<<" drop "<<highest*1000<<" mm return "<<lowest*1000
                 <<" mm, walk/edge errors "<<failed;
        if(vehicle)std::cout<<" driveway obstructions "<<obstacles;
        std::cout<<"\n";
        ok&=highest<.009f&&lowest>.12f&&!failed&&!obstacles;
    }
    return ok;
}
}
