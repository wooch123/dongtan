#pragma once
#include "manoeuvre.hpp"
#include "../places/doors.hpp"

namespace village::mobility {
// Driver's side in the same (+X right, +Z forward) space as InstanceVS.
inline constexpr V hinge{-.862f,.96f},latch{-.883f,-.168f};
inline constexpr float openAngle=65*rad;
inline V swing(V p,float angle){
    V d=p-hinge;
    return hinge+d*cosf(angle)-d.left()*sinf(angle);
}
inline int cabinMesh(int model){return 32+model*2;}
void splitDoor(World&,int model);

struct ShopperPose {
    V p,dir,hinge,edge;
    float angle=0,seat=1,duck=0,reach=0,metres=0,motion=0,glance=0,lookUp=0;
    bool visible()const{return angle>.001f||seat<.999f;}
    float separation(V point)const;
};
struct Shopper {
    places::Door shop{};
    int id=-1;
    float time=0,walkTime=0,dwell=0,pace=0;
    V car,side,stop;
    ShopperPose pose;
    bool blocked=false;
    static constexpr float transfer=4.12f;
    float arrival()const{return transfer+walkTime;}
    float duration()const{return 2*arrival()+dwell;}
    void reset(){id=-1;pose={};blocked=false;time=0;}
    void begin(const World&,const Driver&);
    ShopperPose sample(float seconds)const;
    void advance(float dt,V observer);
    bool push(V& p)const;
};
}
