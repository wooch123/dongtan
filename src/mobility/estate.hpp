#pragma once
#include "../buildings.hpp"

namespace village::mobility {
struct Entrance {
    V start,axis;
    float length;
    V at(float along,float left=0)const{return start+axis*along+axis.left()*left;}
    bool contains(V p,float margin=0)const{
        float s=dot(p-start,axis);
        return s>5 && s<length+margin && fabsf(cross(axis,p-start))<5.9f+margin;
    }
};
inline constexpr int entries[]={1274,1269,1476};
inline Entrance entrance(const World& w,int id){
    const auto& f=w.find(id);
    V d=f.pts.back()-f.pts.front();
    return {f.pts.front(),d.unit(),d.len()};
}
inline bool parkPavement(V p){return p.x>=109&&p.x<=157.8f&&p.z>=9.5f&&p.z<=32;}
struct Link {V a,b;};
vector<Link> drives(const World&);
void prepareEstates(World&);
void estateGates(World&);
void gardenEdges(World&);
void parkCar(World&,V,V,int);
void parkBays(World&);
void parkingDetails(World&);
void residentialParking(World&);
struct Lobby {V p,u;float reach=0;int edge=-1;};
Lobby lobbySite(const World&,const Feature&);
struct Pad { V p,u;float width,depth;int levels; };
vector<Pad> towerPads(const Feature&);
}
