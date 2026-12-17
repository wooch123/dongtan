#include "../../src/main.cpp"
#include "../../src/mobility/streets.hpp"
#include "../../src/mobility/walk.hpp"
#include <iostream>

using namespace village;
int main(){
    auto& w=app.world;
    w.build();
    int blocked=0,walkHits=0,red=0,stops=0;
    float gap=1000,lip=0;
    for(auto& c:mobility::crossings){
        // Require a 1.5 m corridor on the centre of the marked crossing.
        for(float d=c.lo-.32f;d<c.hi+.32f;d+=.1f){
            V p=c.at(d);
            if(!w.clear(p,.75f)){
                std::cout<<"Blocked crossing "<<p.x<<","<<p.z<<"\n";
                ++blocked;break;
            }
        }
        for(float x:{c.lo,c.hi,c.islandLo,c.islandHi})if(x)
            for(float d=-.75f;d<=.75f;d+=.125f)lip=max(lip,mobility::curbHeight(c.at(x)+c.u*d));
    }
    for(const auto& path:mobility::walks){
        float length=(path.b-path.a).len();
        for(float d=0;d<length;d+=.1f){
            V p=path.a+(path.b-path.a)*(d/length);
            if(!w.clear(p,.29f)){
                std::cout<<"Blocked walk "<<path.id<<" at "<<p.x<<","<<p.z<<"\n";
                ++blocked;break;
            }
        }
    }
    vector<float> prior(w.fleet.size());
    for(int k=0;k<=360*30;k++){
        float now=k/30.f,t=fmodf(now,40.f);
        w.simulate(now,{0,0});
        for(const auto& c:w.fleet){
            auto& lane=w.lanes[c.route];
            for(size_t j=0;j<lane.stops.size();j++){
                float bar=lane.stops[j]+.445f; // centre + 2.345 m to bumper
                if(k&&prior[c.id]<=bar&&c.s>bar){
                    bool ew=lane.horizontal&&!(c.route==1&&j==0);
                    if(ew?t>=17:t<21||t>=36){
                        if(++red<=4)std::cout<<"Red entry "<<c.id<<" at "<<now<<" route "<<c.route<<"\n";
                    }
                }
                if(c.speed<.01f&&fabsf(c.s-lane.stops[j])<.01f)stops++;
            }
            prior[c.id]=c.s;
            for(auto& b:w.fleet)if(c.id!=b.id&&c.route==b.route){
                float d=b.s-c.s;
                gap=min(gap,(d<0?d+lane.arc.back():d)-4.69f);
            }
        }
        for(auto& path:mobility::walks)if(path.crossing){
            V p=mobility::sample(path,now).p;
            if(w.touchesCar(p)&&++walkHits<=4)
                std::cout<<"Pedestrian conflict "<<path.id<<" at "<<now<<" "<<p.x<<","<<p.z<<"\n";
        }
    }
    std::cout<<"Crossings "<<std::size(mobility::crossings)<<" curb "<<lip*1000<<" mm, paths "
             <<std::size(mobility::walks)<<", blocked "<<blocked<<", pedestrian conflicts "<<walkHits
             <<", stopped samples "<<stops<<", red entries "<<red<<", minimum bumper gap "<<gap<<" m\n";
    bool ok=lip<.01f&&!blocked&&!walkHits&&!red&&stops>0&&gap>=1.5f;
    std::cout<<(ok?"PASS":"FAIL")<<"\n";
    return ok?0:1;
}
