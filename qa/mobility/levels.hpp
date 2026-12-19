#pragma once
#include "../../src/mobility/sections.hpp"

namespace village::mobility::levels {
inline int verify(const World& w){
    int failed=0,walks=0,parked=0;
    float rise=0;
    auto expect=[&](bool yes,const char* msg){
        if(!yes){std::cout<<"Level failure "<<msg<<'\n';++failed;}
    };
    for(bool high:{true,false}){
        V p=approach(high);
        expect(w.validSpawn(p)&&w.clear(p,.29f),"approach");
    }
    for(float side:{-1.f,1.f}){
        Layer l=Layer::street;
        V p=stair(side,bottom+1.03f);
        auto walk=[&](V end,Layer wanted){
            int n=int(ceilf((p-end).len()/.061f));
            V d=(end-p)*(1.f/n);
            for(int j=0;j<n;j++){
                float y=floor(w,l,p);
                p=step(w,l,p,d);
                rise=max(rise,fabsf(floor(w,l,p)-y));
            }
            expect((p-end).len()<.035f&&l==wanted,"route endpoint");
        };
        walk(stair(side,0),Layer::bridge);
        walk(stair(-side,0),Layer::bridge);
        walk(stair(-side,bottom+1.03f),Layer::street);
        ++walks;
        p=ramp(-1,2.99f*side);
        walk(ramp(32,2.99f*side),Layer::garage);
        walk(ramp(34,1.65f*side),Layer::garage);
        walk(ramp(122,1.65f*side),Layer::garage);
        walk(ramp(122,16),Layer::garage);
        walk(ramp(33,16),Layer::garage);
        walk(ramp(33,-2.99f*side),Layer::garage);
        walk(ramp(-1,-2.99f*side),Layer::street);
        ++walks;
        l=Layer::bridge;
        for(float t=2;t<span-2;t+=.46f){
            V q=bridgePoint(t,0);
            V wall=step(w,l,q,footbridge.u.left()*(side*4.f));
            expect(l==Layer::bridge&&fabsf(bridgeLocal(wall).z)<deckHalf-.28f,"rail");
            expect(floor(w,l,q)>w.ground(q)+5.4f,"headroom");
        }
        p=step(w,l,stair(side,8),footbridge.u*4);
        expect(fabsf(bridgeLocal(p).x-(side+1)*span*.5f)<rail-.28f,"stair rail");
        l=Layer::garage;
        p=step(w,l,ramp(11,1.7f*side),daeun::north*(side*6));
        expect(garageLocal(p).z*side>divider+.28f,"ticket island");
        p=step(w,l,ramp(17,1.7f*side),daeun::north*(-side*6));
        expect(garageLocal(p).z*side<half-.28f,"ramp wall");
        l=Layer::street;
        p=step(w,l,ramp(11,5.4f*side),daeun::north*(side*6));
        expect(garageLocal(p).z*side>half&&l==Layer::street,"surface cut rail");
    }
    for(float x:{39.f,55.f,85.f,110.f}){
        V p=ramp(x,0);
        expect(floor(w,Layer::street,p)==w.ground(p)&&floor(w,Layer::garage,p)<w.ground(p)-3.4f,"plaza separation");
    }
    Layer l=Layer::garage;
    for(int i=0;i<=30;i+=3){
        V p=ramp(37.975f+i*2.65f,8.18f);
        expect((step(w,l,p+daeun::east*1.37f,-daeun::east*3.f)-p).len()>.62f,"column");
    }
    spaces([&](Bay b){
        if(!occupied(b.row,b.col))return;
        V p=ramp(b.x,b.row?16.f:0.f),car=ramp(b.x,b.z);
        V q=step(w,l,p,car-p);
        expect((q-car).len()>2.4f&&(q-p).len()>1,"parked body");++parked;
    });
    expect(parked>=18&&rise<.052f,"continuous grade");
    expect(!covered(Layer::street,ramp(12,0))&&covered(Layer::garage,ramp(12,0)),"roof");
    std::cout<<"Level walks "<<walks<<" indoor cars "<<parked<<" max step "<<rise<<" errors "<<failed<<"\n";
    return failed;
}
}
