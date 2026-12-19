#pragma once
#include "aisle.hpp"
#include "sections.hpp"

namespace village::mobility::levels {
// Each side has its own detector, ticket and servo. A pedestrian in the
// sweep may reopen the arm but cannot authorise a vehicle.
enum class Display { Idle, Scan, Price, Paid, Pass };
struct PayGate {
    Boom arm;
    Display screen=Display::Idle;
    float x=0,side=0,elapsed=0;
    bool accepted=false,passed=false;
    static constexpr float reach=2.03f;
    void setup(const World&,float at,float sign);
    void update(float dt,V person,const Driver*,bool issued);
    bool blocks(V p)const;
    Pose pose(bool live)const;
};

struct Garage {
    static constexpr float mouthIn=7.25f,mouthOut=3.65f,stop=3.29f;
    static constexpr int bays[]={4,7,10};
    ParkingPlan plans[std::size(bays)];
    const ParkingPlan& plan()const{return plans[visit%std::size(bays)];}
    const Path& path()const{
        return phase==ParkingPhase::Reverse?plan().reverse:
            phase==ParkingPhase::Depart?plan().depart:plan().enter;
    }
    PayGate in,out;
    V pedestrian{800,800};
    int owner=-1,visit=0,issued=0,settled=0,fee=0;
    float s=0,entry=0,join=0,wait=0,duration=0;
    bool merging=false,below=false;
    ParkingPhase phase=ParkingPhase::Free;
    Hold hold=Hold::None;
    void build(const World&);
    void reset(const World&);
    int controlled()const{return phase==ParkingPhase::Approach?-1:owner;}
    bool onRoad(int id)const;
    bool underground(int id)const{return id==owner&&below;}
    void constrain(const Driver&,float&,float&)const;
    void advance(World&,float dt,V player);
    bool obstructs(const World&,V p)const;
    void render(const World&,V eye,vector<Pose>* queue)const;
};
void equipment(World&);
}
