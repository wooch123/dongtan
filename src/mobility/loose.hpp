#pragma once
#include "../world.hpp"

namespace village::mobility {
// Lightweight street clutter has no static blocker. The player transfers
// momentum after World::step has resolved walls, cars and fixed furniture.
struct LooseItems {
    enum Type { Sack, Box, Bottle, Cup, Can, Leaflet, Cardboard, Broom, Carton, Wrapping, Crates, WheelBin, Cover, Folded, Drum, AFrame, Cone, Marker, Delineator, TypeCount };
    struct Item {
        Type type;
        V p,axis;
        float radius,halfHeight,drag,kick,lift;
        uint32_t color;
        V velocity{};
        float yawRate=0,lean=0,fallRate=0,roll=0,hop=0,rise=0;
        bool active=false,open=false,spilled=false;
        uint8_t tiers=0;
        bool plainLid=false,paperLabel=false;
        float lid=0,lidRate=0;
        // Nested cartons travel as one bundle. Dimensions below precede
        // the uniform scale applied to the footprint and wrapping.
        float cartonBase()const{return tiers==2?(open?.284f:.191f):0.f;}
        float cartonScale()const{return halfHeight/.107f;}
        float packingHeight()const{return (cartonBase()+.217f)*cartonScale();}
        bool rolls()const{return type==Bottle||type==Cup||type==Can||type==Drum;}
        bool tapered()const{return type==Cone||type==Marker||type==Delineator;}
        bool tipsFromBase()const{return type==Folded||type==Drum||type==AFrame||tapered();}
        float reach()const{
            if(type==Broom)return .364f;
            if(tipsFromBase())return halfHeight*sinf(lean);
            return max(0.f,halfHeight-radius*.55f)*sinf(lean);
        }
        float legSpread()const{return .038f+.099f*cosf(lean);}
    };
    struct Surface {P a,b,c;};
    using Floors=std::map<int,vector<Surface>>;
    // Stored once before renderer upload releases the static triangles.
    std::shared_ptr<const Floors> floors;
    float support(const World&,V p)const;
    float support(const World&,V p,const Item&,V axis)const;
    vector<Item> items;
    float last=-1;
    V previous;
    void place(const World&);
    void advance(const World&,float now,V player);
    void draw(const World&,Batch&,V eye)const;
};
}
