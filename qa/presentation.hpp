#pragma once
#include "../src/draw.hpp"
#include "../src/mobility/crowd.hpp"
#include <iostream>

namespace village {
// The frame limiter controls submissions. DXGI can additionally tell us
// which refresh carried a presented image on a visible flip-model chain.
// Count only consecutive presents. Occlusion, gaps and unsupported
// counters must not masquerade as an interval of a single displayed frame.
struct Presentation {
    DXGI_FRAME_STATISTICS last{};
    unsigned long long one=0,two=0,three=0,longer=0,missing=0,errors=0;
    unsigned maxRefresh=0,maxAhead=0;
    unsigned long long current=0,aheadOne=0,aheadTwo=0,aheadMore=0,unknown=0;
    float step=0,yaw=0,person=0,car=0;
    V prior,walker,vehicle;
    float bearing=0;
    int owner=-1;
    bool started=false;
    void observe(Renderer& r,const World& w,const Player& p){
        const auto& a=w.crowd->aisle;
        if(started){
            step=max(step,(p.p-prior).len());
            yaw=max(yaw,fabsf(std::remainder(p.yaw-bearing,2*pi))/rad);
            person=max(person,(w.crowd->people[mobility::aisleWalker].p-walker).len());
            if(owner>=0&&owner==a.owner)car=max(car,(w.fleet[owner].center()-vehicle).len());
        }
        prior=p.p;bearing=p.yaw;walker=w.crowd->people[mobility::aisleWalker].p;
        owner=a.owner;if(owner>=0)vehicle=w.fleet[owner].center();
        started=true;
        DXGI_FRAME_STATISTICS f{};
        if(FAILED(r.swap->GetFrameStatistics(&f))||!f.PresentCount||!f.PresentRefreshCount){
            ++errors;last={};return;
        }
        // Sample the sequence numbers after Present. This is a queue
        // indicator, not a measurement of input-to-photon latency.
        UINT submitted=0;
        if(FAILED(r.swap->GetLastPresentCount(&submitted))||submitted-f.PresentCount>1000)++unknown;
        else{
            const UINT d=submitted-f.PresentCount;
            maxAhead=max(maxAhead,d);
            if(d==0)++current;
            else if(d==1)++aheadOne;
            else if(d==2)++aheadTwo;
            else ++aheadMore;
        }
        if(f.PresentCount==last.PresentCount)return;
        if(last.PresentCount){
            unsigned delta=f.PresentRefreshCount-last.PresentRefreshCount;
            if(f.PresentCount-last.PresentCount!=1||delta==0||delta>1000)++missing;
            else{
                maxRefresh=max(maxRefresh,delta);
                if(delta==1)++one;
                else if(delta==2)++two;
                else if(delta==3)++three;
                else ++longer;
            }
        }
        last=f;
    }
    void report()const{
        std::cout<<"DXGI consecutive refresh intervals 1="<<one<<" 2="<<two<<" 3="<<three
                 <<" 4+="<<longer<<" maximum="<<maxRefresh<<" discontinuities="<<missing
                 <<" unavailable="<<errors
                 <<"\nSubmission lead 0="<<current<<" 1="<<aheadOne<<" 2="<<aheadTwo
                 <<" 3+="<<aheadMore<<" maximum="<<maxAhead<<" unavailable="<<unknown+errors
                 <<"\nMax step m "<<step<<" yaw deg "<<yaw
                 <<" walker m "<<person<<" car m "<<car<<"\n";
    }
};
}
