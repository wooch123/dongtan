#pragma once
#include "portal.hpp"
#include <optional>
#include "walk.hpp"
#include "shopper.hpp"

namespace village::mobility {
enum class ParkingPhase { Free, Approach, Enter, Shift, Reverse, Parked, Depart };
enum class Hold { None, Walker, Player, Traffic, Gear, Stay, Access };

// One reservation covers the pedestrian strip, the stall and the lane
// merge. Both users of the strip are advanced by the traffic substep.
struct Aisle {
    // Only one car uses the aisle at a time. A second car can wait
    // motionless in the other stall, with its original fleet identity.
    ParkingPlan plan,standby;
    int staged=-1,arrivals=0;
    bool second=false;
    float offer=0;
    Shopper shopper;
    std::optional<Portal> portal;
    int owner=-1;
    ParkingPhase phase=ParkingPhase::Free;
    Hold hold=Hold::None;
    float s=0,wait=0,entry=0,join=0;
    double clock=0;
    bool committed=false,waiting=false;
    void selectBay(bool spare);
    void startVisit(World&);
    bool admit(World&,V observer,bool spare);
    void reset(const World&);
    void advance(World&,float dt,V observer);
    int controlledDriver()const{return phase==ParkingPhase::Approach?-1:owner;}
    bool controls(int id)const{return id>=0&&(controlledDriver()==id||staged==id);}
    bool onRoad(int id)const;
    void constrain(const Driver&,float& speed,float& remaining)const;
    Step pedestrian()const;
    bool reversing()const{return phase==ParkingPhase::Reverse||(phase==ParkingPhase::Shift&&wait<.76f);}
    bool parked()const{return phase==ParkingPhase::Parked&&wait>1.1f;}
    void lamps(Driver&)const;
};

// Shared suspension and rolling reference for lane and manoeuvre poses.
void seatDriver(const World&,Driver&,V centre,V forward);
float parkingLimit(const Path&,float s,float rear,V player,float speed,float margin=.46f);
}
