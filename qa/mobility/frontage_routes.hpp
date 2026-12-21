#pragma once
#include "shoproute.hpp"
#include "../../src/mobility/crowd.hpp"

namespace village::mobility {
// Nine stops per pass. Preserve the previous close-up distances and use
// the local facade axes, so the benchmark exercises the changed geometry.
inline vector<ShopStop> dinerRoute(const World& w){
    if(!w.localBuildings)return {};
    const auto& wall=w.find(80).pts;
    V d=wall[5]-wall[4],u=d.unit(),out=-u.left();
    V base=wall[4]+u*(d.len()*.15f+2.13f+.56f);
    vector<ShopStop> stops;
    for(float x:{-1.15f,.94f,2.61f})for(float depth:{2.15f,3.09f,4.55f}){
        V p=base+u*x+out*depth;
        stops.push_back({1521+int(stops.size()),p,base+u*1.07f+out*.58f});
    }
    return stops;
}
inline vector<ShopStop> binRoute(const World& w){
    if(!w.localBuildings)return {};
    northshops::Lane lane(w);
    vector<ShopStop> stops;
    for(auto& c:lane.cuts)if(c.id==78||c.id==80){
        const auto& wall=w.find(c.id).pts;
        bool high=c.id==80;
        int i=high?4:1;
        V u=(wall[i+1]-wall[i]).unit(),out=-u.left();
        V edge=lane.kerb(c.s,c.side,c.depth)+u*(high?-2.13f:1.59f);
        for(float x:{-.46f,.32f,1.26f})for(float depth:{2.85f,3.54f}){
            if(high&&depth>3)continue;
            stops.push_back({1501+int(stops.size()),edge+u*x+out*depth,edge+u*(high?-.68f:.85f)+out*1.21f});
        }
    }
    return stops;
}
inline vector<ShopStop> crateRoute(const World& w){
    if(!w.localBuildings||!w.crowd)return {};
    const auto& deck=w.crowd->city;
    vector<ShopStop> stops;
    for(float s:{16.36f,17.2f,18.24f})for(float d:{1.51f,2.08f,2.68f})
        stops.push_back({1441+int(stops.size()),deck.at(s,d),deck.at(16.94f,.82f)});
    return stops;
}
}
