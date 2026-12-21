#include "crowd.hpp"

namespace village::mobility {
namespace {
float ease(float x){x=clamp(x,0.f,1.f);return x*x*(3-2*x);}
V rotate(V dir,float angle){return dir*cosf(angle)+dir.left()*sinf(angle);}
float angle(V a,V b){return atan2f(cross(a,b),dot(a,b));}

// Keep the centre of the entrance vacant. Approach the display beside the
// door from the same side of the street, curving around the last planter.
Visit connect(const World& w,const Walk& walk,const places::Door& door){
    if(door.width<1||door.depth<1||fabsf(door.outward.len()-1)>.01f)return {};
    V u=(walk.b-walk.a).unit();
    V n=door.outward;
    auto clear=[&](V p){return w.clear(p,.65f)&&w.pixel(p).asphalt<180;};
    auto segment=[&](V a,V b){
        int steps=max(1,int(ceilf((b-a).len()/.075f)));
        for(int i=0;i<=steps;i++)if(!clear(a+(b-a)*(float(i)/steps)))return false;
        return true;
    };
    for(float side:{-1.f,1.f}){
        V along=n.left()*side;
        V stop=door.centre+n*min(1.16f,door.depth)+along*(door.width*.5f+.69f);
        if(!clear(stop)||!w.validSpawn(stop))continue;
        // Start the bend on a clear part of the existing pavement. The
        // quadratic corner has a common tangent on entry and departure.
        for(float t=0;t<=9;t+=.35f){
            V bend=walk.a+u*t;
            if(!segment(stop,bend)||!segment(bend,walk.b))continue;
            V v=(bend-stop).unit();
            float r=min(1.35f,(bend-stop).len()*.44f);
            if(dot(v,u)<-.84f||r<.1f)continue;
            Visit visit{door,{stop},{0},door.art==0?3.75f:4.65f};
            for(int k=0;k<=12;k++){
                float a=k/12.f;
                visit.path.push_back(bend-v*(r*(1-a)*(1-a))+u*(r*a*a));
            }
            visit.path.push_back(walk.b);
            bool valid=true;
            for(size_t j=1;j<visit.path.size();j++){
                V a=visit.path[j-1],b=visit.path[j];
                if(!segment(a,b)){valid=false;break;}
                visit.arc.push_back(visit.arc.back()+(b-a).len());
            }
            if(valid)return visit;
        }
    }
    return {};
}
}

V Visit::point(float s)const{
    if(s<=0)return path.front();
    if(s>=arc.back())return path.back();
    auto i=std::upper_bound(arc.begin(),arc.end(),s)-arc.begin();
    return path[i-1]+(path[i]-path[i-1])*((s-arc[i-1])/(arc[i]-arc[i-1]));
}
void Crowd::plan(const World& w,const vector<places::Door>& doors){
    loose.place(w);
    visits={};last=-1;
    gate.reset(w);
    aisle.shopper.shop={};
    for(const auto& door:doors){
        if(door.art==53){aisle.shopper.shop=door;continue;}
        // Two existing east-side walkers visit the corner stores. Never
        // infer a shop from proximity, or route to a missing address.
        if(door.art!=0&&door.art!=1)continue;
        size_t index=door.art==0?2:4;
        if(visits[index].path.empty())visits[index]=connect(w,walks[index],door);
    }
}
Pedestrian Crowd::sampleAt(size_t i,float now)const{
    const auto& walk=walks[i];
    const auto& visit=visits[i];
    if(visit.path.empty()){
        auto* control=i==aisleWalker?&aisle:i==gateWalker?&gate:nullptr;
        auto [p,dir,t,period,distance,length]=control?control->pedestrian():sample(walk,now);
        float turn=walk.crossing?1.15f:.81f;
        float pivot=ease((t-period+turn)/turn);
        float motion=ease(distance/.38f)*ease((length-distance)/.36f);
        if(control&&control->waiting)return {p,dir,distance,0,-.57f};
        // Look up the road once before stepping off the kerb.
        float check=walk.crossing?ease((t-period+2.8f)/.65f)*(1-pivot):0;
        return {p,rotate(dir,pi*pivot),distance,motion,.43f*check};
    }

    // Accelerate and ease off over half a second. Count stride distance
    // only while translating, so the shoes settle during the turn.
    constexpr float ramp=.52f,farWait=1.28f;
    float length=visit.arc.back(),trip=length/walk.speed+ramp;
    float t=fmodf(now+(visit.door.art==0?-6.f:-9.f)+2*trip+visit.wait+farWait,2*trip+visit.wait+farWait);
    bool leaving=t>=visit.wait&&t<visit.wait+trip+farWait;
    float elapsed=leaving?t-visit.wait:t<visit.wait?trip+t:t-visit.wait-trip-farWait;
    float clock=clamp(elapsed,0.f,trip);
    float edge=min(clock,trip-clock);
    float distance=walk.speed*(edge<ramp?.5f*edge*edge/ramp:edge-.5f*ramp);
    if(clock>trip*.5f)distance=length-distance;
    float s=leaving?distance:length-distance;
    V p=visit.point(s);
    V tangent=(visit.point(s+.36f)-visit.point(s-.36f)).unit();
    float motion=clamp(edge/ramp,0.f,1.f);
    if(leaving){
        return {p,rotate(tangent,pi*ease((elapsed-trip+.06f)/1.17f)),distance,motion};
    }
    V toDoor=(visit.door.centre-visit.path.front()).unit();
    float waiting=elapsed-trip;
    float arrive=ease((waiting+.34f)/1.23f),depart=ease((waiting-visit.wait+1.12f)/1.12f);
    V inbound=-tangent;
    V face=rotate(inbound,angle(inbound,toDoor)*arrive);
    float look=ease((waiting+1.4f)/1.42f)*(1-depart);
    float lead=clamp(-angle(face,toDoor),-.65f,.65f)*look;
    return {p,rotate(face,angle(face,tangent)*depart),distance,motion,lead,look};
}

void Crowd::advance(const World& w,float now,V player){
    // The same clearance works with or without rain. Changing weather
    // therefore never teleports a walker or resets their gait.
    constexpr float spacing=1.32f,personal=.89f;
    float dt=now-last;
    bool reset=last<0||dt<0||dt>.18f||(player-observer).len()>2;
    if(!reset&&dt==0&&(observer-player).len()<.00001f)return;
    V playerSpeed=!reset&&dt>.0001f?(player-observer)*(1/dt):V{};
    float relax=reset?1.f:1.f-expf(-dt*2.8f);
    last=now;observer=player;
    // A walker waiting at the edge of an aisle must not sidestep
    // towards the passing car just to clear the player. Allow for
    // their umbrella, including during recovery to the centre line.
    auto blocked=[&](size_t i,V p){
        const Aisle* aisleControl=i==gateWalker?&gate:i==aisleWalker?&aisle:nullptr;
        if(aisleControl&&aisleControl->owner>=0){
            const auto& car=w.fleet[aisleControl->owner];
            if(car.fromBody(p).len()<.65f)return true;
        }
        return w.touchesCar(p);
    };
    std::array<V,count> home,velocity;
    for(size_t i=0;i<count;i++){
        auto& a=people[i];
        a=sampleAt(i,now);
        home[i]=a.p;
        velocity[i]=a.dir*(walks[i].speed*a.motion);
        float len=offset[i].len();
        if(len>.001f&&!reset){
            V q=a.p+offset[i]*(1-min(relax,dt*1.47f/len));
            if(w.clear(q,.62f)&&!blocked(i,q))a.p=q;
            else for(float scale:{.96f,.89f,.75f,.5f,.25f}){
                V slide=a.p+(q-a.p)*scale;
                if(w.clear(slide,.62f)&&!blocked(i,slide)){a.p=slide;break;}
            }
        }
    }
    // Constrain the entire adjustment to the pavement. Even on time seeks
    // a free end point on the far side of a railing is not reachable.
    auto shift=[&](size_t i,V delta){
        if(dot(delta,delta)<1e-10f)return false;
        V& p=people[i].p;
        V q=p+delta;
        if(!w.clear(q,.62f)||blocked(i,q))return false;
        V travel=q-home[i];
        for(float d=.18f;d<travel.len();d+=.18f)
            if(!w.clear(home[i]+travel.unit()*d,.52f))return false;
        p=q;
        return true;
    };

    // Take a side before meeting rather than pushing back along the path.
    // Preserve the chosen side through a head-on pass, including a runner.
    auto pass=[&](size_t i,V other,V speed,float width){
        V rel=other-people[i].p,closing=velocity[i]-speed;
        if(dot(rel,rel)>30||dot(closing,closing)<.1f)return;
        V axis=closing.unit();
        float ahead=dot(axis,rel),side=cross(axis,rel);
        if(ahead<0||fabsf(side)>=width)return;
        float weight=ease((.95f-ahead/closing.len())/.71f);
        V lateral=axis.left()*(side>0?-1.f:1.f);
        float limit=reset?width:dt*3.3f;
        float amount=width-fabsf(side);
        V next=people[i].p+velocity[i]*min(.56f,ahead/closing.len());
        if(fabsf(side)<.4f&&!w.clear(next+lateral*amount,.64f)&&w.clear(next-lateral*(width+fabsf(side)),.64f)){
            lateral=-lateral;amount=width+fabsf(side);
        }
        shift(i,lateral*min(limit,amount*weight));
    };
    for(size_t i=0;i<count;i++){
        pass(i,player,playerSpeed,personal+.14f);
        for(size_t j=i+1;j<count;j++){
            V gap=people[j].p-people[i].p;
            if(dot(gap,gap)>21)continue;
            float span=gap.len();
            if(span<.01f)continue;
            V axis=(velocity[i]-velocity[j]).unit();
            if(dot(axis,gap)<=0)continue;
            float share=(spacing+fabsf(cross(axis,gap)))*.5f;
            pass(i,people[j].p,velocity[j],share);
            pass(j,people[i].p,velocity[i],spacing);
        }
    }

    for(int iter=0;iter<5;iter++){
        bool moved=false;
        for(size_t i=0;i<count;i++){
            V& p=people[i].p;
            V gap=p-player;
            if(dot(gap,gap)<personal*personal){
                V axis=gap.len()<.001f?people[i].dir.left():gap.unit();
                for(float turn:{0.f,.6f,-.6f,1.24f,-1.24f,1.76f,-1.76f,pi})
                    if(shift(i,rotate(axis,turn)*(personal+.002f)-gap)){moved=true;break;}
            }
            for(size_t j=i+1;j<count;j++){
                V diff=p-people[j].p;
                if(dot(diff,diff)>=spacing*spacing)continue;
                V axis=diff.len()>.001f?diff.unit():people[i].dir.left();
                V push=axis*(spacing+.002f-diff.len());
                bool a=shift(i,push*.5f);
                bool b=shift(j,-push*(a?.5f:1.f));
                if(a&&!b)shift(i,push*.5f);
                moved|=a||b;
            }
        }
        if(!moved)break;
    }
    for(size_t i=0;i<count;i++)offset[i]=people[i].p-home[i];
}
}
