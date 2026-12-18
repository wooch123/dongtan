#include "portal.hpp"

namespace village::mobility {
namespace {
V intersection(V a,V u,V b,V v){
    return a+u*(cross(b-a,v)/cross(u,v));
}
}
void Portal::build(const World& w,ParkingPlan& plan){
    // Build from the same three road spurs and residential parking row
    // as the markings. No building geometry or address data is needed.
    road=entrance(w,id);
    auto links=drives(w);
    V a=links[3].b,west=(links[5].b-a).unit(),back=west.left();
    V south=road.axis;
    V start=road.at(0,-2.23f),end=road.at(0,2.23f);
    V inbound=road.at(road.length,-2.23f),outbound=road.at(road.length,2.23f);
    V down=(a+west*1.43f-inbound).unit(),up=(outbound-a+west*1.43f).unit();
    const auto& lane=w.lanes[route];
    float s=lane.onRoad(road.start);
    V on=lane.point(s),east=(lane.point(s+12)-lane.point(s-12)).unit();
    V bay=a+west*(19.f+2.66f*2.5f);
    stall=bay+back*7.27f;
    plan={};
    auto& enter=plan.enter;
    enter.bend(intersection(on,east,start,south),east,south,4.79f);
    gateIn=enter.length()+17.66f-along(enter.nodes.back().pose.rear);
    enter.bend(inbound,south,down,62.f);
    enter.bend(intersection(inbound,down,a-back*1.46f,west),down,west,4.76f);
    plan.reverse.gear=-1;
    plan.reverse.bend(bay-back*1.46f,-west,back,4.62f);
    auto shift=plan.reverse.at(0);
    enter.straight(shift.rear,shift.forward);
    plan.reverse.straight(stall,-back);

    auto& depart=plan.depart;
    depart.straight(stall,-back);
    depart.bend(bay-back*.24f,-back,-west,4.65f);
    depart.bend(intersection(a-back*.24f,-west,outbound,up),-west,up,4.86f);
    depart.bend(outbound,up,-south,66.f);
    // Project both stop lines from the straight gate approach before
    // the final turn changes the relation between travel and depth.
    gateOut=depart.length()+along(depart.nodes.back().pose.rear)-24.34f;
    stopOut=gateOut+24.34f-17.14f;
    depart.bend(intersection(end,-south,on,east),-south,east,6.36f);

    auto setup=[&](float side){
        Boom boom;
        boom.base=road.at(21+side*3.34f,side*.535f);
        boom.across=south.left()*side;
        boom.y=w.ground(road.at(21))+1.21f;
        boom.indicator.p=P(road.at(21.3f+side*1.852f,side*2.25f),boom.y+2.94f);
        boom.indicator.x=P(boom.across,0);
        boom.indicator.y={0,1,0};
        boom.indicator.z=cross(boom.indicator.x,boom.indicator.y);
        return boom;
    };
    in=setup(-1);out=setup(1);
}
void Portal::reset(){
    in.angle=in.delay=out.angle=out.delay=0;
}
float Boom::rotation()const{
    return angle*angle*(3-2*angle)*(pi*.492f);
}
Pose Boom::pose(bool live)const{
    float a=live?rotation():pi*.492f;
    Pose m;
    m.p=P(base,y);
    m.x=P(across*cosf(a),sinf(a));
    m.y=P(across*(-sinf(a)),cosf(a));
    m.z=cross(m.x,m.y);
    return m;
}
V Boom::end()const{
    // Only the section below head height blocks the player.
    float a=rotation();
    return base+across*(cosf(a)*min(length,.70f/max(.001f,sinf(a))));
}
bool Boom::push(V& p)const{
    if(angle>=.99f||dot(p-base,p-base)>13)return false;
    V d=p-nearest(p,base,end());
    float r=d.len();
    if(r>=.36f)return false;
    p=p+(r<.00001f?across.left()*.36f:d*((.36f-r)/r));
    return true;
}
void Boom::move(float dt,bool request,V player){
    // Authorisation delay, then the servo opens. A presence detector
    // keeps a raised arm clear of a person walking behind the car.
    V d=player-nearest(player,base,base+across*length);
    bool present=dot(d,d)<.82f*.82f;
    if(request)delay+=dt;
    else delay=0;
    if(request&&delay>.47f)angle=min(1.f,angle+dt/.96f);
    else if(!request){
        if(present&&angle>0)angle=min(1.f,angle+dt/.96f);
        else angle=max(0.f,angle-dt/1.39f);
    }
}
void Portal::move(float dt,V player,const Driver* car){
    auto drive=[&](Boom& arm,float sign){
        bool request=false;
        if(car){
            float d=(21.f+sign*3.34f-along(car->center()))*(-sign);
            request=side(car->center())*sign>1&&d> -3.33f&&d<3.62f&&
                    (car->speed<.12f||arm.delay>0);
        }
        arm.move(dt,request,player);
    };
    drive(in,-1);drive(out,1);
}
bool Portal::push(V& p)const{
    return in.push(p)||out.push(p);
}
void boomMesh(World& w){
    auto previous=w.active;
    w.active=&w.batches[templatesBase+Portal::model];w.active->detail=10;
    const V x={1,0};
    constexpr Paint ink(0x2e3335,Steel),ice(0xe9ede4,CarPaint);
    w.box(x*.11f,x,.27f,.167f,-.097f,.194f,ink);
    w.box(x*1.56f,x,2.97f,.082f,-.067f,.132f,ice);
    w.box(x*1.63f,x,2.86f,.072f,-.091f,.027f,ink);
    for(float side:{-1.f,1.f}){
        for(int i=0;i<6;i++){
            V p{.405f+i*.455f,side*.043f};
            w.box(p,x,.221f,.007f,-.061f,.12f,{0xc93d2d,CarPaint});
            w.box(p,x,.142f,.009f,.006f,.034f,{0xff6148,Illuminated});
        }
    }
    w.box(x*3.03f,x,.076f,.092f,-.085f,.161f,ink);
    for(int id:{Portal::stop,Portal::go}){
        w.active=&w.batches[templatesBase+id];w.active->detail=10;
        for(float side:{-1.f,1.f}){
            if(id==Portal::stop)
                w.pole({-.136f,-.105f*side,0},{.136f,.105f*side,0},.026f,{0xff3321,Illuminated},6);
            else{
                w.pole({side*.126f,.015f,0},{0,-.104f,0},.026f,{0x38ed80,Illuminated},6);
                w.box({side*.01f,0},x,.029f,.046f,-.102f,.237f,{0x38ed80,Illuminated});
            }
        }
    }
    w.active=previous;
}
}
