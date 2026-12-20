#pragma once
#include "../../src/mobility/district.hpp"
#include "../../src/mobility/market.hpp"
#include "../../src/mobility/estate.hpp"
#include <iostream>

namespace village::mobility::district {
inline int check(const World& w){
    int failures=0,trips=0;
    auto fail=[&](const char* name,V p){
        std::cout<<"Blocked G"<<sector(p)<<" "<<name<<" at "<<p.x<<","<<p.z<<"\n";
        ++failures;
    };
    // In every clipped tile at least one walkable sample must survive near
    // the inspection point. Public and original footprints differ.
    constexpr V views[]={
        {-365,322},{-147,389},{3,337},{138,324},{315,312},
        {-474,118},{-151,219},{8,201},{98,153},{336,130},
        {-392,6},{-235,5},{-12,57},{211,-76},{344,0},
        {-475,-131},{-149,-118},{7,-177},{154,-253},{412,-148},
        {-321,-354},{-123,-319},{-83,-406},{182,-381},{353,-342}};
    static_assert(std::size(views)==25);
    for(int i=0;i<25;i++){
        int expected=11+10*(i/5)+i%5;
        bool free=false;
        for(int j=0;j<17&&!free;j++)for(int k=0;k<12&&!free;k++){
            V p=views[i]+dir(k*pi/6)*(j*.5f);
            free=sector(p)==expected&&w.validSpawn(p);
        }
        if(!free)fail("inspection point",views[i]);
    }
    // Static paths only. The live signal and vehicle timing tests are run
    // separately by the downtown crossing suite.
    auto corridor=[&](const char* label,V a,V b,float clearance,bool paved=false){
        int n=int(ceilf((b-a).len()/.093f));
        for(int i=0;i<=n;i++){
            V p=a+(b-a)*(float(i)/n);
            if(!w.clear(p,clearance)||!w.validSpawn(p)||(paved&&w.pixel(p).asphalt<128)){
                fail(label,p);return;
            }
        }
    };
    for(auto& original:links){
        auto& c=landing(original,w.localBuildings);
        V a=c.r.at(0,-c.half-.67f),b=c.r.at(0,c.half+.67f);
        corridor("zebra",a,b,.75f);
        for(int dir=0;dir<2;dir++){
            V p=dir?b:a,end=dir?a:b;
            if(lip(p,w.localBuildings)>.01f)fail("lip",p);
            V step=(end-p)*.005f;
            for(int i=0;i<200;++i)p=w.step(p,step);
            if((end-p).len()>.02f)fail("walk",p);
            ++trips;
        }
    }
    for(float side:{-1.f,1.f}){
        corridor("plaza landing",plazaWalk.at(0,side*3.3f),plazaWalk.at(0,side*7.6f),.66f);
        corridor("shop path",plazaWalk.at(-3.42f,side*5.52f),plazaWalk.at(3.42f,side*5.52f),.41f);
    }
    auto e=entrance(w,1476);
    for(float x:{-4.22f,0.f,4.22f})if(w.validSpawn(e.at(14.5f,x)))fail("pier",e.at(14.5f,x));
    for(float s:{1.f,-1.f}){
        V pier=footbridge.at(22.77f+s*21.07f);
        if(w.validSpawn(pier))fail("bridge support",pier);
        corridor("underpass",footbridge.at(22.77f+s*8,-10),footbridge.at(22.77f+s*8,10),1.09f);
        corridor("bridge lane",creative.at(3,s*2.1f),creative.at(69,s*2.1f),1.01f);
        corridor("bridge lane",meeting.at(3,s*2.f),meeting.at(62,s*2.f),1.01f);
        corridor("bridge lane",parkway.at(3,s*2.1f),parkway.at(48,s*2.1f),1.01f);
    }
    for(auto& edge:{creative,parkway})if(w.clear(edge.at(23),.29f))fail("divider",edge.at(23));
    for(float x:{3.3f,19.74f,35.96f,52.18f})
        corridor("parking aisle",artsLot.at(x,8.36f),artsLot.at(x,artsEnd(x)-3.f),1.16f,true);
    corridor("parking turn",artsLot.at(3.3f,8.36f),artsLot.at(52.18f,8.36f),1.26f,true);
    corridor("parking path",{134,-243},artsLot.at(2.6f,17.13f),.49f);
    int parked=0;
    for(auto& [id,b]:w.batches)if(b.parked){
        V d=b.center-artsLot.p;
        float x=dot(artsLot.u,d),z=cross(artsLot.u,d);
        if(x<0||x>60.5f||z<0||z>artsEnd(x))continue;
        ++parked;
        if(w.pixel(b.center).asphalt<200||w.validSpawn(b.center))fail("parking hull",b.center);
    }
    if(parked<16)fail("parking row",artsLot.p);
    for(float x=1;x<60;x+=1.f)for(float z=1;z<artsEnd(x)-1;z+=1.f){
        V p=artsLot.at(x,z);
        if(fabsf(w.ground(p)-w.ground(p+artsLot.u))>.033f||
           fabsf(w.ground(p)-w.ground(p+artsLot.u.left()))>.033f)fail("parking grade",p);
    }
    const auto& drive=w.find(1063).pts;
    for(size_t i=1;i<drive.size();i++)corridor("arts entry",drive[i-1],drive[i],1.04f);
    market::Lane lane(w);
    auto& plaza=w.find(1081).pts;
    for(size_t j:{size_t(1),size_t(2),size_t(3),size_t(4),plaza.size()-1}){
        V a=plaza[j-1],b=plaza[j],u=(b-a).unit();
        // Check the entire block, including the joins. Between parallel
        // bays the car must fit on a single line with no weaving.
        bool pass=false;
        for(float x:{0.f,-.16f,.16f}){
            bool open=true;
            int samples=int(ceilf((b-a).len()/.063f));
            for(int i=0;i<=samples&&open;i++){
                V p=a+(b-a)*(float(i)/samples)+u.left()*x;
                if(j==plaza.size()-1)p=lane.center(lane.along(p))+u.left()*x;
                open=w.clear(p,1.04f)&&w.validSpawn(p)&&w.pixel(p).asphalt>=128;
            }
            if(open){pass=true;break;}
        }
        if(!pass)fail("one-way street",a);
    }
    std::cout<<"District views "<<std::size(views)<<", arts cars "<<parked
             <<", crossings "<<std::size(links)<<", static walks "<<trips
             <<", errors "<<failures<<"\n";
    return failures;
}
}
