#pragma once
#include "../../src/mobility/display_lock.hpp"

namespace village::mobility {
inline bool checkDisplayLock(){
    RefreshMargin margin;
    if(margin.observe(1,100)||margin.observe(2,103)||margin.observe(2,103)||
       margin.observe(5,109)||margin.observe(6,111)||margin.observe(0,0)||
       margin.observe(8,117)||!margin.observe(9,120)||!margin.early||
       margin.observe(10,123))return false;
    margin={};
    if(margin.observe(1,200)||margin.observe(2,204))return false;
    for(int i=0;i<60;++i)if(margin.observe(2,204))return false;
    if(margin.observe(3,207)||margin.early||margin.observe(4,10000))return false;
    using Ns=DisplayLock::Ns;
    DisplayLock lock;
    if(lock.adjust(3e6)!=Ns(150000)||lock.adjust(-3e6)!=Ns(-150000))return false;
    for(double hz:{119.7,119.88,120.,120.3}){
        const double tick=1e9/hz;
        for(int i=-500;i<=500;++i){
            lock.reset();
            double error=tick*i/1000.;
            for(unsigned j=0;j<DisplayLock::samples;++j){
                auto ns=lock.adjust(error).count();
                if(std::abs(ns)>400000||std::abs(error-ns)>std::abs(error)+.5)return false;
                error-=ns;
            }
            if(lock.remaining||std::abs(error)>.5)return false;
        }
    }
    // Lost measurements and a constantly moving clock must not cause
    // unbounded polling or carry a correction into the next monitor.
    lock.reset();
    for(unsigned j=0;j<DisplayLock::samples;++j)lock.adjust(2e6);
    if(lock.remaining||lock.adjust(2e6)!=Ns(150000))return false;
    lock.reset();lock.clear();
    return !lock.remaining&&lock.adjust(-8000)==Ns(-8000);
}
}
