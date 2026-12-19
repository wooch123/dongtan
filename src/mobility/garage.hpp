#pragma once
#include "aisle.hpp"
#include "sections.hpp"

namespace village::mobility::levels {
// Each side has its own detector, ticket and servo. A pedestrian in the
// sweep may reopen the arm but cannot authorise a vehicle.
enum class Display { Idle, Scan, Price, Paid, Pass };
struct PayGate {
    int driver=-1;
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

// A reservation stays with its original fleet member from the lane
// approach to the merge. Arm ownership lasts only for one passage.
struct Reservation {
    int owner=-1,number=0,fee=0;
    float s=0,entry=0,join=0,wait=0,duration=0;
    bool merging=false,below=false,ticket=false,paid=false;
    ParkingPhase phase=ParkingPhase::Free;
    Hold hold=Hold::None;
    bool controlled()const{return owner>=0&&phase!=ParkingPhase::Approach;}
    bool road()const{
        return !controlled()||(phase==ParkingPhase::Enter&&s<7.5f)||
               (phase==ParkingPhase::Depart&&merging);
    }
};
struct Garage {
    static constexpr float mouthIn=7.25f,mouthOut=3.65f,stop=3.29f;
    static constexpr int bays[]={4,10,16,24};
    static constexpr int capacity=int(std::size(bays));
    static constexpr float stall(int i){return 39.3f+bays[i]*2.65f;}
    ParkingPlan plans[capacity];
    Reservation slots[capacity];
    PayGate in,out;
    vector<float> eligibleAfter;
    V pedestrian{800,800};
    int bookings=0,visit=0,issued=0,settled=0,fee=0,next=0;
    bool accepting=true;
    const Reservation* find(int id)const{
        if(id>=0)for(const auto& r:slots)if(r.owner==id)return &r;
        return nullptr;
    }
    bool onRoad(int id)const{auto r=find(id);return !r||r->road();}
    bool underground(int id)const{auto r=find(id);return r&&r->below;}
    bool controls(int id)const{auto r=find(id);return r&&r->controlled();}
    int focus()const;
    void build(const World&);
    void reset(const World&);
    void leftSurfaceLot(const Driver& c);
    void constrain(const Driver&,float&,float&)const;
    int advance(World&,float dt,V player);
    bool obstructs(const World&,V p)const;
    void render(const World&,V eye,vector<Pose>* queue)const;
private:
    void reserve(const World&);
    void operate(const World&,PayGate&,float dt);
    bool turningClear(const World&,int i,bool depart)const;
    void drive(World&,int i,float dt,V player);
};
void equipment(World&);
}
