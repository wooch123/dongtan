#include "../../src/main.cpp"
#include "../../src/mobility/streets.hpp"
#include "../../src/mobility/walk.hpp"
#include "estate.hpp"
#include "daeun.hpp"
#include "district.hpp"
#include "levels.hpp"
#include "pilot.hpp"
#include "encounters.hpp"
#include "shopping.hpp"
#include "gate-walk.hpp"
#include "garage.hpp"
#include "frontage.hpp"
#include "north_square.hpp"
#include "map_edge.hpp"
#include "loose.hpp"
#include <iostream>

using namespace village;
namespace {
// Replay the same order as App::tick: first move the player against the
// previous poses, then advance the cars using the new player position.
bool traverse(World& w,const mobility::Crossing& c,float sign,bool run,mobility::Crowd& crowd,mobility::Audit& audit,
              int phase=-1){
    const V dir=c.u.left()*sign;
    Player player;
    player.p=c.at(sign>0?c.lo-.58f:c.hi+.58f);
    player.yaw=atan2f(dir.x,dir.z);
    const V exit=c.at(sign>0?c.hi+.39f:c.lo-.39f);
    const float green=c.u.x?21.f:0.f;
    const float start=phase<0?green+(run?9.f:.35f):phase*2.f+.25f;
    if(phase>=0)player.p=player.p+c.u*((phase%5-2)*.38f);
    w.lastTime=crowd.last=-1;
    w.simulate(start,player.p);
    for(int frame=1;frame<=60*25;frame++){
        player.move(w,1.f/60,1,0,run);
        w.simulate(start+frame/60.f,player.p);
        audit.inspect(w,crowd,player.p,frame>1);
        if(!w.clear(player.p,.288f)||w.touchesCar(player.p))return false;
        if(fabsf(dot(player.p-c.p,c.u))>c.width*.5f-.29f)return false;
        if(dot(exit-player.p,dir)<=0)return true;
    }
    return false;
}
}
int main(int argc,char** argv){
    auto& w=app.world;
    w.build();
    if(argc==2&&std::string(argv[1])=="--loose")return mobility::inspectLoose(w)?0:1;
    if(argc==2&&std::string(argv[1])=="--daeun")return mobility::daeun::check(w)?1:0;
    if(argc>=2&&std::string(argv[1])=="--frontage")return mobility::frontage::inspect(w,true)?0:1;
    if(argc>=2&&std::string(argv[1])=="--garage-cycle"){
        int hz=argc>=3?atoi(argv[2]):60,seconds=argc>=4?atoi(argv[3]):600;
        if(hz<24||hz>144||seconds<320||seconds>7200)return 2;
        return mobility::levels::garageTrial(w,hz,seconds)?1:0;
    }
    if(argc>=3&&std::string(argv[1])=="--shopper-encounters"){
        int count=atoi(argv[2]),start=argc>=4?atoi(argv[3]):0;
        if(count<1||count>1000000||start<0||start>1000000)return 2;
        return mobility::parkingQA::visitorTrials(w,count,start)?0:1;
    }
    if(argc>=2&&std::string(argv[1])=="--gate-cycle"){
        int hz=argc>=3?atoi(argv[2]):30,seconds=argc>=4?atoi(argv[3]):7200;
        if(hz<24||hz>120||seconds<480||seconds>7200)return 2;
        return mobility::parkingQA::gateCycle(w,hz,seconds)?0:1;
    }
    bool residential=argc>=3&&std::string(argv[1])=="--gate-encounters";
    if(residential||(argc>=3&&std::string(argv[1])=="--encounters")){
        int count=atoi(argv[2]),start=argc>=4?atoi(argv[3]):0;
        if(count<1||count>1000000||start<0||start>1000000)return 2;
        return mobility::parkingQA::encounters(w,count,start,residential)?0:1;
    }
    int blocked=mobility::checkEstates(w)+mobility::daeun::check(w),walkHits=0,red=0,stops=0;
    blocked+=mobility::district::check(w);
    blocked+=mobility::checkMapEdge(w);
    blocked+=mobility::checkPlazaTurns(w);
    blocked+=mobility::levels::verify(w);
    float gap=1000,lip=0,axleError=0;
    for(auto& c:mobility::crossings){
        // Require a 1.5 m corridor on the centre of the marked crossing.
        for(float d=c.lo-.32f;d<c.hi+.32f;d+=.1f){
            V p=c.at(d);
            if(!w.clear(p,.75f)){
                std::cout<<"Blocked crossing "<<p.x<<","<<p.z<<"\n";
                ++blocked;break;
            }
        }
        for(float x:{c.lo,c.hi,c.islandLo,c.islandHi})if(x)
            for(float d=-.75f;d<=.75f;d+=.125f)lip=max(lip,mobility::curbHeight(c.at(x)+c.u*d));
    }
    for(const auto& path:mobility::walks){
        float length=(path.b-path.a).len();
        for(float d=0;d<length;d+=.1f){
            V p=path.a+(path.b-path.a)*(d/length);
            if(!w.clear(p,.29f)){
                std::cout<<"Blocked walk "<<path.id<<" at "<<p.x<<","<<p.z<<"\n";
                ++blocked;break;
            }
        }
    }
    auto& crowd=*w.crowd;
    mobility::Audit audit;
    mobility::parkingQA::Audit parking,gate;
    gate.residential=true;
    vector<float> prior(w.fleet.size());
    for(int k=0;k<=360*30;k++){
        float now=k/30.f,t=fmodf(now,40.f);
        w.simulate(now,{0,0});
        audit.inspect(w,crowd,{},false);
        parking.inspect(w,1.f/30);
        gate.inspect(w,1.f/30);
        for(const auto& c:w.fleet){
            auto& lane=w.lanes[c.route];
            if(k%6==0){
                auto a=mobility::cars[c.model];
                for(float z:{-a.rear,a.front})for(float x:{-a.track,a.track}){
                    P q=c.pose.p+c.pose.x*x+c.pose.z*z;
                    float floor=w.ground(q.flat());
                    if(crowd.garage.controls(c.id)){
                        using namespace mobility::levels;
                        V a=garageLocal(q.flat());
                        if(a.x>0)floor=a.x<run?rampHeight(w,a.x,a.z):slab(w);
                    }
                    axleError=max(axleError,fabsf(q.y+.004f-floor));
                }
            }
            for(size_t j=0;j<lane.stops.size();j++){
                float bar=lane.stops[j]+.445f; // centre + 2.345 m to bumper
                if(k&&prior[c.id]<=bar&&c.s>bar){
                    bool ew=lane.horizontal&&!(c.route==1&&j==0);
                    if(ew?t>=17:t<21||t>=36){
                        if(++red<=4)std::cout<<"Red entry "<<c.id<<" at "<<now<<" route "<<c.route<<"\n";
                    }
                }
                if(c.speed<.01f&&fabsf(c.s-lane.stops[j])<.01f)stops++;
            }
            prior[c.id]=c.s;
            // Lane distance has no meaning inside the parking area.
            // Check its oriented body separately, including other lanes.
            if(!crowd.onRoad(c.id))continue;
            for(auto& b:w.fleet)if(c.id!=b.id&&c.route==b.route&&crowd.onRoad(b.id)){
                float d=b.s-c.s;
                gap=min(gap,(d<0?d+lane.arc.back():d)-4.69f);
            }
        }
        for(auto& path:mobility::walks){
            V p=&path==&mobility::walks[mobility::aisleWalker]?crowd.aisle.pedestrian().p:
                &path==&mobility::walks[mobility::gateWalker]?crowd.gate.pedestrian().p:mobility::sample(path,now).p;
            if(w.touchesCar(p)&&++walkHits<=4)
                std::cout<<"Pedestrian conflict "<<path.id<<" at "<<now<<" "<<p.x<<","<<p.z<<"\n";
        }
    }
    std::cout<<"Crossings "<<std::size(mobility::crossings)<<" curb "<<lip*1000<<" mm, paths "
             <<std::size(mobility::walks)<<", blocked "<<blocked<<", pedestrian conflicts "<<walkHits
             <<", stopped samples "<<stops<<", red entries "<<red<<", minimum bumper gap "<<gap<<" m\n";
    std::cout<<"Maximum moving axle plane error "<<axleError*1000<<" mm\n";
    int trips=0,failed=0;
    for(auto& c:mobility::crossings)for(float sign:{1.f,-1.f})for(bool run:{false,true}){
        ++trips;
        if(!traverse(w,c,sign,run,crowd,audit)){
            ++failed;
            std::cout<<"Failed traverse "<<c.p.x<<","<<c.p.z<<" dir "<<sign<<" run "<<run<<"\n";
        }
    }
    std::cout<<"Player crossing trips "<<trips<<", failed "<<failed<<"\n";
    // Enter from both curbs, including at the wrong light. A car stopped
    // across the stripes used to trap the player and hit the next walker.
    int staggered=0;
    for(int i=0;i<int(std::size(mobility::crossings));i++)for(int phase=0;phase<20;phase++)for(float sign:{-1.f,1.f}){
        if(!traverse(w,mobility::crossings[i],sign,phase%2==0,crowd,audit,phase)){
            std::cout<<"Blocked at crossing "<<i<<" phase "<<phase<<" sign "<<sign<<"\n";
            failed++;
        }
        staggered++;
    }
    std::cout<<"Staggered crossing trips "<<staggered<<", total failed "<<failed<<"\n";
    audit.pavement(w,crowd);
    int expected=0;
    for(const auto& door:places::pilotDoors(w))if(door.art==0||door.art==1)expected++;
    bool ok=audit.report()&&audit.visits==expected&&axleError<.02f&&failed==0&&lip<.01f&&!blocked&&!walkHits&&!red&&stops>0&&gap>=1.5f;
    ok&=parking.report();
    ok&=mobility::parkingQA::shopping(w);
    if(w.crowd->aisle.shopper.shop.art==53){
        ok&=mobility::parkingQA::pairedTrips(w);
        // Previously could deadlock in the strip behind the bumper.
        ok&=mobility::parkingQA::visitorTrials(w,5,10);
        ok&=mobility::parkingQA::visitorTrials(w,5,60);
    }
    ok&=mobility::frontage::inspect(w,false);
    ok&=mobility::checkNorthSquare(w);
    ok&=gate.report();
    ok&=mobility::parkingQA::testArms(w);
    ok&=mobility::parkingQA::sweep(w,true);
    ok&=mobility::parkingQA::sweep(w);
    ok&=mobility::parkingQA::sweep(w,false,true);
    ok&=mobility::parkingQA::obstruction(w);
    ok&=mobility::parkingQA::obstruction(w,true);
    ok&=mobility::parkingQA::encounters(w);
    ok&=mobility::parkingQA::encounters(w,0,0,true);
    ok&=mobility::levels::garageTrial(w,30,330)==0;
    ok&=mobility::inspectLoose(w);
    std::cout<<(ok?"PASS":"FAIL")<<"\n";
    return ok?0:1;
}
