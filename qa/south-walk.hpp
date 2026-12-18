#pragma once
#include "../src/places/elevations.hpp"
#include "mobility/gate-walk.hpp"

namespace village {
// Inspect the two built south entrances before the GPU releases the
// mesh data. Keep private building footprints out of the route file.
inline bool southDoor(const World& w,bool market,V& door,V& outward){
    for(const auto& f:w.data){
        if(f.type!='B'||f.name!=(market?"103-7":"104-6"))continue;
        size_t k=places::frontage(w,f,market?V{0,1}:V{1,0});
        if(k>=f.pts.size())return false;
        V start=f.pts[k],end=f.pts[(k+1)%f.pts.size()],u=(end-start).unit();
        outward=-u.left();
        int found=0;
        for(const auto& [key,b]:w.batches)for(size_t i=0;i+3<b.vert.size();i++){
            const auto& a=b.vert[i];const auto& d=b.vert[i+1];
            if(a.color!=d.color||(a.color>>24)!=Shop||a.uv.z!=0||d.uv.z!=0||
               a.uv.x>=d.uv.x||a.uv.x<=.001f||d.uv.x>=.999f)continue;
            V p=(a.p.flat()+d.p.flat())*.5f;
            if((nearest(p,start,end)-p).len()>.45f||dot(d.p.flat()-a.p.flat(),u)<.95f)continue;
            ++found;door=p;
        }
        return found==1&&!w.clear(door,.29f)&&w.validSpawn(door+outward);
    }
    return false;
}
struct SouthWalk {
    struct Stop {V p,face;float wait=0;};
    vector<Stop> route;
    size_t stage=0;
    int visits=0,trips=0,besideCar=0;
    bool returned=false;
    float bumper=100;
    float wait=0;
    bool prepare(const World& w){
        using namespace mobility;
        V market,normal,prime,front;
        if(!southDoor(w,true,market,normal))return false;
        if(w.localBuildings&&!southDoor(w,false,prime,front))return false;
        V leaf=market+normal*.76f;
        V end=w.localBuildings?prime+front*1.19f:V{};
        V refuge{lot2::walkX,leaf.z};
        route={{{lot2::walkX,-10.27f},{-15,-17},2.4f},{refuge},{leaf,market,2.5f}};
        if(w.localBuildings){
            // Use the west pavement along the public road. Anchor the
            // last metres at the actual door, independent of its recess.
            vector<V> sidewalk={{-15.08f,leaf.z},{-15.04f,-44},{-14.58f,-54},
                                {-13.91f,-68},{-12.86f,-76}};
            for(auto point:sidewalk)route.push_back({point});
            route.push_back({end,prime,3.f});
            for(auto i=sidewalk.rbegin();i!=sidewalk.rend();++i)route.push_back({*i});
            route.push_back({leaf,market,1.9f});
        }
        route.push_back({refuge});
        for(size_t i=0;i<route.size();i++){
            V a=route[i].p,b=route[(i+1)%route.size()].p;
            int count=int(ceilf((b-a).len()/.055f));
            for(int k=0;k<=count;k++){
                V p=a+(b-a)*(float(k)/max(1,count));
                if(!w.validSpawn(p)||!w.clear(p,.42f)){
                    std::cout<<"South route blocked on leg "<<i<<" at step "<<k<<"\n";
                    return false;
                }
            }
        }
        return true;
    }
    V target(const World& w,V p,float dt,V& look){
        auto& a=w.crowd->aisle;
        auto& stop=route[stage];
        if(a.owner>=0)bumper=min(bumper,mobility::parkingQA::personGap(w.fleet[a.owner],p));
        if((stop.p-p).len()<.155f){
            if(stage==0&&returned){++trips;returned=false;}
            // Every fourth trip, watch the reverse from the painted
            // refuge, then approach the market behind the parked car.
            if(stage==1&&trips%4==0&&a.phase!=mobility::ParkingPhase::Parked){
                look=a.owner>=0?w.fleet[a.owner].center():V{-15,-17};
                return p;
            }
            if(wait<stop.wait){
                wait+=dt;look=stop.face;
                return p;
            }
            if(stage&&stop.wait)++visits;
            if(stage==2&&a.phase==mobility::ParkingPhase::Parked)++besideCar;
            if(++stage>=route.size()){stage=0;returned=true;}
            wait=0;
        }
        return route[stage].p;
    }
    bool report(int minutes)const{
        std::cout<<"South visits "<<visits<<", market with car "<<besideCar
                 <<", player to active car "<<bumper<<" m, round trips "<<trips<<"\n";
        return minutes<4||(besideCar>0&&bumper>=.285f&&trips>=minutes/4);
    }
};
}
