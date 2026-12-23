#include "loose.hpp"
#include "northshops.hpp"
#include "taxi_rank.hpp"
#include "leaders_bins.hpp"
#include "plaza_bins.hpp"
#include "tower_bin.hpp"
#include "jiseong.hpp"
#include "hanbit.hpp"
#include "crowd.hpp"

namespace village::mobility {
namespace {
using Item=LooseItems::Item;
constexpr float flat=pi*.5f;
struct Profile {float radius,halfHeight,drag,kick;};
// Footprint in metres, sliding deceleration and response to a moving shoe.
constexpr Profile shape[]={
    {.181f,.221f,5.7f,.43f}, {.245f,.107f,4.1f,.64f},
    {.045f,.124f,2.4f,1.32f}, {.051f,.078f,3.4f,1.19f},
    {.037f,.065f,2.9f,1.27f}, {.093f,.008f,5.2f,.93f},
    {.228f,.016f,4.9f,.61f}, {.109f,.027f,4.3f,.72f},
    {.243f,.107f,4.55f,.66f}, {.127f,.053f,3.25f,.96f},
    {.241f,.119f,6.5f,.31f}, {.395f,.50f,3.45f,.285f},
    {.309f,.047f,3.28f,.79f}, {.234f,.582f,4.35f,.47f},
    {.210f,.300f,4.85f,.40f}, {.214f,.346f,4.75f,.54f},
    {.158f,.297f,4.25f,.61f}, {.173f,.431f,6.05f,.37f},
    // Detached rubber foot scrubs along the road instead of rolling.
    {.130f,.3755f,6.4f,.31f}
};
static_assert(std::size(shape)==LooseItems::TypeCount);

bool clear(const World& w,const Item& a,V p,V u,float span){
    // Sample a swept capsule, including both ends of a long broom.
    int n=int(ceilf(span/max(.025f,a.radius*.81f)));
    for(int i=-n;i<=n;++i){
        V q=p+u*(n?span*i/n:0);
        if(!w.clear(q,a.radius+.008f)||q.len()>radius-.4f)return false;
    }
    return true;
}

// Project both rectangular rims onto their four face normals. Wall and
// post contacts still use a conservative circle around the outer corners.
bool rimsOverlap(V p,V forward,const Item& other,float extra=0){
    auto span=[](V axis,V n){
        return .136f*fabsf(dot(axis,n))+.191f*fabsf(cross(axis,n));
    };
    for(V n:{forward,forward.left(),other.axis,other.axis.left()})
        if(fabsf(dot(other.p-p,n))>=span(forward,n)+span(other.axis,n)+extra)return false;
    return true;
}

// Reject a translation or rotation before the wall pins the stack against
// its neighbour and makes separation impossible.
bool fitsRow(const LooseItems& scene,const Item& a,V p,V axis){
    for(const auto& b:scene.items)
        if(&a!=&b&&b.type==LooseItems::Crates&&rimsOverlap(p,axis,b))return false;
    return true;
}

bool seat(const World& w,const LooseItems& scene,Item& a,V p,V axis){
    if(!scene.floors)return true;
    float lift=scene.support(w,p,a,axis);
    if(lift>a.lift+.052f)return false;
    a.hop+=max(0.f,a.lift-lift-.008f);
    if(a.hop>0)a.active=true;
    a.lift=lift;
    return true;
}

bool move(const World& w,const LooseItems& scene,Item& a,V to){
    // A push from another object can cross a step too. Update the
    // support after every accepted displacement, even on the last tick.
    auto place=[&](V p){
        // Bins between a sill and a mirror, or cartons against the
        // taxi hedge, can be pinned. Stop just inside the contact band
        // so the impulse transfers before the two shapes overlap.
        auto packing=[](const Item& x){return x.type==LooseItems::Carton||x.type==LooseItems::Cardboard;};
        if(a.type==LooseItems::WheelBin||packing(a))for(const auto& b:scene.items){
            if(&a==&b||(a.type==LooseItems::WheelBin?b.type!=a.type:!packing(b)))continue;
            float limit=a.radius+b.radius+.00025f;
            V end=p-b.p;
            if(dot(end,end)>=limit*limit)continue;
            // On a raised landing allow deflection as the outer
            // box falls over the edge. It can leave the contact plane.
            if(packing(a)&&max(a.lift,b.lift)>.06f&&
               clear(w,b,p-end.unit()*limit,b.axis,b.reach()))continue;
            V from=a.p-b.p,delta=p-a.p;
            float inward=-dot(delta,from);
            if(inward>0)
                p=a.p+delta*clamp((dot(from,from)-limit*from.len())/inward,0.f,1.f);
        }
        if(!clear(w,a,p,a.axis,a.reach()))return false;
        if(a.type==LooseItems::Crates&&!fitsRow(scene,a,p,a.axis))return false;
        if(!seat(w,scene,a,p,a.axis))return false;
        // Contact correction and glancing slides travel on the same wheels.
        if(a.type==LooseItems::WheelBin)a.roll+=dot(p-a.p,a.axis)/.10f;
        // A shoe can move the drum farther than its free velocity would.
        // Count every accepted sideways displacement, including contact
        // corrections, exactly once.
        if(a.rolls()&&a.lean==flat)a.roll+=dot(p-a.p,a.axis.left())/a.radius;
        a.p=p;
        return true;
    };
    if(place(to))return true;
    if(a.type==LooseItems::Crates){
        // Slide along the local ribs when a neighbour stops a diagonal
        // shove. World X/Z would jam rows on a slanted pavement.
        V d=to-a.p;
        for(V axis:{a.axis,a.axis.left()})
            if(!place(a.p+axis*dot(d,axis)))a.velocity=a.velocity-axis*dot(a.velocity,axis);
        return false;
    }
    // A glancing blow should slide along a bin rather than bounce straight back.
    for(int k=0;k<2;++k){
        V q=k?V{a.p.x,to.z}:V{to.x,a.p.z};
        if(!place(q))(k?a.velocity.z:a.velocity.x)*=-.17f;
    }
    return false;
}

// Test the nearest parts of the two horizontal capsules. A nudge of the
// broom handle can displace a nearby can without making either a wall.
bool contact(const World& w,const LooseItems& scene,Item& a,Item& b,bool impulse){
    if(a.type==LooseItems::Crates&&b.type==LooseItems::Crates)return false; // Checked in fitsRow.
    if((a.type==LooseItems::Wrapping&&a.hop>.16f)||
       (b.type==LooseItems::Wrapping&&b.hop>.16f))return false;
    V ab=b.p-a.p;
    // A broad rim or a sheet landing in a narrow gap may engage more
    // than one neighbour in a single step.
    float gap=a.radius+b.radius;
    if(a.type==LooseItems::WheelBin||b.type==LooseItems::WheelBin||
       ((a.type==LooseItems::Carton||a.type==LooseItems::Cardboard)&&
        (b.type==LooseItems::Carton||b.type==LooseItems::Cardboard))||
       a.type==LooseItems::Wrapping||b.type==LooseItems::Wrapping||
       a.type==LooseItems::Cover||b.type==LooseItems::Cover||
       a.type==LooseItems::Drum||b.type==LooseItems::Drum||
       a.type==LooseItems::Folded||b.type==LooseItems::Folded)gap+=.0008f;
    // Leave enough clearance for the parcel between adjacent crate
    // columns while positional corrections settle along the row.
    if((a.type==LooseItems::Carton&&b.type==LooseItems::Crates)||
       (b.type==LooseItems::Carton&&a.type==LooseItems::Crates))gap+=.0018f;
    float limit=gap+a.reach()+b.reach();
    if(dot(ab,ab)>=limit*limit)return false;
    V u=a.axis*a.reach(),v=b.axis*b.reach();
    V p=nearest(b.p,a.p-u,a.p+u),q=nearest(p,b.p-v,b.p+v);
    p=nearest(q,a.p-u,a.p+u);
    float d=(q-p).len();
    if(d>=gap-.0001f)return false;
    V n=d>.0001f?(q-p)*(1/d):ab.unit();
    float share=a.kick/(a.kick+b.kick);
    float closing=dot(a.velocity-b.velocity,n);
    if(impulse&&closing>0){
        a.velocity=a.velocity-n*(1.17f*closing*share);
        b.velocity=b.velocity+n*(1.17f*closing*(1-share));
    }
    // Even a position-only correction can push a sleeping object
    // into its other neighbour. Include it in the remaining passes.
    a.active=b.active=true;
    float depth=gap-d+.0005f;
    bool first=move(w,scene,a,a.p-n*(depth*share));
    if(!move(w,scene,b,b.p+n*(depth*(first?1-share:1)))&&first)
        move(w,scene,a,a.p-n*(depth*(1-share)));
    return true;
}

// Rotate a tall object about its base. Sweep the growing footprint
// before moving the centre. If a wall or another bin arrests the fall,
// return to the upright folds without driving the top through the wall.
void tipFromBase(const World& w,const LooseItems& scene,Item& a,float dt){
    float gravity=a.type==LooseItems::Drum?22.f:12.64f;
    if(a.fallRate>0)a.fallRate+=gravity*sinf(a.lean+.04f)*dt;
    float old=a.lean,span=a.reach();
    a.lean=clamp(old+a.fallRate*dt,0.f,flat);
    float reach=a.reach();
    V centre=a.p+a.axis*(reach-span);
    bool free=clear(w,a,centre,a.axis,reach);
    if(a.fallRate>0)for(const auto& b:scene.items){
        if(&b==&a||(b.p-centre).len()>reach+a.radius+b.radius+b.reach())continue;
        V near=nearest(b.p,centre-a.axis*reach,centre+a.axis*reach);
        if((b.p-near).len()<a.radius+b.radius){free=false;break;}
    }
    if(free&&seat(w,scene,a,centre,a.axis)){
        a.p=centre;
        if(a.lean==flat||a.lean==0)a.fallRate=0;
    }else if(a.type==LooseItems::Folded&&a.fallRate<0){
        // At a kerb the pivot can be blocked during recovery. Let the
        // fold slide inwards within the old footprint instead of trying
        // the same blocked rotation on every following physics tick.
        if(clear(w,a,a.p,a.axis,reach)&&seat(w,scene,a,a.p,a.axis)){
            if(a.lean==0)a.fallRate=0;
        }else{
            a.lean=old;
            a.fallRate=0;
        }
    }else{
        a.lean=old;
        a.fallRate=-2.8f;
    }
}

void tick(const World& w,const LooseItems& scene,Item& a,V foot,V speed,float dt){
    V offset=a.axis*a.reach();
    V hit=nearest(foot,a.p-offset,a.p+offset);
    V d=hit-foot;
    float dist=d.len(),limit=.238f+a.radius;
    if(dist<limit&&dot(speed,speed)>.0001f&&a.hop<.12f){
        V n=dist>.0001f?d*(1/dist):speed.unit();
        float closing=dot(speed,n);
        if(closing>0){
            float impact=min(4.6f,closing*a.kick);
            float gain=impact-dot(a.velocity,n);
            if(gain>0){
                a.velocity=a.velocity+n*gain;
                a.yawRate=clamp(a.yawRate+cross(hit-a.p,n)*gain*11.f+
                    cross(speed,n)*.42f,-6.f,6.f);
                if(!a.active&&(a.type==LooseItems::Leaflet||a.type==LooseItems::Wrapping))
                    a.rise=.32f*impact;
                // A sudden shove along the wheels jolts the hinged lid.
                // Sustained walking and sideways skidding do not pump it.
                if(a.type==LooseItems::WheelBin&&!a.plainLid&&!a.lidRate&&!a.lid){
                    float hitAlong=gain*fabsf(dot(n,a.axis));
                    if(hitAlong>.33f)a.lidRate=min(1.98f,1.57f*hitAlong);
                }
                if(a.type==LooseItems::Carton&&a.open&&a.tiers==2&&!a.active&&gain>.32f)
                    a.lidRate=min(6.f,2.4f*gain);
                if(a.type==LooseItems::Cover&&!a.fallRate&&impact>.32f){
                    // A shoe catches the rim. Lift the near side, then
                    // let gravity and a damped impact settle it flat.
                    a.roll+=atan2f(cross(n,a.axis),dot(n,a.axis));
                    a.axis=n;
                    a.fallRate=min(3.1f,impact*1.42f);
                }
                if(a.tapered()&&!a.lean&&!a.fallRate&&impact>(a.type==LooseItems::Cone?1.15f:1.33f)){
                    a.axis=n;
                    a.fallRate=1.08f+impact;
                    a.yawRate=0;
                }
                if(((a.type==LooseItems::Folded&&a.lean<.16f)||
                    (a.type==LooseItems::AFrame&&!a.lean))&&
                   !a.fallRate&&impact>(a.type==LooseItems::AFrame?1.21f:.54f)){
                    float normal=dot(n,a.axis);
                    if(fabsf(normal)>.45f){
                        // A blow against a tilted bundle first rocks it
                        // upright. Reverse the pivot only once upright,
                        // so the upper rim cannot jump through the foot.
                        if(normal<0&&a.lean>0)a.fallRate=-(1.2f+impact);
                        else{
                            if(normal<0){a.axis=-a.axis;a.roll+=pi;}
                            a.fallRate=1.2f+impact;
                        }
                        a.yawRate=0;
                    }
                }
                // The broad, weighted foot slides under normal walking.
                float threshold=a.type==LooseItems::Drum?.90f:.49f;
                if(a.lean==0&&!a.fallRate&&((a.rolls()&&impact>threshold)||
                    (a.type==LooseItems::Sack&&closing>2.55f))){
                    if(a.type==LooseItems::Sack||a.type==LooseItems::Drum){
                        a.roll+=atan2f(cross(n,a.axis),dot(n,a.axis));
                        if(a.type==LooseItems::Drum)a.yawRate=0;
                    }
                    a.axis=n;
                    a.fallRate=1.9f+min(impact,3.f);
                }
            }
            a.active=true;
            // Correct residual penetration, but do not add the same stroke
            // a second time when integrating the velocity below.
            float overlap=limit-dist-max(0.f,dot(a.velocity,n))*dt;
            if(overlap>0)move(w,scene,a,a.p+n*min(overlap,closing*dt));
        }
    }
    if(!a.active)return;
    if(a.type==LooseItems::Carton&&(a.lidRate||a.lid)){
        // The crease flexes through its rest angle, unlike a rigid lid.
        a.lidRate-=(270.f*a.lid+14.f*a.lidRate)*dt;
        a.lid+=a.lidRate*dt;
        if(fabsf(a.lid)<.001f&&fabsf(a.lidRate)<.015f)a.lid=a.lidRate=0;
    }else if(a.lidRate||a.lid){
        // Gravity about the edge of a 53 cm panel. The moulded lip
        // takes most of the energy when it lands back on the rim.
        a.lidRate-=27.76f*cosf(a.lid)*dt;
        a.lid+=a.lidRate*dt;
        if(a.lid<=0){
            a.lid=0;
            a.lidRate=a.lidRate<-.82f?-.24f*a.lidRate:0;
        }
    }
    if(a.tipsFromBase()&&a.fallRate!=0){
        tipFromBase(w,scene,a,dt);
    }else if(a.type==LooseItems::Cover&&a.fallRate!=0){
        a.fallRate-=23.f*dt;
        a.lean+=a.fallRate*dt;
        if(a.lean<=0){
            a.lean=0;
            a.fallRate=a.fallRate<-.72f?-.23f*a.fallRate:0;
        }
    }else if(a.fallRate!=0){
        float next=a.lean+a.fallRate*dt;
        a.fallRate+=dt*(a.type==LooseItems::Sack?12.f:34.f)*sinf(a.lean+.24f);
        if(next>=flat){
            next=flat;
            a.fallRate=a.fallRate>3.5f&&a.rolls()?-.16f*a.fallRate:0;
        }
        if(next<=0){next=0;a.fallRate=0;}
        float old=a.lean;
        a.lean=next;
        if(!clear(w,a,a.p,a.axis,a.reach())){
            a.lean=old;
            a.fallRate=-max(1.f,fabsf(a.fallRate));
        }
    }
    if(fabsf(a.yawRate)>.035f){
        float t=a.yawRate*dt;
        V u=a.axis*cosf(t)+a.axis.left()*sinf(t);
        if(clear(w,a,a.p,u,a.reach())&&
           (a.type!=LooseItems::Crates||fitsRow(scene,a,a.p,u))&&
           ((a.type!=LooseItems::Broom&&a.type!=LooseItems::WheelBin&&
             !a.tipsFromBase())||
            seat(w,scene,a,a.p,u)))a.axis=u.unit();
        else a.yawRate*=-.21f;
        a.yawRate*=expf(-4.9f*dt);
    }else a.yawRate=0;
    if(a.hop>0||a.rise>0){
        a.rise-=9.81f*dt;
        a.hop=max(0.f,a.hop+dt*a.rise);
        if(!a.hop)a.rise=0;
    }
    float v=a.velocity.len();
    if(v>0){
        bool rolling=a.rolls()&&a.lean==flat;
        float side=rolling?dot(a.velocity,a.axis.left())/v:0;
        float friction=a.drag*(1-.72f*side*side);
        if(a.type==LooseItems::WheelBin){
            // Rubber wheels turn along the bin axis. Sideways motion
            // drags the front skids and loses speed sooner.
            float lateral=dot(a.velocity,a.axis.left())/v;
            friction*=1.f+1.9f*lateral*lateral;
        }
        move(w,scene,a,a.p+a.velocity*dt);
        a.velocity=a.velocity*max(0.f,1-dt*(friction/v+1.04f));
    }
    a.active=dot(a.velocity,a.velocity)>.00001f||a.yawRate||a.fallRate||a.hop>0||a.lid||a.lidRate;
    if(!a.active)a.velocity={};
}
}

namespace {
// Keep full detail near initial objects. Repeated kicks can carry a can
// beyond these cells, so retain low pavement faces across the whole map.
constexpr int bins=640;
int cell(float x){return clamp(int((x+640)*.5f),0,bins-1);}
int key(V p){return cell(p.x)+bins*cell(p.z);}
std::shared_ptr<const LooseItems::Floors> paving(const World& w,const vector<Item>& items){
    auto faces=std::make_shared<LooseItems::Floors>();
    vector<vector<LooseItems::Surface>*> index(bins*bins,nullptr);
    vector<bool> nearby(bins*bins);
    for(auto& a:items)for(int j=-2;j<=2;++j)for(int i=-2;i<=2;++i){
        int x=cell(a.p.x)+i,z=cell(a.p.z)+j;
        if(x>=0&&z>=0&&x<bins&&z<bins)nearby[x+bins*z]=true;
    }
    for(auto& [id,b]:w.batches){
        if(id>=templatesBase||b.detail<0)continue;
        for(size_t i=0;i+2<b.idx.size();i+=3){
            const auto& first=b.vert[b.idx[i]];
            if((first.color>>24)==Ground||fabsf(first.n.y)<.94f)continue;
            P a=first.p;
            float lift=a.y-w.ground(a.flat());
            if(lift<-.02f||lift>.26f)continue;
            auto mat=first.color>>24;
            bool pavement=!b.parked&&lift<=.09f&&(mat==Guide||mat==Tactile||
                mat==Granite||mat==BrickGrey||mat==Grate||mat==Stone||mat==RoadPaint);
            P q=b.vert[b.idx[i+1]].p,r=b.vert[b.idx[i+2]].p;
            int x0=cell(min({a.x,q.x,r.x})),x1=cell(max({a.x,q.x,r.x}));
            int z0=cell(min({a.z,q.z,r.z})),z1=cell(max({a.z,q.z,r.z}));
            for(int z=z0;z<=z1;++z)for(int x=x0;x<=x1;++x){
                int k=x+bins*z;
                if(!pavement&&!nearby[k])continue;
                if(!index[k])index[k]=&(*faces)[k];
                index[k]->push_back({a,q,r});
            }
        }
    }
    return faces;
}
}
float LooseItems::support(const World& w,V p)const{
    if(!floors)return 0;
    auto list=floors->find(key(p));
    if(list==floors->end())return 0;
    float h=w.ground(p),best=0;
    for(auto& f:list->second){
        V u=f.b.flat()-f.a.flat(),v=f.c.flat()-f.a.flat(),d=p-f.a.flat();
        float det=cross(u,v);
        if(fabsf(det)<1e-7f)continue;
        float a=cross(d,v)/det,b=cross(u,d)/det;
        if(a<0||b<0||a+b>1)continue;
        float y=f.a.y+(f.b.y-f.a.y)*a+(f.c.y-f.a.y)*b-h;
        if(y<.26f)best=max(best,y);
    }
    return best+.001f;
}

float LooseItems::support(const World& w,V p,const Item& a,V axis)const{
    float lift=support(w,p);
    if(a.type==AFrame){
        // The hinged feet close towards one another when knocked over.
        float end=a.reach(),span=a.legSpread()*cosf(a.lean);
        for(float side:{-1.f,1.f}){
            V across=p+axis.left()*(.129f*side);
            for(float offset:{end,-end+span,-end-span})
                lift=max(lift,support(w,across+axis*offset));
        }
    }
    if(a.type==Folded){
        for(float sign:{-1.f,1.f}){
            V end=p+axis*(sign*a.reach());
            for(float side:{-1.f,1.f})lift=max(lift,support(w,end+axis.left()*(side*.182f)));
        }
    }
    if(a.tapered()){
        V foot=p-axis*a.reach();
        for(V d:{axis,axis.left()})for(float sign:{1.f,-1.f})
            lift=max(lift,support(w,foot+d*(sign*a.radius*.94f)));
        if(a.lean>1.2f)lift=max(lift,support(w,p+axis*a.reach()));
    }
    if(a.type==Drum){
        // As the drum tips, support changes from the circular foot to
        // the two hoops. Only the last hoop leaving the step starts a drop.
        float width=.173f*cosf(a.lean);
        for(float sign:{-1.f,1.f}){
            V end=p+axis*(sign*max(width,a.reach()));
            lift=max({lift,support(w,end),support(w,p+axis.left()*(sign*width))});
        }
    }
    if(a.type==Cover){
        // A round rim has the same footprint as its grip turns.
        for(float side:{-1.f,1.f})
            for(V d:{V{.292f,0},V{.207f,.207f},V{0,.292f},V{-.207f,.207f}})
                lift=max(lift,support(w,p+d*side));
    }
    // The shaft spans several paving tiles even if only the brush or
    // handle rests on a raised strip. Recheck on rotation in place too.
    if(a.type==Broom)for(int i=1;i<=6;++i){
        V d=axis*(.07f*i);
        lift=max({lift,support(w,p+d),support(w,p-d)});
    }
    // Rear tyres and the two smaller front feet straddle the slab
    // edge at the service return. Vertical offsets follow the grade.
    if(a.type==WheelBin)for(float side:{-1.f,1.f}){
        V across=axis.left()*side;
        lift=max({lift,support(w,p+across*.232f-axis*.146f)-.003f,
                       support(w,p+across*.158f+axis*.144f)-.001f});
    }
    return lift;
}

void LooseItems::place(const World& w){
    items.clear();last=-1;
    auto add=[&](Type type,V p,V axis,uint32_t color,bool down=false,bool open=false,float scale=1.f,
                 uint8_t tiers=0,float lean=0){
        auto s=shape[type];
        if(type==Carton){s.radius*=scale;s.halfHeight*=scale;}
        if(type==Sack||type==Folded)s.halfHeight*=scale;
        Item a{type,p,axis,s.radius,s.halfHeight,s.drag,s.kick,0,color};
        a.open=open;
        a.tiers=tiers;
        a.lean=down?flat:lean;
        if(!clear(w,a,p,axis,a.reach())||!w.validSpawn(p))return;
        for(auto& b:items)if((p-b.p).len()<a.radius+b.radius+a.reach()+b.reach()+.021f){
            if(type!=Crates||b.type!=Crates||rimsOverlap(p,axis,b,.01f))return;
        }
        items.push_back(a);
    };
    if(w.localBuildings){
        northshops::Lane lane(w);
        for(auto& c:lane.cuts){
            auto put=[&](Type type,float x,float z,float angle,uint32_t col,bool down=false){
                V u=lane.base.u;
                add(type,lane.kerb(c.s+x,c.side,z),u*cosf(angle)+u.left()*sinf(angle),col,down);
            };
            if(c.id==116){
                // The shorter red bin stands in front of the faded orange
                // one. The blue flat parcel and white sack lie to the side.
                northshops::PlazaBins bins(w);
                for(int i:{0,1}){
                    auto count=items.size();
                    add(WheelBin,bins.centre(i),bins.facing(i),bins.lids[i]);
                    if(i&&items.size()>count)items.back().halfHeight=.4365f;
                }
                add(Sack,bins.at(-2.11f,.81f),(bins.out+bins.along*.19f).unit(),0xc4d3ca,false,false,.84f);
                add(Box,bins.at(-.92f,1.39f),bins.out,0xdcdace);
                add(Cardboard,bins.at(-1.50f,.86f),(bins.out+bins.along*.22f).unit(),0x315ca9);
                // The bottle is incidental litter, out of the wheel path.
                add(Bottle,bins.at(-2.26f,.37f),bins.along,0x487aaa,true);
                put(Leaflet,c.half+1.88f,3.73f,.28f,0xc6b798);
                put(Cup,-c.half-.95f,1.22f,.12f,0x956542);
            }else if(c.id==108){
                // Winter arrangement just left of the display.
                const auto& pad=w.crowd->leaders;
                V u=pad.right,out=-u.left();
                add(Carton,pad.at(4.542f,1.246f),(out+u*.17f).unit(),0xb98b60);
                add(Carton,pad.at(5.083f,1.185f),(out-u*.08f).unit(),0x97704e,false,true);
                // Only the first pair can be distinguished at the east
                // corner in June. Leave the obscured space behind empty.
                northshops::LeadersBins bins(w);
                for(int i:{0,1})add(WheelBin,bins.centre(i),bins.facing(i),bins.lids[i]);
            }else if(c.id==85){
                // Summer collection point on the right return of the drive.
                // The east view shows a tyre below the grey tub. Keep
                // it behind the sack, just off the raised utility apron.
                auto& wall=w.find(85).pts;
                V u=(wall[1]-wall[0]).unit(),out=-u.left();
                auto at=[&](float x,float d){return wall[1]+u*x+out*d;};
                add(Sack,at(-1.44f,1.33f),(out+u*.18f).unit(),0x963348);
                add(Broom,at(-1.87f,1.924f),(out-u*.32f).unit(),0xe1be5e);
                auto count=items.size();
                add(WheelBin,at(-2.17f,.987f),(out+u*.17f).unit(),0x454c54);
                if(items.size()>count)items.back().plainLid=true;
            }else if(c.id==93){
                northshops::TowerBin curb(lane);
                V along=-curb.out.left();
                auto count=items.size();
                add(WheelBin,curb.bin,(curb.out-along*.41f).unit(),curb.lid);
                if(items.size()>count)items.back().paperLabel=true;
                add(Sack,curb.sack,along,0xd7d9d1,false,false,.625f);
                add(Wrapping,curb.wrap,(along+curb.out*.32f).unit(),0xe8ebe5);
                add(Leaflet,curb.scrap,(along-curb.out*.51f).unit(),0xdcd9cc);
                // Incidental litter farther along the pavement.
                put(Can,c.half+1.39f,2.62f,-1.7f,0xb9673e,true);
                put(Leaflet,-c.half-2.21f,.92f,.65f,0xd5cebb);
            }else if(c.id==78){
                put(Sack,-c.half-.75f,3.28f,.79f,0x494549);
                put(Cardboard,-c.half-1.42f,2.95f,.49f,0x916e4e);
                put(Cup,-c.half-.42f,.77f,.32f,0xd8d6c8,true);
            }else if(c.id==103){
                // Simulation only. Keep the two existing bins clear.
                put(Wrapping,-1.731f,northshops::cityMirrorDepth-.63f,.61f,0xddd6c7);
                put(Bottle,-c.half-1.79f,1.22f,.28f,0x438c81,true);
                const auto& deck=w.crowd->city;
                add(Leaflet,deck.at(3.25f,1.103f),(deck.right+deck.right.left()*.29f).unit(),0xd1c4ae);
                // Four columns along the service wall in the summer view.
                // Each column slides as a unit. Keep the entrance clear.
                constexpr uint32_t colors[]={0x2181b9,0x2265ad,0x1d5846,0xb66825};
                for(int i=0;i<4;i++){
                    size_t count=items.size();
                    constexpr float column[]={16.62f,16.928f,17.026f,17.432f};
                    V p=deck.at(column[i],i==1?1.117f:.677f);
                    add(Crates,p,-deck.right.left(),colors[i]);
                    if(items.size()>count)items.back().tiers=i==1?3:4;
                }
                // Small brown parcel between the left stack and the
                // front edge. The white service door remains accessible.
                add(Carton,deck.at(16.50f,1.09f),(-deck.right.left()+deck.right*.08f).unit(),
                    0xb38b60,false,false,.54f);
                // Dark vessel below the right side of the pickup window
                // in both seasons. Its use and contents are unknown.
                add(Drum,deck.at(18.50f,.68f),-deck.right.left(),0x343538);
            }
            if(c.id==78||c.id==80){
                // Summer arrangement. Use each jamb as the reference because
                // these garages have different setbacks on the original map.
                const bool high=c.id==80;
                const auto& wall=w.find(c.id).pts;
                int i=high?4:1;
                V u=(wall[i+1]-wall[i]).unit(),out=-u.left();
                V edge=lane.kerb(c.s,c.side,c.depth)+u*(high?-2.13f:1.59f);
                auto bin=[&](float x,float y,float turn,uint32_t color){
                    add(WheelBin,edge+u*x+out*y,(out+u*turn).unit(),color);
                };
                if(high)bin(-.68f,1.065f,.16f,0xdc7d42);
                else{
                    bin(.451f,.949f,-.16f,0xe08a46);
                    bin(.851f,1.87f,.215f,0xe68b4a);
                    // Folded packing behind both bins in the June obliques.
                    // The concealed support is unknown. Let the folds stand
                    // directly on the pad, independently of either lid.
                    add(Folded,edge+u*1.25f+out*.48f,(out-u*.055f).unit(),0xab7751);
                    // The opposite June view shows a loose dark round
                    // cover with a low central grip beside the cardboard.
                    add(Cover,edge+u*1.61f+out*2.064f,(out+u*.57f).unit(),0x393c44);
                    // Pale loose wrapping below the stack, between the
                    // sack and the flattened carton. Keep the rack clear.
                    add(Wrapping,edge+u*1.39f+out*1.056f,(out-u*.61f).unit(),0xece9e1);
                }
            }
        }
    }
    // Sparse incidental litter on existing walking surfaces. Use a separate
    // seed, never perturb the vehicle, building or tree placement sequence.
    std::mt19937 rng(71327);
    for(auto& f:w.data)if(f.type=='C'&&f.pts.size()>=2){
        float along=3.f+rng()%26;
        for(size_t k=1;k<f.pts.size();++k){
            V d=f.pts[k]-f.pts[k-1],u=d.unit();
            float len=d.len();
            for(;along<len;along+=19.f+rng()%45){
                V at=f.pts[k-1]+u*along;
                if(at.len()>radius-2.f)continue;
                for(float side:{1.f,-1.f}){
                    V p=at+u.left()*(side*(.52f+(rng()%54)*.01f));
                    if(w.pixel(p).path<180||w.pixel(p).asphalt>45||!w.clear(p,.42f))continue;
                    if(std::any_of(items.begin(),items.end(),[&](auto& a){return (a.p-p).len()<7;}))continue;
                    Type t=Type(Bottle+rng()%4);
                    float turn=(rng()%628)*.01f;
                    add(t,p,dir(turn),t==Bottle?0x43846e:t==Cup?0xa96a4a:
                        t==Can?0x527ca0:0xcfc6b2,rng()%3!=0&&t!=Leaflet);
                    break;
                }
            }
            along-=len;
        }
    }
    if(w.localBuildings){
        // Two movable yellow boards beside the dropped kerb. Add them
        // after scattering so the rest of the district stays identical.
        jiseong::Street st(w);
        for(float t:{72.22f,79.29f}){
            V u=(st.edge(t+.2f)-st.edge(t-.2f)).unit();
            add(AFrame,st.edge(t,-.251f),(-u-u.left()*.08f).unit(),0xe4ac2b);
        }
        // The hospital has a weighted divider at the end of the
        // ochre line. Samhyeon has a cone beyond the gutter inlet.
        auto along=[&](float s){return (st.edge(s+.2f)-st.edge(s-.2f)).unit();};
        float hospital=jiseong::entries[1].center,shop=jiseong::entries[4].center;
        add(Marker,st.edge(hospital,-.21f),along(hospital),0xe54c29);
        add(Cone,st.edge(shop+3.93f,-.29f),along(shop+3.93f),0xb93e2c);
        add(AFrame,st.edge(shop-2.71f,.73f),-along(shop-2.71f),0xefba29);
        // Two pale sacks straddle the green divider in the June view.
        // Put the open box against the shop on the east side, outside
        // the tactile strip and the five marked dispatch axes.
        add(Sack,st.edge(49.107f,5.31f),(-along(49)+along(49).left()*.27f).unit(),
            0xd4d6cd,false,false,1.13f);
        add(Sack,st.edge(50.038f,4.864f),along(50),0xb6c9cf,false,false,.93f);
        auto& shopWall=w.find(79).pts;
        if(shopWall.size()==4){
            V wall=(shopWall[1]-shopWall[0]).unit();
            add(Carton,shopWall[0]+wall*.72f-wall.left()*.495f,(-wall.left()+wall*.15f).unit(),
                0xae8148,false,true,1.115f);
        }
        // Small white bag next to the outdoor unit at World Plaza.
        // Keep the glazed doorway and the lane to Hotel J unobstructed.
        hanbit::Street lane(w);
        const auto& side=lane.arms[0];
        add(Sack,side.at(lane.hotel-5.68f,1,5.43f),side.road.u,0xe0e2df,false,false,.76f);
        northshops::Lane shops(w);
        for(auto& c:shops.cuts)if(c.id==92){
            // Loose at the foot of the first standing post, broad end
            // towards the kerb. Detachment is inferred from the June view.
            float s=c.s+c.half+1.124f;
            V p=shops.kerb(s,c.side,-.91f);
            V u=shops.frame(s).u;
            add(Delineator,p,(-u.left()+u*.094f).unit(),0xc1472e,true);
        }
        // The gap at the south end of the bank hedge contains a few
        // discarded boxes. Keep the boarding point and guide strip free.
        northshops::TaxiRank rank(shops);
        V u=rank.line.u;
        add(Carton,rank.at(14.04f,1.116f),(u.left()+u*.12f).unit(),0xc3986b,false,true,1.13f,2);
        add(Carton,rank.at(14.085f,.493f),(-u.left()+u*.2f).unit(),0xa67d55,false,false,1.04f,2);
        add(Cardboard,rank.at(12.63f,.968f),(u-u.left()*.41f).unit(),0x9c7853);
        // A tied fan next to the flattened sheet. Shorter than the bundle
        // leaning at the recycling bins, with the same corrugated width.
        // The crease supports a small tilt towards the south. Include
        // its projected reach in the initial spacing and surface tests.
        add(Folded,rank.at(12.635f,.418f),(-u+u.left()*.27f).unit(),0xb08b69,false,false,.663f,0,.146f);
        // The red folding board sits down on the paving, just outside
        // the curved awning's timber sill. Keep the sliding leaf clear.
        const auto& front=w.find(116).pts;
        if(front.size()>=5){
            V wall=front[2]-front[1],along=wall.unit(),out=-along.left();
            V bay=front[1]+wall*.375f;
            size_t before=items.size();
            add(AFrame,bay-along*2.565f+out*1.494f,(out+along*.68f).unit(),0x9c2c34);
            if(items.size()>before)items.back().paperLabel=true;
        }
    }
    floors=paving(w,items);
    for(auto& a:items)a.lift=support(w,a.p,a,a.axis);
    std::erase_if(items,[&](const Item& a){
        bool raised=a.type==Carton||a.type==Crates||a.type==Drum||
            (a.type==Leaflet&&w.crowd->city.feet(a.p)>.08f);
        return a.lift>(raised?.09f:.06f);
    });
    items.reserve(items.size()+std::count_if(items.begin(),items.end(),[](const Item& a){return a.open;}));
}

void LooseItems::advance(const World& w,float now,V player){
    float elapsed=now-last;
    V start=previous;
    bool seek=last<0||elapsed<=0||elapsed>.25f||(player-start).len()>6.f*elapsed+.025f;
    previous=player;last=now;
    if(elapsed<=0||elapsed>.25f)return;
    // A camera change must never sweep an invisible foot across the map.
    V speed=seek?V{}:(player-start)*(1/elapsed);
    int steps=max(1,int(ceilf(elapsed*120-.0001f)));
    float dt=elapsed/steps;
    for(int i=1;i<=steps;++i){
        // A hard shove can shed one sheet from an open carton. New
        // sheets enter the simulation on the next substep.
        for(size_t j=0,count=items.size();j<count;++j){
            auto& a=items[j];
            V q=a.p-player;
            if(!a.active&&(seek||dot(q,q)>6.25f))continue;
            tick(w,*this,a,start+speed*(i*dt),speed,dt);
            if(a.open&&!a.spilled&&dot(a.velocity,a.velocity)>2.1f*2.1f){
                const auto& s=shape[Wrapping];
                Item paper{Wrapping,a.p,a.axis,s.radius,s.halfHeight,s.drag,s.kick,a.lift,0xd2d4cf};
                paper.velocity=a.velocity*.12f+a.axis.left()*.91f;
                // Start at the height of the wrapping in the scaled mesh.
                paper.hop=a.packingHeight();
                paper.rise=.97f;
                paper.yawRate=4.7f;
                paper.active=true;
                a.spilled=true;
                items.push_back(paper);
            }
        }
        // A sack wedged between a bin and a carton can move back
        // into the first contact. Correct positions without applying
        // the same impact twice. Stop as soon as the group separates.
        for(int pass=0;pass<5;pass++){
            bool changed=false;
            for(auto& a:items)if(a.active){
                for(auto& b:items){
                    if(&a==&b||(b.active && &b<&a))continue;
                    if(fabsf(a.p.x-b.p.x)<1.f||a.tipsFromBase()||b.tipsFromBase())
                        changed|=contact(w,*this,a,b,pass==0);
                }
            }
            if(!changed)break;
        }
    }
}
}
