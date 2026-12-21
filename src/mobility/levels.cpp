#include "sections.hpp"
#include "autos.hpp"
#include "crowd.hpp"

namespace village::mobility::levels {
namespace {
constexpr float margin=.34f;
constexpr float entry=rail-margin;
constexpr float deckEdge=deckHalf-margin;
bool lane(float z){return fabsf(z)>=divider+margin&&fabsf(z)<=half-margin;}
bool basementFree(V a){
    if(a.x<0||a.x>back-margin||a.z<-half+margin)return false;
    if(a.x<room+margin){
        if(a.z>half-margin)return false;
        return a.x>=run-.55f||fabsf(a.z)>=divider+margin;
    }
    if(a.z>farWall-margin)return false;
    // Keep the turning areas at either end clear, including the fire lane.
    if(a.x<36||a.x>120||a.z<2.5f||a.z>14.f)return true;
    int i=int(floorf((a.x-39.3f)/2.65f+.5f));
    for(int j=max(0,i-1);j<=min(29,i+1);j++){
        float x=39.3f+j*2.65f;
        if(fabsf(a.x-x)<1.32f&&fabsf(a.z-8.18f)<.455f)return false;
        for(int row=0;row<2;row++){
            if(!occupied(row,j))continue;
            const auto car=cars[(j+row*2)%5];
            if(fabsf(a.x-x)<car.width*.5f+.295f&&
               fabsf(a.z-(row?10.79f:5.57f))<car.length*.5f+.295f)return false;
        }
    }
    for(int j=0;j<=30;j+=3)
        if(fabsf(a.x-(37.975f+2.65f*j))<.68f&&fabsf(a.z-8.18f)<.68f)return false;
    return true;
}
bool bridgeFree(V a){
    if(fabsf(a.z)<=deckEdge)return a.x>=-entry&&a.x<=span+entry;
    return fabsf(a.z)<=bottom&&fabsf(a.x-(a.z<0?0:span))<=entry;
}
V single(const World& w,Layer& layer,V p,V delta){
    V q=p+delta;
    if(layer==Layer::street){
        if(p.z<-390&&p.x>150&&p.x<245){
            V a=bridgeLocal(p),b=bridgeLocal(q);
            if(fabsf(a.z)>=bottom&&fabsf(b.z)<bottom&&bridgeFree(b)){
                layer=Layer::bridge;return q;
            }
        }
        if(p.x>-20&&p.x<0&&p.z<-85&&p.z>-119){
            V a=garageLocal(p),b=garageLocal(q);
            if(a.x<=0&&b.x>0&&lane(b.z)&&!w.crowd->garage.obstructs(w,q)){layer=Layer::garage;return q;}
        }
        return w.step(p,delta);
    }
    bool high=layer==Layer::bridge;
    V a=high?bridgeLocal(p):garageLocal(p),b=high?bridgeLocal(q):garageLocal(q);
    auto open=[&](V pos){
        return high?bridgeFree(pos):basementFree(pos)&&!w.crowd->garage.obstructs(w,ramp(pos.x,pos.z));
    };
    bool end=high?fabsf(b.z)>bottom&&fabsf(b.x-(b.z<0?0:span))<=entry:b.x<0&&lane(b.z);
    if(end){
        if(w.validSpawn(q)&&!w.touchesCar(q)){layer=Layer::street;return q;}
        return p;
    }
    if(open(b))return q;
    // Slide along rails and curbs without crossing the corner.
    V axis=high?footbridge.u:-daeun::east;
    if(open({b.x,a.z}))return p+axis*(b.x-a.x);
    if(open({a.x,b.z}))return p+axis.left()*(b.z-a.z);
    return p;
}
}

V step(const World& w,Layer& layer,V p,V delta){
    // Also cover scripted motion and low frame rates. Never sweep straight
    // through a pillar or miss a narrow entry seam in a single update.
    int n=max(1,int(ceilf(delta.len()/.075f)));
    for(int i=0;i<n;i++)p=single(w,layer,p,delta*(1.f/n));
    return p;
}
float floor(const World& w,Layer layer,V p){
    if(layer==Layer::bridge){
        V a=bridgeLocal(p);
        if(fabsf(a.z)<=deckHalf)return deck(w);
        return stairHeight(w,a.z<0?-1.f:1.f,fabsf(a.z),a.x-(a.z<0?0:span));
    }
    if(layer==Layer::garage){
        V a=garageLocal(p);
        return a.x<run?rampHeight(w,a.x,a.z):slab(w);
    }
    float h=w.foot(p)+w.crowd->leaders.feet(p)+w.crowd->city.feet(p);
    if(w.localBuildings)h+=w.crowd->shopStairs.height(w,p);
    return h;
}
V observer(Layer layer,V p){
    // Off-street players must not cause a passing driver to brake or vanish.
    if(layer==Layer::bridge&&fabsf(bridgeLocal(p).z)<bottom-3)return {800,800};
    if(layer==Layer::garage&&garageLocal(p).x>2)return {800,800};
    return p;
}
bool covered(Layer layer,V p){return layer==Layer::garage&&garageLocal(p).x>.35f;}
bool garageVisible(const World& w,V eye,float height){
    // The slab occludes the room from the square. The mouth and the
    // exposed part of the ramp belong to regular street tiles.
    V a=garageLocal(eye);
    if(a.x<=cut)return a.x> -32&&fabsf(a.z)<half+1.f+max(0.f,-a.x);
    return a.x<back+1&&a.z> -half-1&&a.z<farWall+1&&height<w.ground(eye);
}
V approach(bool bridge){return bridge?stair(-1,bottom+1.76f):ramp(-.58f,-2.99f);}
Layer viewpoint(const World& w,int index,V& p,float& yaw,float& pitch){
    const auto& garage=w.crowd->garage;
    V target;
    float stall=Garage::stall(garage.focus());
    switch(index%3){
    case 0:p=ramp(-2.48f,4.35f);target=ramp(3.9f,-1);pitch=-9*rad;break;
    case 1:p=ramp(stall-6.25f,-2.96f);target=ramp(stall+.4f,3.5f);pitch=-5*rad;break;
    default:p=ramp(.82f,2.98f);target=ramp(5,.75f);pitch=-7*rad;break;
    }
    V d=target-p;yaw=atan2f(d.x,d.z);
    return index%3?Layer::garage:Layer::street;
}
V direction(bool bridge){return bridge?footbridge.u.left():-daeun::east;}
}
