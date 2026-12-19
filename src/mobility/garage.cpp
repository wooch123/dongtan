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
        float x=39.3f+bays[i]*2.65f;
        V parked=ramp(x,6.83f);
        trip.enter.bend(a,south,down,4.06f);
        // Move out from the wall before backing. The nose swings towards
        // the north kerb while the rear axle turns into the space.
        V start=ramp(32.8f,inLane),finish=ramp(40,-.69f);
        V diagonal=(finish-start).unit();
        trip.enter.bend(start,down,diagonal,9.f);
        trip.enter.bend(finish,diagonal,down,9.f);
        trip.reverse.gear=-1;
        trip.reverse.bend(ramp(x,-.69f),-down,across,4.62f);
        trip.enter.straight(trip.reverse.at(0).rear,down);
        trip.reverse.straight(parked,-across);
        trip.depart.straight(parked,-across);
        trip.depart.bend(ramp(x,outLane),-across,-down,4.24f);
        trip.depart.bend(b,-down,exit,4.28f);
    }
}
void Garage::reset(const World& w){
    if(plans[0].enter.nodes.empty())build(w);
    owner=-1;visit=issued=settled=fee=0;
    phase=Phase::Free;hold=Hold::None;
    merging=below=false;wait=duration=s=0;
    in.setup(w,mouthIn,-1);out.setup(w,mouthOut,1);
}
bool Garage::onRoad(int id)const{
    if(id!=controlled())return true;
    return (phase==Phase::Enter&&s<7.5f)||(phase==Phase::Depart&&merging);
}
void Garage::constrain(const Driver& c,float& speed,float& limit)const{
    if(owner!=c.id||phase!=Phase::Approach)return;
    float remaining=max(0.f,entry-c.s);
    speed=min(speed,sqrtf(2.5f*2.5f+3.8f*remaining));
    limit=min(limit,remaining);
}
void Garage::advance(World& w,float dt,V player){
    const auto& lane=w.lanes[lot2::lane];
    if(phase==Phase::Free&&in.arm.angle==0&&out.arm.angle==0){
        for(auto& c:w.fleet){
            if(c.hidden||c.route!=lot2::lane||c.id==w.crowd->aisle.owner||c.id==w.crowd->aisle.staged)continue;
            float rear=cars[c.model].rear;
            float start=lane.onRoad(plan().enter.at(0).centre(rear));
            if(start-c.s<.05f||start-c.s>19)continue;
            entry=start;join=lane.onRoad(plan().depart.nodes.back().pose.centre(rear));
            owner=c.id;phase=Phase::Approach;duration=0;fee=0;
            in.setup(w,mouthIn,-1);out.setup(w,mouthOut,1);
            break;
        }
    }
    auto car=owner<0?nullptr:&w.fleet[owner];
    bool hadTicket=in.accepted,paid=out.accepted;
    in.update(dt,pedestrian,phase==Phase::Enter?car:nullptr,true);
    out.update(dt,pedestrian,phase==Phase::Depart?car:nullptr,in.accepted&&in.passed);
    if(!car)return;
    if(!hadTicket&&in.accepted)++issued;
    if(in.accepted&&out.screen==Display::Idle)duration+=dt;
    if(out.screen!=Display::Idle&&!fee)fee=500*max(1,int(ceilf(duration/30.f)));
    if(!paid&&out.accepted)++settled;
    auto& c=*car;
    if(phase==Phase::Approach){
        if(c.s<entry-.001f)return;
        phase=Phase::Enter;s=0;
    }
    if(phase==Phase::Shift||phase==Phase::Parked){
        wait-=dt;
        bool gear=phase==Phase::Shift;
        hold=gear?Hold::Gear:Hold::Stay;
        c.brake=gear||wait<1?1.f:0.f;
        c.pose.flags=1+c.brake+(gear?16+(wait<.68f?4.f:0.f):wait>1?32.f:0.f);
        if(wait>0)return;
        phase=gear?Phase::Reverse:Phase::Depart;s=0;
    }
    bool entering=phase==Phase::Enter,backing=phase==Phase::Reverse,leaving=phase==Phase::Depart;
    float rear=cars[c.model].rear;
    V here=garageLocal(c.center());
    auto& route=path();
    float left=route.length()-s;
    float limit=leaving?100.f:left;
    hold=Hold::None;
    auto yield=[&](float gap,Hold reason){
        if(gap<limit){limit=max(0.f,gap);hold=reason;}
    };
    if(!backing){
        auto& gate=entering?in:out;
        float until=gate.side*(here.x-gate.x);
        if(!gate.passed&&(!gate.accepted||gate.arm.angle<.999f))
            yield(until-stop,Hold::Access);
    }
    if(leaving&&!merging){
        // Hold above the change of grade until a full gap is available.
        // Once committed, reserve the portion of the lane swept by the turn.
        bool clear=true;
        for(auto& other:w.fleet){
            if(other.route!=c.route||other.id==owner||other.hidden||!w.crowd->onRoad(other.id))continue;
            float gap=other.s-join;
            if(gap> -54&&gap<8.8f){clear=false;break;}
        }
        constexpr float refuge=2.95f;
        if(!clear)yield(here.x-refuge,Hold::Traffic);
        else if(here.x<=refuge+.05f)merging=true;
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
    below=garageLocal(c.center()).x>3.f;
    bool right=(entering&&s<9)||(leaving&&left<16);
    bool leftLamp=backing||(entering&&left<8)||(leaving&&s<6);
    c.pose.flags=1+c.brake+4.f*(int(backing)+2*int(right)+4*int(leftLamp));
    if(s<route.length()-.0001f)return;
    if(leaving){
        c.s=join;c.pose.flags=1+c.brake;
        ++visit;owner=-1;phase=Phase::Free;merging=below=false;
    }else{
        c.speed=0;phase=entering?Phase::Shift:Phase::Parked;
        wait=entering?1.17f:9.f+float(c.id%5);
    }
}
bool Garage::obstructs(const World& w,V p)const{
    if(!w.live||w.lastTime<0)return false;
    if(in.blocks(p)||out.blocks(p))return true;
    if(controlled()<0)return false;
    auto& c=w.fleet[owner];
    return !c.hidden&&c.fromBody(p).len()<.30f;
}
void follow(World& w,float time,Layer layer,V p){
    auto& g=w.crowd->garage;
    g.pedestrian=layer==Layer::garage?p:V{800,800};
    w.simulate(time,observer(layer,p));
    g.pedestrian={800,800};
}
}
