#include "streets.hpp"
#include "frontage.hpp"
#include "market.hpp"
#include "autos.hpp"
#include "northshops.hpp"
#include "parking_meter.hpp"

namespace village::mobility::northshops {
namespace {
constexpr Section shape[]={
    {13,0,3.30f},{18,0,3.30f},{33,-1.58f,3.80f},{46,-1.25f,3.80f},
    {74,.48f,3.80f},{93,.98f,3.80f},{126,1.58f,3.80f},
    {139,2.04f,3.80f},{147,1.59f,3.62f},{154,0,3.30f}
};
}
Section Lane::section(float s)const{
    auto a=shape[0];
    for(size_t i=1;i<std::size(shape);i++){
        auto b=shape[i];
        if(s<=b.s){
            float t=clamp((s-a.s)/(b.s-a.s),0.f,1.f);
            return {s,a.centre+t*(b.centre-a.centre),a.half+t*(b.half-a.half)};
        }
        a=b;
    }
    return {s,a.centre,a.half};
}
// The elevation grid dips between both rows of shops. Preserve the
// direction of that dip, but reduce its amplitude across the whole
// street so that the doorways, kerbs and traffic share one profile.
void gradeStreet(World& w){
    if(!w.localBuildings)return;
    Lane lane(w);
    const float datum=.5f*(w.ground(lane.center(crossings[0].station))+
                            w.ground(lane.center(crossings[1].station)));
    const float centre=.5f*(shape[0].s+shape[std::size(shape)-1].s);
    V mid=lane.center(centre);
    auto fade=[](float t){
        t=clamp(t,0.f,1.f);
        return t*t*(3.f-2.f*t);
    };
    // The service passage and Park View have surveyed thresholds at
    // opposite grades. Keep their crossfalls while easing the hill.
    struct Drainage {Cut cut;float slope;};
    vector<Drainage> drains;
    for(auto c:lane.cuts)if(c.id==103||c.id==94){
        float rise=w.ground(lane.kerb(c.s,c.side,c.depth))-w.ground(lane.kerb(c.s,c.side));
        drains.push_back({c,rise/c.depth});
    }
    auto height=[&](int x,int z)->float&{return w.terrain[641*(320+z/2)+320+x/2];};
    // Keep all indices inside the existing 2 m mesh, including the
    // one-ring samples for the normals at the boundary.
    constexpr int reach=204;
    int cx=int(mid.x/2)*2,cz=int(mid.z/2)*2;
    int x0=max(cx-reach,-636),x1=min(cx+reach,636);
    int z0=max(cz-reach,-636),z1=min(cz+reach,636);
    for(int j=z0;j<=z1;j+=2)for(int i=x0;i<=x1;i+=2){
        V p{float(i),float(j)};
        float s=lane.along(p),d=lane.across(p)-lane.section(s).centre;
        // Reach past both end crossings before fading the correction.
        // Starting this blend at the driveways steepens the west zebra.
        float weight=fade((166.f-fabsf(s-centre))/92.f)*fade((74.f-fabsf(d))/62.f);
        if(weight<=0)continue;
        float& h=height(i,j);
        // Limit corrections outside the shopfronts. The quadratic
        // shoulder matches both the central slope and the flat cap.
        float delta=datum-h,t=clamp(fabsf(delta)-5.f,0.f,1.f);
        float magnitude=min(fabsf(delta),5.f)+t*(1.f-.5f*t);
        float correction=copysignf(magnitude,delta);
        for(auto [c,slope]:drains){
            float z=d*c.side-lane.section(s).half;
            float blend=fade((c.half+12.f-fabsf(s-c.s))/10.f)*
                        fade((z+7.f)/5.f)*fade((c.depth+12.f-z)/10.f);
            correction+=blend*slope*z;
        }
        h+=.76f*weight*correction;
    }
    // Land is already triangulated. Update every matching copy at batch
    // seams before any street meshes, entrances or parking are built.
    for(auto& [key,b]:w.batches)if(!b.detail&&(b.center-mid).len()<reach+64){
        for(auto& v:b.vert)if((v.color>>24)==Ground){
            int i=int(v.p.x),j=int(v.p.z);
            if(i<x0||i>x1||j<z0||j>z1)continue;
            v.p.y=height(i,j);
            v.n=P{height(i-2,j)-height(i+2,j),4,height(i,j-2)-height(i,j+2)}.unit();
        }
    }
}
void fit(World& w){
    if(!w.localBuildings)return;
    Lane lane(w);
    constexpr float start=shape[0].s,end=shape[std::size(shape)-1].s;
    for(auto& f:w.data)if(f.type=='C'&&(f.id==1585||f.id==1592)){
        float side=f.id==1585?1.f:-1.f;
        for(size_t i=1;i<f.pts.size();i++){
            V p=f.pts[i-1],q=f.pts[i];
            if(min(lane.along(p),lane.along(q))>start||max(lane.along(p),lane.along(q))<end||
               fabsf(lane.across(p)-side*3.3f)>.35f||fabsf(lane.across(q)-side*3.3f)>.35f)continue;
            vector<V> pts;
            for(auto k:shape)pts.push_back(lane.kerb(k.s,side));
            if(lane.along(p)>lane.along(q))std::reverse(pts.begin(),pts.end());
            f.pts.insert(f.pts.begin()+i,pts.begin(),pts.end());
            break;
        }
    }
    // Retain plaza and ramp surfaces beyond the two narrow strips of
    // reclaimed roadway. Don't write into the adjoining intersections.
    constexpr float scale=maskN/1280.f;
    auto px=[](float v){return clamp(int((v+640)*(maskN/1280.f)),0,maskN-1);};
    V a=lane.base.at(start),b=lane.base.at(end);
    for(int j=px(b.z-8);j<=px(a.z+8);j++)for(int i=px(a.x-8);i<=px(b.x+8);i++){
        V p={(i+.5f)/scale-640,(j+.5f)/scale-640};
        float s=lane.along(p);
        if(s<start-.65f||s>end+1.91f)continue;
        auto k=lane.section(s);
        float distance=k.half-fabsf(lane.across(p)-k.centre);
        if(distance< -3.95f)continue;
        auto& mask=w.mask[j*maskN+i];
        mask.asphalt=uint8_t(255*clamp(.5f+scale*distance,0.f,1.f));
        if(distance<.3f)mask.path=255;
    }
}
float lip(const Lane& lane,V p){
    float s=lane.along(p);
    auto k=lane.section(s);
    if(fabsf(fabsf(lane.across(p)-k.centre)-k.half)>.48f)return .122f;
    float side=lane.across(p)>k.centre?1.f:-1.f;
    // The two tapers overlap on the narrow island at Parkview. Taking
    // the first match produced a step where that taper ran out.
    float h=.122f;
    for(auto c:lane.cuts)if(c.contains(s,side,1.19f)){
        float d=fabsf(s-c.s)-c.half;
        h=min(h,.008f+.114f*clamp((d-.24f)/.95f,0.f,1.f));
    }
    for(auto c:crossings){
        float gap=fabsf(s-c.station)-c.half;
        if(gap<1.58f)h=min(h,.008f+.114f*clamp((gap-.45f)/1.13f,0.f,1.f));
    }
    return h;
}
namespace {
// Locate the first facade on a ray from the kerb. In gaps, keep
// paving through the pedestrian passages but stop before the next row.
float depth(const World& w,const Lane& lane,float s,float side){
    V origin=lane.kerb(s,side),v=lane.base.u.left()*side;
    float back=side>0?10.92f:10.46f;
    if(s>145)back=min(back,4.33f);
    for(int id:{78,80,85,93,92,94,103,108,116}){
        auto& pts=w.find(id).pts;
        V prev=pts.back();
        for(V q:pts){
            float a=lane.along(prev),b=lane.along(q);
            if(s>=min(a,b)&&s<=max(a,b)&&fabsf(b-a)>.001f){
                V p=prev+(q-prev)*((s-a)/(b-a));
                float t=dot(p-origin,v);
                if(t>0.f)back=min(back,t+.045f);
            }
            prev=q;
        }
    }
    return back;
}
// Blue pay-and-display post and a short wraparound guard at the end
// of each group of bays. The clear pedestrian throughway is behind it.
void meter(World& w,const Lane& lane,float s,float side){
    V u=lane.frame(s).u;
    parkingMeter(w,lane.kerb(s,side,.65f),u,u.left()*(-side));
}
// The public passage between the shops continues behind the two
// landings. Follow the actual path, not an endless perpendicular.
void plaza(World& w,const Lane& lane){
    const auto& path=w.find(1191).pts;
    for(float side:{-1.f,1.f}){
        V v=(path[side>0?1:3]-path[2]).unit();
        float s=crossings[1].station;
        auto origin=lane.kerb(s,side,9.98f);
        auto project=[&](float z){return origin+v*z;};
        auto fill=[&](float x,float z,float width,float length,float h,Paint mat){
            auto at=[&](float dx,float dz){
                V a=project(z+dz)+lane.base.u*(x+dx);
                return P{a,w.ground(a)+h};
            };
            w.select(project(z),1);
            w.quad(at(0,0),at(width,0),at(width,length),at(0,length),mat,width,length,x,z);
        };
        w.roadMask(project(-4.2f),project(22.f),3.82f,3,.23f);
        // North of the crossing, red bands pass between the two
        // buildings. The opposite square is laid in cool grey stone.
        for(int j=0;j<35;j++)for(int i=-12;i<(side>0?17:25);i++){
            uint32_t shade=j%7==1||i%6==0?0x92908e:0xb3b0aa;
            if(side>0&&(i%6==1||j%7==2))shade=0xa97368;
            fill(i*.68f,j*.70f,.68f,.70f,.021f,{shade,Granite});
        }
    }
}
// Warning pads sit on the footway, beyond the bevel of the lowered kerb.
void crosswalk(World& w,const Lane& lane,Crossing c){
    float mid=c.station;
    bool plaza=c.half>3;
    float reach=lane.section(mid).half;
    auto p=[&](float s,float offset){return lane.center(mid+s)+lane.base.u.left()*offset;};
    // The two ends have a conventional zebra. In the middle of the
    // street two banks of white bars are set out along the plaza axis.
    if(plaza){
        for(int j=-4;j<=4;j++)for(float direction:{-1.f,1.f}){
            float z=j*.77f;
            w.marking(p(.19f*direction,z),p((c.half-.12f)*direction,z),.374f,district::ivory);
        }
    }else for(int j=-4;j<=4;j++){
        float z=j*.697f;
        w.marking(p(-c.half,z),p(c.half,z),.336f,district::ivory);
    }
    if(mid>20)w.marking(p(-c.half-1.f,-reach+.39f),p(-c.half-1.f,reach-.39f),.30f,district::ivory);
    for(float side:{-1.f,1.f}){
        auto tile=[&](float s,float z,float length,float width,Paint mat){
            auto point=[&](float x,float y){
                V a=lane.kerb(mid+s+x*length,side,z+y*width);
                return P{a,w.ground(a)+.032f};
            };
            w.select(lane.kerb(mid+s,side),1);
            w.quad(point(-.5f,-.5f),point(.5f,-.5f),point(.5f,.5f),point(-.5f,.5f),mat,length,width);
        };
        int count=plaza?10:6;
        for(int i=0;i<count;i++)
            tile((i+.5f-count*.5f)*.60f,.73f,.60f,.60f,{0xe8b33b,Tactile});
        int rows=plaza?15:3;
        for(int i=0;i<rows;i++)tile(0,1.33f+i*.60f,.30f,.60f,{0xe3ae35,Guide});
        for(float sign:{-1.f,1.f}){
            V v=lane.kerb(mid+sign*(c.half+.19f),side,.82f);
            if(!w.clear(v,.42f))continue;
            float h=w.ground(v);
            w.select(v,1);
            w.pole({v,h},{v,h+.78f},.079f,{0x25282b,Steel},9);
            for(float y:{.53f,.66f})w.pole({v,h+y},{v,h+y+.038f},.081f,{0xe1aa33,Metal},9);
            w.block(v,v,.08f);
        }
    }
}
}
void paint(World& w){
    if(!w.localBuildings)return;
    Lane lane(w);
    for(float side:{-1.f,1.f}){
        for(float s=13;s<156;s+=.5f){
            auto strip=[&](float left,float right,Paint mat,float h){
                auto vertex=[&](float x,float inset){
                    V p=lane.kerb(x,side,inset);
                    return P{p,w.ground(p)+h};
                };
                w.select(lane.kerb(s,side),1);
                w.quad(vertex(s,left),vertex(s+.5f,left),vertex(s+.5f,right),vertex(s,right),
                       mat,.5f,right-left,s,left);
            };
            strip(.118f,.39f,{0x938f85,Granite},.014f);
            strip(.39f,1.32f,{0x8b8885,BrickGrey},.013f);
            strip(1.32f,2.66f,{0xa5a39e,BrickGrey},.013f);
            strip(2.66f,2.84f,{0x86817b,Granite},.014f);
            float back=depth(w,lane,s+.25f,side);
            for(float z=2.84f;z<back;z+=.64f){
                bool seam=int(s*2)%10==0;
                strip(z,min(back,z+.64f),{seam?0x898882u:0xb0aaa3u,BrickGrey},.012f);
            }
            bool drive=std::any_of(lane.cuts.begin(),lane.cuts.end(),[&](const Cut& c){
                return c.contains(s+.25f,side,.44f);
            });
            if(!drive&&s>70&&s<114&&fabsf(s-crossings[1].station)>.25f)
                strip(1.91f,2.21f,{0xe5b13c,Guide},.023f);
            bool opening=false;
            for(auto c:crossings)if(fabsf(s+.25f-c.station)<c.half+.57f)opening=true;
            if(!opening&&s>17&&s<151){
                // The two inlets fall in the gaps of the same dashed
                // yellow line. Do not run a dash under either frame.
                if(side>0&&s>=32&&s<50){
                    if(int(s*2)%4==0)
                        w.marking(lane.kerb(s+.75f,side,-.31f),lane.kerb(s+1.75f,side,-.31f),.111f,district::amber);
                    continue;
                }
                bool breaks=drive||(side>0?(s>43&&s<64)||(s>117&&s<131):s>107&&s<140);
                if(!breaks||int(s*2)%4<2)
                    w.marking(lane.kerb(s,side,-.31f),lane.kerb(s+.5f,side,-.31f),.111f,district::amber);
            }
        }
    }
    plaza(w,lane);
    thresholds(w,lane);
    for(auto c:crossings)crosswalk(w,lane,c);
    for(float s:{25.67f,31.87f,72.825f,85.245f,107.45f,140.62f})meter(w,lane,s,1);
    for(float s:{26.335f,38.755f,71.425f,83.845f,106.715f,142.825f})meter(w,lane,s,-1);
    for(float s:{40.f,110.f}){
        auto r=lane.frame(s);
        for(float x:{-1.f,1.f})for(float y:{-1.f,1.f})
            w.marking(r.at(1.72f*x),r.at(0,.61f*y),.145f,district::ivory);
    }
    for(float s:{33.f,84.f,148.f})arrow(w,lane.center(s),lane.frame(s).u,0,true,.81f);
    for(float s:{28.7f,79.6f,143.7f})district::oneWay(w,lane.frame(s));
    for(float s:{22.1f,137.1f})market::safetyMark(w,lane.frame(s));
}

// Keep both crossing sightlines and the ramp approaches open. The
// north row includes the two shops across from the pedestrian square.
void bays(World& w){
    if(!w.localBuildings)return;
    Lane lane(w);
    auto drives=frontage::locate(w);
    auto group=[&](float side,float start,int count,int seed){
        bool join=false;
        for(int i=0;i<count;i++){
            int n=i+seed;
            float s=start+i*6.21f;
            V p=lane.kerb(s,side,-1.134f);
            V u=(lane.kerb(s+2.9f,side)-lane.kerb(s-2.9f,side)).unit();
            bool free=w.clear(p,1.24f);
            for(auto c:lane.cuts)if(c.contains(s,side,3.29f))free=false;
            for(auto& d:drives)if(d.blocksBay(p,3.21f))free=false;
            for(float x:{-2.58f,0.f,2.58f})for(float z:{-.98f,.98f}){
                V q=p+u*x+u.left()*z;
                if(w.pixel(q).asphalt<128||!w.clear(q,.26f))free=false;
            }
            if(!free){join=false;continue;}
            auto end=[&](float d){w.marking(lane.kerb(d,side,-2.08f),lane.kerb(d,side,-.16f),.111f,district::ivory);};
            float a=s-3.105f,b=s+3.105f;
            if(!join)end(a);
            end(b);
            for(int j=0;j<4;j++)w.marking(lane.kerb(a+j*1.5525f,side,-2.08f),
                lane.kerb(a+(j+1)*1.5525f,side,-2.08f),.116f,district::ivory);
            join=true;
            if(n%6==4)continue;
            constexpr int types[]={3,1,0,5,0,4,1,2,3,0,4,1,5};
            int model=types[n%std::size(types)];
            auto car=cars[model];
            V at=p+u*(.063f*((n*5)%7-3));
            w.vehicle(at,u,model,car.length,car.width,car.height,n%4?0xffffff:0x54606f);
        }
    };
    group(1,22.56f,2,1);
    group(-1,23.23f,3,5);
    group(1,69.72f,3,9);
    group(-1,68.32f,3,14);
    group(1,104.35f,2,18);
    group(-1,103.61f,1,20);
    group(1,137.51f,2,23);
    group(-1,139.72f,1,25);
}
}
