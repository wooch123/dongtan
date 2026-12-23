#pragma once
#include <algorithm>
#include <chrono>
#include <cmath>

namespace village::mobility {
// A second missed refresh in one second calls for more compositor time.
// Ignore stale/disjoint counters. Keep the margin until suspend or a mode
// change, so a single heavy scene cannot cause repeated phase reversals.
struct RefreshMargin {
    unsigned present=0,refresh=0,window=0;
    bool early=false;

    bool observe(unsigned id,unsigned count){
        if(early)return false;
        if(window)--window;
        if(!id||!count){
            present=refresh=0;
            return false;
        }
        if(id==present)return false;
        const unsigned delta=count-refresh;
        const bool late=present&&id-present==1&&delta>=3&&delta<=8;
        present=id;
        refresh=count;
        if(!late)return false;
        if(window){
            early=true;
            return true;
        }
        window=60;
        return false;
    }
};

// Two physical refreshes per walking frame. The measured offset is from
// vblank to the start of input, not a delay added to the rendering path.
struct DisplayLock {
    using Ns=std::chrono::nanoseconds;
    static constexpr double phase=.445;
    static constexpr unsigned samples=12;
    static constexpr double stepNs=400000.;

    unsigned remaining=0;
    void reset(){remaining=samples;}
    void clear(){remaining=0;}

    // Consume a fresh phase measurement on every recovery frame. Even
    // half a 119.7 Hz refresh fits into eleven bounded adjustments.
    Ns adjust(double errorNs){
        const double limit=remaining?stepNs:150000.;
        if(remaining){
            if(std::abs(errorNs)<=limit)clear();
            else --remaining;
        }
        return Ns(std::llround(std::clamp(errorNs,-limit,limit)));
    }
};
}
