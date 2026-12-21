#include "autos.hpp"
#include "crowd.hpp"
#include "streets.hpp"
#include "culture.hpp"

namespace village {
V Lane::point(float s)const{
    if(s<=0)return nodes.front();
    if(s>=arc.back())return nodes.back();
    size_t i=std::upper_bound(arc.begin(),arc.end(),s)-arc.begin();
    return nodes[i-1]+(nodes[i]-nodes[i-1])*((s-arc[i-1])/(arc[i]-arc[i-1]));
}
float Lane::onRoad(V p)const{
    float best=1e10f,result=0;
    for(size_t j=1;j<nodes.size();j++){
        V q=nearest(p,nodes[j-1],nodes[j]);float d=(p-q).len();
        if(d<best){best=d;result=arc[j-1]+(nodes[j-1]-q).len();}
    }
    return result;
}
// Round the bends once when constructing each lane. Trim less than half
// of the adjacent chords so successive bends cannot cross one another.
static vector<V> roundBends(const vector<V>& path){
    vector<V> nodes{path.front()};
    for(size_t i=1;i+1<path.size();i++){
        V p=path[i],a=path[i-1]-p,b=path[i+1]-p;
        float r=min(9.f,.46f*min(a.len(),b.len()));
        if(r<.45f||fabsf(cross(a.unit(),b.unit()))<.02f){
            nodes.push_back(p);continue;
        }
        a=a.unit()*r;b=b.unit()*r;
        int n=clamp(int(ceilf(r*2)),5,16);
        for(int j=0;j<=n;j++){
            float t=float(j)/n;
            nodes.push_back(p+a*((1-t)*(1-t))+b*(t*t));
        }
    }
    nodes.push_back(path.back());
    return nodes;
}

void World::motorPool(){
    // Four shared meshes carry separate front and rear wheel vertex groups.
    for(int i:{0,1,2,5}){
        active=&batches[templatesBase+4+i];active->detail=10;
        vehicle({},{0,1},i,4.69f,1.92f,mobility::cars[i].height,0xffffff,true);
        mobility::splitDoor(*this,i);
    }
    auto road=[&](vector<V> path,bool eastWest,vector<V> stop,float velocity,float gap,V anchor){
        int route=int(lanes.size());
        auto& lane=lanes.emplace_back();
        path=roundBends(path);
        lane.nodes=path;lane.horizontal=eastWest;lane.speed=velocity;lane.turn=route<2;
        lane.arc.push_back(0);
        for(size_t j=1;j<path.size();j++)lane.arc.push_back(lane.arc.back()+(path[j]-path[j-1]).len());
        // stop position denotes the bumper. The pose pivot is at the car centre.
        for(V p:stop)lane.stops.push_back(lane.onRoad(p)-2.79f);
        // Burn the wheel tracks into the existing occlusion channel once.
        // Curve wear now follows actual axles through the turn, not a world axis.
        for(size_t i=1;i<path.size();i++){
            V a=path[i-1],b=path[i],side=(b-a).unit().left()*.767f;
            if(nearest({},a,b).len()>265)continue;
            for(float s:{-1.f,1.f}){
                V offset=side*s;
                roadMask(a+offset,b+offset,-.294f,2,.871f);
            }
        }
        float initial=lane.onRoad(anchor);
        for(float d=initial-floorf(initial/gap)*gap;d<lane.arc.back();d+=gap){
            const int models[]={1,5,0,2,1,0,5,1,2,0,1};
            int id=int(fleet.size());
            float speed=velocity*(.9f+.135f*fabsf(sinf(id*7.634f)));
            fleet.push_back({id,route,models[(id+route*2)%11],d,d,speed,speed});
        }
    };
    // Both approaches turn at Eco School Junction. A sequence of short
    // chords and a wheelbase-sized heading stencil keep the turn continuous.
    road({{-554,8.3f},{-184,6},{-158,5.74f},{-131,4.32f},{-30,3.74f},{0,4.56f},
          {52,3.98f},{60,3.8f},{64,3.3f},{67,2.12f},{69.3f,.43f},{71.1f,-2.14f},{72,-6},{72.25f,-15},
          {73.3f,-34},{74.4f,-55},{77.1f,-88},{80.4f,-112},{83.6f,-134},{87.5f,-156},{94.4f,-184},
          {105.8f,-227},{119.5f,-270},{147.7f,-340},{185.6f,-413},{242,-499},{310,-581}},
          true,{{-190,6},{-28.8f,4},{54.6f,4}},8.6f,81,{-48,4});
    road({{270,550},{242,510},{211,470},{196,444},{181.8f,420},{168,394},{150,356},{138.8f,331},
          {131,315},{123,291},{106,238},{88,168},{80,118},{75.81f,86},{73.8f,63},{72.5f,29},{72.4f,23},
          {72,20},{71,16},{69,13},{66,10.9f},{62.5f,9.1f},{57,8.56f},{7,9.1f},{-29,10.54f},{-130,11.07f},
          {-154,10.35f},{-187,10.1f},{-555,12.6f}},
          true,{{72,25.6f},{7.47f,9},{-153.3f,10}},8.3f,72,{36,9});
    vector<V> middle={{21,-252},{10,-199},{1,-152},{-3,-107},{-8,-59},{-9,-5},{-10,7},{-10,54},{-.13f,124},{8,189},{26,261},{30,272}};
    vector<V> west={{44,-638},{8,-588},{-38,-507},{-72,-442},{-98,-378},{-114,-336},{-127,-296},{-142,-238},
                    {-154,-182},{-163,-122},{-168.4f,-65.5f},{-170.4f,-31.3f},{-172,7.9f},{-168.7f,81.7f},{-161,147},
                    {-150.2f,218},{-129,305},{-108,375},{-89,425},{-72,459},{-59,487},{-16,567},{12,613}};
    for(float sign:{1.f,-1.f}){
        auto p=middle;
        for(auto& v:p)v.x+=sign*(v.z>180?1.65f:2.12f);
        if(localBuildings)mobility::culture::Street(*this).lanes(p,sign);
        if(sign<0)std::reverse(p.begin(),p.end());
        road(p,false,{{-9,sign<0?23.79f:-6.76f}},7.61f,97,{-10,sign<0?41.f:-23.f});
        p=west;for(auto& v:p)v.x+=sign*4.71f;
        if(sign<0)std::reverse(p.begin(),p.end());
        road(p,false,{{-171,sign<0?24.8f:-8.88f}},10.74f,102,{-171,sign<0?57.f:-34.f});
    }
    // Add two southbound arrivals in the existing free intervals. Keep
    // every earlier fleet ID stable for the other parking controllers.
    const auto& south=lanes[mobility::lot2::lane];
    for(float z:{-22.f,-67.f}){
        float s=south.onRoad(mobility::levels::ramp(-5.5f,z));
        bool clear=true;
        for(auto& c:fleet)if(c.route==mobility::lot2::lane&&fabsf(c.s-s)<11)clear=false;
        if(clear)fleet.push_back({int(fleet.size()),mobility::lot2::lane,z< -40?2:0,s,s,7.3f,7.3f});
    }
    crowd->garage.reset(*this);
}
bool World::touchesCar(V p)const{
    if(!live)return false;
    for(auto& c:fleet){
        V d=p-c.center();
        if(c.hidden||dot(d,d)>9.f||crowd->garage.underground(c.id))continue;
        V u=c.forward()*1.46f;
        if((nearest(p,c.center()-u,c.center()+u)-p).len()<1.24f||c.fromBody(p).len()<.285f)return true;
    }
    return false;
}
void mobility::seatDriver(const World& w,Driver& car,V p,V u){
    V x=-u.left();
    auto& m=car.pose;
    auto a=mobility::cars[car.model];
    V front=p+u*a.front,rear=p-u*a.rear,track=x*a.track;
    float fl=w.ground(front-track),fr=w.ground(front+track);
    float rl=w.ground(rear-track),rr=w.ground(rear+track);
    float pitch=(fl+fr-rl-rr)/(2*(a.front+a.rear));
    float bank=(fr+rr-fl-rl)/(4*a.track);
    m.x=P(x,bank);m.z=P(u,pitch);m.y=cross(m.z,m.x).unit();
    m.tint=1; m.motion=car.travel;m.flags=1+car.brake;m.p=P(p,(fl+fr+rl+rr)*.25f-.004f-.5f*pitch*(a.front-a.rear));
}
static void locate(const World& w,Driver& car,const Lane& route){
    V u=(route.point(car.s+1.46f)-route.point(car.s-1.46f)).unit();
    mobility::seatDriver(w,car,route.point(car.s),u);
}
void World::drive(float dt,float now,V observer){
    auto& aisle=crowd->aisle;
    auto& gate=crowd->gate;
    // A driver that finishes the manoeuvre has already moved in this
    // substep. Allow the lane controller to take over on the next one.
    const int lotDriver=aisle.controlledDriver();
    const int gateDriver=gate.controlledDriver();
    auto& garage=crowd->garage;
    aisle.advance(*this,dt,observer);
    if(lotDriver>=0&&!aisle.controls(lotDriver))garage.leftSurfaceLot(fleet[lotDriver]);
    gate.advance(*this,dt,observer);
    const int returned=garage.advance(*this,dt,observer);
    const float t=fmodf(now,40.f);
    // A player can step onto the stripes at any point in the cycle. Reserve
    // the full crossing before the car reaches it, including the other lane.
    // Include the curb approach: waiting until a foot is over the paint
    // can leave a bumper halfway across a narrow crossing.
    constexpr float approach=.78f;
    const mobility::Crossing* occupied=nullptr;
    for(const auto& c:mobility::crossings){
        V d=observer-c.p;
        float progress=cross(c.u,d);
        if(fabsf(dot(c.u,d))<=c.width*.5f+.25f&&progress>=c.lo-approach&&progress<=c.hi+approach){
            occupied=&c;
            break;
        }
    }
    struct Walker {V p,velocity;};
    Walker crossing[std::size(mobility::walks)];
    int count=0;
    for(size_t i=0;i<crowd->count;i++){
        const auto& route=mobility::walks[i];
        if(!route.crossing)continue;
        auto at=mobility::sample(route,now);
        // Carry the last measured sidestep into the next short physics step.
        if(crowd->last>=0&&now>=crowd->last&&now-crowd->last<=.18f)at.p=at.p+crowd->offset[i];
        if(at.distance>0&&at.distance<at.length)
            crossing[count++]={at.p,at.dir*route.speed};
    }
    for(auto& c:fleet){
        if(c.id==returned||garage.controls(c.id))continue;
        if(c.id==lotDriver||c.id==gateDriver||aisle.controls(c.id)||gate.controls(c.id))continue;
        auto& lane=lanes[c.route];
        float v=c.preferred,limit=1e5f;
        V u=c.forward(),p=c.center();
        // Feather the throttle on approach and feed it back in on exit.
        if(lane.turn){
            float f=clamp(((p-V{69,7}).len()-10.f)/17.f,0.f,1.f);
            v=min(v,4.18f+f*f*(3-2*f)*(v-4.18f));
        }
        for(size_t i=0;i<lane.stops.size();i++){
            bool ew=lane.horizontal;
            if(c.route==1&&i==0)ew=false;
            float gap=lane.stops[i]-c.s;
            bool green=ew?t<15:(t>=21&&t<34);
            bool amber=ew?(t>=15&&t<17):(t>=34&&t<36);
            if(!green&&gap>=0&&!(amber&&gap<c.speed*c.speed/6.8f+.65f))limit=min(limit,gap);
            // On a bend the downstream crossing can be perpendicular
            // to the current heading. Reserve it in lane distance before
            // queuing across the upstream stripes.
            if(occupied&&lane.turn&&gap>=-.12f&&gap<45){
                float exit=lane.onRoad(occupied->p);
                float ahead=exit-lane.stops[i];
                V offset=lane.point(exit)-occupied->p;
                float side=cross(occupied->u,offset);
                if(ahead>9&&ahead<45&&fabsf(dot(occupied->u,offset))<occupied->width*.5f&&
                   side>occupied->lo-1&&side<occupied->hi+1)
                    limit=min(limit,max(0.f,gap));
            }
        }
        // Following distance and junction blocking. A driver which is already
        // crossing takes precedence over a newly released perpendicular lane.
        for(auto& other:fleet)if(other.id!=c.id&&!other.hidden&&crowd->onRoad(other.id)){
            if(other.route==c.route){
                float gap=other.s-c.s;
                if(gap<0)gap+=lane.arc.back();
                if(gap>0){
                    limit=min(limit,gap-6.27f);
                    // Moving headway and stopping clearance are separate. A
                    // follower eases off before it reaches the hard bumper gap.
                    float headroom=gap-6.27f-c.speed*1.12f;
                    if(headroom<8)v=min(v,max(0.f,other.speed+.81f*headroom));
                }
            }else if(fabsf(dot(u,other.forward()))<.68f){
                V rel=other.center()-p;
                float ahead=dot(u,rel),side=fabsf(cross(u,rel));
                if(ahead>2.2f&&ahead<17&&side<3.86f)limit=min(limit,ahead-3.85f);
            }
        }
        for(int i=0;i<count;i++){
            auto& walker=crossing[i];
            V rel=walker.p-p;
            float distance=dot(rel,u);
            if(distance<.1f||distance>23.f)continue;
            float ahead=clamp((distance-3.5f)/max(2.f,c.speed),0.f,1.54f);
            V future=rel+walker.velocity*ahead;
            float side=cross(u,rel),predicted=cross(u,future);
            if(min(fabsf(side),fabsf(predicted))<1.65f||side*predicted<0)
                limit=min(limit,distance-3.52f);
        }
        V delta=observer-p;
        float forward=dot(delta,u),side=fabsf(cross(delta,u));
        if(occupied&&forward>0&&forward<55&&!c.hidden){
            V axis=occupied->u;
            float cosine=dot(axis,u);
            if(fabsf(cosine)>.76f){
                float along=dot(occupied->p-p,axis)/cosine;
                float across=cross(axis,p+u*along-occupied->p);
                float before=along-(occupied->width*.5f+.8f)/fabsf(cosine)-2.35f;
                // Roundoff in the projected bumper must not release a stopped car.
                if(before>=-.12f&&across>occupied->lo-1&&across<occupied->hi+1){
                    // Hold at the upstream light when the exit is occupied.
                    // Otherwise a queue backs across the opposite crosswalk.
                    for(float stop:lane.stops){
                        float gap=stop-c.s;
                        if(gap>=-.12f&&before-gap<45.f)before=min(before,gap);
                    }
                    limit=min(limit,max(0.f,before));
                }
            }
        }
        if(forward>0&&forward<28&&side<1.91f&&!c.hidden)limit=min(limit,forward-3.39f);
        float entryLimit=1e5f;
        aisle.constrain(c,v,entryLimit);
        gate.constrain(c,v,entryLimit);
        garage.constrain(c,v,entryLimit);
        float wanted=min(v,sqrtf(2*2.94f*max(0.f,limit)));
        if(limit<.75f)wanted=min(wanted,max(.061f,limit*3.24f));
        float speed=clamp(wanted,c.speed-6.24f*dt,c.speed+2.48f*dt);
        float step=min(max(0.f,limit),speed*dt);
        if(step<speed*dt)speed=step/std::max(dt,.0001f);
        float stop=(speed+.013f<c.speed||speed<.35f)?1.f:0.f;
        step=min(step,entryLimit);
        c.brake+=(stop-c.brake)*min(1.f,dt*12);
        c.speed=speed;c.s+=step;c.travel+=step;
        if(c.s>lane.arc.back())c.s-=lane.arc.back();
        locate(*this,c,lane);
        if(c.id==aisle.owner)aisle.lamps(c);
        if(c.id==gate.owner)gate.lamps(c);
        if(garage.find(c.id))c.pose.flags+=8;
    }
}
void World::simulate(float time,V observer){
    crowd->loose.advance(*this,time,observer);
    if(!live||lanes.empty())return;
    if(time==lastTime&&(observer-lastObserver).len()<.00001f)return;
    bool jump=lastTime<0||time<lastTime||time-lastTime>1.f;
    if(jump){
        crowd->last=-1;
        crowd->aisle.reset(*this);
        crowd->gate.reset(*this);
        crowd->garage.reset(*this);
        // Turning traffic back on, or loading a view directly beneath an
        // arm, must not trap a pedestrian in the newly activated barrier.
        auto& portal=*crowd->gate.portal;
        for(auto* arm:{&portal.in,&portal.out}){
            V check=observer;
            if(arm->push(check))arm->angle=1;
        }
        // Include the full first parking trip in deterministic camera seeks.
        lastTime=time>160?time-fmodf(time,40.f):0.f;
        for(auto& c:fleet){
            c.s=c.start;c.speed=c.preferred;c.brake=0;c.travel=0;c.hidden=false;
            locate(*this,c,lanes[c.route]);
        }
    }
    float dt=time-lastTime;int steps=max(1,int(ceilf(dt*30.f)));
    if(dt>0)for(int k=1;k<=steps;k++)drive(dt/steps,lastTime+dt*k/steps,observer);
    nearCars.clear();
    for(auto& c:fleet){
        if(crowd->garage.underground(c.id))continue;
        V u=c.forward()*1.47f;
        if(jump||(lastObserver-observer).len()>2){
            if((observer-nearest(observer,c.center()-u,c.center()+u)).len()<1.38f)c.hidden=true;
        }
        if(c.hidden&&(observer-c.center()).len()>11)c.hidden=false;
        if(!c.hidden&&(observer-c.center()).len()<12)nearCars.push_back(c.id);
    }
    crowd->advance(*this,time,observer);
    lastTime=time;lastObserver=observer;
}
}
