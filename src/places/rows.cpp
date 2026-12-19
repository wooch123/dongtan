#include "places.hpp"
#include "portals.hpp"
#include "../mobility/streets.hpp"
#include "../mobility/walk.hpp"
#if __has_include("../mobility/district.hpp")
#include "../mobility/district.hpp"
#endif

namespace village::places {
namespace {
// Intersect each planting station with the current, piecewise kerb.
// The road axis is a reference for stationing only, not the lane centre.
float kerbOffset(const Feature& kerb,V base,V u,V out){
    float best=10.f;
    for(size_t j=1;j<kerb.pts.size();++j){
        V a=kerb.pts[j-1],d=kerb.pts[j]-a;
        if(fabsf(dot(d.unit(),u))<.94f)continue;
        float t=dot(base-a,u)/dot(d,u);
        if(t<0||t>1)continue;
        float offset=dot(a+d*t-base,out);
        if(offset>0)best=min(best,offset);
    }
    return best;
}
bool protectedStrip(const World& w,V p,bool refit){
    for(auto& walk:mobility::walks)
        if((nearest(p,walk.a,walk.b)-p).len()<1.32f)return true;
    for(auto& c:mobility::crossings)
        if((nearest(p,c.at(c.lo),c.at(c.hi))-p).len()<c.width*.5f+3)return true;
#if __has_include("../mobility/district.hpp")
    // After integration use the same landings as the new zebra stripes.
    for(auto& c:mobility::district::links){
        auto d=p-c.r.p;
        if(fabsf(dot(d,c.r.u))<c.width*.5f+2.3f&&fabsf(cross(d,c.r.u))<c.half+4)return true;
    }
#endif
    for(const auto& f:w.data){
        if(f.type=='S'&&(p-f.pts[0]).len()<6)return true;
        if(f.type!='R'&&f.type!='F')continue;
        float gap=f.type=='R'?f.width*.5f+.53f:f.id==1026?8.f:.76f;
        for(size_t j=1;j<f.pts.size();++j){
            // On the rebuilt block the old R1081 centre and its nominal
            // width extend into the tiled walk. All other masks still apply.
            if(refit&&f.id==1081&&j+1==f.pts.size())continue;
            V a=f.pts[j-1],b=f.pts[j];
            if((nearest(p,a,b)-p).len()<gap)return true;
        }
    }
    return false;
}

void sapling(World& w,V p,V u,int index,bool square){
    // Use the existing two crown LODs and a local phase. Never disturb the
    // city's random stream or place a stake across a walking or cycling lane.
    float h=(square?7.35f:8.5f)+.21f*(index%6);
    V axis=dir(index*2.4f);
    float width=h*(square?.68f:.83f);
    float y=w.ground(p);
    Pose m;
    m.x={axis*width,0};m.y={0,h,0};m.z={axis.left()*width,0};
    m.p={p,y-.025f};m.shade=.93f+.027f*(index%5);m.tint=.90f+.031f*(index%4);
    w.grove.push_back({m,square?0:2*(index%2)});
    w.block(p,p,h*.023f);
    w.select(p,1);
    w.box(p,u,1.06f,.78f,y-.032f,.049f,{0x484a40,Grate});
    for(float s:{-1.f,1.f})
        w.box(p+u*(.55f*s),u,.04f,.78f,y-.034f,.059f,{0xa59886,Granite});
}
}

void roadsideRows(World& w){
    // Add last, once all parking, doors and existing tree pits are known.
    // Reject a station as a whole when there is no continuous bypass.
    struct Approach { V centre,u; float half,length; };
    vector<Approach> approaches;
    if(w.localBuildings)for(const auto& f:w.data)if(f.type=='B'&&!f.name.empty()){
        V a=f.pts.back();
        for(V b:f.pts){
            V u=(b-a).unit();
            float span=(b-a).len();
            auto m=mouth(w,f,u,span);
            // Include the entire tree grate, not just the trunk.
            if(m.width)approaches.push_back({a+u*(m.fraction*span),u,m.width*.5f+.68f,m.approach+.68f});
            a=b;
        }
    }
    vector<V> added;
    auto row=[&](int id,float step){
        const auto& r=w.find(id);
        if(r.type!='R')return;
        const bool plaza=id==1081,bridge=id==1367||id==1373;
        float travelled=0;
        int index=0;
        for(size_t j=1;j<r.pts.size();++j){
            V a=r.pts[j-1],b=r.pts[j],u=(b-a).unit();
            float len=(b-a).len();
            if(plaza&&j>4&&j+1!=r.pts.size())continue;
            // South and north parking rows follow opposite directions.
            if(plaza)travelled=0;
            const bool refit=w.localBuildings&&plaza&&j+1==r.pts.size();
            for(float s=step*.5f-travelled;s<len;s+=step){
                ++index;
                if(s<0||(plaza&&(s<7||len-s<7)))continue;
                V base=a+u*s;
                if(base.len()>radius+12||((bridge||id==1115)&&base.z> -300))continue;
                if(refit&&fabsf(dot(base-w.find(1449).pts.back(),u))<6.f)continue;
                for(float side:{-1.f,1.f}){
                    V out=u.left()*side;
                    float edge=refit?kerbOffset(w.find(side>0?1596:1597),base,u,out):r.width*.5f;
                    if(refit&&edge>=10.f)continue;
                    for(float offset:{.76f,1.07f,1.42f}){
                        V p=base+out*(edge+offset);
                        if(p.len()>radius-1||w.pixel(p).asphalt||!w.pixel(p).path)continue;
                        if(std::any_of(approaches.begin(),approaches.end(),[&](const Approach& s){
                            V d=p-s.centre;
                            float depth=dot(d,-s.u.left());
                            // Keep the driveway and dropped-kerb tapers free
                            // on this side even where the footway has widened.
                            if(refit&&dot(out,s.u.left())>.92f&&depth>=0&&depth<14.f)
                                return fabsf(dot(d,s.u))<s.half+1.05f;
                            return depth>-.68f&&depth<s.length&&fabsf(dot(d,s.u))<s.half;
                        }))continue;
                        if(!w.validSpawn(p)||!w.clear(p,1.03f))continue;
                        if(std::any_of(added.begin(),added.end(),[&](V q){return (q-p).len()<6.f;}))continue;
                        if(std::any_of(w.grove.begin(),w.grove.end(),[&](const Plant& t){
                            return (t.pose.p.flat()-p).len()<4.75f;
                        }))continue;
                        bool open=true;
                        for(float dx:{-1.2f,0.f,1.2f}){
                            V q=p+u*dx,walk=q+out*1.22f;
                            if(w.pixel(q-out*.43f).asphalt||w.pixel(walk).asphalt||
                               !w.validSpawn(walk)||!w.clear(walk,.79f))open=false;
                        }
                        if(!open||protectedStrip(w,p,refit))continue;
                        sapling(w,p,u,index,plaza);
                        added.push_back(p);
                        break;
                    }
                }
            }
            travelled=fmodf(travelled+len+step*.5f,step)-step*.5f;
        }
    };
    row(1081,9.2f);
    row(1225,11.5f);
    row(1400,11.5f);
    // The street-level view in the southernmost row is already on Banseok-ro.
    row(1115,11.5f);
    for(int id:{1124,1312,1018,1344})row(id,10.7f);
    for(int id:{1367,1373})row(id,10.6f);
}
}
