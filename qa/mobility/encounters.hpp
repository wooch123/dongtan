#pragma once
#include "parking.hpp"
#include <random>

namespace village::mobility::parkingQA {
// Repeatable approaches at both walking and running speed. Each trial
// has its own seed so a failure can be replayed in isolation.
inline bool encounter(World& w,int trial,float& gap,int& frames,bool residential){
    std::mt19937 dice(45125+trial);
    auto random=[&](float a,float b){return a+(b-a)*(dice()%100000)*.00001f;};
    constexpr int hz[]={24,30,60,75,120};
    float begin=random(25,73),end=begin+random(10,20),dt=1.f/hz[trial%5];
    Player p;
    p.p={random(-35,-17),-14.66f};
    if(trial%4==1)p.p={lot2::walkX,-26.96f};
    if(trial%4==2)p.p={lot2::stallX,-14.5f};
    if(trial%4==3)p.p={-16.41f,-17.88f};
    auto& a=residential?w.crowd->gate:w.crowd->aisle;
    auto& portal=*w.crowd->gate.portal;
    auto& e=portal.road;
    int zone=trial%6;
    if(residential){
        // Cover both sides of the crosswalk, both arms, the reverse
        // and the last bend. Start off the path of any moving car.
        constexpr float times[]={0,7,38,76,84,92};
        begin=times[zone]+random(0,zone==2?14.f:9.f);
        end=begin+random(10,20);
        float side=trial%12<6?-1.f:1.f;
        if(zone==2)p.p=portal.stall+V{random(-2,2),10.6f};
        else p.p=e.at(zone==3?33.f:zone==4?26.f:11.4f,side*4.58f);
    }
    w.lastTime=-1;
    w.simulate(begin,p.p);
    float deadline=begin;
    V q;
    constexpr V targets[]={{lot2::walkX,-28},{lot2::stallX,-28.1f},{-34.94f,-16.94f},
                           {-10.67f,-19.2f},{lot2::walkX,-9.21f}};
    for(float t=begin+dt;t<end;t+=dt){
        if(t>=deadline){
            int n=dice()%6;
            if(!residential)q=n<5?targets[n]:V{random(-36,-12),random(-25,-14)};
            else if(zone==2)q=n<2?portal.stall:portal.stall+V{random(-7,13),random(1,11)};
            else{
                float s=zone==1?17.66f:zone==3||zone==4?24.34f:11.4f;
                float lane=zone==1?-2.23f:2.23f;
                q=n==0?e.at(s,lane):n==1?e.at(11.4f,portal.side(p.p)<0?4.58f:-4.58f):
                  e.at(random(max(4.6f,s-10.f),s+10.f),random(-4.f,4.f));
            }
            deadline=t+random(1.1f,5.f);
        }
        V d=q-p.p;
        p.yaw=atan2f(d.x,d.z);
        p.move(w,dt,d.len()>.2f,0,trial%3!=0);
        w.simulate(t,p.p);
        ++frames;
        auto walker=w.crowd->people[residential?gateWalker:aisleWalker].p;
        bool good=w.clear(p.p,.288f)&&!w.touchesCar(p.p)&&w.clear(walker,.61f)&&
                  !w.touchesCar(walker)&&(walker-p.p).len()>=.78f;
        if(residential){
            V test=p.p;
            if(portal.push(test)&&(test-p.p).len()>.001f)good=false;
        }
        if(a.shopper.id>=0&&a.shopper.pose.separation(p.p)<-.001f)good=false;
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
            std::cout<<"Player touches "<<w.touchesCar(p.p)<<" walker touches "<<w.touchesCar(walker)
                     <<" player gap "<<gap<<" walker gap "<<(a.owner>=0?personGap(w.fleet[a.owner],walker):100.f)
                     <<" walker shift "<<(walker-a.pedestrian().p).len()<<" waiting "<<a.waiting<<"\n";
            return false;
        }
    }
    return true;
}
inline bool encounters(World& w,int count=0,int start=0,bool residential=false){
    // These approaches used to graze the bumper between two samples.
    constexpr int regression[]={96,186,266};
    constexpr int gateRegression[]={695,977,1655,3035,3095,3443,3545,3635};
    int frames=0,failed=0;
    float gap=100;
    int n=count>0?count:residential?int(std::size(gateRegression)):int(std::size(regression));
    for(int i=0;i<n;i++){
        int trial=count>0?start+i:residential?gateRegression[i]:regression[i];
        float distance=100;
        if(!encounter(w,trial,distance,frames,residential))failed++;
        gap=min(gap,distance);
        if((i+1)%500==0||i+1==n)
            std::cout<<(residential?"Gate":"Lot")<<" encounters "<<i+1<<" frames "<<frames<<" min player "<<gap<<" m, failed "<<failed<<std::endl;
    }
    w.lastTime=-1;
    return failed==0;
}
}
