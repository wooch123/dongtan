#pragma once
#include "../../src/mobility/nojak.hpp"
#include <iostream>

namespace village::mobility::nojak {
inline bool inspect(const World& w){
    if(!w.localBuildings)return true;
    Section r(w);
    if(!r.complete()){
        std::cout<<"Nojak missing kerb\n";return false;
    }
    int steps=0,bikes=0,links=0,parked=0,lanes=0,errors=0;
    auto fail=[&](const char* reason,float s,float d){
        if(errors<9)std::cout<<"Nojak "<<reason<<" s "<<s<<" d "<<d<<"\n";
        ++errors;
    };
    auto test=[&](V p,V q,float s,float d){
        if(!w.validSpawn(q)||(w.step(p,q-p)-q).len()>.003f)fail("path",s,d);
        if(w.pixel(q).asphalt>=128||w.pixel(q).path<128)fail("pavement",s,d);
    };
    for(float sign:{-1.f,1.f})for(float x:{-.49f,0.f,.49f}){
        float a=sign>0?4.f:177.f;
        V p=r.at(a,r.foot(a)+x);
        for(int j=1;j<=2162;j++){
            float s=a+sign*j*.08f;
            V q=r.at(s,r.foot(s)+x);
            test(p,q,s,r.foot(s)+x);
            p=q;++steps;
            float track=r.track(s)+x*.72f;
            V c=r.at(s,track);
            if(!w.clear(c,.365f)||w.pixel(c).path<128||w.pixel(c).asphalt>127)fail("cycle",s,track);
            ++bikes;
        }
    }
    // Crossing landing, flight to each block, and both boarding points.
    for(float s:{19.23f,54.81f,77.76f,96.96f,122.8f,153.5f,161.5f}){
        for(float x:{-.58f,0.f,.58f}){
            bool boarding=s>146;
            float a=s<20||boarding?.48f:r.track(s);
            float end=s<20||boarding?r.foot(s):8.47f;
            V p=r.at(s+x,a);
            for(int j=1;j<=120;j++){
                float d=a+(end-a)*j/120;
                V q=r.at(s+x,d);
                test(p,q,s+x,d);
                p=q;++links;
            }
        }
    }
    for(float s:{95.83f,109.5f}){
        for(auto& [id,b]:w.batches)if(b.parked&&(b.center-r.at(s,1.24f)).len()<2.61f){
            ++parked;
            if(w.clear(b.center,.08f))fail("bicycle collision shape",s,1.24f);
        }
        for(float d:{-.86f,.86f}){
            V p=r.at(s+1.97f*d,.39f);
            if(w.clear(p,.13f))fail("rack rail",s,.39f);
        }
    }
    for(float s=24;s<177;s+=.12f)for(float d:{-1.94f,-5.39f,-8.84f}){
        V p=r.at(s,d);
        if(!w.clear(p,1.11f)||w.pixel(p).asphalt<128)fail("road",s,d);
        ++lanes;
    }
    if(parked!=5||steps!=12972||bikes!=12972||links!=2520||lanes<3800)fail("coverage",0,0);
    std::cout<<"Nojak steps "<<steps<<" cycling "<<bikes<<" approaches "<<links
             <<" parked "<<parked<<" thru "<<lanes<<" errors "<<errors<<"\n";
    return !errors;
}
}
