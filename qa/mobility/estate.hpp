#pragma once
#include "../../src/mobility/estate.hpp"
#include "../../src/mobility/crowd.hpp"
#include "../../src/mobility/autos.hpp"
#include <iostream>
namespace village::mobility {
inline int checkEstates(World& w){
    int errors=0;
    auto fail=[&](const char* label,V p){
        std::cout<<"Blocked "<<label<<" "<<p.x<<","<<p.z<<"\n";
        ++errors;
    };
    auto lane=[&](const char* name,V a,V b,float radius){
        V u=(b-a).unit();
        for(float d=0;d<=(b-a).len();d+=.12f){
            V p=a+u*d;
            if(!w.clear(p,radius)||!w.validSpawn(p)){fail(name,p);break;}
        }
    };
    auto solid=[&](V p,V u,float range){
        V from=p+u*range;
        if(!w.validSpawn(from)){fail("fixture approach",from);return;}
        for(int i=0;i<range*25;i++)from=w.step(from,-u*.04f);
        if(dot(from-p,u)<.29f||!w.clear(from,.288f))fail("fixture collision",from);
    };
    V front=w.crowd->gate.portal->frontView();
    if(!w.validSpawn(front)||!w.clear(front,.6f)||!w.pixel(front).path||w.pixel(front).asphalt)
        fail("front sidewalk",front);
    for(int id:entries){
        auto e=entrance(w,id);
        for(float s:{-1.f,1.f}){
            // Test the usable lane width with the movable barrier raised.
            // The integration test separately drives both arms and walks
            // into each closed side with the normal player controller.
            auto& portal=*w.crowd->gate.portal;
            auto& arm=s<0?portal.in:portal.out;
            float saved=arm.angle;
            if(id==Portal::id)arm.angle=1;
            lane("drive",e.at(5,s*2.23f),e.at(e.length-1,s*2.23f),1.02f);
            arm.angle=saved;
            lane("path",e.at(10,s*5.35f),e.at(e.length-2,s*5.35f),.4f);
            if(id==Portal::id){
                V pier=e.at(14.55f,s*6.82f);
                if(w.validSpawn(pier))fail("arch interior",pier);
                solid(pier,e.axis.left()*-s,1.47f);
                lane("arch path",e.at(12,s*5.37f),e.at(16,s*5.37f),.58f);
            }
            solid(e.at(21),e.axis.left()*s,2.23f);
            solid(e.at(21.3f,s*4.31f),e.axis.left()*s,1.25f);
        }
    }
    auto links=drives(w);
    for(size_t i=std::size(entries);i<links.size();i++){
        auto [a,b]=links[i];
        for(float s:{-1.52f,1.52f}){
            V offset=(b-a).unit().left()*s;
            lane("inner street",a+offset,b+offset,1.04f);
        }
    }
    lane("east access",{99,3.43f},{124,3.43f},1.06f);
    V turn{124,8.43f};
    for(int j=0;j<32;j++){
        V p=turn+dir((j/31.f-1)*pi*.5f)*5;
        if(!w.clear(p,1.31f)||!w.validSpawn(p)){fail("east turn",p);break;}
    }
    lane("east entrance",{129,8},{129,19},1.12f);
    lane("east lot",{114,20.3f},{154,20.3f},1.16f);
    lane("east transfer",{122.17f,16.4f},{122.17f,31.2f},.6f);
    lane("central lot",{-36.4f,-18.1f},{-10,-18.1f},1.1f);
    lane("central transfer",{-23.47f,-14.1f},{-23.47f,-8.15f},.5f);
    solid({156,20},{-1,0},2);
    solid({114.1f,26.65f},{1,0},1.15f);
    float grade=0;
    for(int x=115;x<154;x++)for(int z=11;z<30;z++){
        V p{float(x),float(z)};
        for(V v:{V{1,0},V{0,1}})grade=max(grade,fabsf(w.ground(p)-w.ground(p+v)));
    }
    if(grade>.035f)++errors;
    int parked=0,east=0,central=0,residential=0;
    float worst=0;
    for(auto& [id,batch]:w.batches)if(batch.parked){
        int model=int(batch.vert[0].color>>24)-48;
        if(model<0||model>=6)continue;
        V p=batch.center;
        auto a=cars[model];
        auto found=std::find_if(w.interiors.begin(),w.interiors.end(),[&](auto b){
            return (b.p-p).len()<.001f&&fabsf(2*b.w-a.length+.08f)<.001f
                &&fabsf(2*b.d-a.width+.08f)<.001f;});
        if(found==w.interiors.end()||w.validSpawn(p)){fail("car hull",p);continue;}
        ++parked;
        bool park=parkPavement(p),centre=p.x< -15&&p.x> -38&&p.z< -8&&p.z> -30;
        if(park)++east;
        if(centre)++central;
        bool home=p.x< -220&&p.z< -46;
        if(home)++residential;
        // Test collision from both long sides where a person can stand.
        if(park||home||centre){
            for(float s:{-1.f,1.f}){
                V v=found->u.left()*s;
                V q=p+v*(found->d+.36f);
                if(!w.validSpawn(q)){fail("car gap",q);break;}
                V end=found->u*found->w;
                lane("alongside parked vehicle",q-end,q+end,.29f);
                solid(p,v,found->d+.36f);
            }
        }
        float contacts[]={1e6f,1e6f,1e6f,1e6f};
        for(auto& v:batch.vert){
            if(int(v.color>>24)!=48+model)continue;
            V q=v.p.flat();
            if(fabsf(cross(found->u,q-p))<.45f)continue;
            int i=(dot(q-p,found->u)>0?2:0)+(cross(found->u,q-p)>0?1:0);
            contacts[i]=min(contacts[i],v.p.y-w.ground(q));
        }
        for(float d:contacts)worst=max(worst,fabsf(d));
    }
    std::cout<<"Stationary cars "<<parked<<", east "<<east<<", central "<<central
             <<", residential "<<residential<<", max tyre error "<<worst*1000<<" mm\n";
    if(east!=13||central!=7||!residential||worst>.015f)++errors;
    int pads=0,lobbies=0;
    for(auto& f:w.data)if(f.type=='B'&&buildings::role(f)==buildings::Role::Mixed){
        auto towers=towerPads(f);
        std::cout<<"Podium "<<f.id<<" towers "<<towers.size()<<"\n";
        bool twin=f.id==15||f.id==43||f.id==58;
        if(towers.size()!=(twin?2u:1u))++errors;
        if(towers.size()==2&&fabsf(dot(towers[0].p-towers[1].p,towers[0].u))
            <(towers[0].width+towers[1].width)*.5f+5.99f)++errors;
        pads+=int(towers.size());
    }
    for(auto& a:w.interiors)if(a.w==.41f&&a.d==.508f)
        for(auto& b:w.interiors)if(b.w==a.w&&b.d==a.d&&(b.p-a.p-a.u*5.24f).len()<.001f){
            V p=(a.p+b.p)*.5f;
            solid(p,-a.u.left(),1.86f);
            ++lobbies;
        }
    if(!lobbies||!pads)++errors;
    std::cout<<"Gates "<<std::size(entries)<<", lobbies "<<lobbies<<", pads "<<pads
             <<", east lot grade "<<grade*100<<"%, errors "<<errors<<"\n";
    return errors;
}
}
