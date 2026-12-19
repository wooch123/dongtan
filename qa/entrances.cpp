#include "../src/mobility/frontage.hpp"
#include "../src/places/portals.hpp"
#include <iostream>
using namespace village;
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
    return errors?1:0;
}
