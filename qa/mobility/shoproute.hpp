#pragma once
#include "../../src/mobility/mallnorth.hpp"
#include "../../src/mobility/mallramp.hpp"
#include "../../src/mobility/northshops.hpp"
#include "../../src/mobility/hanbit.hpp"
#include "../../src/mobility/hanbitlot.hpp"
#include "../../src/mobility/platinum.hpp"
#include "../../src/mobility/jiseong.hpp"

namespace village::mobility {
// Surveyed approaches, derived at runtime from the private map. Check
// the starting point rather than silently testing a different street.
struct ShopStop {int id; V eye,target;};
// Match the surveyed crossing, the protected shoulder, garage, hotel
// parking aisle and both mall entrances in a single nine-stop pass.
inline vector<ShopStop> eastRoute(const World& w){
    if(!w.localBuildings)return {};
    hanbit::Street street(w);
    auto& out=street.arms[3].road;
    platinum::Site site(w.find(70));
    hanbitlot::Site lot(w);
    mallnorth::Entry na(w);
    mallramp::Mouth so(w);
    return {
        {211,out.at(-.5f,1.1f),out.at(15,-2.75f)},
        {212,out.at(1.45f,.7f),out.at(8,-5.1f)},
        {213,out.at(8.35f,-.62f),out.at(19,-3.87f)},
        {214,out.at(13.62f,-4.43f),out.at(6,-4.73f)},
        {215,site.gate(7.91f,-1.07f),site.gate(.25f)},
        {216,lot.at(20),lot.at(36)},
        {217,lot.at(70),lot.at(78,5)},
        {69,so.at(12.7f,3.3f),so.at(21.77f,6.16f)},
        {95,na.at(12,-3.33f),na.at(19.1f,-6.71f)}
    };
}
// Visit each approach in all three lighting conditions. For each pass
// rotate the order to change the weather at each building as well.
inline vector<ShopStop> jiseongRoute(const World& w){
    vector<ShopStop> result;
    if(!w.localBuildings)return result;
    jiseong::Street st(w);
    constexpr int sites[]={79,77,72};
    for(int pass=0;pass<3;pass++)for(int k=0;k<3;k++){
        int id=sites[(pass+k)%3];
        for(auto c:jiseong::entries)if(c.building==id){
            auto at=[&](float x,float d){return st.edge(c.center+x,d);};
            V eye=pass==0?at(.28f,-3.85f):pass==1?at(-c.half-1.2f,1.66f):at(1.1f,1.9f);
            V target=pass==2?at(-c.half,-.4f):at(.06f,c.back-st.width(c.center));
            result.push_back({id,eye,target});
        }
    }
    return result;
}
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
