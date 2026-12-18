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
    ParkingPlan plan;
    Shopper shopper;
    std::optional<Portal> portal;
    int owner=-1;
    ParkingPhase phase=ParkingPhase::Free;
    Hold hold=Hold::None;
    float s=0,wait=0,entry=0,join=0;
    double clock=0;
    bool committed=false,waiting=false;
    void reset(const World&);
    void advance(World&,float dt,V observer);
    int controlledDriver()const{return phase==ParkingPhase::Approach?-1:owner;}
    bool controls(int id)const{return id>=0&&controlledDriver()==id;}
    bool onRoad(int id)const;
    void constrain(const Driver&,float& speed,float& remaining)const;
    Step pedestrian()const;
    bool reversing()const{return phase==ParkingPhase::Reverse||(phase==ParkingPhase::Shift&&wait<.76f);}
    bool parked()const{return phase==ParkingPhase::Parked&&wait>1.1f;}
    void lamps(Driver&)const;
};

// Shared suspension and rolling reference for lane and manoeuvre poses.
void seatDriver(const World&,Driver&,V centre,V forward);
}
