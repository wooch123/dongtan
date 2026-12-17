#pragma once
#include "parking.hpp"
#include <random>

namespace village::mobility::parkingQA {
// Repeatable approaches at both walking and running speed. Each trial
// has its own seed so a failure can be replayed in isolation.
inline bool encounter(World& w,int trial,float& gap,int& frames){
    std::mt19937 dice(45125+trial);
    auto random=[&](float a,float b){return a+(b-a)*(dice()%100000)*.00001f;};
    constexpr int hz[]={24,30,60,75,120};
    float begin=random(25,73),end=begin+random(10,20),dt=1.f/hz[trial%5];
    Player p;
    p.p={random(-35,-17),-14.66f};
    if(trial%4==1)p.p={lot2::walkX,-26.96f};
    if(trial%4==2)p.p={lot2::stallX,-14.5f};
    if(trial%4==3)p.p={-16.41f,-17.88f};
    w.lastTime=-1;
    w.simulate(begin,p.p);
    float deadline=begin;
    V q;
    constexpr V targets[]={{lot2::walkX,-28},{lot2::stallX,-28.1f},{-34.94f,-16.94f},
                           {-10.67f,-19.2f},{lot2::walkX,-9.21f}};
    for(float t=begin+dt;t<end;t+=dt){
        if(t>=deadline){
            int n=dice()%6;
            q=n<5?targets[n]:V{random(-36,-12),random(-25,-14)};
            deadline=t+random(1.1f,5.f);
        }
        V d=q-p.p;
        p.yaw=atan2f(d.x,d.z);
        p.move(w,dt,d.len()>.2f,0,trial%3!=0);
        w.simulate(t,p.p);
        ++frames;
        auto& a=w.crowd->aisle;
        auto walker=w.crowd->people[aisleWalker].p;
        bool good=w.clear(p.p,.288f)&&!w.touchesCar(p.p)&&w.clear(walker,.61f)&&
                  !w.touchesCar(walker)&&(walker-p.p).len()>=.78f;
        if(a.owner>=0){
            auto& c=w.fleet[a.owner];
            gap=min(gap,personGap(c,p.p));
            good&=gap>=.285f&&personGap(c,walker)>=.34f;
            for(const auto& b:w.fleet)if(c.id!=b.id&&(c.center()-b.center()).len()<8)
                good&=bodyGap(c.center(),c.forward(),b.center(),b.forward())>0;
        }
        if(!good){
            std::cout<<"Failed encounter "<<trial<<" time "<<t<<" player "<<p.p.x<<","<<p.p.z
                     <<" walker "<<walker.x<<","<<walker.z<<" phase "<<int(a.phase)<<" hold "<<int(a.hold)<<"\n";
            return false;
        }
    }
    return true;
}
inline bool encounters(World& w,int count=0,int start=0){
    // These approaches used to graze the bumper between two samples.
    constexpr int regression[]={96,186,266};
    int frames=0,failed=0;
    float gap=100;
    int n=count>0?count:int(std::size(regression));
    for(int i=0;i<n;i++){
        int trial=count>0?start+i:regression[i];
        float distance=100;
        if(!encounter(w,trial,distance,frames))failed++;
        gap=min(gap,distance);
        if((i+1)%500==0||i+1==n)
            std::cout<<"Lot encounters "<<i+1<<" frames "<<frames<<" min player "<<gap<<" m, failed "<<failed<<std::endl;
    }
    w.lastTime=-1;
    return failed==0;
}
}
