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
inline bool sweep(const World& w){
    ParkingPlan plan;
    plan.build(w.lanes[lot2::lane]);
    vector<Barrier> obstacles;
    for(auto& b:w.barriers)if((nearest({-24,-20},b.a,b.b)-V{-24,-20}).len()<23)obstacles.push_back(b);
    // The tree grilles are low enough to step on but are not part of
    // the drivable surface. Add their complete kerbs to the sweep.
    for(float d:{0.f,lot2::secondPit}){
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
        if(fabsf(parked.x-lot2::stallX)>.01f||parked.z-2.345f< -29.9f||parked.z+2.345f> -24.69f||
            parked.z-car.rear-lot2::wheelStop<.395f)++errors;
    }
    std::cout<<"Lot sweep "<<samples<<" bodies, clearance "<<clearance<<" m, inner lock "<<maxLock
             <<" deg, rear slip "<<slip*1000<<" mm, errors "<<errors<<"\n";
    if(clearance<.18f)std::cout<<"Closest obstacle "<<obstacle.x<<","<<obstacle.z<<" body "<<where.x<<","<<where.z<<"\n";
    return !errors&&clearance>.18f&&maxLock<=38&&slip<.0004f;
}

struct Audit {
    ParkingPhase phase=ParkingPhase::Free;
    int id=-1,entered=0,parked=0,rejoined=0,errors=0,walkerStops=0,roadStops=0;
    float gap=100,person=100;
    V prior;
    void inspect(const World& w,float dt){
        const auto& a=w.crowd->aisle;
        if(a.owner<0){
            if(id>=0){
                const auto& c=w.fleet[id];
                if(phase!=ParkingPhase::Depart||(c.center()-prior).len()>.2f||
                   (w.lanes[c.route].point(c.s)-c.center()).len()>.02f)++errors;
                ++rejoined;
            }
            id=-1;phase=a.phase;return;
        }
        const auto& c=w.fleet[a.owner];
        if(id>=0){
            if(a.owner!=id||(c.center()-prior).len()>dt*9+.012f)errors++;
            if(a.phase==ParkingPhase::Reverse&&dot(c.center()-prior,c.forward())>.0005f)errors++;
        }
        if(a.phase!=phase){
            if(int(a.phase)!=int(phase)+1)errors++;
            if(a.phase==ParkingPhase::Enter)entered++;
            if(a.phase==ParkingPhase::Parked)parked++;
        }
        prior=c.center();id=c.id;phase=a.phase;
        if(c.hidden)errors++;
        if(phase==ParkingPhase::Parked&&(c.speed>.01f||fabsf(prior.x-lot2::stallX)>.02f||
            c.forward().z<.9999f||fabsf(prior.z-cars[c.model].rear-lot2::wheelStop-.42f)>.01f))errors++;
        if(a.hold==Hold::Walker&&c.speed<.01f)walkerStops++;
        if(a.hold==Hold::Traffic&&c.speed<.01f)roadStops++;
        for(const auto& b:w.fleet)if(c.id!=b.id)
            gap=min(gap,bodyGap(c.center(),c.forward(),b.center(),b.forward()));
        for(const auto& p:w.crowd->people)person=min(person,personGap(c,p.p));
    }
    bool report()const{
        std::cout<<"Lot entries "<<entered<<", parked "<<parked<<", rejoined "<<rejoined
                 <<", stopped samples pedestrian "<<walkerStops<<", merge "<<roadStops
                 <<", min car "<<gap<<" m, walker "<<person<<" m, errors "<<errors<<"\n";
        return rejoined>=3&&parked>=rejoined&&walkerStops>0&&gap>.25f&&person>.65f&&!errors;
    }
};
inline bool obstruction(World& w){
    // Enter the path before the car arrives. Hold for at least two
    // seconds at a standstill, then require the same driver to finish.
    constexpr V positions[]={{-14,-17},{-25,-17.35f},{-34,-17.35f},{-28.09f,-22.2f},
                             {-28.09f,-27.35f},{-25.3f,-21.5f},{-16.8f,-21.5f},{-11,-25},{-11,-26}};
    int failures=0,stops=0;
    float gap=100;
    for(auto p:positions){
        w.lastTime=-1;
        // The last approach steps into the street only once the gap
        // opens. The preceding one holds through traffic before the merge.
        bool queue=p.z==-25,late=p.z==-26;
        bool released=false,complete=false;
        int owner=-1,held=0;
        for(int frame=0;frame<=140*60;frame++){
            V observer=released||(late&&!w.crowd->aisle.committed)?V{}:p;
            w.simulate(frame/60.f,observer);
            const auto& a=w.crowd->aisle;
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
    std::cout<<"Lot obstructions "<<stops<<"/"<<std::size(positions)<<", min player "<<gap<<" m, failed "<<failures<<"\n";
    return !failures&&gap>.3f;
}
}
}
