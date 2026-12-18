#pragma once
#include "parking.hpp"

namespace village::mobility::parkingQA {
// The long render pass also monitors traffic outside the camera frustum.
// Reject even a brief overlap between full body outlines on different
// roads. The inexpensive distance test excludes only circles that cannot
// meet (diagonal of a car is 5.07 m).
struct FleetAudit {
    float gap=100,still=0;
    int overlaps=0,contacts=0;
    vector<float> stops;
    void inspect(const World& w,V player,float dt){
        if(stops.size()!=w.fleet.size())stops.resize(w.fleet.size());
        for(size_t i=0;i<w.fleet.size();++i){
            const auto& a=w.fleet[i];
            stops[i]=a.speed<.01f?stops[i]+dt:0;
            still=max(still,stops[i]);
            for(size_t j=0;j<i;++j){
                const auto& b=w.fleet[j];
                V d=a.center()-b.center();
                if(dot(d,d)>64)continue;
                float space=bodyGap(a.center(),a.forward(),b.center(),b.forward());
                gap=min(gap,space);
                if(space<=0&&overlaps++<3)
                    std::cout<<"Body contact "<<w.lastTime<<" s, cars "<<a.id<<" / "<<b.id
                             <<" at "<<a.center().x<<","<<a.center().z<<"\n";
            }
        }
        V check=player;
        const auto& visit=w.crowd->aisle.shopper;
        if((visit.id>=0&&visit.pose.separation(player)<-.001f)||
           !w.clear(player,.288f)||w.touchesCar(player)||
           (w.crowd->gate.portal->push(check)&&(check-player).len()>.001f)){
            if(contacts++<3)std::cout<<"Player contact "<<w.lastTime<<" s at "<<player.x<<","<<player.z<<"\n";
        }
        for(const auto& person:w.crowd->people){
            if((person.p-player).len()<.78f||w.touchesCar(person.p)||!w.clear(person.p,.61f)){
                if(contacts++<3)std::cout<<"Walker contact "<<w.lastTime<<" s at "<<person.p.x<<","<<person.p.z<<"\n";
            }
        }
    }
    bool report()const{
        std::cout<<"Fleet gap "<<gap<<" m, overlaps "<<overlaps<<", contacts "<<contacts
                 <<", longest stop "<<still<<" s\n";
        return !overlaps&&!contacts&&still<120;
    }
};
}
