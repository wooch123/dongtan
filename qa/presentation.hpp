#pragma once
#include "../src/draw.hpp"
#include "../src/mobility/crowd.hpp"
#include <iostream>

namespace village {
// Tags count test submissions, not swap-chain presents. The initial view
// may already have presented before the first tagged frame. Map two fresh
// counter samples only if the submission and tag deltas agree.
struct RefreshPairs {
    vector<UINT> byTag;
    UINT priorTag=0,priorPoll=0,priorSent=0,priorShown=0,priorRefresh=0;
    void observe(UINT poll,const DXGI_FRAME_STATISTICS& f,bool known,UINT sent){
        byTag.push_back(0); // 0 means unavailable, never a zero-refresh frame.
        if(poll!=byTag.size()||!f.PresentCount||!f.PresentRefreshCount){
            priorTag=0;return;
        }
        if(priorTag&&priorShown==f.PresentCount){
            if(f.PresentRefreshCount!=priorRefresh)priorTag=0;
            return;
        }
        UINT age=sent-f.PresentCount;
        if(!known||age>=poll||age>1000){priorTag=0;return;}
        UINT tag=poll-age,delta=f.PresentRefreshCount-priorRefresh;
        if(priorTag&&tag==priorTag+1&&f.PresentCount-priorShown==1&&
           sent-priorSent==poll-priorPoll&&delta&&delta<=1000)
            byTag[tag-1]=delta;
        priorTag=tag;priorPoll=poll;priorSent=sent;
        priorShown=f.PresentCount;priorRefresh=f.PresentRefreshCount;
    }
};

// The frame limiter controls submissions. DXGI can additionally tell us
// which refresh carried a presented image on a visible flip-model chain.
// Count only consecutive presents. Occlusion, gaps and unsupported
// counters must not masquerade as an interval of a single displayed frame.
struct Presentation {
    RefreshPairs pairs;
    DXGI_FRAME_STATISTICS last{};
    unsigned long long one=0,two=0,three=0,longer=0,missing=0,errors=0;
    unsigned maxRefresh=0,maxAhead=0,unchanged=0,repeat=0,longestRepeat=0;
    unsigned long long current=0,aheadOne=0,aheadTwo=0,aheadMore=0,unknown=0;
    float step=0,yaw=0,person=0,car=0;
    V prior,walker,vehicle;
    float bearing=0;
    int owner=-1;
    bool started=false;
    void observe(Renderer& r,const World& w,const Player& p,UINT tag=0){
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
        if(FAILED(r.swap->GetFrameStatistics(&f)))f={};
        UINT submitted=0;
        bool known=f.PresentCount&&f.PresentCount!=last.PresentCount&&
                   SUCCEEDED(r.swap->GetLastPresentCount(&submitted));
        if(tag)pairs.observe(tag,f,known,submitted);
        record(f,known,submitted);
    }
    void record(const DXGI_FRAME_STATISTICS& f,bool known,UINT submitted){
        if(!f.PresentCount||!f.PresentRefreshCount){
            ++errors;last={};repeat=0;return;
        }
        // A window can keep returning one old presentation for hundreds
        // of polls. Count those separately instead of turning the age of
        // stale telemetry into a supposed render queue depth.
        if(f.PresentCount==last.PresentCount){
            ++unchanged;longestRepeat=max(longestRepeat,++repeat);
            return;
        }
        repeat=0;
        // Compare IDs only when the displayed ID has changed. A gap
        // can include skipped submissions. It does not measure latency.
        if(!known||submitted-f.PresentCount>1000)++unknown;
        else{
            const UINT d=submitted-f.PresentCount;
            maxAhead=max(maxAhead,d);
            if(d==0)++current;
            else if(d==1)++aheadOne;
            else if(d==2)++aheadTwo;
            else ++aheadMore;
        }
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
                 <<"\nDXGI unchanged polls "<<unchanged<<" longest run "<<longestRepeat
                 <<"\nNew display ID gap 0="<<current<<" 1="<<aheadOne<<" 2="<<aheadTwo
                 <<" 3+="<<aheadMore<<" maximum="<<maxAhead<<" unavailable="<<unknown+errors
                 <<"\nMax step m "<<step<<" yaw deg "<<yaw
                 <<" walker m "<<person<<" car m "<<car<<"\n";
    }
};

// Exercise telemetry that stands still, then jumps to a fresh sample.
// Include a discontinuity so no interval straddles an invalid reading.
inline bool checkPresentation(){
    Presentation p;
    DXGI_FRAME_STATISTICS f{};
    RefreshPairs pairs;
    auto sample=[&](UINT sent,UINT shown,UINT refresh){
        f.PresentCount=shown;f.PresentRefreshCount=refresh;
        pairs.observe(UINT(pairs.byTag.size()+1),f,sent!=0,sent);
    };
    sample(12,11,32); // Untagged loading image.
    sample(13,12,34);
    sample(0,12,34);  // Stale reading, then a fresh pair for tags 1 and 2.
    sample(15,13,36);
    sample(16,15,40); // Missing 14. No inferred interval for that gap.
    sample(17,16,43);
    sample(0,0,0);
    sample(19,17,45); // No interval across a failed poll.
    sample(20,18,46);
    sample(0,19,48);  // Submitted ID missing.
    sample(22,20,50);
    sample(26,21,52); // Inconsistent offset.
    if(pairs.byTag!=vector<UINT>{0,2,0,0,3,0,1,0,0,0,0,0})return false;
    f.PresentCount=7;f.PresentRefreshCount=14;
    p.record(f,true,8);
    for(UINT i=9;i<509;i++)p.record(f,true,i);
    f.PresentCount=509;f.PresentRefreshCount=1018;
    p.record(f,true,511);
    ++f.PresentCount;f.PresentRefreshCount+=2;
    p.record(f,true,511);
    p.record({},false,0);
    ++f.PresentCount;f.PresentRefreshCount+=2;
    p.record(f,false,0);
    return p.unchanged==500&&p.longestRepeat==500&&p.maxAhead==2&&p.aheadOne==2&&p.aheadTwo==1&&
           p.unknown==1&&p.missing==1&&p.errors==1&&p.two==1&&!p.one&&!p.three&&!p.longer;
}
}
