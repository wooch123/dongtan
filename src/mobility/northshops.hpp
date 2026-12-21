#pragma once
#include "district.hpp"

namespace village::mobility::northshops {
// Distance along Dongtan JungSimsangga 2-gil, west to east.
// Cross sections are fitted between the two surveyed corner radii.
struct Section { float s,centre,half; };
// These are the exterior parts of the drives. Normally the outer
// wall is still closed until the entrance survey for that facade lands.
struct Cut {
    int id;
    float s,side,half,depth;
    bool contains(float x,float sign,float margin=0)const{
        return sign==side&&fabsf(x-s)<half+margin;
    }
    // First open slot of the roadside inlet, relative to the drive axis.
    float basinStart()const{
        if(id==108)return -half+.64f;
        if(id==103)return half-.40f;
        return -half-.61f;
    }
};
struct Lane {
    district::Axis base;
    vector<Cut> cuts;
    explicit Lane(const World&);
    float along(V p)const{return dot(p-base.p,base.u);}
    float across(V p)const{return dot(p-base.p,base.u.left());}
    Section section(float s)const;
    V center(float s)const{return base.at(s,section(s).centre);}
    // North pavement flares away from the straight running lane at
    // the western zebra. The return is tangent to both streets.
    static constexpr float tangent=18.f,radiusWest=8.5f;
    static float flare(float s){
        float a=clamp(tangent-s,0.f,radiusWest);
        return radiusWest-sqrtf(max(0.f,radiusWest*radiusWest-a*a));
    }
    V turn(float angle,float inset=0)const{
        float r=radiusWest-inset;
        return base.at(tangent-r*sinf(angle),3.30f+radiusWest-r*cosf(angle));
    }
    V kerb(float s,float side,float inset=0)const{
        auto k=section(s);
        if(side>0&&s<tangent)inset+=flare(s);
        return base.at(s,k.centre+side*(k.half+inset));
    }
    district::Axis frame(float s)const{return district::line(center(s),center(s+.35f));}
};
struct Crossing {float station,half;};
// Shared joints of the south guide at the tower corner and driveway.
inline constexpr float towerJoin=21.55f,cornerInset=2.83f,towerApron=9.28f,apronInset=2.08f;
// Twelve 60 cm units end at the warning pad beside each plaza drive.
inline constexpr int plazaUnits=12;
inline constexpr float plazaLead=.72f,plazaPitch=.60f,plazaInset=2.32f;
// Single metered space between the Leaders and City garage returns.
inline constexpr float leadersBay=55.40f,bayHalf=3.105f;
inline constexpr float deliveryStop=leadersBay+bayHalf+1.86f,deliveryInset=-.566f;
// Start the two City Plus spaces beyond the eastern kerb return.
inline float cityMeter(const Cut& c){return c.s+c.half+.98f;}
// Street side of the Leaders bins, before the City Plus ramp return.
inline constexpr float cityMirrorDepth=3.95f;
inline constexpr float cityGuideJoint=70.5f;
// Two pairs across the street from City Plus share a meter per pair.
inline constexpr float southApron=13.84f,southRow=64.165f,southHalf=2.915f;
inline constexpr float southPay=southRow+2*southHalf,southPayEnd=southPay+4*southHalf;
inline constexpr float southEnd=southRow+8*southHalf,southGuideJoint=88.f;
inline float plazaJoin(const Cut& c){
    return c.s-c.half-plazaLead-plazaUnits*plazaPitch;
}
inline constexpr Crossing crossings[]={{15.65f,1.92f},{92.46f,3.28f},{153.4f,1.97f}};
float lip(const Lane&,V p);
void gradeStreet(World&);
void fit(World&);
void paint(World&);
void thresholds(World&,const Lane&);
void bays(World&);
void civicBike(World&);
}
