#pragma once
#include "fleet.hpp"

namespace village::mobility::parkingQA {
inline bool steer(Player& p,V d,V look,float dt,float threshold=.29f){
    bool move=d.len()>=threshold;
    V aim=move?d:look-p.p;
    float angle=atan2f(aim.x,aim.z)-p.yaw;
    float yaw=atan2f(sinf(angle),cosf(angle));
    p.yaw+=clamp(yaw,-dt*4.64f,dt*4.64f);
    return move&&fabsf(yaw)<.31f;
}

// Wait for the rear bumper to leave the gate, walk the western verge,
// watch the same driver back in, then walk back to the exit crosswalk.
struct GateWalk {
    static constexpr V route[]={{-260.15f,-5.43f},{-260.14f,-17.6f},{-260.38f,-38},
        {-262.15f,-46.6f},{-261.14f,-59.36f},{-275.6f,-59.68f},{-261.14f,-59.36f},
        {-262.15f,-46.6f},{-260.38f,-38},{-260.14f,-17.6f},{-260.12f,-3.08f},
        {-249.54f,-3.f},{-260.12f,-3.08f}};
    int stage=0,trips=0;
    V target(const World& w,V p){
        using Phase=mobility::ParkingPhase;
        const auto& a=w.crowd->gate;
        if((route[stage]-p).len()<.29f){
            if(stage==0&&(a.phase!=Phase::Enter||a.s<26))return route[stage];
            if(stage==5&&a.phase!=Phase::Depart)return route[stage];
            if(stage==9&&(a.phase!=Phase::Depart||a.s<76))return route[stage];
            if(stage==10&&a.phase==Phase::Depart)return route[stage];
            if(++stage==std::size(route)){stage=0;++trips;}
        }
        return route[stage];
    }
};

// Fixed-step reproduction of the walking test. This uses the same inputs
// and the same two all-vehicle inspections without rendering or a timer.
inline bool gateCycle(World& w,int hz,int seconds){
    GateWalk walk;
    Player p;
    p.p=walk.route[0];p.yaw=.26f;
    const auto& a=w.crowd->gate;
    Audit gate,lot;
    gate.residential=true;
    FleetAudit fleet;
    float dt=1.f/hz;
    w.lastTime=-1;
    for(int i=0;i<=seconds*hz;i++){
        V d=walk.target(w,p.p)-p.p;
        V look=a.owner>=0?w.fleet[a.owner].center():V{-257,-9};
        p.move(w,dt,steer(p,d,look,dt),0,d.len()>2.5f);
        w.simulate(float(i)/hz,p.p);
        int errors=gate.errors+lot.errors;
        gate.inspect(w,dt);lot.inspect(w,dt);fleet.inspect(w,p.p,dt);
        if(gate.errors+lot.errors>errors&&errors<5)std::cout<<"Parking error at step "<<i<<"\n";
    }
    std::cout<<(w.localBuildings?"Local":"Preview")<<" simulation "<<seconds<<" s at "<<hz
             <<" Hz, walks "<<walk.trips<<"\n";
    bool ok=gate.report();
    ok&=lot.report();
    ok&=fleet.report();
    return ok&&walk.trips>=seconds/180&&gate.rejoined>=seconds/180&&lot.rejoined>=seconds/120;
}
}
