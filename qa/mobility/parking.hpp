#pragma once
#include "../../src/mobility/crowd.hpp"
#include <iostream>

namespace village::mobility {
namespace parkingQA {
inline float personGap(const Driver& car,V p){
    V d=p-car.center(),u=car.forward();
    return V{max(0.f,fabsf(dot(d,u))-2.345f),max(0.f,fabsf(cross(d,u))-.96f)}.len();
}
// Full oriented body versus a segment with rounded ends. Separating
// axes give a conservative clearance even at the corners of parked cars.
inline float segmentGap(V p,V u,V a,V b,float radius){
    V half=(b-a)*.5f,d=a+half-p;
    auto gap=[&](V v){
        return fabsf(dot(d,v))-fabsf(dot(half,v))-2.345f*fabsf(dot(u,v))-.96f*fabsf(cross(u,v));
    };
    float dMin=max(gap(u),gap(u.left()));
    if(half.len()>.0001f)dMin=max(dMin,gap(half.left().unit()));
    return dMin-radius;
}
inline bool sweep(const World& w,bool residential=false,bool spare=false){
    ParkingPlan plan;
    Portal portal;
    if(residential)portal.build(w,plan);
    else plan.build(w.lanes[lot2::lane],spare?lot2::spareX:lot2::stallX);
    V centre=residential?portal.road.at(36,-10):V{-24,-20};
    vector<Barrier> obstacles;
    for(auto& b:w.barriers)if((nearest(centre,b.a,b.b)-centre).len()<(residential?56:23))obstacles.push_back(b);
    // The tree grilles are low enough to step on but are not part of
    // the drivable surface. Add their complete kerbs to the sweep.
    if(!residential)for(float d:{0.f,lot2::secondPit}){
        V u=V{.9f,-40}.unit(),p=V{-14.11f,-10}+u*d;
        for(float s:{-.62f,.62f}){
            V a=p+u.left()*s;
            obstacles.push_back({a-u*.83f,a+u*.83f,0});
        }
    }
    int samples=0,errors=0;
    float clearance=100,maxLock=0,slip=0;
    V obstacle,where;
    for(int model:{0,1,2,5}){
        auto car=cars[model];
        for(const Path* path:{&plan.enter,&plan.reverse,&plan.depart}){
            Axle prev=path->at(0);
            int n=int(ceilf(path->length()/.025f));
            for(int i=0;i<=n;i++){
                auto a=path->at(path->length()*i/n);
                V p=a.centre(car.rear),u=a.forward;
                for(auto& b:obstacles){
                    float d=segmentGap(p,u,b.a,b.b,b.r);
                    if(d<clearance){clearance=d;obstacle=nearest(p,b.a,b.b);where=p;}
                }
                // During a handover one whole car is already stopped
                // beside the swept path. Check all four rear offsets.
                if(!residential)for(int neighbour:{0,1,2,5}){
                    V stall{spare?lot2::stallX:lot2::spareX,lot2::wheelStop+.42f+cars[neighbour].rear};
                    float d=bodyGap(p,u,stall,{0,1});
                    if(d<clearance){clearance=d;obstacle=stall;where=p;}
                }
                for(float x:{-.74f,.74f})for(float z:{-car.rear,car.front})
                    if(w.pixel(p+u*z+u.left()*x).asphalt<120)++errors;
                if(i){
                    V v=a.rear-prev.rear;
                    slip=max(slip,fabsf(cross(v,(prev.forward+u).unit())));
                    if(dot(v,u)*path->gear<.024f||v.len()>.026f)++errors;
                }
                maxLock=max(maxLock,atanf(fabsf(a.curvature)*(car.rear+car.front)/
                                 (1-car.track*fabsf(a.curvature)))/rad);
                ++samples;prev=a;
            }
        }
        V parked=plan.reverse.nodes.back().pose.centre(car.rear);
        if(residential){
            V u=plan.reverse.nodes.back().pose.forward;
            if((parked-u*car.rear-portal.stall).len()>.001f||car.rear+2.345f>4.01f)++errors;
        }else if(fabsf(parked.x-(spare?lot2::spareX:lot2::stallX))>.01f||parked.z-2.345f< -29.9f||parked.z+2.345f> -24.69f||
            parked.z-car.rear-lot2::wheelStop<.395f)++errors;
    }
    std::cout<<(residential?"Gate":spare?"Spare":"Lot")<<" sweep "<<samples<<" bodies, clearance "<<clearance<<" m, inner lock "<<maxLock
             <<" deg, rear slip "<<slip*1000<<" mm, errors "<<errors<<"\n";
    if(clearance<.18f)std::cout<<"Closest obstacle "<<obstacle.x<<","<<obstacle.z<<" body "<<where.x<<","<<where.z<<"\n";
    return !errors&&clearance>.18f&&maxLock<=38&&slip<.0004f;
}

inline bool testArms(World& w){
    auto& gate=*w.crowd->gate.portal;
    int failures=0,checks=0;
    for(auto* arm:{&gate.in,&gate.out})for(int hz:{24,30,60,75,120}){
        float dt=1.f/hz;
        V beneath=arm->base+arm->across*1.7f,away=beneath+arm->across.left()*2;
        w.lastTime=-1;
        w.simulate(0,beneath);
        bool ok=arm->angle==1;
        for(int i=0;i<hz*3;i++)arm->move(dt,false,beneath);
        ok&=arm->angle==1;
        for(int i=0;i<hz*2;i++)arm->move(dt,false,away);
        V p=beneath;
        ok&=arm->angle==0&&arm->push(p)&&(p-beneath).len()>.35f;
        for(int i=0;i<hz*2;i++){
            arm->move(dt,true,away);
            if((i+1)*dt<.47f&&arm->angle>0)ok=false;
        }
        ok&=arm->angle==1&&!arm->push(beneath);
        // A pedestrian interrupts an already closing barrier.
        for(int i=0;i<hz/2;i++)arm->move(dt,false,away);
        for(int i=0;i<hz;i++)arm->move(dt,false,beneath);
        if(!ok||arm->angle!=1)failures++;
        checks++;
    }
    w.lastTime=-1;
    std::cout<<"Boom sensors "<<checks<<" trials, failed "<<failures<<"\n";
    return failures==0;
}
struct Audit {
    ParkingPhase phase=ParkingPhase::Free;
    int id=-1,entered=0,parked=0,rejoined=0,errors=0,walkerStops=0,roadStops=0;
    float gap=100,person=100;
    V prior;
    bool residential=false;
    int lifts=0,closed=0,readers=0;
    float lastIn=0,lastOut=0;
    int alighted=0,visits=0,boarded=0,heldId=-1,pairs=0,resumed=0;
    V heldPos;
    bool pendingVisit=false;
    float hingeClearance=100,sideClearance=100;
    V shopperAt;
    bool seen=false,atDoor=false;
    void inspectVisit(const World& w,const Aisle& a,const Driver& c,float dt){
        const auto& s=a.shopper;
        if(!s.shop.art)return;
        const auto& p=s.pose;
        if(s.id<0){
            if(seen){
                if(!atDoor||a.phase!=ParkingPhase::Parked)++errors;
                ++boarded;seen=atDoor=false;
            }
            if(a.phase==ParkingPhase::Parked&&phase!=ParkingPhase::Parked)++errors;
            return;
        }
        if(c.id!=s.id||a.phase!=ParkingPhase::Parked||c.speed!=0||c.hidden)++errors;
        if(seen&&(p.p-shopperAt).len()>1.80f*dt+.006f)++errors;
        if(!seen)++alighted;
        seen=true;shopperAt=p.p;
        if(!atDoor&&p.lookUp>.9f&&(p.p-s.stop).len()<.015f){
            atDoor=true;++visits;
        }
        if(!w.clear(p.p,.33f))++errors;
        if(p.seat<.001f){
            sideClearance=min(sideClearance,c.fromBody(p.p).len());
            if(p.angle>.1f)hingeClearance=min(hingeClearance,(p.p-nearest(p.p,p.hinge,p.edge)).len());
            if(sideClearance<.34f||hingeClearance<.28f)++errors;
        }
        if(p.visible()){
            for(const auto& person:w.crowd->people)if((person.p-p.p).len()<.82f)++errors;
            for(const auto& car:w.fleet)if(car.id!=c.id&&!car.hidden&&(p.p-car.center()).len()<5&&
                (car.fromBody(p.p).len()<.34f||car.fromBody(p.edge).len()<.13f))++errors;
        }
    }
    void inspect(const World& w,float dt){
        const auto& a=residential?w.crowd->gate:w.crowd->aisle;
        if(residential){
            auto arm=[&](const Boom& b,float& previous){
                if(b.angle>=1&&previous<1)lifts++;
                if(b.angle==0&&previous>0)closed++;
                if(fabsf(previous-b.angle)>dt*1.08f+.001f)errors++;
                if(a.owner>=0&&b.angle<.999f){
                    const auto& c=w.fleet[a.owner];
                    if(segmentGap(c.center(),c.forward(),b.base,b.end(),.095f)<.01f)++errors;
                }
                previous=b.angle;
            };
            arm(a.portal->in,lastIn);arm(a.portal->out,lastOut);
        }
        // A long frame can contain both a return to the lane and the
        // next reservation. Check the outgoing car before changing IDs.
        if(id>=0&&a.owner!=id){
            const auto& c=w.fleet[id];
            if(a.staged==id){
                if((c.center()-prior).len()>dt*1.7f+.009f)++errors;
                if(phase==ParkingPhase::Reverse){
                    ++parked;pendingVisit=true;
                }else if(phase==ParkingPhase::Parked)++pairs;
                else ++errors;
            }else{
                if(phase!=ParkingPhase::Depart||(c.center()-prior).len()>dt*3.45f+.009f||
                   (w.lanes[c.route].point(c.s)-c.center()).len()>.02f)++errors;
                ++rejoined;
            }
            id=-1;phase=ParkingPhase::Free;
        }
        if(heldId>=0){
            const auto& hold=w.fleet[heldId];
            if((hold.center()-heldPos).len()>.001f||hold.hidden||hold.speed>.001f)++errors;
            if(a.staged!=heldId){
                if(a.owner!=heldId||a.phase!=ParkingPhase::Parked)++errors;
                id=heldId;prior=heldPos;phase=ParkingPhase::Parked;
                if(a.second)pendingVisit=false;
                ++resumed;
            }
        }
        heldId=a.staged;
        if(heldId>=0){
            const auto& hold=w.fleet[heldId];
            V at=a.standby.reverse.nodes.back().pose.centre(cars[hold.model].rear);
            if((hold.center()-at).len()>.005f||a.onRoad(heldId)||!hold.parked()||!a.controls(heldId))++errors;
            heldPos=hold.center();
        }
        if(a.owner<0)return;
        const auto& c=w.fleet[a.owner];
        if(id>=0){
            if(a.owner!=id||(c.center()-prior).len()>dt*9+.012f)errors++;
            if(a.phase==ParkingPhase::Reverse&&dot(c.center()-prior,c.forward())>.0005f)errors++;
        }
        if(!residential)inspectVisit(w,a,c,dt);
        if(a.phase!=phase){
            if(int(a.phase)!=int(phase)+1)errors++;
            if(a.phase==ParkingPhase::Enter)entered++;
            if(a.phase==ParkingPhase::Parked)parked++;
        }
        prior=c.center();id=c.id;phase=a.phase;
        if(c.hidden)errors++;
        if(phase==ParkingPhase::Parked){
            auto parked=a.plan.reverse.nodes.back().pose;
            if(c.speed>.01f||(prior-parked.centre(cars[c.model].rear)).len()>.01f||
               dot(c.forward(),parked.forward)<.9999f)errors++;
        }
        if(a.hold==Hold::Access&&c.speed<.01f)readers++;
        if(a.hold==Hold::Walker&&c.speed<.01f)walkerStops++;
        if(a.hold==Hold::Traffic&&c.speed<.01f)roadStops++;
        for(const auto& b:w.fleet)if(c.id!=b.id)
            gap=min(gap,bodyGap(c.center(),c.forward(),b.center(),b.forward()));
        for(const auto& p:w.crowd->people)person=min(person,personGap(c,p.p));
    }
    bool report()const{
        if(pairs)std::cout<<"Paired arrivals "<<pairs<<" resumed "<<resumed<<" pending "<<pendingVisit<<"\n";
        if(alighted)std::cout<<"Driver visits started "<<alighted<<" reached "<<visits<<" boarded "<<boarded
            <<" upright min car "<<sideClearance<<" m, panel "<<hingeClearance<<" m\n";
        if(residential)std::cout<<"Boom lifts "<<lifts<<", closed "<<closed<<", reader stops "<<readers<<"\n";
        std::cout<<(residential?"Gate":"Lot")<<" entries "<<entered<<", parked "<<parked<<", rejoined "<<rejoined
                 <<", stopped samples pedestrian "<<walkerStops<<", merge "<<roadStops
                 <<", min car "<<gap<<" m, walker "<<person<<" m, errors "<<errors<<"\n";
        return (!residential||(lifts>=rejoined*2&&closed>=rejoined*2&&readers>0))&&
               (!alighted||(alighted+int(pendingVisit)==parked&&visits>=boarded&&boarded>=rejoined))&&
               rejoined>=3&&parked>=rejoined&&walkerStops>0&&gap>.25f&&person>.65f&&!errors;
    }
};
inline bool obstruction(World& w,bool residential=false){
    // Enter the path before the car arrives. Hold for at least two
    // seconds at a standstill, then require the same driver to finish.
    constexpr V positions[]={{-14,-17},{-25,-17.35f},{-34,-17.35f},{-28.09f,-22.2f},
                             {-28.09f,-27.35f},{-25.3f,-21.5f},{-16.8f,-21.5f},{-11,-25},{-11,-26}};
    auto& a=residential?w.crowd->gate:w.crowd->aisle;
    auto& gate=*w.crowd->gate.portal;
    const V approaches[]={gate.road.at(10,-2.23f),gate.road.at(23,-2.23f),gate.road.at(38,-2.23f),
        a.plan.enter.at(70).rear,a.plan.reverse.at(7).rear,gate.stall,
        a.plan.depart.at(19).rear,gate.road.at(35,2.23f),gate.road.at(20,2.23f),gate.road.at(9,2.23f)};
    vector<V> points;
    if(residential)points.assign(std::begin(approaches),std::end(approaches));
    else points.assign(std::begin(positions),std::end(positions));
    int failures=0,stops=0;
    float gap=100;
    for(auto p:points){
        w.lastTime=-1;
        // The last approach steps into the street only once the gap
        // opens. The preceding one holds through traffic before the merge.
        bool queue=!residential&&p.z==-25,late=!residential&&p.z==-26;
        bool released=false,complete=false;
        int owner=-1,held=0;
        for(int frame=0;frame<=(residential?240:140)*60;frame++){
            V observer=released||(late&&!a.committed)?V{}:p;
            w.simulate(frame/60.f,observer);
            if(a.owner<0){
                if(owner>=0){complete=true;break;}
                continue;
            }
            auto& car=w.fleet[a.owner];
            if(owner<0)owner=a.owner;
            if(car.hidden||a.owner!=owner||w.touchesCar(observer))break;
            gap=min(gap,personGap(car,observer));
            if(!released){
                if(car.speed<.01f&&a.hold==(queue?Hold::Traffic:Hold::Player))held++;
                else held=0;
                if(held==120){released=true;stops++;}
            }
        }
        if(!complete||!released){
            std::cout<<"Failed parking obstruction "<<p.x<<","<<p.z<<" released "<<released<<" finished "<<complete<<"\n";
            failures++;
        }
    }
    w.lastTime=-1;
    std::cout<<(residential?"Gate":"Lot")<<" obstructions "<<stops<<"/"<<points.size()<<", min player "<<gap<<" m, failed "<<failures<<"\n";
    return !failures&&gap>.3f;
}
}
}
