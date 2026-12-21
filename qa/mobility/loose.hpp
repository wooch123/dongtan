#pragma once
#include "../../src/mobility/crowd.hpp"
#include "../../src/mobility/northshops.hpp"
#include <iostream>

namespace village::mobility {
inline bool inspectLoose(World& w){
    using Props=LooseItems;
    auto& live=w.crowd->loose;
    Props original=live;
    int errors=0,drills=0,contacts=0,moved=0,areas=0;
    unsigned types=0;
    std::array<bool,4> quadrant{};
    for(auto& item:original.items){
        types|=1u<<item.type;
        quadrant[(item.p.x>0)+2*(item.p.z>0)]=true;
        if(!w.validSpawn(item.p)||!w.clear(item.p,item.radius)||
           fabsf(original.support(w,item.p)-item.lift)>.0011f)++errors;
        for(int i=-4;i<=4;i++)if(!w.clear(item.p+item.axis*(item.reach()*i*.25f),item.radius))++errors;
    }
    for(bool q:quadrant)areas+=q;
    std::cout<<"Street items "<<original.items.size()<<" kinds "<<types<<" quadrants "<<areas<<" invalid "<<errors<<"\n";
    if(original.items.empty()||(w.localBuildings&&(types!=255||areas<3)))return false;
    if(!w.localBuildings)return errors==0;
    northshops::Lane lane(w);
    V u=lane.base.u,n=u.left();
    auto find=[&](Props::Type type)->Props::Item{
        for(auto& a:original.items)if(a.type==type)return a;
        ++errors;return original.items.front();
    };
    auto bottle=find(Props::Bottle),sack=find(Props::Sack),broom=find(Props::Broom);
    auto cup=find(Props::Cup),can=find(Props::Can),box=find(Props::Box);
    // Replay a short path on the actual pavement. At each refresh rate use
    // the same endpoints; the collider must never become a walking barrier.
    auto exercise=[&](Props::Item a,int hz,float pace,V toward,bool fallen=false){
        Props sim;sim.floors=original.floors;
        a.p=lane.kerb(lane.along(sack.p),1,2.36f);
        a.lift=sim.support(w,a.p);
        a.axis=toward.left();a.lean=fallen?pi*.5f:0;
        sim.items={a};
        V from=a.p-toward*1.12f;
        auto& b=sim.items.front();
        sim.advance(w,0,from);
        for(int i=1;i<=hz*5;++i){
            V foot=from+toward*min(1.32f,pace*i/hz);
            sim.advance(w,float(i)/hz,foot);
            if(!w.clear(b.p,b.radius)||!std::isfinite(b.lean+b.p.x+b.p.z+b.roll)
                ||b.lean<0||b.lean>pi*.5f+.0001f)++errors;
        }
        float shift=dot(b.p-a.p,toward);
        if(b.active||b.hop>0||shift<.15f||shift>5.5f)++errors;
        V resting=b.p;
        sim.advance(w,5.01f,resting-toward*.35f);
        sim.advance(w,5.01f,resting+toward*.35f);
        sim.advance(w,5.02f,resting-toward*.35f);
        sim.advance(w,8,resting+toward*.35f);
        if(b.active||(b.p-resting).len()>.00001f)++errors;
        ++drills;
        return std::array<float,3>{shift,b.lean,fabsf(b.roll)};
    };
    for(int hz:{30,60,120}){
        auto slow=exercise(sack,hz,1.72f,u),fast=exercise(sack,hz,5.6f,u);
        auto knock=exercise(bottle,hz,1.72f,-n),carton=exercise(box,hz,1.72f,u);
        auto roll=exercise(can,hz,1.72f,u,true),paper=exercise(find(Props::Leaflet),hz,1.72f,u);
        auto brush=exercise(broom,hz,1.72f,u),coffee=exercise(cup,hz,1.72f,u);
        exercise(find(Props::Cardboard),hz,1.72f,u);
        if(slow[1]>.01f||fast[1]<1.5f||fast[0]<=slow[0]||knock[1]<1.5f||coffee[1]<1.5f||
           roll[2]<2||carton[1]!=0||brush[0]<=0||paper[0]<=0)++errors;
        std::cout<<"Loose "<<hz<<"Hz bag "<<slow[0]<<"/"<<fast[0]<<" tilt "<<fast[1]
                 <<" bottle "<<knock[0]<<" angle "<<knock[1]<<" can rad "<<roll[2]<<" errors "<<errors<<"\n";
    }
    Props coll;coll.floors=original.floors;
    can.p=lane.kerb(lane.along(sack.p),1,2.36f);can.axis=n;can.lean=pi*.5f;
    box.p=can.p-u*.51f;
    box.lift=coll.support(w,box.p);can.lift=coll.support(w,can.p);
    coll.items={box,can};coll.advance(w,0,box.p-u*.71f);
    for(int i=1;i<=150;++i)coll.advance(w,float(i)/60,box.p+u*(min(i,18)*.028f-.71f));
    if(dot(coll.items[1].p-can.p,u)<.10f)++errors;
    // Walk into each arrangement from both sides. The live player calls
    // World::step and then World::simulate, just as in the interactive app.
    for(auto& a:original.items){
        if(a.type!=Props::Sack&&a.type!=Props::Bottle&&a.type!=Props::Broom)continue;
        if(fabsf(lane.across(a.p))>12||lane.along(a.p)>140)continue;
        for(float sign:{-1.f,1.f}){
            V dir=n*sign;
            Player player;player.p=a.p-dir*.91f;
            if(!w.validSpawn(player.p))continue;
            player.yaw=atan2f(dir.x,dir.z);
            live=original;
            w.simulate(0,player.p);
            for(int i=1;i<=185;++i){
                player.move(w,1.f/60,i<50?1.f:0.f,0,false);
                w.simulate(i/60.f,player.p);
                if(!w.validSpawn(player.p))++errors;
                for(auto& b:live.items)if(b.active&&!w.clear(b.p,b.radius))++errors;
            }
            auto& b=live.items[size_t(&a-original.items.data())];
            if((b.p-a.p).len()>.05f)++moved;
            if(b.active)++errors;
            ++contacts;
        }
    }
    if(moved<5||contacts<6)++errors;
    live=original;
    std::cout<<"Loose drills "<<drills<<" live approaches "<<contacts<<" displaced "<<moved
             <<" errors "<<errors<<"\n";
    return errors==0;
}
}
