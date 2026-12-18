#pragma once
#include "parking.hpp"

namespace village::mobility::parkingQA {
inline bool shopping(World& w){
    auto& lot=w.crowd->aisle;
    int checks=0,events=0,fail=0;
    float minCar=100,minDoor=100,maxSpeed=0;
    for(bool spare:{false,true})for(int model:{0,1,2,5}){
        auto key=templatesBase+cabinMesh(model);
        const auto& frame=w.batches.at(key);
        const auto& panel=w.batches.at(key+1);
        if(panel.idx.empty()||frame.idx.empty())++fail;
        for(auto b:{&frame,&panel})for(auto i:b->idx)if(i>=b->vert.size())++fail;
        // A-only builds can have no surveyed door until B is integrated.
        if(!lot.shopper.shop.art)continue;
        Driver c{};c.model=model;c.id=model+11;
        Axle axle=(spare==lot.second?lot.plan:lot.standby).reverse.nodes.back().pose;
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
    return !fail&&(!lot.shopper.shop.art||(events==200&&checks>40000&&maxSpeed<1.8f&&minCar>.34f&&minDoor>.28f));
}
// The same through traffic sees the bay free, already in use by a
// pedestrian, and obstructed after the turn has been reserved.
inline bool pairedTrips(World& w){
    auto& a=w.crowd->aisle;
    const V spot{lot2::spareX,lot2::wheelStop+1.76f};
    const auto& lane=w.lanes[lot2::lane];
    int failures=0;
    for(int mode:{0,1,2}){
        Audit lot;
        int held=0,passes=0,offers=0,started=0,returned=0;
        bool stopped=false;
        int through=-1;
        float line=0;
        w.lastTime=-1;
        for(int i=0;i<=600*30;i++){
            V observer{};
            if(mode==1||(i&&mode==2&&a.second&&a.staged>=0&&!stopped))observer=spot;
            w.simulate(i/30.f,observer);
            lot.inspect(w,1.f/30);
            if(w.touchesCar(observer)||!w.clear(observer,.287f)){++failures;break;}
            if(a.offer>0){
                ++offers;
                for(const auto& c:w.fleet)if(c.route==lot2::lane&&c.id!=a.owner&&!c.hidden){
                    float entry=lane.onRoad(a.standby.enter.at(0).centre(cars[c.model].rear));
                    if(through<0&&entry-c.s>.1f&&entry-c.s<=16){
                        through=c.id;line=entry;
                    }
                }
            }
            // A car can cross the entry line just after the offer
            // expires. Track its identity until it passes the entrance.
            if(through>=0){
                auto& c=w.fleet[through];
                if(c.s>=line+.7f&&c.s<line+2&&c.speed>1&&a.onRoad(through)){
                    ++passes;through=-1;
                }
            }
            if(a.second&&a.staged>=0&&a.hold==Hold::Player&&w.fleet[a.owner].speed<.01f)
                if(++held>=60)stopped=true;
            if(a.second&&a.phase==ParkingPhase::Parked){
                if(a.shopper.id>=0)started=a.owner+1;
                else if(started==a.owner+1){++returned;started=0;}
            }
        }
        if(!offers||!lot.report())++failures;
        if(mode==1){
            if(lot.pairs||lot.resumed||!passes)++failures;
        }else if(!lot.pairs||lot.resumed<2||!returned||(mode==2&&!stopped))++failures;
        std::cout<<"Two bays case "<<mode<<", pairs "<<lot.pairs<<", through cars "<<passes
                 <<", yielded "<<held<<", spare visits completed "<<returned<<", failures "<<failures<<"\n";
    }
    w.lastTime=-1;
    return !failures;
}
// Exercise the actual player controller against the moving panel and
// the pedestrian. No respawn, input injection or skipped return phase.
inline bool visitorTrials(World& w,int count,int start){
    constexpr int rates[]={24,30,60,75,120};
    auto& a=w.crowd->aisle;
    if(a.shopper.shop.art!=53)return false;
    int blocked=0,completed=0,failures=0,frames=0;
    float margin=100;
    for(int k=0;k<count;k++){
        const int trial=k+start;
        std::mt19937 dice(91651+trial);
        float dt=1.f/rates[trial%5];
        Player p;
        V refuge{lot2::stallX-3.29f,-26.75f};
        p.p=refuge;
        w.lastTime=-1;
        float startTime=58.61f;
        w.simulate(startTime,p.p);
        auto& driver=a.shopper;
        int id=driver.id;
        if(id<0||a.phase!=ParkingPhase::Parked)return false;
        const V targets[]={driver.sample(1.7f).edge,driver.side,driver.stop,
                           driver.side+V{-.06f,-1.26f},driver.car+V{-.9f,.29f}};
        int choice=(trial/5)%5;
        float approach=(trial/25)%2?driver.arrival()+driver.dwell-.4f:0;
        approach+=(dice()%300)*.01f;
        float leave=approach+3.f+(dice()%650)*.01f;
        bool stopped=false,ok=true,back=false;
        V target=targets[choice]+V{(int(dice()%41)-20)*.01f,(int(dice()%51)-25)*.01f};
        int i=0;
        for(;i*dt<50;i++){
            float t=i*dt;
            V to=t<approach||t>leave?refuge:target;
            V delta=to-p.p;
            p.yaw=atan2f(delta.x,delta.z);
            p.move(w,dt,delta.len()>.12f,0,trial%3!=0);
            w.simulate(startTime+(i+1)*dt,p.p);++frames;
            if(!w.clear(p.p,.287f)||w.touchesCar(p.p)||a.owner!=id||w.fleet[id].hidden){ok=false;break;}
            if(driver.id<0){back=true;break;}
            auto& pose=driver.pose;
            margin=min(margin,pose.separation(p.p));
            stopped|=driver.blocked;
            if(pose.separation(p.p)<-.001f||w.fleet[id].speed!=0||driver.id!=id){ok=false;break;}
        }
        if(!ok||!back){
            if(failures++<6)std::cout<<"Visitor trial "<<trial<<" at "<<i*dt<<" p "<<p.p.x<<","<<p.p.z
                <<" visitor "<<driver.time<<" margin "<<driver.pose.separation(p.p)<<" stop "<<driver.blocked<<"\n";
        }else ++completed;
        blocked+=stopped;
        if((k+1)%500==0||k+1==count)std::cout<<"Visitor encounters "<<k+1<<" frames "<<frames
            <<" yielded "<<blocked<<" reboarded "<<completed<<" min margin "<<margin<<" m, failed "<<failures<<std::endl;
    }
    w.lastTime=-1;
    return !failures;
}
}
