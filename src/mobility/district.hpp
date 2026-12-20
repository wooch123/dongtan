#pragma once
#include "../world.hpp"

// The row is counted south from the northern edge, the column east from
// the western edge. The four corners are clipped by the 500 m walking limit.
namespace village::mobility::district {
inline int sector(V p){
    int row=clamp(int(floorf((radius-p.z)/200)),0,4);
    int column=clamp(int(floorf((p.x+radius)/200)),0,4);
    return 11+10*row+column;
}
struct Axis {
    V p,u;
    V at(float along,float left=0)const{return p+u*along+u.left()*left;}
};
inline Axis line(V a,V b){return {a,(b-a).unit()};}
inline Axis road(const World& w,int id,float distance){
    auto& points=w.find(id).pts;
    for(size_t i=1;i<points.size();++i){
        V a=points[i-1],b=points[i];
        float len=(b-a).len();
        if(distance<=len||i+1==points.size())return {a+(b-a).unit()*clamp(distance,0.f,len),(b-a).unit()};
        distance-=len;
    }
    return {points.front(),{1,0}};
}
// The road and the bridge deck use the same frame even on sloping ground.
inline const Axis creative=line({-160.92f,147.13f},{-150.15f,218.09f});
inline const Axis meeting=line({-.42f,124.04f},{7.87f,189.02f});
inline const Axis parkway=line({85.64f,117.41f},{92.65f,166.98f});
inline const Axis footbridge=line({173.35f,-431.82f},{215.25f,-413.99f});
inline const Axis culture=line({-404.49f,-377.13f},{21.05f,-252.26f});
inline const Axis center=line({-10,54},{0,124});
inline const Axis artsLot=line({152,-276},{213,-257});
inline float artsEnd(float x){return 21.f+.544f*x;}
void artsPaving(World&);
void artsParking(World&);
// On a split carriageway only one side receives a stop bar.
struct Walkway {Axis r;float half,width;int side=0;};
// Local unsignalled geometry only. The downtown signal cycles and the
// pedestrian phase table are not applicable to these approaches.
// Intersection of the mapped south one-way road (1081) and footpath
// 1383. The zebra lines up with the wider passage just east of the node.
inline const Axis plazaNode=line({-60.99f,-164.04f},{-29.90f,-157.74f});
inline const Axis plazaWalk{plazaNode.at(2.58f),plazaNode.u};
// B uses links to reserve the full crossing before placing tree grates.
// The preview has the old symmetric road and needs its original landing.
inline const Walkway previewStation{line({-99,372.4f},{-21,346}),4.97f,5.34f};
inline constexpr float stationWidth=5.34f;
inline const Walkway links[]={
    {plazaWalk,3.29f,3.84f,-1},
    {line({-126.6f,382.2f},{-108,375}),4.97f,5.96f},
    {{previewStation.r.at(5.77f,1.49f),previewStation.r.u},6.52f,stationWidth},
    {line({-111,364},{-108,375}),9.64f,5.4f},
    {line({-104.3f,384.6f},{-101,394}),9.64f,5.4f},
    {line({37.3f,323.5f},{46,320}),4.97f,4.6f},
    {line({129.1f,315.8f},{137.1f,335.8f}),5.39f,5.4f,1},
    {line({141.6f,310.8f},{149.6f,330.8f}),5.39f,5.4f,-1},
    {line({114.8f,274.1f},{121.2f,294.1f}),5.39f,5.4f,1},
    {line({127.1f,270.16f},{133.5f,290.16f}),5.39f,5.4f,-1},
    {line({-161.9f,-132},{-154,-182}),9.54f,5.28f},
    {line({-155.7f,-171.5f},{-154,-182}),9.54f,4.68f},
    {line({-4.81f,-153.21f},{2.18f,-151.95f}),3.29f,3.43f},
    {line({9.36f,-150.97f},{2.18f,-151.95f}),3.29f,3.43f},
    {line({.46f,-145.8f},{1,-152}),4.29f,3.1f},
    {line({2.18f,-158.15f},{1,-152}),4.29f,3.1f},
    {line({-130.7f,-283.7f},{-128,-295}),9.54f,5.68f},
    {line({-122.56f,-310.36f},{-127,-296}),9.54f,5.68f},
    {line({-143.7f,-300.65f},{-127,-296}),9.46f,5.6f},
    {line({-111.2f,-291},{-16,-263}),9.46f,5.6f},
    {line({89.3f,-232.4f},{38,-247}),9.46f,5.2f},
    {line({99.85f,-214},{94.85f,-194}),5.39f,5.36f,1},
    {line({112.6f,-210.81f},{107.6f,-190.81f}),5.39f,5.36f,-1},
    {line({107.35f,-239.9f},{101.15f,-219.9f}),5.39f,5.36f,1},
    {line({119.94f,-236},{113.74f,-216}),5.39f,5.36f,-1}
};
inline const Walkway& stationEast=links[2];
inline const Walkway& stationNorth=links[4];
inline const Walkway& landing(const Walkway& c,bool local){
    return !local && &c==&stationEast?previewStation:c;
}
// Subtract the crossing areas before painting longitudinal lines. Each
// continuous interval is emitted once, even across short map connectors.
template<class Draw> void laneRuns(V a,V b,bool local,Draw draw){
    struct Gap {V p;float length;};
    constexpr Gap gaps[]={
        {{-107.62f,375.25f},11.1f},{{45.98f,320.18f},7.3f},{{126.41f,289.08f},15.9f},
        {{-163,-119},5.f},{{1.5f,-152},6.6f},{{-127.39f,-295.82f},13.f},{{109.78f,-226.2f},13.4f}};
    V u=(b-a).unit();
    float len=(b-a).len();
    vector<V> cuts;
    auto cut=[&](V p,float half){
        float t=dot(p-a,u);
        if(t+half>0&&t-half<len)cuts.push_back({t-half,t+half});
    };
    for(auto& g:gaps)if(fabsf(cross(u,g.p-a))<8.f)cut(g.p,g.length);
    for(auto& link:links){
        auto& c=landing(link,local);
        if(fabsf(dot(u,c.r.u))>.92f&&fabsf(cross(u,c.r.p-a))<2.5f)
            cut(c.r.p,c.width*.5f+1.42f);
    }
    std::sort(cuts.begin(),cuts.end(),[](V x,V y){return x.x<y.x;});
    float start=0;
    for(auto s:cuts){
        if(s.x-start>.26f)draw(a+u*start,a+u*s.x);
        start=max(start,s.z);
    }
    if(len-start>.26f)draw(a+u*start,b);
}
inline float lip(V p,bool local=true){
    float height=.122f;
    for(auto& link:links){
        auto& c=landing(link,local);
        V delta=p-c.r.p;
        if(fabsf(delta.x)>14||fabsf(delta.z)>14||fabsf(cross(c.r.u,delta))>c.half+.76f)continue;
        float t=clamp((fabsf(dot(c.r.u,delta))-c.width*.5f-.53f)/1.16f,0.f,1.f);
        // Short side roads share a corner with the transverse ramp.
        height=min(height,.008f+.114f*t*t*(3-2*t));
    }
    return height;
}
inline constexpr uint32_t red=0x9c514e,ivory=0xf4f0dc,amber=0xf0ba41;
void surface(World&,V,V,float width,uint32_t rgb,float y=.012f);
void railing(World&,V,V,bool mesh=false);
void hump(World&,Axis,float width);
void routes(World&);
void bridges(World&);
void oneWay(World&,Axis);
void plazaBays(World&);
void walks(World&);
}
