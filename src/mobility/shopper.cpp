#include "shopper.hpp"

namespace village::mobility {
namespace {
constexpr float ramp=.42f,curve=.345f;
float ease(float time,float a,float b){
    float u=clamp((time-a)/(b-a),0.f,1.f);
    return u*u*(3-2*u);
}
V turn(V from,V to,float t){
    float yaw=atan2f(cross(from,to),dot(from,to))*t;
    return from*cosf(yaw)+from.left()*sinf(yaw);
}
constexpr float doorRadius=.444f,personal=.675f;
}

float ShopperPose::separation(V q)const{
    float gap=100;
    if(angle>.001f)gap=(nearest(q,hinge,edge)-q).len()-doorRadius;
    if(visible())gap=min(gap,(q-p).len()-personal);
    return gap;
}

void Shopper::begin(const World& world,const Driver& c){
    reset();
    if(shop.art!=53||shop.width<1||shop.depth<.62f||shop.outward.z<.97f)return;
    car=c.center();
    side=car+V{-1.414f,-.36f};
    // Walk through the centre of the gap between two pairs of stops.
    // Follow the apron behind the bumper, leaving the doorway itself free.
    stop=shop.centre+shop.outward*min(shop.depth,.697f)+shop.outward.left()*(.5f*shop.width+.51f);
    if(stop.x-side.x<curve||stop.x-side.x>4||side.z-stop.z<2||side.z-stop.z>5)return;
    pace=1.08f+.047f*((c.id*7+1)%6);
    dwell=4.53f+.52f*((c.id*13+5)%7);
    walkTime=(side.z-stop.z+stop.x-side.x-.4f*curve)/pace+ramp;
    // Reject obstructed paths at load/arrival, including the door arc.
    // Never spawn a substitute person at the shop when access is blocked.
    for(float t=0;t<arrival()+.05f;t+=.045f){
        const auto a=sample(t);
        if(!world.clear(a.p,.353f))return;
        if(t<transfer){
            for(int j=0;j<=6;j++)if(!world.clear(a.hinge+(a.edge-a.hinge)*(j/6.f),.156f))return;
        }else if(c.fromBody(a.p).len()<.35f)return;
    }
    pose=sample(0);id=c.id;
}

ShopperPose Shopper::sample(float seconds)const{
    ShopperPose a;
    float t=min(seconds,duration()-seconds);
    bool back=seconds>arrival()+dwell;
    a.hinge=car+hinge;
    // The same joint track plays in reverse for boarding. Both feet and
    // the driver's shoulder clear the pillar before the latch can move.
    float open=ease(t,.69f,1.61f),close=ease(t,3.01f,3.92f);
    a.angle=openAngle*(open-close);
    a.edge=car+swing(latch,a.angle);
    float out=ease(t,1.36f,2.73f),step=ease(t,2.26f,3.03f);
    float rise=ease(t,1.79f,2.89f);
    a.seat=1-rise;
    a.duck=ease(t,1.04f,1.89f)*(1-ease(t,2.25f,2.94f));
    a.reach=ease(t,.38f,.88f)*(1-ease(t,1.69f,2.53f))+
            ease(t,2.63f,3.02f)*(1-ease(t,3.79f,4.07f));
    a.p=car+V{-.458f-.956f*out,.172f-.053f*out-.479f*step};
    a.dir=turn({0,1},{-1,0},ease(t,1.03f,2.04f));
    a.dir=turn(a.dir,{.045f,1},ease(t,2.24f,3.06f));
    a.glance=.36f*ease(t,.2f,.72f)-.67f*ease(t,2.35f,3.14f);
    a.glance*=1-ease(t,3.38f,4.16f);
    V down{0,-1},east{1,0};
    if(t<transfer){
        a.dir=turn(a.dir,back?-down:down,ease(t,3.41f,4.36f));
        return a;
    }
    float tau=clamp(t-transfer,0.f,walkTime),edge=min(tau,walkTime-tau);
    float d=pace*(edge<ramp?.5f*edge*edge/ramp:edge-.5f*ramp);
    float length=(walkTime-ramp)*pace;
    if(tau>walkTime*.5f)d=length-d;
    float bend=side.z-stop.z-curve;
    auto at=[&](float s){
        if(s<bend)return side+down*s;
        if(s>bend+1.6f*curve)return stop-east*(length-s);
        float r=(s-bend)/(1.6f*curve);
        return V{side.x+curve*r*r,stop.z+curve*(1-r)*(1-r)};
    };
    a.p=at(d);
    V facing=(at(d+.156f)-at(d-.156f)).unit();
    a.metres=back?2*length-d:d;
    a.motion=clamp(edge/ramp,0.f,1.f);
    a.dir=back?-facing:turn({.045f,1},facing,ease(t,3.41f,4.36f));
    // Notice the fascia before stopping. Pivot in place without
    // resetting stride phase during either turn.
    float pause=seconds-arrival();
    V toShop=(shop.centre-stop).unit();
    if(!back){
        a.dir=turn(a.dir,toShop,ease(pause,-.29f,.58f));
        a.dir=turn(a.dir,-east,ease(pause,dwell-.94f,dwell));
    }
    a.lookUp=ease(pause,-.57f,.67f)*(1-ease(pause,dwell-1.91f,dwell-.84f));
    a.glance=.33f*sinf(pause*1.83f)*a.lookUp;
    return a;
}

void Shopper::advance(float dt,V observer){
    if(id<0)return;
    float next=min(duration(),time+dt);
    // There is room for only one person between the rear bumper and
    // the glass. Leave a route past the corner even if the other person
    // turns back towards the stall. Backstep along the checked curve,
    // never through a wall or the person we are yielding to.
    bool inApron=observer.z<car.z-1.91f&&observer.z>stop.z-1.18f&&
                 observer.x>side.x-.63f&&observer.x<stop.x+.91f;
    float holdLine=transfer+.59f;
    bool yielding=inApron&&next>=holdLine&&time<arrival();
    if(yielding)next=time>holdLine?max(holdLine,time-dt*.72f):time;
    auto proposed=sample(next);
    float before=pose.separation(observer),after=proposed.separation(observer);
    blocked=(after<.029f&&after<before)||next==time;
    if(blocked){
        pose.motion=max(0.f,pose.motion-5*dt);
        return;
    }
    if(yielding)proposed.motion*=.72f;
    proposed.motion=min(proposed.motion,pose.motion+dt*5);
    pose=proposed;time=next;
    if(time>=duration())reset();
}
bool Shopper::push(V& p)const{
    if(id<0||!pose.visible())return false;
    bool hit=false;
    auto resolve=[&](V base,float radius){
        V delta=p-base;
        float distance=delta.len();
        if(distance>=radius)return;
        p=base+(distance<.00001f?V{-1,0}:delta.unit())*(radius+.0005f);
        hit=true;
    };
    if(pose.angle>.001f)resolve(nearest(p,pose.hinge,pose.edge),doorRadius);
    resolve(pose.p,personal);
    return hit;
}
}
