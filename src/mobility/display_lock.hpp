#pragma once
#include <algorithm>
#include <chrono>
#include <cmath>

namespace village::mobility {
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
