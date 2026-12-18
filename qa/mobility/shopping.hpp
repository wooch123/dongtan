#pragma once
#include "parking.hpp"

namespace village::mobility::parkingQA {
inline bool shopping(World& w){
    auto& lot=w.crowd->aisle;
    int checks=0,events=0,fail=0;
    float minCar=100,minDoor=100,maxSpeed=0;
    for(int model:{0,1,2,5}){
        auto key=templatesBase+cabinMesh(model);
        const auto& frame=w.batches.at(key);
        const auto& panel=w.batches.at(key+1);
        if(panel.idx.empty()||frame.idx.empty())++fail;
        for(auto b:{&frame,&panel})for(auto i:b->idx)if(i>=b->vert.size())++fail;
        // A-only builds can have no surveyed door until B is integrated.
        if(!lot.shopper.shop.art)continue;
        Driver c{};c.model=model;c.id=model+11;
        Axle axle=lot.plan.reverse.nodes.back().pose;
        seatDriver(w,c,axle.centre(cars[model].rear),axle.forward);
        Shopper s=lot.shopper;
        s.begin(w,c);
        if(s.id!=c.id){++fail;continue;}
        for(int hz:{24,30,60,75,120}){
            auto a=s;
            auto last=a.pose;
            bool visited=false,unlatched=false;
            float dt=1.f/hz;
            for(int k=0;a.id>=0&&k<40*hz;k++){
                a.advance(dt,{});
                if(a.id<0)break;
                auto& now=a.pose;
                maxSpeed=max(maxSpeed,(now.p-last.p).len()/dt);
                if(fabsf(now.angle-last.angle)>2.2f*dt||dot(now.dir,last.dir)<.91f||
                   a.id!=c.id||!w.clear(now.p,.33f))++fail;
                if(now.angle>1)unlatched=true;
                if(now.lookUp>.9f&&(now.p-a.stop).len()<.01f)visited=true;
                if(now.seat<=.001f){
                    minCar=min(minCar,c.fromBody(now.p).len());
                    if(now.angle>.1f)minDoor=min(minDoor,(now.p-nearest(now.p,now.hinge,now.edge)).len());
                }
                if(a.time>1.68f&&a.time<a.duration()-1.68f&&!now.visible())++fail;
                ++checks;
                last=now;
            }
            if(a.id>=0||!visited||!unlatched||last.angle>.001f||last.seat<.999f)++fail;
            // Obstruct the arc, the exit, the approach and both return
            // stages. The same occupant resumes as soon as the way clears.
            for(int stage=0;stage<5;stage++){
                auto b=s;
                float start=stage==4?s.duration()-4:stage==3?s.arrival()+s.dwell:0;
                b.time=start;b.pose=b.sample(start);
                V target=stage==0||stage==4?b.sample(1.68f).edge:stage==1||stage>=3?s.side:s.stop;
                bool stopped=false;
                for(int k=0;b.id>=0&&k<20*hz;k++){
                    b.advance(dt,target);
                    if(b.pose.separation(target)<-.0001f)++fail;
                    if(b.blocked){stopped=true;break;}
                }
                if(!stopped){++fail;continue;}
                float held=b.time;
                for(int k=0;k<2*hz;k++)b.advance(dt,target);
                if(b.id!=s.id||b.time!=held)++fail;
                for(int k=0;b.id>=0&&k<40*hz;k++)b.advance(dt,{});
                if(b.id>=0)++fail;
                ++events;
            }
        }
        s.shop={};s.begin(w,c);
        if(s.id!=-1)++fail;
    }
    std::cout<<"Shopper samples "<<checks<<", pauses "<<events<<", max speed "<<maxSpeed
             <<", upright gap car "<<minCar<<", panel "<<minDoor<<", errors "<<fail<<"\n";
    return !fail&&(!lot.shopper.shop.art||(events==100&&checks>20000&&maxSpeed<1.8f&&minCar>.34f&&minDoor>.28f));
}
}
