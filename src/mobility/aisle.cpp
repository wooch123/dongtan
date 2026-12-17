#include "aisle.hpp"
#include "crowd.hpp"

namespace village::mobility {
using Phase=ParkingPhase;
namespace {
constexpr float mouth=13.12f;
constexpr float turningSpeed=2.76f;
// Signed clearance to the full rectangle and to the capsule used by the
// player controller. Test both to protect corners while the nose swings.
float clearance(Axle a,float rear,V p){
    V d=p-a.centre(rear);
    float x=fabsf(dot(d,a.forward)),y=fabsf(cross(d,a.forward));
    float capsule=V{max(0.f,x-1.46f),y}.len()-1.27f;
    float corner=V{max(0.f,x-2.345f),max(0.f,y-.96f)}.len()-.30f;
    return min(capsule,corner);
}
float playerLimit(const Path& path,float s,float rear,V observer,float speed){
    auto here=path.at(s);
    if((here.rear-observer).len()>13)return 100;
    float d=clearance(here,rear,observer);
    float limit=min(path.length()-s,2.2f+speed*speed/3);
    // A person beside a stationary bumper can back out. Allow motion
    // away from them, including parallel travel with a small side gap.
    for(float t=0;t<limit;){
        t=min(limit,t+(d<.17f?.014f:.09f));
        float next=clearance(path.at(s+t),rear,observer);
        if(next<.46f&&next<d-.0001f)return max(0.f,t-.10f);
        d=next;
    }
    return 100;
}
void brake(Driver& car,float speed,float dt){
    bool slow=speed+.005f<car.speed||speed<.22f;
    car.brake+=((slow?1.f:0.f)-car.brake)*min(1.f,dt*12);
    car.speed=speed;
}
}
void Aisle::reset(const World& w){
    if(plan.enter.nodes.empty())plan.build(w.lanes[lot2::lane]);
    phase=Phase::Free;owner=-1;hold=Hold::None;
    s=wait=0;clock=0;committed=waiting=false;
}
bool Aisle::onRoad(int id)const{
    if(!controls(id))return true;
    return (phase==Phase::Enter&&s<6.65f)||(phase==Phase::Depart&&committed);
}
void Aisle::constrain(const Driver& c,float& speed,float& remaining)const{
    if(owner!=c.id||phase!=Phase::Approach)return;
    float d=max(0.f,entry-c.s);
    speed=min(speed,sqrtf(turningSpeed*turningSpeed+3.74f*d));
    remaining=min(remaining,d);
}
Step Aisle::pedestrian()const{return sample(walks[aisleWalker],float(clock));}
void Aisle::lamps(Driver& car)const{
    // Car instance flags reserve the low range [1..2] for brake intensity,
    // then groups of four for reverse, right, left and parked lights.
    bool right=phase==Phase::Approach||(phase==Phase::Enter&&s<7.6f)||phase==Phase::Depart;
    bool left=phase==Phase::Shift||phase==Phase::Reverse||(phase==Phase::Enter&&s>18.f);
    int lights=int(reversing())+2*int(right)+4*int(left)+8*int(parked());
    car.pose.flags=1+car.brake+4.f*lights;
}
void Aisle::advance(World& w,float dt,V observer){
    const auto& lane=w.lanes[lot2::lane];
    // An approaching walker has priority. Once the car has passed its
    // yield line, a NEW walker waits behind the paint until the tail clears.
    bool crossing=false;
    if(owner>=0){
        float x=w.fleet[owner].center().x-lot2::walkX;
        crossing=(phase==Phase::Enter&&x<4.04f&&x> -3.8f)||
                 (phase==Phase::Depart&&x> -4.39f&&x<3.8f);
    }
    auto onStrip=[](V p){return p.z< -12.43f&&p.z> -25.61f;};
    const auto& walk=walks[aisleWalker];
    auto walker=pedestrian();
    waiting=crossing&&!onStrip(walker.p)&&onStrip(sample(walk,float(clock+dt)).p);
    if(!waiting){
        clock+=dt;
        if(clock>=2*walker.period)clock-=2*walker.period;
        walker=pedestrian();
    }
    if(owner<0){
        for(const auto& c:w.fleet){
            if(c.route!=lot2::lane||c.hidden)continue;
            float rear=cars[c.model].rear;
            float start=lane.onRoad(plan.enter.at(0).centre(rear));
            if(start-c.s<.1f||start-c.s>16)continue;
            owner=c.id;phase=Phase::Approach;entry=start;
            join=lane.onRoad(plan.depart.nodes.back().pose.centre(rear));
            break;
        }
        if(owner<0)return;
    }
    auto& car=w.fleet[owner];
    if(phase==Phase::Approach){
        if(car.s<entry-.001f)return;
        phase=Phase::Enter;s=0;
    }
    if(phase==Phase::Shift||phase==Phase::Parked){
        wait=max(0.f,wait-dt);
        hold=phase==Phase::Shift?Hold::Gear:Hold::Stay;
        brake(car,0,dt);
        if(parked())car.brake=0;
        lamps(car);
        if(wait>0)return;
        phase=phase==Phase::Shift?Phase::Reverse:Phase::Depart;
        s=0;
    }
    const bool entering=phase==Phase::Enter,backing=phase==Phase::Reverse;
    const Path& path=entering?plan.enter:backing?plan.reverse:plan.depart;
    const float rear=cars[car.model].rear;
    float limit=phase==Phase::Depart?100.f:path.length()-s;
    hold=Hold::None;
    auto yield=[&](float ahead,Hold reason){
        if(ahead<limit){limit=max(0.f,ahead);hold=reason;}
    };
    float x=car.center().x-lot2::walkX;
    auto& crowd=*w.crowd;
    V walkerPos=walker.p+crowd.offset[aisleWalker];
    bool nearby=crowd.last>=0&&crowd.offset[aisleWalker].len()>.01f;
    if(onStrip(walker.p)||(nearby&&onStrip(walkerPos))){
        if(entering&&x>=4.04f)yield(x-4.19f,Hold::Walker);
        if(phase==Phase::Depart&&x<=-4.39f)yield((-x-4.55f)*.84f,Hold::Walker);
    }
    if(phase==Phase::Depart&&!committed){
        // Wait clear of the public lane. A released car becomes a leader
        // on that lane before its nose swings into through traffic.
        bool clear=true;
        for(auto& other:w.fleet)if(other.id!=owner&&other.route==car.route&&!other.hidden){
            float delta=other.s-join;
            if(delta> -48&&delta<8){clear=false;break;}
        }
        if(!clear)yield(mouth-s,Hold::Traffic);
        else if(s>=mouth-.03f)committed=true;
    }
    if(nearby)yield(playerLimit(path,s,rear,walkerPos,car.speed),Hold::Walker);
    yield(playerLimit(path,s,rear,observer,car.speed),Hold::Player);
    float cruise=backing?1.24f:entering?turningSpeed:2.38f;
    if(backing&&limit<1.7f)cruise=min(cruise,.39f+.56f*limit);
    float target=min(cruise,sqrtf((backing?1.92f:3.5f)*limit));
    if(limit<.4f)target=min(target,max(.065f,limit*3.85f));
    float speed=clamp(target,car.speed-4.65f*dt,car.speed+(backing?.89f:1.47f)*dt);
    float step=min(min(speed*dt,limit),path.length()-s);
    // Resolve the exact last substep too. At grazing angles the
    // closest corner can change between two prediction samples.
    if(step>0&&(observer-car.center()).len()<4){
        float after=clearance(path.at(s+step),rear,observer);
        if(after<0&&after<clearance(path.at(s),rear,observer)){
            hold=Hold::Player;step=speed=0;
        }
    }
    brake(car,limit<speed*dt?limit/max(dt,.00001f):speed,dt);
    s+=step;car.travel+=path.gear*step;
    auto axle=path.at(s);
    seatDriver(w,car,axle.centre(rear),axle.forward);
    car.pose.tint=1+axle.curvature;
    car.s=lane.onRoad(car.center());
    lamps(car);
    if(s<path.length()-.0001f)return;
    if(phase==Phase::Depart){
        car.s=join;car.pose.flags=1+car.brake;
        committed=false;owner=-1;phase=Phase::Free;hold=Hold::None;
    }else{
        phase=entering?Phase::Shift:Phase::Parked;
        wait=entering?1.25f:8.75f;car.speed=0;
    }
}
}
