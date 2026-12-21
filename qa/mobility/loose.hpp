#pragma once
#include "../../src/mobility/crowd.hpp"
#include "../../src/mobility/northshops.hpp"
#include <iostream>

namespace village::mobility {
inline bool inspectLanding(const World& w,const LooseItems& scene){
    using Props=LooseItems;
    const auto& pad=w.crowd->leaders;
    V u=pad.right,out=-u.left();
    int errors=0,steps=0,boxes=0,open=0,drills=0,sheets=0;
    float high=0,drop=0,flight=0;
    // Walk onto the shop threshold and back. The guard must catch a
    // head-on approach but leave both the door and the driveway free.
    for(float x:{1.32f,3.41f,3.78f,4.04f})for(int direction:{-1,1}){
        V prev;
        float last=0;
        for(int i=0;i<=96;++i){
            float d=.79f+(direction>0?i:96-i)*.023f;
            V p=pad.at(x,d);
            float h=levels::floor(w,levels::Layer::street,p);
            if(!w.validSpawn(p))++errors;
            if(i){
                if((w.step(prev,p-prev)-p).len()>.003f)++errors;
                high=max(high,fabsf(last-h));
                ++steps;
            }
            if(d<1.41f&&fabsf(h-w.ground(p)-(x>3?.082f:0.f))>.001f)++errors;
            last=h;prev=p;
        }
    }
    V rail=pad.at(2.23f,.448f),walk=rail+out*.93f;
    if(w.validSpawn(rail)||!w.validSpawn(walk))++errors;
    for(int k=0;k<40;++k)walk=w.step(walk,-out*.026f);
    if(fabsf(dot(walk-rail,out)-.347f)>.004f)++errors;
    for(int k=0;k<30;++k)walk=w.step(walk,out*.026f);
    if(!w.validSpawn(walk)||dot(walk-rail,out)<1.11f)++errors;
    for(auto& b:scene.items)if(b.type==Props::Carton){
        ++boxes;open+=b.open;
        if(fabsf(b.lift-.083f)>.004f||!w.clear(b.p,b.radius+.008f))++errors;
    }
    // A diagonal push sends the near box down and deflects the far
    // one towards the display. Also push each box straight off the lip.
    for(int hz:{30,60,120})for(float pace:{1.7f,5.4f})for(int path=0;path<3;++path){
        Props sim;sim.floors=scene.floors;
        for(auto& a:scene.items)if(a.type==Props::Carton)sim.items.push_back(a);
        if(sim.items.size()!=2)return false;
        auto before=sim.items;
        V start=pad.at(3.78f,.752f),dir=(u+out*.641f).unit();
        if(path){start=sim.items[path-1].p-out*.237f;dir=out;}
        if(!w.validSpawn(start))++errors;
        V foot=start;
        float air=0;
        sim.advance(w,0,foot);
        for(int j=1;j<=hz*5;++j){
            V target=start+dir*min(2.5f,pace*j/hz);
            foot=w.step(foot,target-foot);
            sim.advance(w,float(j)/hz,foot);
            if(!w.validSpawn(foot)||(target-foot).len()>.003f)++errors;
            for(const auto& a:sim.items){
                if(a.type==Props::Carton)air=max(air,a.hop);
                else if(a.type==Props::Wrapping)flight=max(flight,a.hop);
                if(!w.clear(a.p,a.radius)||fabsf(a.lift-sim.support(w,a.p))>.001f)++errors;
            }
        }
        if(air<.032f)++errors;
        if(path==2&&pace>5){
            if(sim.items.size()!=3||!sim.items[1].spilled)++errors;
            else{
                const auto& paper=sim.items.back();
                if(paper.type!=Props::Wrapping||paper.active||paper.hop||
                   (paper.p-sim.items[1].p).len()<.37f)++errors;
                ++sheets;
                // A second touch moves the loose sheet without creating
                // another one or dragging the empty carton back with it.
                V rest=paper.p,empty=sim.items[1].p;
                V from=rest-u*.56f;
                sim.advance(w,6,from);
                for(int k=1;k<=hz*3;++k)
                    sim.advance(w,6+float(k)/hz,from+u*min(1.08f,1.72f*k/hz));
                if(sim.items.size()!=3||sim.items.back().active||
                   (sim.items.back().p-rest).len()<.1f||(sim.items[1].p-empty).len()>.001f)++errors;
            }
        }
        if(pace<2&&sim.items.size()!=2)++errors;
        drop=max(drop,air);
        for(int i=0;i<2;++i){
            auto& a=sim.items[i];
            if(a.active||a.hop)++errors;
            if(!path&&i==1){
                if((a.p-before[i].p).len()<.08f||a.lift<.076f)++errors;
            }else if(!path||i==path-1){
                if(a.lift>.045f||dot(a.p-pad.origin,out)<pad.front+.18f)++errors;
            }
        }
        ++drills;
    }
    if(high>.012f||boxes!=2||open!=1||sheets!=3||flight<.23f)++errors;
    std::cout<<"Leaders landing "<<steps<<" steps peak "<<high<<" cartons "<<boxes<<" open "<<open
             <<" pushes "<<drills<<" drop "<<drop<<" sheets "<<sheets<<" flight "<<flight
             <<" errors "<<errors<<"\n";
    return !errors;
}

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
    // Wrapping starts inside a carton, never as a second, overlapping prop.
    if(original.items.empty()||(w.localBuildings&&(types!=(1u<<Props::Wrapping)-1||areas<3)))return false;
    if(!w.localBuildings)return errors==0;
    if(!inspectLanding(w,original))++errors;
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
