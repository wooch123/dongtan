#include "manoeuvre.hpp"

namespace village::mobility {
Axle Path::at(float s)const{
    if(s<=0)return nodes.front().pose;
    if(s>=length())return nodes.back().pose;
    auto it=std::upper_bound(nodes.begin(),nodes.end(),s,[](float x,const Node& n){return x<n.s;});
    const Node& a=it[-1];
    const Node& b=*it;
    float t=(s-a.s)/(b.s-a.s);
    return {a.pose.rear+(b.pose.rear-a.pose.rear)*t,
            (a.pose.forward+(b.pose.forward-a.pose.forward)*t).unit(),
            a.pose.curvature+(b.pose.curvature-a.pose.curvature)*t};
}
void Path::straight(V rear,V forward){
    float s=0;
    if(!nodes.empty()){
        V gap=rear-nodes.back().pose.rear;
        if(gap.len()<.0001f)return;
        if(dot(forward,gap.unit())*gear<.9999f||dot(nodes.back().pose.forward,forward)<.9999f)
            throw std::logic_error("Discontinuous parking tangent");
        s=length()+gap.len();
    }
    nodes.push_back({{rear,forward,0},s});
}
void Path::bend(V corner,V incoming,V outgoing,float radius){
    // Integrate a linear ramp in curvature at each end of the circular
    // arc. This avoids snapping the front wheels to full lock. Both
    // tangent offsets follow from symmetry, including non-square turns.
    float angle=atan2f(cross(incoming,outgoing),dot(incoming,outgoing));
    float arc=fabsf(angle)*radius,lead=min(1.1f,arc*.5f);
    float length=arc+lead,sign=angle<0?-1.f:1.f;
    int n=int(ceilf(length/.072f));
    auto heading=[&](float s){
        float end=length-s;
        float a=s<lead?s*s/(2*lead):end<lead?arc-end*end/(2*lead):s-.5f*lead;
        return incoming*cosf(a/radius)+incoming.left()*(sign*sinf(a/radius));
    };
    float ds=length/n;
    V offset{};
    for(int j=0;j<n;j++)offset=offset+heading(ds*(j+.5f))*ds;
    V sum=incoming+outgoing;
    float setback=dot(offset,sum)/dot(sum,sum);
    V p=corner-incoming*setback;
    straight(p,incoming*float(gear));
    float start=nodes.back().s;
    for(int j=1;j<=n;j++){
        float s=ds*j;
        p=p+heading(s-.5f*ds)*ds;
        float k=sign*min(1.f,min(s,length-s)/lead)/radius;
        Axle pose{p,heading(s)*float(gear),k*gear};
        if(j==n)pose={corner+outgoing*setback,outgoing*float(gear),0};
        nodes.push_back({pose,start+s});
    }
}

void ParkingPlan::build(const Lane& lane,float stallX){
    using namespace lot2;
    const V north{0,1},east{1,0};
    V a=lane.point(lane.onRoad({-11,-16})),b=lane.point(lane.onRoad({-11,-25}));
    V south=(b-a).unit();
    auto road=[&](float z){return a+south*((z-a.z)/south.z);};
    *this={};
    // Southbound right turn. Pass the empty stall, stop, then reverse
    // along a left-steered arc. Straighten before reaching the neighbours.
    enter.bend(road(inZ),south,-east,4.85f);
    reverse.gear=-1;
    reverse.bend({stallX,inZ},east,-north,4.65f);
    auto shift=reverse.at(0);
    enter.straight(shift.rear,shift.forward);
    V parked{stallX,wheelStop+.42f};
    reverse.straight(parked,north);
    depart.straight(parked,north);
    depart.bend({stallX,outZ},north,east,4.56f);
    depart.bend(road(outZ),east,south,4.74f);
}
}
