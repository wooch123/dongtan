#pragma once
#include "../../src/mobility/mallnorth.hpp"
#include "../../src/mobility/mallramp.hpp"
#include "../../src/mobility/northshops.hpp"

namespace village::mobility {
// Surveyed approaches, derived at runtime from the private map. Check
// the starting point rather than silently testing a different street.
struct ShopStop {int id; V eye,target;};
inline vector<ShopStop> shopRoute(const World& w,bool driveways=false){
    vector<ShopStop> result;
    if(!w.localBuildings)return result;
    northshops::Lane lane(w);
    auto add=[&](int id){
        for(auto c:lane.cuts)if(c.id==id){
            auto at=[&](float x,float d){return lane.kerb(c.s+x,c.side,d);};
            result.push_back({id,at(-.74f,-1.7f),at(.12f,c.depth)});
        }
    };
    if(driveways){
        // Keep the test order stable even when the cut registry changes.
        for(int id:{116,108,93,85,103,94,92,80,78})add(id);
        return result;
    }
    for(int id:{94,103,92,78,80})add(id);
    for(int id:{142,151}){
        const auto& pts=w.find(id).pts;
        int k=id==142?4:2;
        if(pts.size()<=size_t(k+1))return {};
        V a=pts[k],d=pts[k+1]-a,u=d.unit(),v=-u.left();
        if(id==142)result.push_back({id,a+d+u*3.5f-v*3.5f,a+d-v*2.1f});
        else result.push_back({id,a+d*.1f+v*13.f,a+d*.48f});
    }
    mallramp::Mouth b(w);
    mallnorth::Entry a(w);
    result.push_back({69,b.at(17,-27),b.at(49,-16)});
    result.push_back({95,a.at(11,-16),a.at(23,-21)});
    return result;
}
}
