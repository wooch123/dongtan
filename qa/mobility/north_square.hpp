#pragma once
#include "../../src/world.hpp"
#include <iostream>

namespace village::mobility {
inline bool checkNorthSquare(World& w){
    if(!w.localBuildings)return true;
    const auto& a=w.find(142);
    const auto& b=w.find(151);
    int missing=0,blocked=0,seen=0,covered=0;
    float steep=0;
    auto run=[&](V from,V to,float length){
        V u=(to-from).unit(),v=-u.left();
        for(float offset:{1.55f,2.38f,3.15f,4.2f}){
            for(int j=0;j<=int(length*20);j++){
                V p=from+u*(.05f*j)+v*offset;
                if(w.pixel(p).path<128||w.pixel(p).asphalt)missing++;
                steep=max(steep,fabsf(w.ground(p+v*.25f)-w.ground(p-v*.25f))*2);
                steep=max(steep,fabsf(w.ground(p+u*.25f)-w.ground(p-u*.25f))*2);
                covered++;
                if(p.len()>radius-.4f)continue;
                seen++;
                for(float sign:{-1.f,1.f}){
                    V move=u*(sign*.04f);
                    if(!w.validSpawn(p)||(w.step(p,move)-p-move).len()>.002f)blocked++;
                }
            }
        }
    };
    run(b.pts[2],b.pts[3],(b.pts[3]-b.pts[2]).len());
    run(a.pts[4],a.pts[5],(a.pts[5]-a.pts[4]).len());
    run(a.pts[5],a.pts[0],7);
    std::cout<<"North square samples "<<covered<<", reachable "<<seen<<", bare "<<missing
             <<", blocked legs "<<blocked<<", max grade "<<steep<<"\n";
    return seen>0&&!missing&&!blocked&&steep<.085f;
}
}
