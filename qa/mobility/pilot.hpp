#pragma once
#include "../../src/mobility/crowd.hpp"
#include <iostream>

namespace village::mobility {
struct Audit {
    int walls=0,cars=0,pairs=0,contacts=0,trips=0,errors=0,visits=0;
    float gap=100,personal=100,step=0;
    std::array<Pedestrian,Crowd::count> previous{};
    void inspect(const World& w,const Crowd& crowd,V player,bool continuous){
        for(size_t i=0;i<crowd.count;i++){
            V p=crowd.people[i].p;
            if(continuous)step=max(step,(p-previous[i].p).len());
            if(!w.clear(p,.61f))walls++;
            if(w.touchesCar(p)&&cars++<5){
                for(const auto& c:w.fleet)if(!c.hidden&&(c.center()-p).len()<3)
                    std::cout<<"Crowd conflict t="<<crowd.last<<" walker "<<i<<" at "<<p.x<<","<<p.z
                             <<" car "<<c.id<<" at "<<c.center().x<<","<<c.center().z
                             <<" gap "<<c.fromBody(p).len()<<" player "<<player.x<<","<<player.z<<"\n";
            }
            float d=(p-player).len();
            personal=min(personal,d);
            if(d<.78f)contacts++;
            for(size_t j=0;j<i;j++){
                float r=(p-crowd.people[j].p).len();
                gap=min(gap,r);
                // Two rib tips, including full scale and idle sway.
                if(r<1.26f)pairs++;
            }
        }
        previous=crowd.people;
    }

    void pavement(World& w,Crowd& crowd){
        auto trip=[&](V start,V end,float time,bool run){
            Player p;
            p.p=start;
            V u=(end-start).unit();
            p.yaw=atan2f(u.x,u.z);
            w.lastTime=crowd.last=-1;
            w.simulate(time,p.p);
            ++trips;
            for(int k=1;k<=2400;k++){
                p.move(w,1.f/60,1,0,run);
                float now=time+k/60.f;
                w.simulate(now,p.p);
                inspect(w,crowd,p.p,k>1);
                if(!w.clear(p.p,.288f)||w.touchesCar(p.p))break;
                if(dot(end-p.p,u)<=0)return;
            }
            std::cout<<"Pavement trip failed "<<trips<<" remaining "<<dot(end-p.p,u)<<" m\n";
            ++errors;
        };
        for(int i=0;i<5;i++)for(bool run:{false,true}){
            trip(walks[i].a,walks[i].b,8,run);
            trip(walks[i].b,walks[i].a,3,run);
        }
        for(const auto& v:crowd.visits)if(!v.path.empty()){
            ++visits;
            const auto& door=v.door;
            V n=door.outward,side=n.left();
            float time=door.art?9.8f:6.8f;
            if(fabsf(dot(v.path.front()-door.centre,side))<door.width*.5f+.62f)++errors;
            for(float sign:{-1.f,1.f}){
                V q=door.centre+n*1.24f,ds=side*(sign*1.95f);
                for(bool run:{false,true})trip(q-ds,q+ds,time,run);
                V threshold=door.centre+n*.56f;
                V outside=door.centre+n*door.depth;
                trip(sign<0?threshold:outside,sign<0?outside:threshold,time,false);
                V p=outside+side*(sign*.3f);
                for(int k=0;k<90;k++)p=w.step(p,-n*.035f);
                float d=dot(p-door.centre,n);
                // The contact point uses World::step's movement tolerance.
                // Check spawn clearance after actually backing off the glass.
                V back=w.step(p,n*.035f);
                if(d<.29f||d>.55f||!w.clear(p,.288f)||dot(back-p,n)<.034f||!w.validSpawn(back)){
                    std::cout<<"Leaf "<<door.art<<" gap "<<d<<" retreat "<<dot(back-p,n)<<"\n";
                    ++errors;
                }
            }
        }
    }
    bool report()const{
        std::cout<<"Shop routes "<<visits<<", pavement trips "<<trips<<", blocked "<<errors
                 <<", min pair "<<gap<<" m, min player "<<personal<<" m, max 60 Hz step "<<step<<" m\n"
                 <<"Crowd: walls "<<walls<<", cars "<<cars<<", umbrellas "<<pairs<<", player "<<contacts<<"\n";
        return !errors&&!walls&&!cars&&!pairs&&!contacts&&step<.19f;
    }
};
}
