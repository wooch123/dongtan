#include "garage.hpp"
#include "crowd.hpp"

namespace village::mobility::levels {
using Phase=ParkingPhase;
namespace {
const V down=-daeun::east,across=-daeun::north;
constexpr float inLane=-1.55f,outLane=1.55f;
void alignCar(const World& w,Driver& c,Axle a){
    auto body=cars[c.model];
    V u=a.forward,v=-u.left(),p=a.centre(body.rear);
    auto height=[&](V t){
        V q=garageLocal(t);
        return q.x<=0?w.ground(t):q.x<run?rampHeight(w,q.x,q.z):slab(w);
    };
    auto h=[&](float along,float side){return height(p+u*along+v*(body.track*side));};
    float fl=h(body.front,-1),fr=h(body.front,1),rl=h(-body.rear,-1),rr=h(-body.rear,1);
    float rise=(fl+fr-rl-rr)/((body.front+body.rear)*2);
    float roll=(fr+rr-fl-rl)/(4*body.track);
    auto& m=c.pose;
    m.x=P(v,roll);m.z=P(u,rise);m.y=cross(m.z,m.x).unit();
    m.p=P(p,(rl+rr)*.5f+body.rear*rise-.004f);
    m.motion=c.travel;m.tint=1+a.curvature;
}
}
void Garage::build(const World& w){
    const auto& lane=w.lanes[lot2::lane];
    // Follow the tangent of the southbound road at each driveway.
    auto turn=[&](float z){
        V p=ramp(0,z);
        float t=lane.onRoad(p);
        V a=lane.point(t),u=(lane.point(t+1)-lane.point(t-1)).unit();
        V corner=a+u*(cross(p-a,down)/cross(u,down));
        return std::pair{corner,u};
    };
    auto [a,south]=turn(inLane);
    auto [b,exit]=turn(outLane);
    for(size_t i=0;i<std::size(bays);i++){
        auto& trip=plans[i];
        // Keep the rear axle short of the wheel stops. Use an open bay on
        // the left to clear the inside rear corner when pulling out.
        float x=stall(int(i));
        V parked=ramp(x,6.61f);
        trip.enter.bend(a,south,down,4.06f);
        // Move out from the wall before backing. The nose swings towards
        // the north kerb while the rear axle turns into the space.
        V start=ramp(32.8f,inLane),finish=ramp(42,-.91f);
        V diagonal=(finish-start).unit();
        trip.enter.bend(start,down,diagonal,15.f);
        trip.enter.bend(finish,diagonal,down,15.f);
        trip.reverse.gear=-1;
        trip.reverse.bend(ramp(x,-.91f),-down,across,4.62f);
        trip.enter.straight(trip.reverse.at(0).rear,down);
        trip.reverse.straight(parked,-across);
        trip.depart.straight(parked,-across);
        trip.depart.bend(ramp(x,outLane),-across,-down,4.24f);
        trip.depart.bend(b,-down,exit,4.28f);
    }
}
void Garage::reset(const World& w){
    if(plans[0].enter.nodes.empty())build(w);
    for(auto& r:slots)r={};
    bookings=visit=issued=settled=fee=next=0;
    eligibleAfter.assign(w.fleet.size(),0.f);
    accepting=true;
    in.setup(w,mouthIn,-1);out.setup(w,mouthOut,1);
}
int Garage::focus()const{
    // Follow the next parking manoeuvre, then the oldest occupied bay.
    int selected=next,rank=100;
    for(int i=0;i<capacity;i++){
        const auto& r=slots[i];
        if(r.owner<0)continue;
        int priority=r.phase==Phase::Reverse?0:r.phase==Phase::Shift?1:r.phase==Phase::Enter?2:
            r.phase==Phase::Parked?3:r.phase==Phase::Approach?4:5;
        if(priority<rank||(priority==rank&&r.number<slots[selected].number)){
            selected=i;rank=priority;
        }
    }
    return selected;
}
void Garage::leftSurfaceLot(const Driver& c){
    // A returning shopper passes the underground entrance on the same
    // road. Keep this driver in traffic until beyond the next junction.
    eligibleAfter[c.id]=c.travel+138.f;
}
void Garage::reserve(const World& w){
    if(!accepting||bookings-visit>=capacity)return;
    // Leave the next driver in normal traffic until the short entrance
    // throat has cleared. Do not form a queue across the sidewalk.
    for(const auto& r:slots)if(r.phase==Phase::Approach||
        (r.phase==Phase::Enter&&garageLocal(w.fleet[r.owner].center()).x<2.9f))return;
    int bay=next;
    while(slots[bay].owner>=0)bay=(bay+1)%capacity;
    const auto& lane=w.lanes[lot2::lane];
    const auto& plan=plans[bay];
    const Driver* lead=nullptr;
    float nearest=19.f,start=0;
    for(const auto& c:w.fleet){
        if(c.route!=lot2::lane||c.hidden||find(c.id)||c.travel<eligibleAfter[c.id]||
           w.crowd->aisle.owner==c.id||w.crowd->aisle.staged==c.id)continue;
        float position=lane.onRoad(plan.enter.at(0).centre(cars[c.model].rear));
        float gap=position-c.s;
        if(gap<.05f||gap>nearest)continue;
        lead=&c;start=position;nearest=gap;
    }
    if(!lead)return;
    auto& r=slots[bay];
    r.owner=lead->id;r.phase=Phase::Approach;r.number=++bookings;
    r.entry=start;
    r.join=lane.onRoad(plan.depart.nodes.back().pose.centre(cars[lead->model].rear));
    next=(bay+1)%capacity;
}
void Garage::constrain(const Driver& c,float& speed,float& limit)const{
    const auto* r=find(c.id);
    if(!r||r->phase!=Phase::Approach)return;
    float remaining=max(0.f,r->entry-c.s);
    speed=min(speed,sqrtf(2.5f*2.5f+3.8f*remaining));
    limit=min(limit,remaining);
}
void Garage::operate(const World& w,PayGate& gate,float dt){
    bool arrival=gate.side<0;
    if(gate.passed&&gate.arm.angle==0){
        gate.setup(w,gate.x,gate.side);
        if(!arrival)fee=0;
    }
    // Reuse the reader only after the previous vehicle's tail has
    // cleared and the arm has closed. Never inherit another car's payment.
    Reservation* active=nullptr;
    float closest=15.f;
    for(auto& r:slots){
        if(r.owner<0)continue;
        if(gate.driver>=0){
            if(r.owner==gate.driver)active=&r;
            continue;
        }
        if(arrival?r.phase!=Phase::Enter||r.ticket:r.phase!=Phase::Depart||!r.ticket||r.paid)continue;
        float d=gate.side*(garageLocal(w.fleet[r.owner].center()).x-gate.x);
        if(d>0&&d<closest){active=&r;closest=d;}
    }
    if(active&&gate.driver<0)gate.driver=active->owner;
    const Driver* c=active?&w.fleet[active->owner]:nullptr;
    gate.update(dt,pedestrian,c,arrival||(active&&active->ticket));
    if(!active)return;
    if(arrival){
        if(gate.accepted&&!active->ticket){active->ticket=true;++issued;}
    }else{
        if(gate.screen!=Display::Idle&&!active->fee)
            fee=active->fee=500*clamp(int(ceilf(active->duration/30.f)),1,19);
        if(gate.accepted&&!active->paid){active->paid=true;++settled;}
    }
}
bool Garage::turningClear(const World& w,int i,bool departing)const{
    // The nose crosses the opposite lane at the stall. A straight car
    // already in this interval passes first. The neighbouring stalls
    // are far enough apart to operate their own turns concurrently.
    for(int k=0;k<capacity;k++){
        const auto& other=slots[k];
        if(k==i||!other.controlled()||other.phase==Phase::Parked)continue;
        float dx=garageLocal(w.fleet[other.owner].center()).x-stall(i);
        if(other.phase==Phase::Depart&&dx> -8.f&&dx<(departing?6.5f:12.8f))return false;
        if(departing&&other.phase==Phase::Enter&&dx> -11.8f&&dx<5.f)return false;
    }
    return true;
}
int Garage::advance(World& w,float dt,V player){
    reserve(w);
    operate(w,in,dt);operate(w,out,dt);
    int returned=-1;
    for(int i=0;i<capacity;i++){
        auto& r=slots[i];
        if(r.owner<0)continue;
        if(r.ticket&&!r.fee)r.duration+=dt;
        int id=r.owner;
        drive(w,i,dt,player);
        if(r.owner<0)returned=id;
    }
    return returned;
}
void Garage::drive(World& w,int i,float dt,V player){
    auto& r=slots[i];
    auto& c=w.fleet[r.owner];
    auto& phase=r.phase;
    auto& hold=r.hold;
    auto& s=r.s;
    const auto& plan=plans[i];
    const auto& lane=w.lanes[lot2::lane];
    if(phase==Phase::Approach){
        if(c.s<r.entry-.001f)return;
        phase=Phase::Enter;s=0;
    }
    if(phase==Phase::Shift||phase==Phase::Parked){
        r.wait=max(0.f,r.wait-dt);
        bool gear=phase==Phase::Shift;
        hold=gear?Hold::Gear:Hold::Stay;
        c.brake=gear||r.wait<1?1.f:0.f;
        c.pose.flags=1+c.brake+(gear?16+(r.wait<.68f?4.f:0.f):r.wait>1?32.f:0.f);
        if(r.wait>0)return;
        if(!turningClear(w,i,!gear)){hold=Hold::Traffic;return;}
        phase=gear?Phase::Reverse:Phase::Depart;s=0;
    }
    bool entering=phase==Phase::Enter,backing=phase==Phase::Reverse,leaving=phase==Phase::Depart;
    float rear=cars[c.model].rear;
    V here=garageLocal(c.center());
    const auto& route=entering?plan.enter:backing?plan.reverse:plan.depart;
    float left=route.length()-s;
    float limit=leaving?100.f:left;
    hold=Hold::None;
    auto yield=[&](float gap,Hold reason){
        if(gap<limit){limit=max(0.f,gap);hold=reason;}
    };
    if(!backing){
        const auto& gate=entering?in:out;
        float until=gate.side*(here.x-gate.x);
        bool released=entering?r.ticket:r.paid;
        if(!released||(gate.driver==r.owner&&!gate.passed&&gate.arm.angle<.999f))
            yield(until-stop,Hold::Access);
    }
    for(int k=0;k<capacity;k++){
        const auto& other=slots[k];
        if(k==i||!other.controlled()||other.phase==Phase::Parked)continue;
        const auto& ahead=w.fleet[other.owner];
        float x=garageLocal(ahead.center()).x;
        if(entering){
            if(other.number<r.number&&(other.phase==Phase::Enter||other.phase==Phase::Shift||other.phase==Phase::Reverse)){
                // Leave space behind the stall before the leader reverses.
                float end=plans[k].enter.length()-6.59f-6.f;
                float safe=other.phase==Phase::Enter?min(end,other.s-6.18f):end;
                yield(safe-s,Hold::Traffic);
            }
            if(other.phase==Phase::Depart&&other.s<11.5f&&here.x<stall(k))
                yield(stall(k)-12.25f-here.x,Hold::Traffic);
        }
        if(leaving){
            if(other.phase==Phase::Depart&&x<here.x)
                yield(here.x-x-6.25f,Hold::Traffic);
            if(other.phase==Phase::Reverse&&here.x>stall(k))
                yield(here.x-stall(k)-13.f,Hold::Traffic);
        }
    }
    if(leaving&&!r.merging){
        // Hold above the change of grade until a full gap is available.
        // Once committed, reserve the portion of the lane swept by the turn.
        bool clear=true;
        for(auto& other:w.fleet){
            if(other.route!=c.route||other.id==r.owner||other.hidden||!w.crowd->onRoad(other.id))continue;
            float gap=other.s-r.join;
            if(gap> -54&&gap<8.8f){clear=false;break;}
        }
        constexpr float refuge=2.95f;
        if(!clear)yield(here.x-refuge,Hold::Traffic);
        else if(here.x<=refuge+.05f)r.merging=true;
    }
    auto protect=[&](V p){yield(parkingLimit(route,s,rear,p,c.speed,.074f),Hold::Player);};
    if(here.x<4.5f)protect(player);
    protect(pedestrian);
    float cruise=backing?1.22f:2.57f;
    if(!backing)cruise+=1.13f*clamp(min(here.x-9.f,leaving?s-8:left-4)*.22f,0.f,1.f);
    float target=min(cruise,sqrtf((backing?1.88f:3.46f)*limit));
    if(limit<.4f)target=min(target,max(.069f,limit*3.95f));
    float speed=clamp(target,c.speed-4.9f*dt,c.speed+(backing?.87f:1.56f)*dt);
    float step=min(min(limit,left),speed*dt);
    if(step<speed*dt&&limit<left)speed=step/dt;
    c.brake+=((speed<.18f||speed+.004f<c.speed?1.f:0.f)-c.brake)*min(1.f,dt*12);
    c.speed=speed;s+=step;c.travel+=step*route.gear;
    auto a=route.at(s);
    alignCar(w,c,a);
    c.s=lane.onRoad(c.center());
    r.below=garageLocal(c.center()).x>3.f;
    bool right=(entering&&s<9)||(leaving&&left<16);
    bool leftLamp=backing||(entering&&left<8)||(leaving&&s<6);
    c.pose.flags=1+c.brake+4.f*(int(backing)+2*int(right)+4*int(leftLamp));
    if(s<route.length()-.0001f)return;
    if(leaving){
        c.s=r.join;c.pose.flags=1+c.brake;
        ++visit;r={};
    }else{
        c.speed=0;phase=entering?Phase::Shift:Phase::Parked;
        r.wait=entering?1.17f:(i==0?21.f:13.f)+float(c.id%5)*1.65f;
    }
}
bool Garage::obstructs(const World& w,V p)const{
    if(!w.live)return false;
    if(in.blocks(p)||out.blocks(p))return true;
    for(auto& r:slots)if(r.controlled()){
        const auto& c=w.fleet[r.owner];
        if(!c.hidden&&c.fromBody(p).len()<.30f)return true;
    }
    return false;
}
void follow(World& w,float time,Layer layer,V p){
    auto& g=w.crowd->garage;
    g.pedestrian=layer==Layer::garage?p:V{800,800};
    w.simulate(time,observer(layer,p));
    g.pedestrian={800,800};
}
}
