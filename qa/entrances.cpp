#include "../src/mobility/frontage.hpp"
#include "../src/mobility/jiseong.hpp"
#include "../src/places/portals.hpp"
#include "../src/places/station.hpp"
#include <iostream>
using namespace village;

// The station is not a driveway. Check the drawn edges of both stripes
// at each threshold against B's openings, then sweep A's approach axes.
static int stationLinks(const World& w){
    if(!w.localBuildings)return 0;
    using namespace mobility::jiseong;
    const auto& fire=entries[0];
    const auto& f=w.find(fire.building);
    if(!places::station::matches(w,f,7))return 1;
    Street st(w);
    V a=f.pts[7],wall=f.pts[8]-a,u=wall.unit();
    int corners[5]={},probes=0,errors=0;
    float spare=100;
    for(const auto& [key,b]:w.batches)if(b.detail==1&&(b.center-st.at(fire.center,fire.back)).len()<72){
        for(const auto& v:b.vert){
            if(v.color!=Paint(0xd8b550,RoadPaint).code()&&v.color!=Paint(0xb6a062,RoadPaint).code())continue;
            V p=v.p.flat();
            // Project the corners forward. Inverting the bend at this
            // distance from the centreline loses several millimetres.
            for(int k=0;k<5;k++)for(int i=0;i<4;i++){
                float s=fireLanes[k]+(i<2?-1.39f:1.39f)+(i%2?.064f:-.064f);
                if((p-st.at(s,fire.back)).len()>.001f)continue;
                corners[k]|=1<<i;
                auto bay=places::station::bays[k/2];
                float along=dot(p-a,u);
                // Allow for the jamb and the projecting shutter guides.
                spare=min(spare,min(along-wall.len()*bay.left,wall.len()*bay.right-along)-.215f);
            }
        }
    }
    constexpr float radius=1.31f;
    for(int k=0;k<5;k++){
        if(corners[k]!=15){std::cout<<"Missing guide tips "<<k<<" mask "<<corners[k]<<"\n";++errors;}
        float s=fireLanes[k];
        for(float z=st.width(s)-2;z<fire.back-radius-.28f;z+=.057f){
            if(!w.clear(st.at(s,z),radius))++errors;
            ++probes;
        }
    }
    if(spare<0||probes==0)++errors;
    std::cout<<"Station painted guides spare "<<spare<<" m, approaches "<<probes<<" errors "<<errors<<"\n";
    return errors;
}

int main(){
    World w;
    w.build();
    auto sites=mobility::frontage::locate(w);
    // Check both directions. A missing model on either side must fail,
    // including a second garage accidentally matched to the same driveway.
    vector<int> matches(sites.size());
    int errors=0,entries=0;
    for(auto& f:w.data)if(f.type=='B'&&!f.pts.empty()){
        V a=f.pts.back();
        for(V b:f.pts){
            float span=(b-a).len();
            if(span>.02f){
                V u=(b-a).unit();
                auto m=places::mouth(w,f,u,span);
                if(m.form!=places::Reveal::None){
                    int found=0;
                    for(size_t i=0;i<sites.size();i++){
                        auto& d=sites[i];
                        if(d.id==f.id&&(d.door-(a+(b-a)*m.fraction)).len()<.01f&&
                           dot(d.u,u)>.9999f&&fabsf(2*d.half-m.width)<.01f){
                            ++matches[i]; ++found;
                        }
                    }
                    ++entries;
                    if(found!=1){std::cout<<"Unpaired portal "<<f.id<<"\n";++errors;}
                }
            }
            a=b;
        }
    }
    for(size_t i=0;i<sites.size();i++)if(matches[i]!=1){
        std::cout<<"Unpaired drive "<<sites[i].id<<"\n";++errors;
    }
    if(w.localBuildings&&sites.empty())++errors;
    if(!w.localBuildings&&(!sites.empty()||entries!=0))++errors;
    std::cout<<"Drives "<<sites.size()<<" portals "<<entries<<" mismatches "<<errors<<"\n";
    return (errors+stationLinks(w))?1:0;
}
