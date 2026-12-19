#include "aisle.hpp"
#include "crowd.hpp"

namespace village::mobility {
using Phase=ParkingPhase;
namespace {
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
}
float parkingLimit(const Path& path,float s,float rear,V observer,float speed,float margin){
    auto here=path.at(s);
    if((here.rear-observer).len()>13)return 100;
    float d=clearance(here,rear,observer);
    float limit=min(path.length()-s,2.2f+speed*speed/3);
    // A person beside a stationary bumper can back out. Allow motion
    // away from them, including parallel travel with a small side gap.
    for(float t=0;t<limit;){
        t=min(limit,t+(d<.17f?.014f:.09f));
        float next=clearance(path.at(s+t),rear,observer);
        if(next<margin&&next<d-.0001f)return max(0.f,t-.10f);
        d=next;
    }
    return 100;
}
namespace {
void brake(Driver& car,float speed,float dt){
    bool slow=speed+.005f<car.speed||speed<.22f;
    car.brake+=((slow?1.f:0.f)-car.brake)*min(1.f,dt*12);
    car.speed=speed;
}
}
void Aisle::selectBay(bool spare){
    if(second==spare)return;
    std::swap(plan,standby);
    second=spare;
}
void Aisle::startVisit(World& w){
    auto& car=w.fleet[owner];
    ++arrivals;
    phase=Phase::Parked;
    s=plan.reverse.length();
    shopper.begin(w,car);
    wait=shopper.id>=0?1.34f+.077f*(car.id%6):8.75f;
    car.speed=car.brake=0;
    lamps(car);
}
bool Aisle::admit(World& w,V observer,bool spare){
    int route=portal?Portal::route:lot2::lane;
    const auto& lane=w.lanes[route];
    if(spare){
        // Decline the reservation rather than queue across the pavement.
        // The next through car continues along its ordinary lane.
        V p=observer-V{lot2::spareX,lot2::wheelStop+1.76f};
        if(p.x> -2.33f&&p.x<1.34f&&fabsf(p.z)<2.97f)return false;
    }
    const auto& target=spare?standby:plan;
    for(const auto& c:w.fleet){
        if(c.route!=route||c.hidden||c.id==owner||c.id==staged)continue;
        float rear=cars[c.model].rear;
        float start=lane.onRoad(target.enter.at(0).centre(rear));
        if(start-c.s<.1f||start-c.s>16)continue;
        if(spare){
            staged=owner;
            selectBay(true);
        }
        owner=c.id;phase=Phase::Approach;entry=start;
        join=lane.onRoad(plan.depart.nodes.back().pose.centre(rear));
        offer=0;committed=false;hold=Hold::None;
        return true;
    }
    return false;
}
void Aisle::reset(const World& w){
    selectBay(false);
    staged=-1;arrivals=0;offer=0;
    if(plan.enter.nodes.empty()){
        if(portal)portal->build(w,plan);
        else{
            plan.build(w.lanes[lot2::lane]);
            standby.build(w.lanes[lot2::lane],lot2::spareX);
        }
    }
    if(portal)portal->reset();
    shopper.reset();
    phase=Phase::Free;owner=-1;hold=Hold::None;
    s=wait=0;clock=0;committed=waiting=false;
}
bool Aisle::onRoad(int id)const{
    if(!controls(id))return true;
    if(id==staged)return false;
    return (phase==Phase::Enter&&s<6.65f)||(phase==Phase::Depart&&committed);
}
void Aisle::constrain(const Driver& c,float& speed,float& remaining)const{
    if(owner!=c.id||phase!=Phase::Approach)return;
    float d=max(0.f,entry-c.s);
    speed=min(speed,sqrtf(turningSpeed*turningSpeed+3.74f*d));
    remaining=min(remaining,d);
}
Step Aisle::pedestrian()const{return sample(walks[portal?gateWalker:aisleWalker],float(clock));}
void Aisle::lamps(Driver& car)const{
    // Car instance flags reserve the low range [1..2] for brake intensity,
    // then groups of four for reverse, right, left and parked lights.
    bool right=phase==Phase::Approach||(phase==Phase::Enter&&s<8.f)||
               (phase==Phase::Depart&&(!portal||s<12||s>plan.depart.length()-27));
    if(portal&&phase==Phase::Enter&&s>plan.enter.length()-36&&s<plan.enter.length()-23)right=true;
    bool left=phase==Phase::Shift||phase==Phase::Reverse||(phase==Phase::Enter&&s>plan.enter.length()-7.7f);
    if(portal&&phase==Phase::Depart&&s>18&&s<42)left=true;
    int lights=int(reversing())+2*int(right)+4*int(left)+8*int(parked());
    car.pose.flags=1+car.brake+4.f*lights;
}
void Aisle::advance(World& w,float dt,V observer){
    int route=portal?Portal::route:lot2::lane;
    const auto& lane=w.lanes[route];
    size_t pedestrianId=portal?gateWalker:aisleWalker;
    if(portal)portal->move(dt,observer,owner<0?nullptr:&w.fleet[owner]);
    // An approaching walker has priority. Once the car has passed its
    // yield line, a NEW walker waits behind the paint until the tail clears.
    bool crossing=false;
    if(owner>=0){
        V p=w.fleet[owner].center();
        if(portal){
            float z=portal->along(p);
            crossing=(phase==Phase::Enter&&z>7.1f&&z<15.3f)||
                     (phase==Phase::Depart&&z<15.66f&&z>7.35f);
        }else{
            float x=p.x-lot2::walkX;
            crossing=(phase==Phase::Enter&&x<4.04f&&x> -3.8f)||
                     (phase==Phase::Depart&&x> -4.39f&&x<3.8f);
        }
    }
    auto onStrip=[&](V p){return portal?portal->strip(p):p.z< -12.43f&&p.z> -25.61f;};
    const auto& walk=walks[pedestrianId];
    auto walker=pedestrian();
    waiting=crossing&&!onStrip(walker.p)&&onStrip(sample(walk,float(clock+dt)).p);
    if(!waiting){
        clock+=dt;
        if(clock>=2*walker.period)clock-=2*walker.period;
        walker=pedestrian();
    }
    if(owner<0&&!admit(w,observer,false))return;
    auto& car=w.fleet[owner];
    if(phase==Phase::Approach){
        if(car.s<entry-.001f)return;
        phase=Phase::Enter;s=0;
    }
    if(phase==Phase::Shift||phase==Phase::Parked){
        if(shopper.id>=0){
            shopper.advance(dt,observer);
            // Some drivers stay in the car after returning. Only offer
            // the adjacent bay once their driver-side door is latched.
            if(shopper.id<0&&!second&&arrivals%3==2)offer=31.f;
        }else if(offer>0){
            offer=max(0.f,offer-dt);
            if(offer<30.75f&&admit(w,observer,true))return;
        }else wait=max(0.f,wait-dt);
        hold=phase==Phase::Shift?Hold::Gear:Hold::Stay;
        brake(car,0,dt);
        if(shopper.blocked)hold=Hold::Player;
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
    auto& crowd=*w.crowd;
    V walkerPos=walker.p+crowd.offset[pedestrianId];
    bool nearby=crowd.last>=0&&crowd.offset[pedestrianId].len()>.01f;
    bool crossingNow=onStrip(walker.p)||(nearby&&onStrip(walkerPos));
    if(portal){
        float z=portal->along(car.center());
        if(entering&&portal->in.angle<.999f&&s<portal->gateIn)
            yield(portal->gateIn-3.47f-rear-s,Hold::Access);
        if(phase==Phase::Depart&&portal->out.angle<.999f&&s<portal->gateOut)
            yield(portal->gateOut-3.47f-rear-s,Hold::Access);
        if(crossingNow){
            if(entering&&z<=7.1f)yield(6.91f-z,Hold::Walker);
            if(phase==Phase::Depart&&z>=15.66f)yield(portal->stopOut-s,Hold::Walker);
        }
    }else if(crossingNow){
        float x=car.center().x-lot2::walkX;
        if(entering&&x>=4.04f)yield(x-4.19f,Hold::Walker);
        if(phase==Phase::Depart&&x<=-4.39f)yield((-x-4.55f)*.84f,Hold::Walker);
    }
    if(phase==Phase::Depart&&!committed){
        // Wait clear of the public lane. A released car becomes a leader
        // on that lane before its nose swings into through traffic.
        float mouth=portal?portal->stopOut:13.12f+(second?lot2::stallX-lot2::spareX:0);
        bool clear=true;
        // The other parked car projects onto the same lane but is off-road.
        for(auto& other:w.fleet)if(other.id!=owner&&other.id!=staged&&other.route==car.route&&!other.hidden){
            float delta=other.s-join;
            if(delta>(portal?-61.f:-48.f)&&delta<8){clear=false;break;}
        }
        if(!clear)yield(mouth-s,Hold::Traffic);
        else if(s>=mouth-.03f&&(!portal||!crossingNow))committed=true;
    }
    if(nearby)yield(parkingLimit(path,s,rear,walkerPos,car.speed),Hold::Walker);
    yield(parkingLimit(path,s,rear,observer,car.speed),Hold::Player);
    float cruise=backing?1.24f:entering?turningSpeed:2.38f;
    if(backing&&!portal)cruise-=.037f*((car.id*11)%5);
    if(portal&&!backing){
        // Open up on the access road, easing off at the row and booth.
        float room=entering?min(s-28,plan.enter.length()-37-s):
                            min(s-43,portal->gateOut-8-s);
        cruise=turningSpeed+1.67f*clamp(room/5.f,0.f,1.f);
    }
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
        if(staged>=0){
            // The first car cleared the aisle. Resume the second car from
            // its unchanged axle position, then allow its driver to alight.
            owner=staged;staged=-1;
            selectBay(true);
            join=lane.onRoad(plan.depart.nodes.back().pose.centre(cars[w.fleet[owner].model].rear));
            startVisit(w);
        }else selectBay(false);
    }else{
        phase=entering?Phase::Shift:Phase::Parked;
        car.speed=0;
        wait=entering?1.25f:8.75f;
        if(!portal){
            // Stable variation on repeat plays, independent of frame rate.
            if(entering)wait=1.08f+.065f*((car.id*5+6)%7);
            else if(staged>=0){
                // Both are now parked. Keep the newcomer stationary while
                // the older reservation gets the shared aisle back.
                car.brake=0;lamps(car);
                std::swap(staged,owner);
                selectBay(false);
                s=plan.reverse.length();wait=1.82f;
                join=lane.onRoad(plan.depart.nodes.back().pose.centre(cars[w.fleet[owner].model].rear));
            }else startVisit(w);
        }
    }
}
}
