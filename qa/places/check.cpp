#include "../../src/places/elevations.hpp"
#include "../../src/places/doors.hpp"
#include "../../src/places/portals.hpp"
#include "../../src/places/suseong.hpp"
#include "../../src/places/passages.hpp"
#include "../../src/places/plaza_fittings.hpp"
#include "../../src/places/leaders_row.hpp"
#include "../../src/places/north_pair.hpp"
#if __has_include("../../src/shop_light.hpp")
#include "../../src/shop_light.hpp"
#endif
#include "../../src/places/hotel_fittings.hpp"
#include "../../src/places/station.hpp"
#include "../../src/places/station_street.hpp"
#include "../../src/places/tower_edge.hpp"
#include "../../src/places/tower_north.hpp"
#if __has_include("../../src/mobility/platinum.hpp")
#include "../../src/places/platinum_trim.hpp"
#endif
#if __has_include("../../src/mobility/tower_walk.hpp")
#include "../../src/mobility/tower_walk.hpp"
#endif
#if __has_include("../../src/mobility/tower_bin.hpp")
#include "../../src/mobility/tower_bin.hpp"
#endif
#include "../../src/places/plaza_corner.hpp"
#include "../../src/places/plaza_west.hpp"
#include "../../src/places/rank_furniture.hpp"
#include "../../src/places/red_corner.hpp"
#include "../../src/places/red_verge.hpp"
#include "../../src/places/townhall_verge.hpp"
#include "../../src/places/townhall.hpp"
#if __has_include("../../src/mobility/station_drive.hpp")
#include "../../src/mobility/station_drive.hpp"
#endif
#include "../../src/places/station_west.hpp"
#include "../../src/places/streetwall.hpp"
#include "../../src/places/south.hpp"
#include "../../src/places/trim.hpp"
#include "../../src/places/ramps.hpp"
#include "../../src/places/terrace.hpp"
#include "../../src/buildings.hpp"
#include <set>
#include "../../src/mobility/streets.hpp"
#include "../../src/mobility/walk.hpp"
#if __has_include("../../src/mobility/mallnorth.hpp")
#include "../../src/mobility/mallnorth.hpp"
#include "../../src/mobility/mallramp.hpp"
#endif
#if __has_include("../../src/mobility/whitearch.hpp")
#include "../../src/mobility/whitearch.hpp"
#include "../../src/mobility/frontage.hpp"
#endif
#if __has_include("../../src/mobility/jiseong.hpp")
#include "../../src/mobility/jiseong.hpp"
#include "../../src/mobility/northshops.hpp"
#include "../../src/mobility/hanbit.hpp"
#endif
#include <iostream>
#include "../../src/draw.hpp"
using namespace village;
namespace {
World world;
int failures=0;
void check(bool pass,const char* message){
    if(!pass){std::cerr<<"FAIL "<<message<<'\n';++failures;}
}

bool approach(V p,V forward,float distance,float halfWidth){
    // Sample player centres. The collision solver adds 29 cm on either side.
    float margin=halfWidth-.29f;
    int cols=max(1,int(ceilf(20*margin))),rows=max(1,int(ceilf(10*distance)));
    for(int i=0;i<=cols;i++)
        for(int j=0;j<=rows;j++){
            V q=p+forward*(distance*j/rows)+forward.left()*(margin*(2.f*i/cols-1));
            if(!world.clear(q,.29f)){
                if(!world.localBuildings)std::cerr<<"Obstacle near "<<q.x<<", "<<q.z<<'\n';
                return false;
            }
        }
    return true;
}
void pilotEntrances(){
    using namespace places;
    check(signSlots(5,2,{7,3,9,6})==vector<int>{7,3,-1,9,6},"ordered signs beside lobby");
    check(signSlots(2,-1,{1,0})==vector<int>{1,0},"two signs on one wall");
    check(signSlots(2,1,{0,1})==vector<int>{-1,-1},"oversubscribed facade");
    check(signSlots(1,0,{0})==vector<int>{-1},"lobby replaced by shop");
    std::map<int,const Feature*> expected;
    for(const auto& f:world.data)if(f.type=='B'){
        if(f.name=="92-7")expected[0]=&f;
        if(f.name=="106-1")expected[1]=&f;
    }
    if(!world.localBuildings)check(expected.size()==2,"preview pilot models");
    const auto doors=pilotDoors(world);
    check(doors.size()==expected.size(),"pilot door count");
    static World other;
    check(pilotDoors(other).empty(),"cross-world entrance leak");
    std::set<int> seen;
    for(const auto& d:doors){
        check(seen.insert(d.art).second&&expected.count(d.art),"duplicate or unverified entrance");
        if(!expected.count(d.art))continue;
        auto& f=*expected.at(d.art);
        V normal=V{-1,d.art==0?-1.f:1.f}.unit();
        check(fabsf(d.outward.len()-1)<1e-5f&&dot(normal,d.outward)>.88f,"wrong door facing or artwork");
        auto edge=frontage(world,f,normal);
        if(edge>=f.pts.size()){check(false,"pilot edge missing");continue;}
        V wall=nearest(d.centre,f.pts[edge],f.pts[(edge+1)%f.pts.size()]);
        check((wall+d.outward*leafOffset-d.centre).len()<.001f,"wrong building or recess");
        check(d.width>1&&d.depth>=1.56f,"door dimensions");
        check(approach(d.centre+d.outward*.56f,d.outward,d.depth-.56f,d.width*.5f),"pilot approach");
        check(!world.clear(d.centre,.29f),"walk through closed leaf");
        int glass=0,sign=0;
        for(const auto& [key,b]:world.batches)for(size_t j=0;j+3<b.vert.size();++j){
            auto& a=b.vert[j];auto& z=b.vert[j+1];
            if(a.color!=z.color||a.uv.z!=0||z.uv.z!=0||a.uv.x>=z.uv.x)continue;
            V centre=(a.p.flat()+z.p.flat())*.5f,axis=z.p.flat()-a.p.flat();
            if((a.color>>24)==Shop&&(centre-d.centre).len()<.001f&&
               fabsf(axis.len()-d.width)<.001f&&dot(-axis.unit().left(),d.outward)>.999f)++glass;
            if(a.color==Paint(d.art,Sign).code()&&axis.len()>2&&
               fabsf(dot(centre-d.centre,d.outward)-(.417f-leafOffset))<.002f&&
               fabsf(dot(centre-d.centre,axis.unit()))+d.width*.5f<axis.len()*.5f)++sign;
        }
        check(glass==1&&sign==1,"pilot door must match one rendered leaf and fascia");
        std::cout<<"pilot art "<<d.art<<" width "<<d.width<<" depth "<<d.depth<<'\n';
    }
    const auto again=pilotDoors(world);
    check(again.size()==doors.size(),"pilot repeat count");
    for(size_t i=0;i<min(doors.size(),again.size());++i)
        check((again[i].centre-doors[i].centre).len()==0&&again[i].art==doors[i].art,
              "unstable pilot entrance");
}
void planting(){
    // Use a clear world to exercise both generators even where parking or an
    // unrelated obstacle would have suppressed the plant anyway.
    static World probe;
    probe.load();probe.mask.resize(maskN*maskN);
    auto plant=[](V p,bool hedge,bool allowed){
        probe.landscaping(p,p+V{.5f,0},1,8,hedge);
        bool placed=!probe.batches.empty()||!probe.grove.empty();
        check(placed==allowed,"planting clearance boundary");
        probe.batches.clear();probe.grove.clear();probe.barriers.clear();
        for(auto& cells:probe.grid)cells.clear();
    };
    for(int id:{1274,1269,1476}){
        auto& road=probe.find(id);
        check(road.type=='R'&&road.pts.size()==2,"driveway geometry changed");
        V a=road.pts.front(),b=road.pts.back(),u=(b-a).unit();
        for(bool hedge:{true,false}){
            plant(a+u*5.9f,hedge,true);
            plant(a+u*6.1f,hedge,false);
            for(float side:{1.f,-1.f}){
                plant(b-u+u.left()*(side*5.69f),hedge,false);
                plant(b-u+u.left()*(side*5.71f),hedge,true);
            }
            plant(b+u*.2f,hedge,true);
        }
    }
    plant({113,12},false,false);
    plant({157,31},false,false);
    plant({130,20},true,true);
    plant({157.2f,31},false,true);
}
// Horizontal rays through the opening at eye level catch visual obstacles
// even when a fitting has no collision body. Stop just short of the glass.
bool clearView(const places::Door& door,float height){
    const V u=door.outward.left();
    for(const auto& [key,b]:world.batches){
        for(size_t i=0;i+2<b.idx.size();i+=3){
            auto point=[&](size_t k){return b.vert[b.idx[i+k]].p;};
            P p=point(0),q=point(1),r=point(2);
            if((p.y<height&&q.y<height&&r.y<height)||(p.y>height&&q.y>height&&r.y>height))continue;
            if((p.flat()-door.centre).len()>door.depth+(p-q).len()+(p-r).len()+door.width)continue;
            V cuts[2];int n=0;
            auto cut=[&](P a,P z){
                if((a.y>height)==(z.y>height))return;
                cuts[n++]=(a+(z-a)*((height-a.y)/(z.y-a.y))).flat()-door.centre;
            };
            cut(p,q);cut(q,r);cut(r,p);
            if(n!=2)continue;
            float a=dot(cuts[0],u),z=dot(cuts[1],u);
            for(float side:{-.27f,.27f}){
                float x=side*door.width;
                if((a>x)==(z>x))continue;
                float d=dot(cuts[0]+(cuts[1]-cuts[0])*((x-a)/(z-a)),door.outward);
                if(d>.073f&&d<door.depth)return false;
            }
        }
    }
    return true;
}
#if __has_include("../../src/mobility/jiseong.hpp")
// Only the integrated project provides these street cross-sections.
// Validate the actual fitted aprons without duplicating their coordinates.
void jiseongStreetCheck(){
    if(!world.localBuildings)return;
    int samples=0,blocked=0,aligned=0;
    auto walk=[&](V curb,V front,float width){
        V v=(front-curb).unit(),u=v.left();
        for(float offset:{1.35f,1.95f,2.55f})for(float sign:{-1.f,1.f}){
            V prev=curb+v*offset-u*(width*.5f*sign);
            for(int i=1;i<=int(ceilf(width/.08f));i++){
                V q=curb+v*offset+u*((min(width,.08f*i)-width*.5f)*sign);
                ++samples;
                if(!world.validSpawn(q)||(world.step(prev,q-prev)-q).len()>.003f)++blocked;
                prev=q;
            }
        }
    };
    mobility::northshops::Lane north(world);
    for(auto c:north.cuts)walk(north.kerb(c.s,c.side),north.kerb(c.s,c.side,c.depth),2*c.half);
    mobility::jiseong::Street road(world);
    for(auto c:mobility::jiseong::entries){
        if(c.building==86)continue; // fire station, not part of this sample
        V curb=road.edge(c.center),end=road.at(c.center,c.back);
        walk(curb,end,2*c.half);
        if(!c.building){
            check(approach(curb,(end-curb).unit(),(end-curb).len(),.61f),"pedestrian gap beside Jeonggwanjang");
            continue;
        }
        if(c.building!=72&&c.building!=77&&c.building!=79)continue;
        auto& f=world.find(c.building);
        V a=f.pts.back();
        for(V b:f.pts){
            V u=(b-a).unit(),v=-u.left();
            auto row=places::jiseong(world,f,u,(b-a).len());
            if(row.id){
                ++aligned;
                V p=a+u*row.centre;
                check(fabsf(dot(p-end,u))<.01f&&dot(end-p,v)>0&&dot(end-p,v)<.8f&&
                      dot(v,(curb-end).unit())>.998f&&row.half<c.half,"recess misses existing apron");
            }
            a=b;
        }
    }
    mobility::hanbit::Street h(world);
    auto& arm=h.arms[0];
    walk(arm.at(h.hotel,1),arm.at(h.throat(5.f),1,5.f),4.44f);
    float margin=999;
    for(int i=0;i<=380;i++){
        float d=.02f*i;
        V q=arm.at(h.throat(d),1,d);
        for(const auto& b:world.barriers)
            margin=min(margin,(nearest(q,b.a,b.b)-q).len()-b.r-1.04f);
    }
    std::cout<<"Jiseong aligned "<<aligned<<" walk "<<blocked<<"/"<<samples<<" hotel margin "<<margin<<'\n';
    check(aligned==3&&margin>=.1248f,"parking alignment or Hotel J clearance");
    check(lroundf(margin*1e6f)>=124801,"Hotel J margin below integrated baseline");
    V curb=arm.at(h.hotel,1),end=arm.at(h.throat(7.6f),1,7.6f),in=(end-curb).unit();
    float y=world.ground(arm.at(h.throat(6.27f),1,6.27f));
    int masked=0;
    // clearView traces both sides at 27% of the supplied width.
    for(float x:{.075f,.59f,1.164801f})for(float height:{.91f,1.58f,3.10f})
        if(!clearView({curb,in,x/.27f,(end-curb).len(),-1},y+height))++masked;
    std::cout<<"Hotel J visual masks "<<masked<<"/9 at 7.60 m, margin um "<<lroundf(margin*1e6f)<<'\n';
    check(!masked&&h.lip(curb,arm.left)<.01f,"Hotel J visual corridor or kerb");
    check(samples==5058&&!blocked,"apron walk changed");
}
#endif
// Keep the two north-plaza thresholds separate from both the matched
// vehicle registry and the gate in the passage to City Plus.
void plazaPairCheck(){
    using namespace places;
    int count=0,walks=0,blocked=0;
    auto walk=[&](V a,V b){
        int n=int(ceilf((b-a).len()/.08f));
        V prev=a;
        for(int i=1;i<=2*n;i++){
            V q=a+(b-a)*(float(n-abs(n-i))/n);
            if(!world.validSpawn(q)||(world.step(prev,q-prev)-q).len()>.003f)++blocked;
            ++walks;prev=q;
        }
    };
    for(auto& f:world.data)if(f.type=='B'&&!f.pts.empty()){
        V last=f.pts.back();
        for(V b:f.pts){
            V a=last;last=b;
            const float span=(b-a).len();
            if(span<1)continue;
            V u=(b-a).unit(),v=-u.left();
            auto row=apronRow(world,f,u,span);
            if(row.id!=116&&row.id!=108)continue;
            const bool rose=row.id==116;
            ++count;
            V p=a+u*row.centre;
            check(f.id==row.id&&row.garage()==(rose?4:0)&&!mouth(world,f,u,span).width&&
                  fabsf(row.half-(rose?2.50f:1.92f))<.001f,"plaza pair identity or opening width");
            check(!world.clear(p,.08f),"plaza boundary opened to basement");
            int obstructions=0,panes=0,lobbies=0,shops=0;
            for(const auto& wall:world.barriers){
                V delta=nearest(p,wall.a,wall.b)-p;
                if(fabsf(dot(delta,v))<.55f&&fabsf(dot(delta,u))<row.half+wall.r&&
                   (fabsf(wall.r-.093f)<.001f||fabsf(wall.r-.16f)<.001f))++obstructions;
            }
            for(const auto& [key,mesh]:world.batches)for(size_t j=0;j+3<mesh.vert.size();++j){
                const auto& l=mesh.vert[j];const auto& r=mesh.vert[j+1];
                if((l.color>>24)!=Shop||l.color!=r.color||l.uv.z||r.uv.z||l.uv.x>=r.uv.x)continue;
                V mid=(l.p.flat()+r.p.flat())*.5f;
                float x=dot(mid-p,u),w=(r.p.flat()-l.p.flat()).len();
                if(fabsf(dot(mid-p,v))>.46f||dot((r.p.flat()-l.p.flat()).unit(),u)<.99f)continue;
                if(fabsf(x)<row.half+.5f*w)++panes;
                if(l.uv.x<=.001f||r.uv.x>=.999f||x+row.centre<0||x+row.centre>=span)continue;
                if(rose?(x< -9&&x> -13):(x>6.9f&&x<10)){
                    ++lobbies;
                    if(!rose)check(fabsf(x-8.31f)<.025f&&fabsf(w-2.32f)<.003f,"Leaders lobby moved");
                    for(float s:{-.3f,0.f,.3f})walk(mid+v*.56f+u*s,mid+v*3.65f+u*s);
                }else if(rose?(x< -row.half&&x> -9):(x>row.half&&x<6.9f)){
                    ++shops;
                    walk(mid+v*.56f,mid+v*3.52f);
                }
            }
            check(!obstructions&&!panes,"plaza shop glass or pier inside clear width");
            check(lobbies==1&&shops==(rose?2:1),"plaza lobby or adjacent shop door");
            float eye=world.ground(p)+1.62f;
            for(float side:{-1.f,1.f}){
                V rim=p+u*(side*row.half);
                V out=(v-u*(rose?.0485f:.0462f)).unit();
                check(clearView({rim-u*(side*.11f)-out*2.98f,out,.18f,4.0f,-1},eye)&&
                     !clearView({rim+u*(side*.11f)-v*.40f,v,.18f,1.f,-1},eye),"plaza jamb clearance");
            }
            for(float h:{eye,eye+.81f})
                check(clearView({p-v*3.13f,v,3.68f,4.7f,-1},h),"plaza entrance masked");
            for(float d=1.14f;d<5.7f;d+=.08f)
                check(world.clear(p+v*d,1.03f),"plaza approach obstructed");
            std::cout<<row.id<<" frontage panes "<<panes<<" obstructions "<<obstructions
                     <<" lobby "<<lobbies<<" shops "<<shops<<'\n';
        }
    }
    check(count==(world.localBuildings?2:0),"plaza pair map isolation");
#if __has_include("../../src/mobility/northshops.hpp")
    if(world.localBuildings){
        namespace ns=mobility::northshops;
        ns::Lane lane(world);
        float left=0,right=0;
        int matched=0,northMatched=0,stepMatched=0;
        float highEnd=0,lowStart=0;
        for(auto c:lane.cuts){
            auto at=[&](float x,float d){return lane.kerb(c.s+x,c.side,d);};
            if(c.id==103){
                int arms=0,oldMirrors=0,newMirrors=0,retiredMirrors=0;
                const V oldPole=at(-1.63f,c.depth-1.71f),retired=at(-1.736f,4.54f);
                const V newPole=at(-1.736f,ns::cityMirrorDepth);
                for(auto& b:world.barriers){
                    if((b.a-oldPole).len()<.01f&&(b.b-oldPole).len()<.01f&&fabsf(b.r-.059f)<.001f)++oldMirrors;
                    if((b.a-newPole).len()<.01f&&(b.b-newPole).len()<.01f&&fabsf(b.r-.057f)<.001f)++newMirrors;
                    if((b.a-retired).len()<.01f&&(b.b-retired).len()<.01f&&fabsf(b.r-.057f)<.001f)++retiredMirrors;
                    if((b.a-at(-1.58f,c.depth-.23f)).len()<.01f&&
                       (b.b-at(1.64f,c.depth-.23f)).len()<.01f&&fabsf(b.r-.091f)<.001f)++arms;
                }
#if __has_include("../../src/mobility/city_entry.hpp")
                constexpr int expectedNew=1;
#else
                constexpr int expectedNew=0;
#endif
                check(arms==1&&newMirrors==expectedNew&&oldMirrors==1-expectedNew&&!retiredMirrors,
                      "City Plus arm or mirror duplicated or missing");
                walk(at(0,1.95f),at(0,c.depth-1.1f));
                ++matched;
            }
            const bool north=c.id==93||c.id==85;
            const bool stepped=c.id==80||c.id==78;
            if(!north&&!stepped&&c.id!=116&&c.id!=108)continue;
            const auto& f=world.find(c.id);
            const int i=stepped?(c.id==80?4:1):north?0:c.id==116?3:2;
            V a=f.pts[i],b=f.pts[i+1],u=(b-a).unit();
            auto row=apronRow(world,f,u,(b-a).len());
            V centre=a+u*row.centre;
            check(row.id==c.id&&(at(0,c.depth)-centre).len()<.01f&&row.half<c.half,
                  "plaza misses apron");
            int grates=0,oldGrates=0,basin=0,returns[2]{};
            // At I Plaza the channel runs just outside the garage.
            // At Leaders the visible runoff grate is at the road edge.
            float drain=c.id==78?c.depth-.46f:c.id==116?c.depth-.34f:c.id==93?c.depth-.55f:2.99f;
            float inset=c.id==116?.06f:.25f;
            V l=at(-c.half+inset,drain-.119f),r=at(c.half-inset,drain-.119f);
            V oldL=at(-c.half+.25f,2.99f-.119f),oldR=at(c.half-.25f,2.99f-.119f);
            // The wall normal is not the driveway direction. Measure
            // both generated jamb returns against the actual drain axis.
            V axis=(centre-at(0,0)).unit();
            for(auto& [key,batch]:world.batches)for(size_t j=0;j+1<batch.vert.size();++j){
                const auto& cur=batch.vert[j];
                V x=cur.p.flat(),y=batch.vert[j+1].p.flat();
                if(cur.color==Paint(0x252629,Metal).code()){
                    if((x-l).len()<.005f&&(y-r).len()<.005f)++grates;
                    if((x-oldL).len()<.005f&&(y-oldR).len()<.005f)++oldGrates;
                    if(c.id==108||c.id==116)for(int k=0;k<7;k++){
                        float s=-c.half+(c.id==108?.64f:-.61f)+k*.071f;
                        if((x-at(s,-.257f)).len()<.005f&&(y-at(s+.037f,-.257f)).len()<.005f)++basin;
                    }
                }
                // The same quad has two parallel edges. Use its first
                // UV corner and check each side exactly once.
                if(cur.color!=Paint(0x9c9284,Panels).code()||cur.uv.x||cur.uv.z||(y-x).len()<.86f)continue;
                for(float side:{-1.f,1.f}){
                    V front=centre+u*(side*row.half)-u.left()*.245f;
                    if((x-front).len()>.005f&&(y-front).len()>.005f)continue;
                    if(fabsf(dot((y-x).unit(),axis))>.99999f)++returns[side>0];
                }
            }
            float drainError=fabsf(dot(axis.left(),at(0,drain)-centre));
            std::cout<<c.id<<" returns "<<returns[0]<<"/"<<returns[1]<<" drain error "<<drainError<<'\n';
            check(returns[0]==1&&returns[1]==1&&drainError<.005f,"plaza return skew");
            if(c.id==108||c.id==116)
                check(basin==7&&oldGrates==0,"plaza catch basin or obsolete mid-walk grate");
            if(c.id==93)check(!oldGrates,"old tower grate at the public walk");
            check(grates==(c.id==108?0:1)&&ns::lip(lane,at(0,0))<.01f,"plaza drain or lowered kerb");
            for(float d=0;d<c.depth-1.14f;d+=.08f)
                check(world.clear(at(0,d),1.03f),"plaza vehicle line");
            if(stepped){
                ++stepMatched;
                const bool high=c.id==80;
                if(high)highEnd=c.s+c.half;
                else lowStart=c.s-c.half;
                check(c.side<0&&fabsf(c.half*2-(high?5.02f:3.85f))<.001f&&
                      fabsf(c.depth-(high?11.22f:4.37f))<.025f,"north apron boundary");
                const auto paving=Paint(high?0x986e65u:0xa39c91u,BrickGrey).code();
                int brick=0;
                for(auto& [key,batch]:world.batches)for(auto& x:batch.vert){
                    if(x.color!=paving)continue;
                    V q=x.p.flat(),d=q-at(0,0);
                    float t=dot(d,axis);
                    if(t<.3f||t>c.depth||fabsf(dot(d,axis.left()))>c.half-.2f)continue;
                    if(fabsf(x.p.y-world.ground(q)-.029f)<.002f)++brick;
                }
                check(brick>100,"brick surface missing or at wrong height");
                std::cout<<"Passage "<<c.id<<" apron "<<2*c.half<<" depth "<<c.depth
                         <<" rise "<<world.ground(centre)-world.ground(at(0,0))<<'\n';
                continue;
            }
            if(north){++northMatched;continue;}
            if(c.id==116)left=c.s+c.half;
            else{
                right=c.s-c.half;
                // Clear the observed tactile turn as well as the modelled
                // crossing. No assumption of an existing local tile here.
                walk(at(c.half+.48f,2.1f),at(c.half+.48f,3.88f));
                walk(at(c.half+.48f,3.88f),at(8.31f,3.88f));
            }
            ++matched;
        }
        check(northMatched==2,"missing north pair returns");
        check(stepMatched==2&&fabsf(lowStart-highEnd-2.004f)<.02f&&
              ns::lip(lane,lane.kerb((lowStart+highEnd)*.5f,-1))>.09f,"passage kerbs joined");
        check(matched==3&&right-left>3.4f&&ns::lip(lane,lane.kerb((left+right)*.5f,1))>.12f,
              "plaza divider between the two kerb cuts");
        float cross=ns::crossings[0].station;
        V pad=lane.kerb(cross,1,.73f);
        bool tactile=false;
        for(auto& [key,batch]:world.batches)for(auto& v:batch.vert)
            if((v.color>>24)==Tactile&&(v.p.flat()-pad).len()<.35f)tactile=true;
        check(tactile,"north tactile crossing missing");
        walk(pad,lane.kerb(cross,1,2.05f));
        for(float d:{1.75f,2.05f,2.35f}){
            V x=lane.kerb(left-5.5f,1,d),y=lane.kerb(right+4.36f,1,d);
            walk(x,y);
        }
    }
#endif
    check(!blocked,"plaza return walk blocked");
    if(count)std::cout<<"Plaza pair walk failures "<<blocked<<"/"<<walks<<'\n';
}
// On the north-facing walls, positive station along the wall is west
// (right when seen from the street). Detect leaves in the finished mesh.
// The two north aprons end at different setbacks. Test the built shop
// panes and leaves, not just the intended opening in the layout table.
void passageCheck(){
    using namespace places;
    int count=0,samples=0,blocked=0,alarms=0;
    for(const auto& f:world.data)if(f.type=='B'&&(f.id==78||f.id==80)){
        const bool high=f.id==80;
        for(size_t i=0;i<f.pts.size();++i){
            V a=f.pts[i],d=f.pts[(i+1)%f.pts.size()]-a;
            V u=d.unit(),v=-u.left();
            auto row=apronRow(world,f,u,d.len());
            if(row.id!=f.id)continue;
            ++count;
            const V p=a+u*row.centre,out=(v-u*(high?.0512f:.0594f)).unit();
            check(i==(high?4:1)&&v.z>.9f&&!mouth(world,f,u,d.len()).width&&
                  fabsf(row.half-(high?2.13f:1.59f))<.001f&&!world.clear(p,.08f),"passage edge or routing");
            // A56 adds exactly one four-sided housing to each passage.
            // Match undirected edges, not a zone around the pillar.
            const V alarm=p+u*(high?-2.390f:2.006f)+v*(high?.516f:.338f);
            const V dx=u*.162f,dz=v*.112f;
            const V corner[]={alarm-dx-dz,alarm+dx-dz,alarm+dx+dz,alarm-dx+dz};
            int edges=0;
            float rim=99;
            float spare=99;
            for(const auto& wall:world.barriers){
                V q=nearest(p,wall.a,wall.b)-p;
                if(fabsf(dot(q,v))>1.f)continue;
                int mask=0;
                for(int k=0;k<4;++k){
                    V l=corner[k],r=corner[(k+1)%4];
                    auto same=[](V x,V y){return (x-y).len()<.0002f;};
                    if((same(wall.a,l)&&same(wall.b,r))||(same(wall.a,r)&&same(wall.b,l)))
                        mask=1<<k;
                }
                if(mask){
                    check(wall.r==0&&!(edges&mask),"invalid or duplicate passage alarm edge");
                    edges|=mask;
                    float side=high?-1.f:1.f;
                    for(V t:{wall.a,wall.b})
                        rim=min(rim,side*dot(t-p,u)-row.half-wall.r);
                    continue;
                }
                if(fabsf(wall.r-.065f)<.001f)continue;
                spare=min(spare,fabsf(dot(q,u))-wall.r-row.half);
            }
            check((edges==0||edges==15)&&rim>=.09f,"incomplete or intruding passage alarm");
            if(edges==15)++alarms;
            std::cout<<"Passage alarm "<<f.id<<" mask "<<edges<<" rim "<<rim<<" glass "<<spare<<'\n';
            check(spare>.29f,"glass or post intrudes on passage");
            const float eye=world.ground(p)+1.55f;
            for(float side:{-1.f,1.f}){
                V edge=p+u*(row.half*side);
                check(clearView({edge-u*(side*.106f)-out*3.f,out,.16f,4.f,-1},eye)&&
                     !clearView({edge+u*(side*.11f)-v*.32f,v,.16f,1.f,-1},eye),"discontinuous passage wall");
            }
            float head=world.ground(p)+(high?3.46f:2.52f);
            check(clearView({p-out*3.1f,out,2*row.half,4.45f,-1},head-.13f)&&
                 !clearView({p-v*.31f,v,1.f,1.25f,-1},head+.12f)&&
                 !clearView({p-out*3.62f,out,1.6f,4.24f,-1},eye),"passage height or back stop");
            int panes=0,leaves=0,found=0;
            for(auto& [key,m]:world.batches)for(size_t j=0;j+3<m.vert.size();++j){
                auto& l=m.vert[j];auto& r=m.vert[j+1];
                if((l.color>>24)!=Shop||l.color!=r.color||l.uv.z||r.uv.z||l.uv.x>=r.uv.x)continue;
                V mid=(l.p.flat()+r.p.flat())*.5f,w=r.p.flat()-l.p.flat();
                float x=dot(mid-p,u);
                if(fabsf(dot(mid-p,v))>.52f||dot(w.unit(),u)<.999f)continue;
                if(fabsf(x)<row.half+w.len()*.5f)++panes;
                if(l.uv.x<=.001f||r.uv.x>=.999f||x+row.centre<0||x+row.centre>d.len())continue;
                ++leaves;
                float dist=high?x:-x;
                float sill=!high&&fabsf(dist-3.814f)<.03f?.171f:.036f;
                check(fabsf(l.p.y-world.ground(mid)-sill)<.004f,"passage door sill above local grade");
                if(fabsf(dist-(high?4.354f:3.814f))<.03f&&fabsf(w.len()-1.12f)<.01f)found|=1;
                if(fabsf(dist-(high?7.687f:6.497f))<.03f&&fabsf(w.len()-(high?2.32f:1.40f))<.01f)found|=2;
                if(fabsf(dist-(high?14.337f:10.651f))<.03f&&fabsf(w.len()-1.91f)<.01f)found|=4;
                // Follow three tracks from each leaf to the pavement and back.
                for(float off:{-.28f,0.f,.28f}){
                    V start=mid+u*off+v*.56f,prev=start;
                    int n=high?110:30;
                    for(int k=1;k<=2*n;k++){
                        V q=start+v*(.08f*(n-abs(k-n)));
                        if(!world.validSpawn(q)||(world.step(prev,q-prev)-q).len()>.003f)++blocked;
                        prev=q;++samples;
                    }
                }
            }
            std::cout<<f.id<<" passage panes "<<panes<<" edge margin "<<spare<<" doors "<<leaves
                     <<" order "<<found<<" blocked "<<blocked<<'\n';
            check(!panes&&leaves==3&&found==7,"passage door or storefront order");
        }
    }
    check(alarms==0||alarms==count,"one passage alarm missing");
    check(count==(world.localBuildings?2:0)&&!blocked,"passage isolation or return walk");
    if(count)std::cout<<"Passage walk failures "<<blocked<<"/"<<samples<<'\n';
}

// Panoramic shops crop UVs at their door jambs. The recessed tower
// leaf has its own smoke glass with physical UVs; neither fixed light
// shares that material. Require the actual 1.26 m bottom edge too.
bool towerDoorEdge(const Vertex& a,const Vertex& b){
    return a.color==Paint(0x303d47,Glass).code()&&a.color==b.color&&
        a.uv.z==0&&b.uv.z==0&&a.uv.x==0&&fabsf(b.uv.x-1.26f)<.002f&&
        fabsf((b.p-a.p).len()-1.26f)<.002f;
}
void northPairCheck(){
    using namespace places;
    int count=0,samples=0,errors=0;
    V towerLeaf{};
    auto walk=[&](V a,V b){
        int n=int(ceilf((a-b).len()/.08f));
        V prev=a;
        for(int j=1;j<=2*n;j++){
            V q=a+(b-a)*(float(n-abs(n-j))/n);
            ++samples;
            if(!world.validSpawn(q)||(world.step(prev,q-prev)-q).len()>.003f)++errors;
            prev=q;
        }
    };
    for(const auto& f:world.data)if(f.type=='B'&&f.pts.size()>1){
        V a=f.pts.back();
        for(V b:f.pts){
            const V start=a;a=b;
            float span=(b-start).len();
            if(span<1)continue;
            V u=(b-start).unit(),v=-u.left();
            auto row=apronRow(world,f,u,span);
            if(row.id!=85&&row.id!=93)continue;
            ++count;
            const bool tower=f.id==93;
            const V p=start+u*row.centre;
            check(row.id==f.id&&v.z>.9f&&fabsf(row.half-(tower?2.05f:1.85f))<.001f&&
                  !mouth(world,f,u,span).width&&!world.clear(p,.08f),"north pair wall or duplicate driveway");
            int panes=0,blocks=0,folds=0,doors=0,red=0;
            float margin=99;
            for(const auto& wall:world.barriers){
                V d=nearest(p,wall.a,wall.b)-p;
                if(fabsf(dot(d,v))>1.03f||fabsf(wall.r-.065f)<.001f)continue;
                float spare=fabsf(dot(d,u))-wall.r-row.half;
                margin=min(margin,spare);
                if(spare<0)++blocks;
                if(tower&&dot(d,u)>row.half&&dot(d,u)<4&&fabsf(wall.r-.093f)<.001f&&
                   fabsf(dot(wall.a-wall.b,v))>.4f)++folds;
            }
            for(auto& [key,mesh]:world.batches)for(size_t j=0;j+3<mesh.vert.size();++j){
                const auto& l=mesh.vert[j];const auto& r=mesh.vert[j+1];
                V mid=(l.p.flat()+r.p.flat())*.5f;
                if(fabsf(dot(mid-p,v))>1.42f)continue;
                if(l.color==Paint(0xc43b34,Sunshade).code()&&fabsf(dot(l.p.flat()-p,u))<10){
                    ++red;
                    check(dot(l.p.flat()-p,u)<-row.half,"red awning crosses the parking sign");
                }
                bool vestibule=tower&&towerDoorEdge(l,r);
                if((!vestibule&&(l.color>>24)!=Shop)||l.color!=r.color||l.uv.z||r.uv.z||l.uv.x>=r.uv.x||
                   dot((r.p.flat()-l.p.flat()).unit(),u)<.99f)continue;
                float x=dot(mid-p,u),width=(r.p.flat()-l.p.flat()).len();
                if(fabsf(x)<row.half+width*.5f)++panes;
                if(!vestibule&&(l.uv.x<=.001f||r.uv.x>=.999f))continue;
                if(tower?(x<3.7f||x>6.2f):(x> -3||x< -7.6f))continue;
                if(tower)towerLeaf=mid;
                ++doors;
                check(fabsf(x)-width*.5f>row.half+.6f,"pedestrian leaf touches portal");
                if(tower)check(dot(mid-p,v)>.5f&&fabsf(width-1.26f)<.002f,"folded door geometry");
                else check(fabsf(x+4.55f)<.02f&&fabsf(width-1.91f)<.002f,"Lohas shop leaf shifted");
                for(float d:{-.28f,0.f,.28f})
                    walk(mid+u*d+v*.56f,mid+u*d+v*(tower?3.84f:2.85f));
            }
            check(!panes&&!blocks&&margin>.1f,"glass or pier in north garage");
            check(doors==1&&folds==int(tower)&&(tower?red==0:red>=4),"north leaf, glass fold or awning");
            float eye=world.ground(p)+1.62f;
            V out=(v-u*(tower?.0645f:.0453f)).unit();
            for(float sign:{-1.f,1.f}){
                V rim=p+u*(sign*row.half);
                check(clearView({rim-u*(sign*.10f)-out*2.97f,out,.17f,4.f,-1},eye)&&
                     !clearView({rim+u*(sign*.10f)-v*.38f,v,.17f,1.f,-1},eye),"north jamb width");
            }
            for(float h:{eye,eye+.76f})
                check(clearView({p-out*3.1f,out,3.3f,4.6f,-1},h),"masked north parking width");
            for(float z=1.14f;z<4.8f;z+=.08f)
                check(world.clear(p+out*z,1.03f),"north frontage vehicle clearance");
            std::cout<<f.id<<" north pair panes "<<panes<<" obstructions "<<blocks<<" door "<<doors
                     <<" edge margin "<<margin<<'\n';
        }
    }
    check(count==(world.localBuildings?2:0),"north pair map isolation");
#if __has_include("../../src/mobility/northshops.hpp")
    if(world.localBuildings){
        namespace ns=mobility::northshops;
        ns::Lane lane(world);
        int cuts=0;
        for(auto c:lane.cuts)if(c.id==93||c.id==85){
            ++cuts;
            auto at=[&](float x,float d){return lane.kerb(c.s+x,c.side,d);};
            check(c.side<0&&ns::lip(lane,at(c.half+1.35f,0))>.115f,"raised north kerb");
            if(c.id!=93||!towerLeaf.len())continue;
            // Walk from the built west crossing to the front walk, then
            // follow the observed turn. The final yellow tiles belong to A.
            float station=ns::crossings[0].station;
            V pad=lane.kerb(station,-1,.73f);
            bool tactile=false;
            for(auto& [k,batch]:world.batches)for(auto& x:batch.vert)
                if((x.color>>24)==Tactile&&(x.p.flat()-pad).len()<.35f)tactile=true;
            check(tactile,"south tactile pad missing");
            float turn=lane.along(towerLeaf);
            check(turn<c.s-c.half-1&&turn>station,"Einstein turn crosses driveway");
            V track=lane.kerb(station,-1,2.06f);
            walk(pad,track);
            for(float x=station;x<turn;x+=.5f){
                V next=lane.kerb(min(turn,x+.5f),-1,2.06f);
                walk(track,next);track=next;
            }
            walk(track,towerLeaf+(at(0,0)-at(0,c.depth)).unit()*.56f);
        }
        check(cuts==2,"north pair apron count");
    }
#endif
    if(count)std::cout<<"North pair walks "<<errors<<"/"<<samples<<'\n';
    check(errors==0,"north pair return walk");
}
// One pedestrian route wraps around the market. The other runs past
// the covered gap and no. 34's printed wall. Exercise the actual glass,
// including the return to the pavement, without opening a driving route.
void southWalkCheck(){
    if(!world.localBuildings)return;
    const auto& shop=world.find(3);
    const auto& block=world.find(13);
    const auto& won=world.find(20);
    if(shop.pts.size()!=4||block.pts.size()!=4||won.pts.size()!=4){
        check(false,"south frontage polygon changed");return;
    }
    const V corner=shop.pts.front(),along=(corner-shop.pts.back()).unit(),out=-along.left();
    const V north=(shop.pts[1]-corner).unit(),wall=block.pts.front()-block.pts.back();
    const V a=block.pts.back(),u=wall.unit(),v=-u.left();
    auto d=won.pts.front()-won.pts.back();
    auto m=places::mouth(world,won,d.unit(),d.len());
    check(m.form==places::Reveal::Wonyoung&&fabsf(m.fraction-.87f)<.001f&&fabsf(m.width-3.60f)<.001f&&
          !places::mouth(world,shop,along,(corner-shop.pts.back()).len()).width&&
          !places::mouth(world,block,u,wall.len()).width,"south garage ownership or alignment");
    int errors=0,samples=0;
    auto walk=[&](V begin,V end,bool sidewalk){
        int n=int(ceilf((end-begin).len()/.05f));
        V prev=begin;
        for(int i=1;i<=2*n;i++){
            V p=begin+(end-begin)*(float(n-abs(n-i))/n);
            bool bad=!world.validSpawn(p)||!world.clear(p,.30f)||(world.step(prev,p-prev)-p).len()>.003f;
#if __has_include("../../src/mobility/jiseong.hpp")
            // The marked footway continues north of the red wall. The
            // turnaround in front of parked cars is part of the surface lot.
            bad|=sidewalk&&world.pixel(p).asphalt>127;
#endif
            errors+=bad;++samples;prev=p;
        }
    };
    int logos=0,doors=0,folds=0,returns=0,leaves=0;
    float run=0;
    for(const auto& [key,b]:world.batches)for(size_t i=0;i+3<b.vert.size();++i){
        const auto& l=b.vert[i];const auto& r=b.vert[i+1];
        if(l.color!=r.color)continue;
        const V mid=(l.p.flat()+r.p.flat())*.5f,edge=r.p.flat()-l.p.flat();
        if(l.color==Paint(0x3b5648,Steel).code()&&dot(edge,u)>.20f&&dot(edge,u)<.36f&&
           dot(mid-a,u)<0&&dot(mid-a,u)>-3.4f&&fabsf(dot(mid-a,v)-.14f)<.004f){
            check(!b.detail&&l.p.y-world.ground(a)>2.30f,"low or distant green lip");
            run+=dot(edge,u);++folds;
        }
        if(l.uv.x>=r.uv.x||l.uv.z!=r.uv.z)continue;
        if(l.color==Paint(53,Sign).code()&&dot(edge,along)>1.90f&&
           fabsf(dot(mid-corner,out))<.48f&&fabsf(dot(mid-corner,along))<2){
            check(!b.detail&&fabsf(dot(mid-corner,out)-.384f)<.002f&&
                  l.p.y-world.ground(mid)>.18f&&b.vert[i+2].p.y-world.ground(mid)<.83f,
                  "east logo above food panels or buried in ribs");
            ++logos;
        }
        if((l.color>>24)!=Shop||l.uv.z)continue;
        if(fabsf(dot(edge,u))<.16f*edge.len()){
            const bool left=dot(edge,v)<0;
            V start=left?won.pts[0]:a;
            V axis=(left?won.pts[1]:block.pts[2])-start;
            V nearEnd=(left?l:r).p.flat();
            float x=dot(nearEnd-start,axis.unit());
            if(x>0&&x<6.5f&&fabsf(dot(mid-start,axis.unit().left()))<.41f){
                check(x>(left?2.1f:3.12f),"display glass inside green return");
                ++returns;
                if(l.uv.x>.001f&&r.uv.x<.999f){
                    ++leaves;
                    check(clearView({mid,-edge.unit().left(),edge.len(),1.56f,-1},l.p.y+1.53f),
                          "side entry masked by green return");
                }
            }
        }
        if(dot(edge,u)<.01f||fabsf(dot(mid-a,v))>.42f)continue;
        float x=dot(mid-a,u);
        if(x<0||x>wall.len()||dot(edge.unit(),u)<.999f)continue;
        check(dot(l.p.flat()-a,u)>2.97f,"shop glazing under ballpark board");
        if(l.uv.x<=.001f||r.uv.x>=.999f)continue;
        ++doors;
        if(x<wall.len()/4)check(fabsf(x-3.94f)<.02f&&fabsf(edge.len()-1.46f)<.005f,
                               "no. 34 leaf misplaced");
        check(clearView({mid,v,edge.len(),1.56f,-1},l.p.y+1.53f),"south shop leaf masked");
        for(float off:{-.32f,0.f,.32f})
            walk(mid+v*.56f+u*off,mid+v*2.50f+u*off,true);
    }
    check(folds==10&&fabsf(run-dot(a-won.pts.front(),u))<.002f,"green canopy outside gap");
    check(logos==1&&doors==4,"missing east logo or south doors");
    check(returns>=4&&leaves==2,"covered returns lost existing side leaves");
    for(float offset:{1.25f,1.60f,2.02f}){
        walk(shop.pts.back()+out*offset,corner+out*offset+along*3.90f,true);
        walk(a+v*offset,block.pts.front()+v*offset,true);
    }
    int streetSamples=samples;
    for(auto door:places::southDoors(world))if(door.art==53){
        check(fabsf(dot(door.centre-corner,north)-10.6f)<.005f&&fabsf(door.width-2.08f)<.005f,
              "driver destination moved");
        for(float t:{.72f,.87f,1.02f}){
            V turn=corner+out*1.60f+along*t,wait=door.centre+door.outward*(t-places::leafOffset);
            walk(turn,wait,false);
            walk(wait,door.centre+door.outward*.56f,false);
        }
    }
    std::cout<<"South return "<<errors<<"/"<<samples<<" street "<<streetSamples
             <<" lot "<<samples-streetSamples<<" leaves "<<doors<<" cover "<<run<<'\n';
    check(samples>streetSamples&&errors==0,"market or no. 34 walk obstructed");
}
// Walk to the actual glass leaves and back, not just the directory
// positions. Sweep the raised north sill in three columns as well.
void plazaWalkCheck(){
    if(!world.localBuildings)return;
    int walked=0,errors=0,inside=0;
    auto walk=[&](V a,V b,float recess=0.f){
        int n=int(ceilf((b-a).len()/.04f));
        V prev=a;
        for(int i=1;i<=2*n;++i){
            V p=a+(b-a)*(float(n-abs(n-i))/n);
            // Spawning inside the footprint is forbidden, including
            // Highvill's inset. Movement and radius still apply throughout.
            bool inset=(p-a).len()<recess;
            inside+=inset;
            if(world.validSpawn(p)==inset||!world.clear(p,.30f)||
               (world.step(prev,p-prev)-p).len()>.003f)++errors;
            prev=p;++walked;
        }
    };
    for(int id:{27,25,33}){
        const auto& f=world.find(id);
        int k=id==33?1:3;
        if(f.pts.size()<=size_t(k)){check(false,"missing plaza wall");continue;}
        V a=f.pts[k],d=f.pts[(k+1)%f.pts.size()]-a,u=d.unit(),v=-u.left();
        int doors=0,start=walked,thresholds=0;
        for(const auto& [key,b]:world.batches)for(size_t j=0;j+3<b.vert.size();++j){
            const auto &l=b.vert[j],&r=b.vert[j+1];
            if(l.color!=r.color)continue;
            V p=(l.p.flat()+r.p.flat())*.5f,edge=r.p.flat()-l.p.flat();
            float x=dot(p-a,u),z=dot(p-a,v);
            if(x<0||x>d.len()||z< -1.45f||z>.85f||dot(edge,u)<1.f||dot(edge.unit(),u)<.9999f)continue;
            if(id==33&&l.color==Paint(0x363c41,Panels).code()&&dot(edge,u)>5.f&&z>.25f&&
               fabsf(b.vert[j+2].p.y-l.p.y-.021f)<.001f){
                check(!b.detail&&fabsf(x-26.054f)<.02f,"north nosing position or LOD");
                ++thresholds;
            }
            if((l.color>>24)!=Shop||l.uv.z||r.uv.z||l.uv.x<=.001f||r.uv.x>=.999f||l.uv.x>=r.uv.x)continue;
            if(id==27){
                bool game=fabsf(x-3.306f)<.02f,common=fabsf(x-15.429f)<.02f;
                check((game||common||fabsf(x-10.96f)<.06f)&&
                      fabsf(edge.len()-(game?1.91f:common?2.32f:1.47f))<.003f,"SM shop or lobby moved");
            }
            if(id==25)check(fabsf(x-4.486f)<.02f,"City21 street leaf moved");
            ++doors;
            check(clearView({p,v,edge.len(),1.56f,-1},l.p.y+1.5f),"plaza leaf screened");
            float recess=id==33&&z< -1.f?-z-.56f:0.f;
            for(float xOff:{-.36f,0.f,.36f})
                walk(p+u*xOff+v*.56f,p+u*xOff+v*((id==33?3.65f:1.86f)-z),recess);
        }
        check(doors==(id==27?3:id==25?1:7),"wrong plaza doorway count");
        check(thresholds==(id==33?3:0),"missing or extra Highvill step");
        for(float t:{1.f,1.45f,1.9f}){
            if(id==25&&t==1.f){
                // Walk around the exit beacon at the western corner, then
                // return to the 1 m line. No exception for its collision.
                V turn=a+u*.72f+v*t;
                walk(a+v*1.22f,turn);
                walk(turn,a+d+v*t);
            }else walk(a+v*t,a+d+v*t);
        }
        std::cout<<"White walk "<<id<<" doors "<<doors<<" steps "<<thresholds<<" samples "
                 <<walked-start<<" cumulative errors "<<errors<<'\n';
    }
#if __has_include("../../src/mobility/whitearch.hpp")
    const mobility::whitearch::Passage arch(world);
    check(arch.half>1.28f&&arch.half<1.29f,"white passage width");
    const V post=arch.at(1.446f,-.409f);
    int beacons=0;
    for(const auto& b:world.barriers)if((post-b.a).len()<.002f&&(post-b.b).len()<.002f&&
                                        fabsf(b.r-.15f)<.001f)++beacons;
    check(beacons==1&&!world.clear(post,.30f),"white arch beacon missing or duplicated");
    int masks=0,drives=0;
    auto sight=[&](V p,V in,float extent,float radius){
        for(float x:{.05f,radius})for(float h:{.88f,1.54f})
            if(!clearView({p,in,x/.27f,extent,-1},world.ground(p)+h))++masks;
    };
    sight(arch.at(0,-.42f),arch.north,12.35f,1.04f);
    for(float t:{1.38f,1.68f,1.98f})walk(arch.at(-6.f,-t),arch.at(5.f,-t));
    using namespace mobility::frontage;
    for(const auto& d:locate(world)){
        if(d.id==25&&d.style==Style::Bandal){
            ++drives;
            check(arch.offset(d.door)>8.f&&fabsf(d.half-2.10f)<.002f,"black and white arches confused");
            sight(d.door+d.out*4.4f,-d.out,3.2f,1.04f);
        }
        if(d.id!=44||d.style!=Style::Blue)continue;
        ++drives;
        check(fabsf(d.half-3.2f)<.001f,"Blue Parking width");
        sight(d.at(0,1),-d.out,d.depth-1.5f,1.04f);
        sight(d.at(blueSide,1),-d.out,23.f,2.9f);
        for(float dx:{-2.9f,0.f,2.9f})walk(d.at(blueSide+dx,1),d.at(blueSide+dx,25));
        for(float t:{1.19f,2.23f,3.44f})walk(d.at(blueSide-4.81f,t),d.at(blueSide+4.81f,t));
    }
    std::cout<<"White arch width "<<2*arch.half<<" masks "<<masks<<"/16 samples "<<walked
             <<" errors "<<errors<<'\n';
    check(drives==2&&!masks,"Bandal or Highvill/Blue vehicle visibility");
#endif
    check(!errors&&inside==117,"plaza threshold, drive or corner walk");
}
// Preserve the original leaf decisions at both mall corners. Check the
// emitted glass itself (including the sloping entrance beside the ramp).
// A supplies the complete traffic geometry. Test just the added vertices
// in its road frames and verify the existing sign / approach tests too.
void terraceFittingsCheck(){
#if __has_include("../../src/mobility/mallnorth.hpp")
    if(!world.localBuildings)return;
    mobility::mallnorth::Entry a(world);
    mobility::mallramp::Mouth b(world);
    for(int id:{69,95}){
        auto mesh=std::make_unique<World>();
        // These helpers use local ground heights. Take the terrain only,
        // so a new collision or light cannot be hidden by existing ones.
        mesh->terrain=world.terrain;
        mesh->localBuildings=true;
        if(id==95)places::gardenEquipment(*mesh,a,world.ground(a.at(17.8f))+6.85f);
        else places::exhaustEquipment(*mesh,b,mobility::mallramp::roof(world,b));
        int errors=0,markers=0,triangles=0;
        for(auto& [key,batch]:mesh->batches){
            auto real=world.batches.find(key);
            if(real==world.batches.end()){++errors;continue;}
            if(batch.detail<1||batch.detail>2)++errors;
            triangles+=int(batch.idx.size()/3);
            for(size_t i=0;i<batch.vert.size();++i){
                auto& v=batch.vert[i];
                V at=v.p.flat();
                if(id==69){
                    float x=b.into(at),z=b.west(at);
                    if(z<6.43f||z>7.30f||x<20.14f||x>24.70f)++errors;
                    if(x<20.37f&&world.clear(at,.11f))++errors;
                }else{
                    float x=a.along(at),z=a.across(at);
                    bool corner=x>17.46f&&x<18.16f&&z>-8.39f&&z< -7.38f;
                    bool onPier=false;
                    for(float t:{21.12f,23.78f})
                        if((at-a.at(t)).len()<.52f)onPier=true;
                    if(!corner&&!onPier)++errors;
                }
                if(i%61==0||i+1==batch.vert.size()){
                    auto& vs=real->second.vert;
                    ++markers;
                    if(!std::any_of(vs.begin(),vs.end(),[&](const Vertex& found){
                        return v.color==found.color&&(v.p-found.p).len()<.002f;
                    }))++errors;
                }
            }
        }
        std::cout<<"Mall fittings "<<id<<" samples "<<markers<<" triangles "<<triangles<<" errors "<<errors<<'\n';
        check(!errors&&markers>4&&triangles<900&&mesh->barriers.empty()&&mesh->lights.empty(),
              "mall fitting envelope or missing detail");
    }
#endif
}

void terraceWalkCheck(){
    if(!world.localBuildings)return;
    int steps=0,errors=0;
    vector<V> stops;
    auto walk=[&](V from,V to){
        int n=max(1,int(ceilf((to-from).len()/.04f)));
        V last=from;
        for(int i=0;i<=2*n;++i){
            V p=from+(to-from)*(float(n-abs(n-i))/n);
            if(!world.validSpawn(p)||!world.clear(p,.30f)||
               (world.step(last,p-last)-p).len()>.003f)++errors;
            ++steps;last=p;
        }
    };
    for(int k:{16,17,7}){
        const auto& f=world.find(k==7?69:95);
        if(f.pts.size()<=size_t(k+1)||f.name!=(k==7?"98":"96")){
            check(false,"mall feature / address mismatch");continue;
        }
        V a=f.pts[k],d=f.pts[k+1]-a,u=d.unit(),v=-u.left();
        int leaves=0,outside=0,start=steps;
        float delta=0;
        for(const auto& [key,b]:world.batches)for(size_t i=0;i+3<b.vert.size();++i){
            const auto &l=b.vert[i],&r=b.vert[i+1];
            if((l.color>>24)!=Shop||l.color!=r.color||l.uv.z||r.uv.z||
               l.uv.x<=.001f||r.uv.x>=.999f||l.uv.x>=r.uv.x)continue;
            V p=(l.p.flat()+r.p.flat())*.5f,edge=r.p.flat()-l.p.flat();
            float station=dot(p-a,u);
            if(station<(k==16?30.f:0.f)||station>d.len()||fabsf(dot(p-a,v))>.3f||
               dot(edge.unit(),u)<.9999f)continue;
            ++leaves;
            check(fabsf(edge.len()-1.91f)<.002f&&fabsf(dot(p-a,v)-places::leafOffset)<.002f,
                  "mall doorway width or alignment");
            delta=max(delta,fabsf(l.p.y-world.ground(p)-.036f));
            check(clearView({p,v,edge.len(),1.56f,-1},l.p.y+1.51f),"mall doorway screened");
            // The fourth north leaf lies beyond the original playable disc.
            if(p.len()>500.f){
                ++outside;
                check(k==17&&station>22.f,"unexpected out-of-range door");
                continue;
            }
            for(float off:{-.32f,0.f,.32f})walk(p+u*off+v*.56f,p+u*off+v*1.56f);
            if(k==16||(k==17&&station<5.f)||(k==7&&station<13.f))
                stops.push_back(p+v*.65f);
        }
        std::cout<<"Terrace "<<f.id<<" edge "<<k<<" leaves "<<leaves<<" outside "<<outside
                 <<" max sill error "<<delta<<" samples "<<steps-start<<" errors "<<errors<<'\n';
        check(leaves==(k==16?2:k==17?4:8)&&outside==(k==17?1:0)&&delta<.002f,
              "mall threshold datum or count");
    }
#if __has_include("../../src/mobility/mallnorth.hpp")
    mobility::mallnorth::Entry a(world);
    mobility::mallramp::Mouth b(world);
    int start=steps,masks=0;
    // Follow the paved turn around the existing bed, then the east return.
    walk(a.at(8.51f,-13.84f),a.at(22.65f,-13.84f));
    walk(a.at(22.65f,-13.84f),a.at(22.65f,-10.37f));
    walk(a.at(22.65f,-10.37f),a.at(37.55f,-10.37f));
    // B: ground traversability is distinct from actual paving coverage.
    walk(b.at(10,-8.25f),b.at(46,-8.25f));
    walk(b.at(46,-8.25f),b.at(46,-18.84f));
    walk(b.at(10,-18.84f),b.at(46,-18.84f));
    // Tie the routes to the generated glass, not estimated door centres.
    check(stops.size()==5,"mall corner door links");
    for(V p:stops){
        V foot=p;
        float distance=100.f;
        auto link=[&](V x,V y){
            V nearPoint=nearest(p,x,y);
            if((nearPoint-p).len()<distance){foot=nearPoint;distance=(foot-p).len();}
        };
        link(a.at(22.65f,-13.84f),a.at(22.65f,-10.37f));
        link(a.at(22.65f,-10.37f),a.at(37.55f,-10.37f));
        link(b.at(46,-8.25f),b.at(46,-18.84f));
        check(distance<3.5f,"mall corner route no longer meets the doors");
        walk(foot,p);
    }
    for(float z:{-3.24f,2.17f,4.96f})for(float h:{1.25f,2.23f}){
        V p=a.at(11,z),q=b.at(13,z);
        if(!clearView({p,a.road.u,1.92f/.54f,13.2f,-1},world.ground(p)+h))++masks;
        if(!clearView({q,b.north,1.92f/.54f,11.9f,-1},world.ground(q)+h))++masks;
    }
    std::cout<<"Terrace links "<<steps-start<<" masks "<<masks<<"/12 errors "<<errors<<'\n';
    check(!masks,"mall ramp view obstructed");
#endif
    check(!errors,"mall corner walk");
}

// Both street-side garage fronts are outside the playable disc. Exercise
// the actual square-side meshes without moving the player past the limit.
// The return behind the plaza is partly outside the play circle.
// Check the complete mesh envelope, but walk only the legal samples.
void squareFittingsCheck(){
    if(!world.localBuildings)return;
    const auto& c=world.find(142);
    const auto& p=world.find(151);
    V west=p.pts[3],north=(p.pts[0]-west).unit(),right=-north.left();
    V east=c.pts[4],south=(east-c.pts[3]).unit();
    float leftEdge=0,rightEdge=10;
    int errors=0,ribs=0,slats=0,walked=0,cases=0;
    V timber=c.pts[5],axis=(c.pts[0]-timber).unit();
    float door=-1;
    for(auto& [k,b]:world.batches)for(size_t i=0;i<b.vert.size();++i){
        const auto& a=b.vert[i];
        V pos=a.p.flat(),rel=pos-west;
        if((a.color>>24)==Shop&&a.uv.x>0&&i+1<b.vert.size()){
            const auto& r=b.vert[i+1];
            V e=r.p.flat()-pos;
            if(a.color==r.color&&r.uv.x>a.uv.x&&r.uv.x<1&&fabsf(e.len()-1.91f)<.002f&&
               dot(e.unit(),axis)>.9999f&&(nearest(pos,timber,timber+axis*7.5f)-pos).len()<.24f)
                door=dot(pos+e*.5f-timber,axis);
        }
        float t=dot(rel,north),x=dot(rel,right);
        if(t<.18f||t>4.13f||x<0||x>4.f)continue;
        if(a.color==Paint(0x7e8a8d,Steel).code()&&b.detail==2)++ribs;
        if(a.color==Paint(0x292b2b,Steel).code()&&b.detail==2)++slats;
        if(a.color==Paint(0xc7c5b8,Steel).code()&&b.detail==1)++cases;
        float y=a.p.y-world.ground(pos);
        if(y<.05f||y>2.31f)continue;
        if(x<1.9f)leftEdge=max(leftEdge,x);
        else rightEdge=min(rightEdge,x);
    }
    int boards=0;
    for(auto& [k,b]:world.batches)for(auto& v:b.vert){
        if(v.color!=Paint(0x69412c,Wood).code()&&v.color!=Paint(0x866048,Wood).code())continue;
        V d=v.p.flat()-timber;
        float x=dot(d,axis);
        if(x<0||x>7.59f||fabsf(dot(d,axis.left()))>.45f)continue;
        ++boards;
        if(fabsf(x-door)<.955f)++errors;
    }
    for(V fixture:{west+north*.57f+right*.385f,east-south*.94f-south.left()*.385f,
                   east-south*1.96f-south.left()*.385f,east-south*3.47f-south.left()*.382f})
        if(world.clear(fixture,.03f))++errors;
    for(int col=0;col<5;++col){
        V previous{};
        bool first=true;
        for(int j=0;j<=240;++j){
            float z=-.42f+.04f*(120-abs(j-120));
            V q=west+north*z+right*(.95f+col*.459f);
            if(!world.clear(q,.30f))++errors;
            if(q.len()>radius-.05f){first=true;continue;}
            if(!world.validSpawn(q)||(!first&&(world.step(previous,q-previous)-q).len()>.003f))++errors;
            previous=q;first=false;++walked;
        }
    }
    std::cout<<"Square fittings limits "<<leftEdge<<" "<<rightEdge<<" span "<<rightEdge-leftEdge
             <<" ribs "<<ribs<<" slats "<<slats<<" cases "<<cases<<" timber "<<boards
             <<" door "<<door<<" walk "<<walked<<" errors "<<errors<<'\n';
    check(ribs>=1400&&slats>=64&&cases>=24&&boards>50&&door>0,"missing square fittings");
    check(!errors&&walked>=180&&rightEdge-leftEdge>=2.38f,"square passage / timber clearance");
}

void squareEdgeCheck(){
    if(!world.localBuildings)return;
    int errors=0;
    for(int id:{142,151}){
        const auto& f=world.find(id);
        bool central=id==142;
        if(f.pts.size()!=(central?6u:4u)||f.name!=(central?"88-3":"88-2")){
            check(false,"square edge feature mismatch");continue;
        }
        int steps=0,leaves=0,reached=0,sideGlass=0;
        auto walk=[&](V from,V to){
            int n=max(1,int(ceilf((to-from).len()/.04f)));
            V last=from;
            for(int i=0;i<=2*n;++i){
                V p=from+(to-from)*(float(n-abs(n-i))/n);
                if(p.len()>radius||!world.validSpawn(p)||!world.clear(p,.30f)||
                   (world.step(last,p-last)-p).len()>.003f)++errors;
                last=p;++steps;
            }
        };
        for(int k:{3,central?4:2,5}){
            if(k==5&&!central)continue;
            V a=f.pts[k],d=f.pts[(k+1)%f.pts.size()]-a,u=d.unit(),v=-u.left();
            float span=k==3&&!central?d.len()/4:k==5?d.len()*.5f:d.len();
            int count=0;
            for(const auto& [key,b]:world.batches)for(size_t i=0;i+3<b.vert.size();++i){
                const auto &l=b.vert[i],&r=b.vert[i+1];
                if((l.color>>24)!=Shop||l.color!=r.color||l.uv.z||r.uv.z||l.uv.x>=r.uv.x)continue;
                V p=(l.p.flat()+r.p.flat())*.5f,edge=r.p.flat()-l.p.flat();
                float station=dot(p-a,u);
                if(station<0||station>span||fabsf(dot(p-a,v))>.3f||dot(edge.unit(),u)<.9999f)continue;
                if(k==3){++sideGlass;continue;}
                if(l.uv.x<=.001f||r.uv.x>=.999f)continue;
                ++leaves;++count;
                float sill=!central&&station<span/3?.134f:k==5&&station<span*.5f?.17f:.036f;
                check(fabsf(l.p.y-world.ground(p)-sill)<.002f&&fabsf(edge.len()-1.91f)<.002f,
                      "square leaf elevation or width");
                check(clearView({p,v,edge.len(),1.56f,-1},l.p.y+1.50f),"square shop view blocked");
                if(p.len()>radius)continue;
                ++reached;
                for(float off:{-.32f,0.f,.32f})walk(p+u*off+v*.56f,p+u*off+v*1.56f);
            }
            check(count==(k==3?0:k==5?2:3),"wrong count of square openings");
            if(k==3)continue;
            if(k==5){
                for(float offset:{1.f,1.45f,1.90f})walk(a+v*offset,a+v*offset+u*10.25f);
            }else{
                // Phil's three leaf centres lie outside the circle. Only
                // the walking strip looking at them can be exercised.
                for(float dist:{.95f,1.45f,1.95f}){
                    V shift=v*(dist+(central?0.f:11.5f));
                    walk(a+shift,a+d+shift);
                }
            }
        }
        std::cout<<"Square edge "<<id<<" leaves "<<leaves<<" walkable "<<reached
                 <<" side panes "<<sideGlass<<" samples "<<steps<<" cumulative errors "<<errors<<'\n';
        check(!sideGlass&&reached==(central?4:0),"false side shop or play boundary changed");
    }
    check(!errors,"square walk or radius failure");
}

// These two doors open onto the street. The side modules underneath
// the hotel sign must never read as extra shopfronts inside the lane.
void hotelJCheck(){
    if(!world.localBuildings)return;
    for(bool left:{true,false}){
        const auto& f=world.find(left?71:78);
        V corner=f.pts[4],front=left?corner-f.pts[3]:f.pts[0]-corner;
        V u=front.unit(),v=-u.left(),side=f.pts[left?5:3]-corner,axis=side.unit();
        float reach=left?side.len():side.len()/3;
        int leaves=0,glass=0,blocked=0,samples=0,stripes=0;
        for(const auto& [key,b]:world.batches)for(size_t i=0;i+3<b.vert.size();i++){
            const auto& l=b.vert[i];const auto& r=b.vert[i+1];
            V delta=l.p.flat()-corner;
            if(l.color==Paint(0xd79a35,Steel).code()&&fabsf(dot(delta,axis.left()))<.21f&&
               dot(delta,axis)>0&&dot(delta,axis)<3.5f)++stripes;
            if((l.color>>24)!=Shop||l.color!=r.color||l.uv.z||r.uv.z||l.uv.x>=r.uv.x)continue;
            V mid=(l.p.flat()+r.p.flat())*.5f,w=r.p.flat()-l.p.flat();
            float t=dot(mid-corner,axis);
            if(fabsf(dot(w.unit(),axis))>.999f&&fabsf(dot(mid-corner,axis.left()))<.42f&&
               t>0&&t<reach)++glass;
            float x=dot(mid-corner,u)*(left?-1.f:1.f);
            if(dot(w.unit(),u)<.999f||x<0||x>front.len()*.5f||fabsf(dot(mid-corner,v))>.42f||
               l.uv.x<=.001f||r.uv.x>=.999f)continue;
            ++leaves;
            check(fabsf(x-(left?3.80f:5.89f))<.025f&&fabsf(w.len()-(left?2.32f:1.91f))<.005f,
                  "Hotel J adjacent shop leaf moved");
            check(clearView({mid,v,w.len(),1.56f,-1},world.ground(mid)+1.52f),"Hotel J leaf masked");
            for(float off:{-.36f,0.f,.36f}){
                V begin=mid+u*off+v*.56f,prev=begin;
                for(int k=1;k<=100;k++){
                    V q=begin+v*(.08f*(50-abs(k-50)));
                    if(!world.validSpawn(q)||(world.step(prev,q-prev)-q).len()>.003f)++blocked;
                    ++samples;prev=q;
                }
            }
        }
        std::cout<<"Hotel J "<<f.id<<" leaves "<<leaves<<" side glass "<<glass<<" warning "<<stripes
                 <<" blocked "<<blocked<<"/"<<samples<<'\n';
        check(!glass&&leaves==1&&!blocked&&samples==300&&stripes==20,"Hotel J returns or access");
    }
}

// Look down the open-air corner, then along each shop return. The
// unchanged boundary at the street must still stop a simulated vehicle.
// Inspect the added triangles independently of paving and then verify
// that the real building pass emits them on the correct side and LOD.
void equipmentCheck(){
    using namespace places;
    if(!world.localBuildings)return;
    const auto& park=world.find(94);
    auto shell=parkShell(park,parkCorner(world,park));
    int totals[3]={};
    for(int id:{94,103,108}){
        const auto& f=world.find(id);
        V start,axis;
        float len=0;
        auto sample=std::make_unique<World>();
        if(id==94){
            start=shell[3];
            V run=shell[4]-start;
            axis=run.unit();len=run.len();
            V u=(shell[3]-shell[2]).unit();
            float sill=world.ground(shell[2]+u*(parkCorner(world,park).centre-2.008f))+.943f;
            parkEquipment(*sample,start,axis,len,world.ground(start),sill);
        }else{
            int k=id==103?1:3;
            V d=f.pts[(k+1)%4]-f.pts[k];
            axis=d.unit();len=d.len()/(id==103?4:5);
            start=id==103?f.pts[2]-axis*len:f.pts[3];
            V mid=start+axis*(len*.5f);
            float y=world.ground(mid)+.036f;
            if(id==103)cityEquipment(*sample,mid,axis,len,y,cityDeckLevel(world,mid,axis,len));
            else leadersConduit(*sample,mid,axis,len,y);
        }
        float bound=0;
        int fans=0,errors=0,markers=0;
        for(auto& [key,b]:sample->batches){
            if(b.detail<0||b.detail>2||b.idx.size()%3){++errors;continue;}
            totals[b.detail]+=int(b.idx.size()/3);
            auto real=world.batches.find(key);
            if(real==world.batches.end()){++errors;continue;}
            for(size_t i=0;i<b.idx.size();i+=3){
                auto a=b.idx[i],c=b.idx[i+1],d=b.idx[i+2];
                if(max(a,max(c,d))>=b.vert.size()){++errors;continue;}
                P p=b.vert[a].p;
                if(!(cross(b.vert[c].p-p,b.vert[d].p-p).len()>1.e-7f))++errors;
            }
            for(size_t i=0;i<b.vert.size();++i){
                auto& v=b.vert[i];
                V delta=v.p.flat()-start;
                float x=dot(delta,axis),out=dot(delta,-axis.left());
                if(!(fabsf(v.n.len()-1)<.002f&&x>=-.001f&&x<=len+.001f))++errors;
                if(id==94||v.p.y<world.ground(start)+3.10f)bound=max(bound,out);
                if(id==103&&out>.202f&&(out>.65f||v.p.y-world.ground(v.p.flat())<3.10f))++errors;
                if(v.color==Paint(0x565954,Steel).code()||v.color==Paint(0x272c2d,Steel).code()){
                    ++fans;
                    if(b.detail!=1)++errors;
                }
                if(i%127==0||i==b.vert.size()-1){
                    ++markers;
                    auto& vertices=real->second.vert;
                    if(!std::any_of(vertices.begin(),vertices.end(),[&](const Vertex& a){
                        return a.color==v.color&&(a.p-v.p).len()<.002f;
                    }))++errors;
                }
            }
        }
        std::cout<<"Fittings "<<id<<" projection "<<bound<<" markers "<<markers<<" errors "<<errors<<'\n';
        check(!errors&&markers&&sample->lights.empty()&&sample->barriers.empty(),"service mesh / placement");
        check(fans==(id==94?7*21:0),"Park View fan backing");
        check(bound>0&&bound<=(id==94?.725f:id==103?.202f:.186f),"equipment outside wall clearance");
    }
    check(totals[0]<=12&&totals[1]<2000&&totals[2]<3000,"service LOD budget");
}

void rampCheck(){
    if(!world.localBuildings)return;
    using namespace places;
    const auto& park=world.find(94);
    V a=park.pts[2],d=park.pts[3]-a,u=d.unit(),out=-u.left();
    auto row=apronRow(world,park,u,d.len());
    V p=a+u*row.centre;
    check(row.id==94&&fabsf(row.centre/d.len()-.866f)<.0001f&&
          fabsf(row.half-1.75f)<.001f&&!mouth(world,park,u,d.len()).width&&
          !world.clear(p,.08f),"Park View closed boundary or apron");
    float h=world.ground(p);
    for(float y:{.55f,1.55f,6.4f})
        check(clearView({p+out*.52f,-out,6.4f,7.33f,-1},h+y),"Park View ramp frontage covered");
    check(!clearView({p+out*.52f,-out,1.4f,9.f,-1},h+1.5f),"Park View rear missing");
    int intrusions=0,blocked=0,samples=0;
    for(auto& b:world.barriers){
        V delta=nearest(p,b.a,b.b)-p;
        if(fabsf(dot(delta,out))<.6f&&fabsf(dot(delta,u))<row.half+b.r&&fabsf(b.r-.065f)>.001f)
            ++intrusions;
    }
    for(int id:{94,103,108}){
        const auto& f=world.find(id);
        const V start=f.pts[2],front=f.pts[3]-start,dir=front.unit(),v=-dir.left();
        const bool west=id==103;
        const V corner=west?start:f.pts[3],side=f.pts[west?1:0]-corner,axis=side.unit();
        const float reach=side.len()*(west?.5f:id==108?.4f:.25f);
        int panes=0,leaves=0,order=0;
        for(auto& b:world.barriers){
            if(fabsf(b.r-.093f)>.001f&&fabsf(b.r-.16f)>.001f)continue;
            V delta=nearest(corner+axis*(reach*.5f),b.a,b.b)-corner;
            if(dot(delta,axis)>.08f&&dot(delta,axis)<reach-.08f&&fabsf(dot(delta,axis.left()))<.45f)
                ++intrusions;
        }
        for(auto& [key,batch]:world.batches)for(size_t j=0;j+3<batch.vert.size();++j){
            auto& l=batch.vert[j];auto& r=batch.vert[j+1];
            int kind=l.color>>24;
            if((kind!=Shop&&kind!=Sign)||l.color!=r.color||l.uv.x>=r.uv.x)continue;
            V mid=(l.p.flat()+r.p.flat())*.5f,w=r.p.flat()-l.p.flat();
            if(w.len()<.06f)continue;
            V delta=mid-corner;
            if(fabsf(dot(delta,axis.left()))<.62f&&dot(delta,axis)>.10f&&dot(delta,axis)<reach-.10f&&
               fabsf(dot(w.unit(),axis))>.999f&&l.p.y<world.ground(mid)+4.55f)++panes;
            if(kind!=Shop||l.uv.z||r.uv.z||dot(w.unit(),dir)<.999f||fabsf(dot(mid-start,v))>.52f)continue;
            float x=dot(mid-start,dir);
            if(x<0||x>front.len())continue;
            if(id==94&&fabsf(x-row.centre)<row.half+w.len()*.5f)++panes;
            if(l.uv.x<=.001f||r.uv.x>=.999f)continue;
            auto at=[&](float centre,float width){return fabsf(x-centre)<.035f&&fabsf(w.len()-width)<.01f;};
            if(id==94){
                if(at(6.32f,1.91f))order|=1;
                if(at(10.405f,1.03f))order|=2;
                if(at(12.39f,1.12f))order|=4;
            }else if(id==103){
                if(at(6.16f,1.91f))order|=1;
                if(at(15.07f,2.32f))order|=2;
            }else{
                if(x<front.len()-4.f)continue; // Other leaves checked by plazaPairCheck.
                if(at(front.len()-2.07f,1.91f))order|=1;
            }
            ++leaves;
            for(float off:{-.27f,0.f,.27f}){
                V begin=mid+dir*off+v*.56f,prev=begin;
                for(int k=1;k<=60;k++){
                    V q=begin+v*(.08f*(30-abs(k-30)));
                    if(!world.validSpawn(q)||(world.step(prev,q-prev)-q).len()>.003f)++blocked;
                    prev=q;++samples;
                }
            }
        }
        std::cout<<"Ramp "<<id<<" side panes "<<panes<<" leaves "<<leaves<<" order "<<order<<'\n';
        check(!panes&&leaves==(id==94?3:west?2:1)&&order==((1<<leaves)-1),"ramp shop/door separation");
    }
    std::cout<<"Ramp obstructions "<<intrusions<<" blocked "<<blocked<<"/"<<samples<<'\n';
    check(!intrusions&&!blocked&&samples==1080,"ramp column, glazing or door return");
#if __has_include("../../src/mobility/northshops.hpp")
    namespace ns=mobility::northshops;
    ns::Lane lane(world);
    int seen=0;
    for(auto c:lane.cuts)if(c.id==94||c.id==103){
        ++seen;
        bool ramp=c.id==94;
        auto at=[&](float x,float depth){return lane.kerb(c.s+x,c.side,depth);};
        V end=ramp?p:(world.find(108).pts[3]+world.find(103).pts[2])*.5f+lane.base.u.left()*2.52f;
        float rise=world.ground(end)-world.ground(at(0,0));
        check(c.side>0&&(at(0,c.depth)-end).len()<.01f&&fabsf(c.half*2-(ramp?4.13f:3.69f))<.001f&&
              fabsf(c.depth-(ramp?5.602f:8.518f))<.02f&&fabsf(rise-(ramp?.066f:-.051f))<.01f&&
              ns::lip(lane,at(0,0))<.01f,"ramp width, grade or end mismatch");
        // June 2026: Parkview has a pale stone threshold, while the
        // City Plus grate sits back towards the gate. Reject either
        // old, duplicated black grate across the public footway.
        float off=ramp?0.f:.25f,edge=ramp?3.098f:c.depth-1.409f;
        float oldOff=ramp?.36f:.25f,oldEdge=(ramp?c.depth-2.36f:2.99f)-.119f;
        V left=at(-c.half+off,edge),right=at(c.half-off,edge);
        V oldL=at(-c.half+oldOff,oldEdge),oldR=at(c.half-oldOff,oldEdge);
        int bands=0,obsolete=0,stripes=0,lids=0;
        float lidX=ramp?c.half+.56f:-c.half-.49f;
        for(auto& [key,batch]:world.batches)for(size_t i=0;i+1<batch.vert.size();++i){
            auto& x=batch.vert[i];
            V l=x.p.flat(),r=batch.vert[i+1].p.flat();
            bool black=x.color==Paint(0x252629,Metal).code();
            if(black&&(l-oldL).len()<.005f&&(r-oldR).len()<.005f)++obsolete;
            if((ramp?x.color==Paint(0xd6d2c9,Granite).code():black)&&
               (l-left).len()<.005f&&(r-right).len()<.005f)++bands;
            if(x.color==Paint(0x554c45,Cover).code()&&(l-at(lidX-.253f,.857f)).len()<.005f&&
               (r-at(lidX+.253f,.857f)).len()<.005f)++lids;
            if(!ramp||(!black&&x.color!=Paint(0xe2ae3d,Metal).code())||fabsf((r-l).len()-.27f)>.003f)continue;
            for(float side:{-1.f,1.f})for(int j=1;j<=8;j++){
                float t=c.depth-.16f-j*.252f,b=side*(c.half-.19f);
                if(black==(j%2!=0)&&(l-at(b-.135f,t)).len()<.005f&&(r-at(b+.135f,t)).len()<.005f)
                    ++stripes;
            }
        }
        float spare=99.f;
        // Stop before the retained wall or the actual arm. Include every
        // obstacle, including the mirror, in the clear radius measurement.
        for(float t=0;t<=c.depth-(ramp?1.14f:1.55f);t+=.05f){
            V q=at(0,t);
            for(auto& b:world.barriers)spare=min(spare,(nearest(q,b.a,b.b)-q).len()-b.r-1.03f);
            check(world.clear(q,1.03f),"ramp external approach");
        }
        std::cout<<"Ramp "<<c.id<<" paving "<<2*c.half<<" depth "<<c.depth<<" rise "<<rise
                 <<" threshold "<<bands<<" old grate "<<obsolete<<" lid "<<lids
                 <<" strips "<<stripes<<" axis spare "<<spare<<'\n';
        check(bands==1&&!obsolete&&lids==1&&stripes==(ramp?16:0)&&spare>0,
              "ramp threshold, grate, cover, kerb strips or axis");
    }
    check(seen==2,"ramp apron missing");
#endif
}

// Independent of A's driveway registry. Verify the mesh and colliders
// on the real frontage, including the door that must stay under the shade.
// Build a second copy without the rest of the street. Bound all vertices
// against the relevant wall, then sample the actual world batches.
template<class Build,class Accept>
void fittingEnvelope(const char* name,int limit,Build build,Accept accept){
    auto mesh=std::make_unique<World>();
    mesh->terrain=world.terrain;
    mesh->localBuildings=true;
    build(*mesh);
    int errors=0,markers=0,triangles=0;
    for(const auto& [key,b]:mesh->batches){
        if(b.vert.empty())continue;
        auto real=world.batches.find(key);
        if(real==world.batches.end()){++errors;continue;}
        if(b.detail<1||b.detail>2)++errors;
        triangles+=int(b.idx.size()/3);
        for(size_t j=0;j<b.idx.size();j+=3){
            auto i=b.idx[j],k=b.idx[j+1],m=b.idx[j+2];
            if(max(i,max(k,m))>=b.vert.size()){++errors;continue;}
            P p=b.vert[i].p;
            if(!(cross(b.vert[k].p-p,b.vert[m].p-p).len()>1.e-7f))++errors;
        }
        for(size_t j=0;j<b.vert.size();++j){
            const auto& v=b.vert[j];
            if(!(fabsf(v.n.len()-1)<.002f&&accept(v.p)))++errors;
            if(j%53==0||j+1==b.vert.size()){
                ++markers;
                const auto& vs=real->second.vert;
                if(!std::any_of(vs.begin(),vs.end(),[&](const Vertex& a){
                    return a.color==v.color&&(a.p-v.p).len()<.002f;
                }))++errors;
            }
        }
    }
    std::cout<<"Fittings "<<name<<" markers "<<markers<<" triangles "<<triangles<<" errors "<<errors<<'\n';
    check(!errors&&markers>=2&&triangles>0&&triangles<=limit&&mesh->barriers.empty()&&mesh->lights.empty(),
          "invalid or missing fittings in street mesh");
}

void northFittingsCheck(){
    using namespace places;
    if(!world.localBuildings)return;
    int samples=0,blocked=0;
    for(int id:{85,93}){
        const auto& f=world.find(id);
        V a=f.pts[0],edge=f.pts[1]-a,u=edge.unit(),v=-u.left();
        float span=edge.len();
        const auto row=apronRow(world,f,u,span);
        check(row.id==id,"north fittings frontage");
        if(id==93){
            float start=row.edge(1,span),bay=row.edge(2,span)-start;
            V origin=a+u*start;
            auto leaf=EinsteinGlass::layout(bay);
            V sill=origin+u*(bay*.5f+leaf.centre)+v*(EinsteinGlass::offset+leafOffset);
            float y=world.ground(sill)+.045f;
            fittingEnvelope("93 frame",360,[&](World& m){
                towerFittings(m,origin,u,y);
            },[&](P pt){
                V d=pt.flat()-origin;
                float x=dot(d,u),z=dot(d,v),h=pt.y-y;
                // Protect the full clear part of the folded door and
                // separate the cabinet below the blue address tablet.
                return x>.52f&&x<4.4f&&z<.82f&&
                    (h>2.45f||fabsf(x-2.64f)>.534f)&&
                    (x<3.65f||h<1.35f);
            });
            continue;
        }
        V end=a+u*row.edge(2,span),west=a+edge;
        fittingEnvelope("85 return",350,[&](World& m){
            lohasReturn(m,west,u);
        },[&](P pt){
            V d=pt.flat()-west;
            return dot(d,u)>-.75f&&dot(d,u)<-.12f&&dot(d,v)<.51f;
        });
        fittingEnvelope("85 unit",308,[&](World& m){
            lohasPlant(m,end,u);
        },[&](P pt){
            V d=pt.flat()-end;
            float x=dot(d,u),z=dot(d,v);
            return x<-.21f&&x> -3.33f&&z<(x< -1.44f?.26f:.512f);
        });

        float l=row.edge(3,span),r=row.edge(4,span);
        V q=a+u*((l+r)*.5f),mid=q+u*.08f;
        float y=world.ground(q)+.036f;
        fittingEnvelope("85 shade",710,[&](World& m){
            lohasTrim(m,mid,u,y,(r-l)*.5f-.19f);
        },[&](P pt){
            V d=pt.flat()-mid;
            float x=dot(d,u),z=dot(d,v),h=pt.y-y;
            if(fabsf(x)>3.09f||z>1.32f)return false;
            if(h>2.52f)return h<3.23f||h>4.278f||fabsf(x)>2.35f;
            float fromGarage=dot(pt.flat()-a,u)-row.centre;
            return z<.33f&&(fromGarage< -5.68f||fromGarage> -3.42f);
        });

        // Three parallel traces in front of the right-hand window of
        // the timber shop and across the entrance beside it.
        for(float offset:{.92f,1.27f,1.62f}){
            V p=end+v*offset-u*1.82f,prev=p;
            for(int i=1;i<=180;++i){
                V next=p+u*((90-abs(90-i))*.08f);
                ++samples;
                if(!world.validSpawn(next)||(world.step(prev,next-prev)-next).len()>.003f)++blocked;
                prev=next;
            }
        }
    }
    std::cout<<"Fittings 85 lobby blocked "<<blocked<<'/'<<samples<<'\n';
    check(!blocked&&samples==540,"Lohas unit and lobby path");
}

#if __has_include("../../src/mobility/jiseong.hpp")
void stationFurnitureCheck(){
    if(!world.localBuildings)return;
    using namespace places;
    const station::Street road(world);
    float margin=100,lane=100;
    float east=100;
    fittingEnvelope("86 verge",4400,[&](World& m){station::fittings(m,road);},[&](P p){
        float s=road.along(p.flat());
        V n=road.at(s,1)-road.at(s);
        float d=dot(n,p.flat()-road.edge(s))/dot(n,n);
        if(s>=48.9f&&s<=50.4f){
            lane=min(lane,s-48.53f);
            east=min(east,(p.flat()-road.edge(51.33f,d)).len()-.29f);
            return d>4.f&&d<18.6f;
        }
        margin=min(margin,1.48f-d-.29f);
        return s>=21.65f&&s<=27.43f&&d>.035f&&d<1.19f;
    });
    int blocked=0,steps=0;
    auto walk=[&](auto point,int count){
        V p=point(0);
        for(int i=1;i<=2*count;++i){
            V q=point(count-abs(count-i));
            blocked+=!world.clear(q,.29f)||!world.validSpawn(q)||(world.step(p,q-p)-q).len()>.003f;
            ++steps;p=q;
        }
    };
    for(int k=0;k<=14;++k)walk([&](int i){return road.edge(20+.05f*i,1.48f+.09f*k);},180);
    for(float s:{25.1f,26.1f,27.1f})walk([&](int i){return road.edge(s,2.1f+.066f*i);},100);
    walk([&](int i){return road.edge(51.33f,2.1f+.05f*i);},320);
    int supports=0;
    for(V q:{road.edge(23.26f,.72f),road.edge(24.57f,.542f),road.edge(25.54f,.532f),
             road.edge(26.62f,.62f),road.edge(49.59f,10.f)}){
        int found=0;
        for(auto& b:world.barriers)found+=(nearest(q,b.a,b.b)-q).len()<b.r;
        supports+=found==1;
    }
    V start=road.edge(station::divide,station::first),end=road.edge(station::divide,station::last+.62f);
    int spine=0,clips=0,leaves=0,board=0,panes=0;
    for(const auto& line:world.barriers)
        spine+=(line.a-start).len()<.001f&&(line.b-end).len()<.001f&&fabsf(line.r-.155f)<.001f;
    for(const auto& [key,b]:world.batches)for(const auto& t:b.vert){
        if((t.p.flat()-start).len()>17.f)continue;
        clips+=t.color==Paint(0xadb09a,Metal).code();
        leaves+=t.color==Paint(0x779654,Twig).code();
        board+=t.color==Paint(0x235491,Panels).code();
        panes+=t.color==Paint(0x293333,Plain).code();
    }
    std::cout<<"Station east spine "<<spine<<" walk gap "<<east<<" clips "<<clips
             <<" foliage "<<leaves<<" blue "<<board<<" fixed "<<panes<<'\n';
    check(spine==1&&east>.64f&&clips==64&&leaves==224&&board==4&&panes>=8,
          "86 fence, east walk or 79 side finish changed");
    std::cout<<"Station verge "<<steps<<" blocked "<<blocked<<" supports "<<supports
             <<" spare "<<margin<<" apron "<<lane<<" curb "<<road.width(23.26f)<<'\n';
    check(steps==6640&&!blocked&&supports==5&&margin>.04f&&lane>.36f,
          "fire station verge or east divider clearance");
}
#endif

#if __has_include("../../src/mobility/jiseong.hpp")
void stationWestCheck(){
    if(!world.localBuildings)return;
    using namespace places;
    const station::Street road(world);
    if(!station::hasLanding(road))return;
    const auto& line=world.find(1592);
    auto at=[&](float z,float d){return station::westPoint(line,road,z,d);};
    int supports=0,steps=0,blocked=0,shrub=0,hardware=0;
    for(auto [z,d,r]:station::westPads){
        V p=at(z,d);
        check(p.len()>1,"missing west kerb");
        for(const auto& b:world.barriers){
            if((b.a-p).len()<.002f&&(b.b-p).len()<.002f){
                check(fabsf(b.r-r)<.001f,"station west pad size");
                ++supports;
            }
        }
    }
    float spare=10,soil=10,curb=10;
    fittingEnvelope("86 west",2700,[&](World& m){station::westDetails(m,road,line);},[&](P p){
        V q=p.flat();
        float s=road.along(q);
        V n=road.at(s,1)-road.at(s);
        float z=dot(q-road.at(s),n)/dot(n,n);
        if(z<18||z>32)return false;
        V axis=(road.at(1,z)-road.at(0,z)).unit();
        float d=dot(q-at(z,0),axis);
        if(d>3){
            ++shrub;
            soil=min(soil,d);
            // Test all leaf cards against the soil edge and both west wall segments.
            const auto& wall=world.find(86).pts;
            for(int i:{3,4})
                if((q-nearest(q,wall[i],wall[i+1])).len()<.16f)return false;
            return d>3.17f&&d<5.12f&&z>22;
        }
        ++hardware;
        curb=min(curb,d);
        return d>.18f&&d<.843f&&z<20;
    });
    for(float d:{1.32f,2.1f,2.6f})for(int sign:{-1,1}){
        float from=sign>0?10.4f:47.9f;
        V p=at(from,d);
        for(int i=1;i<=500;++i){
            V q=at(from+sign*.075f*i,d);
            for(auto [z,inset,r]:station::westPads)
                spare=min(spare,(q-at(z,inset)).len()-r-.42f);
            blocked+=!world.clear(q,.42f)||!world.validSpawn(q)||(world.step(p,q-p)-q).len()>.003f;
            ++steps;p=q;
        }
    }
    std::cout<<"Station west steps "<<steps<<" blocked "<<blocked<<" supports "<<supports
             <<" spare "<<spare<<" soil "<<soil<<" curb "<<curb<<'\n';
    check(hardware&&shrub&&supports==3&&steps==3000&&!blocked&&spare>.025f,"station west walk");
}

void stationCornerCheck(){
    if(!world.localBuildings)return;
    using namespace places;
    const station::Street road(world);
    const bool aligned=fabsf(road.width(14.85f)-8.04f)<.005f;
    check(station::hasLanding(road)==aligned,"station corner road version");
    int count=0;
    for(float s:{11.54f,18.22f,20.57f}){
        V base=road.edge(s,s>20?.72f:.724f);
        for(auto& b:world.barriers)if((base-b.a).len()<.01f&&(b.b-b.a).len()<.01f){
            check(fabsf(b.r-(s>20?.237f:.098f))<.001f,"north landing support size");
            ++count;
        }
    }
    check(count==(aligned?3:0),"signal or bollard duplicated on north landing");
    if(!aligned)return;
    float spare=100;
    int leaf=0,post=0,ends=0;
    fittingEnvelope("86 corner",1800,[&](World& m){station::cornerDetails(m,road);},[&](P p){
        V q=p.flat();
        float s=road.along(q);
        V n=road.at(s,1)-road.at(s);
        float d=dot(n,q-road.edge(s))/dot(n,n);
        if(d>3){
            ++leaf;
            // Clear the old 14.13m paving limit as well as the turn.
            return s>14.4f&&s<16.85f&&d+road.width(s)>14.13f&&d<6.94f;
        }
        if(d<.16f||d>1.184f||s>21.25f)return false;
        if(s>19){
            ++post;
            return s>19.87f;
        }
        ++ends;
        spare=min(spare,fabsf(s-14.85f)-2.67f);
        return s>11.27f&&s<18.45f;
    });
    int steps=0,blocked=0;
    auto path=[&](V a,V b,int intervals){
        V p=a;
        for(int j=1;j<=intervals*2;++j){
            V q=a+(b-a)*(float(intervals-abs(intervals-j))/intervals);
            blocked+=!world.clear(q,.42f)||!world.validSpawn(q)||(world.step(p,q-p)-q).len()>.003f;
            p=q;++steps;
        }
    };
    // All 41 lines, including the outside edges, use the full crossing.
    for(int i=-20;i<=20;++i){
        float s=14.85f+2.67f*i/20;
        path(road.edge(s,-.65f),road.edge(s,2.86f),72);
    }
    for(float d:{1.48f,2.1f,2.74f}){
        path(road.edge(11.1f,d),road.edge(18,d),138);
        path(road.edge(18,d),road.edge(21.56f,d),72);
    }
    std::cout<<"Corner steps "<<steps<<" blocked "<<blocked<<" spare "<<spare
             <<" foliage "<<leaf<<" mast "<<post<<" bollards "<<ends<<'\n';
    check(leaf&&post&&ends&&spare>.48f&&steps==7164&&!blocked,"station corner walk or pads");
}
#endif

struct FixtureAudit {
    int errors=0,blocked=0,steps=0,tris=0,marks=0;
    void walk(V p,V end,int n,float r){
        V d=end-p;
        for(int j=0;j<2*n;++j){
            V q=end-d*(float(abs(n-1-j))/n);
            if(!world.clear(q,r)||!world.validSpawn(q)||(world.step(p,q-p)-q).len()>.003f)++blocked;
            p=q;++steps;
        }
    }
    void sample(const World& g,auto visit){
        for(auto& [key,b]:g.batches){
            tris+=int(b.idx.size()/3);
            auto it=world.batches.find(key);
            if(it==world.batches.end()){++errors;continue;}
            int k=0;
            for(const auto& t:b.vert){
                visit(t.p);
                if(fabsf(t.n.len()-1.f)>.002f)++errors;
                if(k++%47==0){
                    const auto& mesh=it->second.vert;
                    if(!std::any_of(mesh.begin(),mesh.end(),[&](const Vertex& a){
                        return a.color==t.color&&(a.p-t.p).len()<.002f;
                    }))++errors;
                    ++marks;
                }
            }
        }
    }
};

// The centre door and the four marked bays are outside the walk circle.
// Audit the visible structure there, and only step on the public approach.
void civicShelterCheck(){
    if(!world.localBuildings)return;
    namespace hall=places::townhall;
    const auto& f=world.find(148);
    if(!hall::matches(world,f))return;
    FixtureAudit audit;
    auto& [errors,blocked,steps,tris,marks]=audit;
    auto g=std::make_unique<World>();
    g->terrain=world.terrain;
    auto s=hall::frame(*g,f,hall::bench);
    hall::waiting(s);
    float edge=100,head=100,front=0,range=100;
    const float level=world.ground(s.at(-.613f,2.773f));
    int foot=0,shortSeat=0,backs=0,roofEnds=0;
    audit.sample(*g,[&](P p){
        V d=p.flat()-s.base;
        float x=dot(d,s.along),z=dot(d,-s.along.left());
        range=min(range,p.flat().len()-radius);
        edge=min(edge,z);
        front=max(front,z);
        if(x>-.986f&&x<.055f&&p.y-world.ground(p.flat())<1.80f)++errors;
    });
    for(auto& [key,b]:g->batches)for(const auto& t:b.vert){
        V p=t.p.flat();
        float x=dot(p-s.base,s.along);
        if(t.color==Paint(0x605c55,Metal).code()){
            if(fabsf(t.p.y-world.ground(p))>.135f)++errors;
            ++foot;
        }
        if(t.color==Paint(0xa0846e,Wood).code()&&x<-1.35f)++shortSeat;
        if(t.color==Paint(0x62453a,Wood).code()&&x>.52f&&t.p.y>level+.51f)++backs;
        // Sample the actual flat part of the curved roof. Side screens
        // also use the green finish and must not stand in for the roof.
        if(t.color==Paint(0x458985,CarPaint).code()&&x<.21f&&t.p.y>level+2.4f){
            head=min(head,t.p.y-world.ground(p));
            ++roofEnds;
        }
    }
    std::cout<<"Civic shelter rear "<<edge<<" front "<<front<<" roof "<<head<<" feet "<<foot
             <<" short "<<shortSeat<<" backs "<<backs<<" outside "<<range<<" tris "<<tris
             <<" samples "<<marks<<" errors "<<errors<<'\n';
    check(foot>=64&&shortSeat>=16&&backs>=64&&roofEnds>=4&&!errors&&head>1.9f&&head<2.6f&&edge>.022f&&front<3.61f&&
          range>10.f&&g->barriers.empty()&&g->lights.empty()&&g->grove.empty(),"civic waiting area");
}

void civicStairCheck(){
    namespace hall=places::townhall;
    if(!world.localBuildings)return;
    const auto& f=world.find(148);
    if(!hall::matches(world,f))return;
    auto g=std::make_unique<World>();
    g->terrain=world.terrain;
    auto s=hall::frame(*g,f,hall::entrance);
    hall::stairDetails(s);
    int feet[4]{},leaves[2]{};
    float baseError=0,stepGap=100,beyond=100,top=0;
#if __has_include("../../src/mobility/civic_gate.hpp")
    const mobility::northshops::Lane lane(world);
    const mobility::northshops::TaxiRank rank(lane);
    const hall::CivicGate c(rank);
    const V bike=c.at(39.29f,6.35f),axis=(-c.edge.u+c.edge.u.left()*.17f).unit();
    float parking=100,tiles=100,vehicle=100;
#endif
    for(const auto& [key,b]:g->batches)for(const auto& t:b.vert){
        V p=t.p.flat(),d=p-s.base;
        float x=dot(d,s.along),z=dot(d,-s.along.left()),h=t.p.y-world.ground(p);
        if(h<.04f){
            ++feet[x>0?1:z>2.55f?0:z>2.f?3:2];
            baseError=max(baseError,fabsf(h+.006f));
        }
        if((t.color>>24)==Twig)++leaves[x>0];
        // The stair is scenery. Test the actual tread and cheek
        // envelopes here, not a simulated walk beyond the map radius.
        stepGap=min(stepGap,max(fabsf(x+.212f)-2.076f,z-2.868f));
        stepGap=min(stepGap,max(fabsf(x+2.363f)-.089f,z-1.934f));
        beyond=min(beyond,p.len()-radius);
        top=max(top,h);
#if __has_include("../../src/mobility/civic_gate.hpp")
        const float a=c.along(p),r=c.depth(p);
        parking=min(parking,a-(c.accessibleStart+3.762f));
        // Warning strip across the stair and the horizontal return to the cycle strip.
        tiles=min(tiles,min(max(34.44f-a,a-37.44f),r-5.46f));
        vehicle=min(vehicle,max(fabsf(dot(p-bike,axis))-1.f,fabsf(dot(p-bike,axis.left()))-.405f));
#endif
    }
    std::cout<<"Civic stair feet "<<feet[0]<<"/"<<feet[1]<<"/"<<feet[2]<<"/"<<feet[3]
             <<" error "<<baseError<<" step "<<stepGap<<" outside "<<beyond<<" top "<<top<<'\n';
    check(feet[0]==20&&feet[1]==20&&feet[2]==14&&feet[3]==14&&leaves[0]&&leaves[1]&&
          baseError<.0001f&&stepGap>.025f&&beyond>8&&top<.72f&&g->barriers.empty()&&
          g->lights.empty(),"civic stair contact or clearance");
#if __has_include("../../src/mobility/civic_gate.hpp")
    std::cout<<"Civic stairs parking "<<parking<<" tactile "<<tiles<<" bike "<<vehicle<<'\n';
    check(parking>.16f&&tiles>.025f&&vehicle>.025f,"civic apron's parking, tiles or bike");
#endif
}

void civicCheck(){
    namespace hall=places::townhall;
    if(!world.localBuildings)return;
    const auto& f=world.find(148);
    if(!hall::matches(world,f)){check(false,"wrong civic building");return;}
    FixtureAudit audit;
    auto& [errors,blocked,steps,tris,marks]=audit;
    float y=0;
    for(V p:f.pts)y+=world.ground(p);
    float top=y/f.pts.size()+places::elevation(f,true).slab(4);
    int phantom=0,inside=0,door=0;
    std::vector<float> sheetEnds;
    int outerGrip=0;
    float radiusMargin=100;
    const auto vestibule=hall::frame(world,f,hall::entrance);
#if __has_include("../../src/mobility/civic_gate.hpp")
    const mobility::northshops::Lane lane(world);
    const mobility::northshops::TaxiRank rank(lane);
    const hall::CivicGate c(rank);
    float gap=100,roof=100;
#endif
    for(size_t k=hall::screen;k<=hall::bench;++k){
        auto side=hall::frame(world,f,k);
        float span=(f.pts[k+1]-f.pts[k]).len();
        if(hall::dressed(world,f,k)){
            for(auto& [key,b]:world.batches){
                if((b.center-side.base).len()>80)continue;
                for(auto& t:b.vert){
                    if(t.color>>24!=Shop)continue;
                    V d=t.p.flat()-side.base;
                    float z=dot(d,-side.along.left());
                    if(z>.02f&&z<.32f&&fabsf(dot(d,side.along))<span*.5f-.12f)++phantom;
                }
            }
        }
        auto g=std::make_unique<World>();
        g->terrain=world.terrain;
        g->localBuildings=world.localBuildings;
        if(!hall::elevation(*g,f,k,span,top))++errors;
        if(!g->barriers.empty())++errors;
        audit.sample(*g,[&](P p){
            V a=p.flat();
            if(k==hall::centre){
                const V d=a-side.base;
                if(fabsf(dot(d,-side.along.left())-.303f)<.002f&&
                   fabsf(p.y-side.level-2.63f)<.002f)
                    sheetEnds.push_back(dot(d,side.along));
            }
            if(k==hall::entrance||k==hall::bench){
                radiusMargin=min(radiusMargin,a.len()-radius);
                if(a.len()<=radius)++inside;
            }
            if(k==hall::entrance){
                V d=a-vestibule.base;
                float x=dot(d,vestibule.along)+.212f,z=dot(d,-vestibule.along.left());
                float h=p.y-vestibule.level;
                if(x< -2.28f&&x> -2.36f&&z>.13f&&z<1.92f&&h>.863f&&h<.93f)++outerGrip;
                if(fabsf(z-.161f)<.002f&&fabsf(x)<.8f&&h<1.f)++door;
                if(fabsf(x)<1.06f&&z>.208f&&z<2.94f&&h>1.0f&&h<3.06f)++errors;
            }
#if __has_include("../../src/mobility/civic_gate.hpp")
            float t=c.along(a),d=c.depth(a);
            if(p.y-world.ground(a)<2.35f){
                float sideDistance=max(c.nearBay-t,t-(c.accessibleStart+3.762f));
                gap=min(gap,max(sideDistance,d-(c.step+5.04f)));
            }
            if(fabsf(t-c.mid)<3.26f&&p.y-world.ground(c.at(c.mid,c.lipX))<3.19f)
                roof=min(roof,d-7.08f);
#endif
        });
    }
    std::cout<<"Civic walls tris "<<tris<<" marks "<<marks<<" errors "<<errors<<" shop "<<phantom
             <<" lobby "<<door<<" outside "<<radiusMargin<<'\n';
    check(door==4&&!errors&&!inside&&!phantom&&radiusMargin>8.f&&marks>145&&tris<6000,
          "civic shell, door sightline or walk boundary");
    std::sort(sheetEnds.begin(),sheetEnds.end());
    float gapMin=100.f;
    for(size_t i=2;i<sheetEnds.size();i+=2)gapMin=min(gapMin,sheetEnds[i]-sheetEnds[i-1]);
    std::cout<<"Civic notices edges "<<sheetEnds.size()<<" gap "<<gapMin<<" grip "<<outerGrip<<'\n';
    check(sheetEnds.size()==12&&gapMin>.035f&&gapMin<.05f&&outerGrip>=12,
          "civic glass notices or stair handrail missing");
#if __has_include("../../src/mobility/civic_gate.hpp")
    for(float d:{1.62f,1.98f,2.31f})audit.walk(c.at(10.25f,d),c.at(22.25f,d),240,.42f);
    for(float t:{16.3f,17.94f,19.49f})audit.walk(c.at(t,3.f),c.at(t,5.50f),50,.3f);
    int trees=0;
    for(auto& plant:world.grove)
        if((plant.pose.p.flat()-c.at(12.34f,6.83f)).len()<.002f)++trees;
    auto g=std::make_unique<World>();
    g->terrain=world.terrain;
    hall::island(*g,c);
    for(auto& b:g->barriers)
        if(world.clear((b.a+b.b)*.5f,.02f))++errors;
    audit.sample(*g,[&](P p){
        float t=c.along(p.flat()),x=c.depth(p.flat());
        if(x<5.46f||t<10.4f||t>14.42f)++errors;
    });
    std::cout<<"Civic walk "<<steps<<" blocked "<<blocked<<" parking "<<gap<<" gate "<<roof
             <<" trees "<<trees<<" errors "<<errors<<'\n';
    check(!blocked&&steps==1740&&trees==1&&gap>.16f&&roof>.10f&&!errors,"civic gate or planted island");
#endif
}

// The corner is a fixed street facade without a confirmed door schedule.
// Check the walk up to its glass, not a new route through the footprint.
void redCornerCheck(){
    using namespace places;
    if(!world.localBuildings)return;
    const auto& f=world.find(124);
    if(!redcorner::matches(world,f)){check(false,"red corner building mismatch");return;}
    auto front=redcorner::side(world,f,false);
    FixtureAudit audit;
    auto& [errors,blocked,steps,tris,marks]=audit;
    for(float x:{-2.53f,-6.54f})
        for(int i=-3;i<=3;++i)
            audit.walk(front.at(x+.117f*i,.56f),front.at(x+.117f*i,1.49f),24,.3f);
    int panels=0,bends=0;
    for(auto& [key,b]:world.batches){
        if((b.center-front.base).len()>80)continue;
        for(auto& t:b.vert){
            V d=t.p.flat()-front.base;
            if(d.len()>7)continue;
            float x=dot(front.along,d),z=dot(-front.along.left(),d);
            if(t.color==Paint(0xb92e31,Panels).code()&&x<-.01f&&z>.08f)++panels;
            if(t.color==Paint(0xd1c9ae,Metal).code()&&x>0&&z< -3.73f)++bends;
        }
    }
    std::cout<<"Red corner walk "<<steps<<" blocked "<<blocked<<" panels "<<panels<<" pipe "<<bends<<'\n';
    check(!blocked&&steps==672&&panels>12&&bends>50,"office frontage or food window");
#if __has_include("../../src/mobility/west_apron.hpp")
    const mobility::northshops::Lane lane(world);
    const mobility::northshops::TaxiRank rank(lane);
    const redcorner::WestApron r(rank);
    steps=blocked=0;
    for(float x:{1.79f,1.98f,2.28f,4.78f,7.22f})
        audit.walk(r.at(-19.f,x),r.at(-1.f,x),360,.32f);
    for(float x:{-2.53f,-6.54f})
        for(float dx:{-.2f,0.f,.2f}){
            V p=front.at(x+dx,.62f);
            audit.walk(p,r.at(r.along(p),4.62f),72,.30f);
        }
    auto g=std::make_unique<World>();
    g->terrain=world.terrain;
    redcorner::verge(*g,r);
    float spare=100;
    for(auto& b:g->barriers){
        float lo=min(r.depth(b.a),r.depth(b.b))-b.r;
        float hi=max(r.depth(b.a),r.depth(b.b))+b.r;
        spare=min(spare,lo-5.18f);
        if(lo<5.46f||hi>6.63f||world.clear((b.a+b.b)*.5f,.02f))++errors;
    }
    int trunks=0;
    for(float t:redcorner::trunks)
        for(auto& p:world.grove)if((p.pose.p.flat()-r.at(t,6.018f)).len()<.002f)++trunks;
    audit.sample(*g,[&](P p){
        float t=r.along(p.flat()),x=r.depth(p.flat());
        if(x<5.46f||x>6.63f||t< -19.f||t> -1.f)++errors;
    });
    std::cout<<"Red corner strip walk "<<steps<<" blocked "<<blocked<<" gap "<<spare
             <<" trunks "<<trunks<<" tris "<<tris<<" marks "<<marks<<" errors "<<errors<<'\n';
    check(!blocked&&!errors&&steps==4464&&spare>.28f&&trunks==2&&marks>20&&tris<2300,
          "west apron box, planting or walk");
#endif
}

// Sample the existing leaves, their actual scene geometry, and the same
// taxi gaps in both directions. A builds the walk and queue separately.
void rankCrossingCheck(){
    if(!world.localBuildings)return;
    const auto& f=world.find(157);
    if(f.pts.size()!=5||f.use!=4999||f.levels<4){check(false,"north crossing building");return;}
    // Test the assembled scene rather than a stand-alone copy of the wall.
    // Each ordinary group has four panes. The top band and one south
    // colour panel replace complete groups, never the street-level shops.
    const auto cap=Paint(0x3b4458,Panels).code(),film=Paint(0x925973,Panels).code();
    for(int k=0;k<5;++k){
        V start=f.pts[k],edge=f.pts[(k+1)%5]-start,u=edge.unit();
        const V centre=start+edge*.5f;
        int panes=0,heads=0,films=0,errors=0;
        for(const auto& [key,b]:world.batches){
            if(b.hi.x<centre.x-edge.len()||b.lo.x>centre.x+edge.len()||
               b.hi.z<centre.z-edge.len()||b.lo.z>centre.z+edge.len())continue;
            for(const auto& t:b.vert){
                bool window=(t.color>>24)==Glass;
                if(!window&&t.color!=cap&&t.color!=film)continue;
                V q=t.p.flat()-start;
                if(fabsf(dot(q,u.left()))>.002f||dot(q,u)<-.002f||dot(q,u)>edge.len()+.002f||
                   fabsf(dot(t.n.flat(),u.left()))<.999f)continue;
                if(t.color==cap)++heads;
                else if(t.color==film)++films;
                else if(t.color==Paint(0x527383,Glass).code()||t.color==Paint(0x658a96,Glass).code()||
                        t.color==Paint(0x537e86,Glass).code()||t.color==Paint(0x71939b,Glass).code())++panes;
                else continue;
                if(b.detail||t.p.y<=world.ground(t.p.flat()))++errors;
            }
        }
        int groups=k==2?4:k==3?3:0,accent=k==3?1:0;
        check(heads==4*groups&&films==4*accent&&panes==16*((f.levels-2)*groups-accent)&&!errors,
              "north crossing glass, face selection or distance detail");
        if(groups)std::cout<<"Crossing side "<<k<<" panes "<<panes/4<<" heads "<<heads/4
                           <<" film "<<films/4<<" errors "<<errors<<'\n';
    }
}

void northStopCheck(){
#if __has_include("../../src/mobility/taxi_rank.hpp")
    if(!world.localBuildings)return;
    const mobility::northshops::Lane lane(world);
    const mobility::northshops::TaxiRank rank(lane);
    const auto& path=world.find(1407).pts;
    if(path.size()<3){check(false,"missing north road");return;}
    auto road=mobility::district::line(path[1],path[2]);
    V lamp=rank.at(58.34f,-19.8f),centre=road.at(19.65f,-12.125f),stall=rank.at(44.83f,5.51f);
    int upper[4]{},lower[4]{},sashes=0,returns[2]{},screens[2]{},bands=0;
    float drain=100,warning=100,display=100,fascia=100,guide=100;
    int feet=0,roof=0,cap=0,legs=0,panels=0,posts=0,errors=0;
    float margin=100,head=100,tree=100,kerb=100,bed=100,signal=100;
    for(const auto& [key,b]:world.batches){
        if(b.detail<0||(b.center-centre).len()>82)continue;
        for(const auto& v:b.vert){
            V p=v.p.flat();
            float above=v.p.y-world.ground(p);
            if((p-lamp).len()<.25f&&v.color==Paint(0x443738,Steel).code()){
                if(above<0)++feet;
                if(rank.inset(p)>-19.62f||rank.along(p)<58.16f)++errors;
            }else if((p-centre).len()<4.1f){
                float z=dot(p-path[1],road.u),d=-dot(p-path[1],road.u.left());
                if(v.color==Paint(0x374043,Steel).code()){
                    if(above>2.f){++roof;head=min(head,above-.163f);}
                }else if(v.color==Paint(0x20282b,Steel).code()){
                    if(above<0)++posts;
                }else if(v.color==Paint(0x252e30,Metal).code()){
                    if(above<0)++legs;
                }else if(v.color==Paint(0xc7cebc,Metal).code())++panels;
                else if(v.color==Paint(0x20434a,CarPaint).code()){
                    int side=z>19.65f;
                    if(fabsf(z-(side?23.25f:16.05f))>.018f)++errors;
                    if(side)guide=min(guide,z-22.80f);
                    ++returns[side];
                }else if(v.color==Paint(0x151b22,Steel).code()){
                    // The apron and guide rise by at most 134 mm above ground.
                    fascia=min(fascia,above-.134f);
                    ++bands;
                }else if(v.color==Paint(0x211f28,Steel).code()||
                         v.color==Paint(0x0c1b21,CarPaint).code()){
                    if(z<16.17f||z>16.38f||d<11.58f||d>12.64f)++errors;
                    display=min(display,above-.134f);
                    if(v.color==Paint(0x0c1b21,CarPaint).code())++screens[z>16.274f];
                }else continue;
                if(z<14.8f||z>24.5f||d<11.35f||d>12.9f)++errors;
                kerb=min(kerb,d-9.69f);
                for(auto& g:world.grove)
                    tree=min(tree,(g.pose.p.flat()-p).len()-g.pose.y.y*.024f);
            }else if((p-stall).len()<1.72f){
                float t=rank.along(p);
                if(v.color==Paint(0xbdb9a9,Metal).code())++cap;
                else if(v.color==Paint(0xc6bcab,Metal).code()||v.color==Paint(0x948c80,Metal).code()){
                    ++sashes;
                    drain=min(drain,rank.inset(p)-4.25f);
                    warning=min(warning,t-43.50f);
                }else if(v.color==Paint(0x4f3d37,CarPaint).code()||
                         v.color==Paint(0x766258,Steel).code()){
                    int bay=int((rank.inset(p)-4.51f)/.50f);
                    if(bay<0||bay>=4||fabsf(t-43.812f)>.01f)++errors;
                    else if(v.color==Paint(0x4f3d37,CarPaint).code())++upper[bay];
                    else ++lower[bay];
                }else continue;
                bed=min(bed,min(46.51f-t,t-38.09f));
                signal=min(signal,(p-rank.at(47.21f,.66f)).len());
                if(fabsf(t-44.83f)>1.13f||fabsf(rank.inset(p)-5.51f)>1.24f)++errors;
            }else continue;
            margin=min(margin,p.len()-radius);
        }
    }
    std::cout<<"Rank stop feet "<<feet<<" posts "<<posts<<" legs "<<legs<<" roof "<<roof
             <<" panel "<<panels<<" booth "<<cap<<" outside "<<margin<<" head "<<head
             <<" kerb "<<kerb<<" tree "<<tree<<" bed "<<bed<<" signal "<<signal
             <<" errors "<<errors<<'\n';
    check(!errors&&feet>=8&&posts>=28&&legs>=16&&roof>=8&&cap>=8&&panels>=8&&
          margin>2.f&&head>2.3f&&kerb>1.65f&&tree>3.f&&bed>.54f&&signal>3.f,
          "rank lamp, shelter or north booth clearance");
    for(int i=0;i<4;++i)
        check(upper[i]==24&&lower[i]==24,"north booth south panel pair missing or duplicated");
    check(sashes==9*24&&drain>.21f&&warning>.24f,"north booth sash or paving clearance");
    check(returns[0]==96&&returns[1]==96&&guide>.40f&&bands==24&&fascia>2.02f&&
          screens[0]==24&&screens[1]==24&&display>2.05f,"north stop returns or display clearance");
    std::cout<<"Booth drain "<<drain<<" warning "<<warning<<" stop guide "<<guide
             <<" fascia "<<fascia<<" display "<<display<<'\n';
#endif
}

void crossingFurnitureCheck(){
#if __has_include("../../src/mobility/taxi_rank.hpp")
    if(!world.localBuildings)return;
    const mobility::northshops::Lane lane(world);
    const mobility::northshops::TaxiRank r(lane);
    struct Base {float t,x,half,depth,top; Paint paint;};
    const Base bases[]={
        {34.56f,1.42f,.391f,.246f,.835f,{0x2d2b2c,Steel}},
        {35.55f,1.42f,.215f,.230f,.076f,{0x972639,Metal}},
        {36.86f,1.42f,.5075f,.263f,.158f,{0x777672,Granite}},
        {44.38f,2.78f,.174f,.174f,.130f,{0x312e30,Steel}}
    };
    float verge=100,guide=100,cycle=100,outside=100,headroom=100;
    int corners[4]{},panels=0,errors=0;
    for(const auto& [key,b]:world.batches){
        if(b.detail<0||(b.center-r.at(39,-21)).len()>54)continue;
        for(const auto& v:b.vert){
            V p=v.p.flat();
            float t=r.along(p),x=-r.inset(p)-19.4f;
            if(t<33||t>46||x<-.5f||x>4)continue;
            if(v.color==Paint(0x633f40,Sunshade).code()||v.color==Paint(0x6e4847,Sunshade).code()){
                ++panels;
                headroom=min(headroom,v.p.y-world.ground(p));
                outside=min(outside,p.len()-radius);
                if(x<.07f||x>3.18f||t<41.8f||t>44.8f)++errors;
            }
            for(int i=0;i<4;++i){
                auto f=bases[i];
                if(v.color!=f.paint.code()||fabsf(t-f.t)>.6f)continue;
                float h=v.p.y-world.ground(r.at(f.t,-19.4f-f.x));
                if(h>f.top+.002f)continue;
                if(fabsf(fabsf(t-f.t)-f.half)>.002f||fabsf(fabsf(x-f.x)-f.depth)>.002f)++errors;
                if(h<0){
                    if(v.p.y>=world.ground(p)+.016f)++errors;
                    corners[i]|=1<<((t>f.t?2:0)+(x>f.x?1:0));
                }
                if(i<3){
                    verge=min(verge,x-1.02f);
                    if(t>=37.87f)++errors;
                }
                guide=min(guide,fabsf(x-1.98f)-.15f);
                cycle=min(cycle,3.26f-x);
                outside=min(outside,p.len()-radius);
            }
        }
    }
    for(int mask:corners)if(mask!=15)++errors;
    std::cout<<"West corner panels "<<panels<<" verge "<<verge<<" guide "<<guide
             <<" cycle "<<cycle<<" outside "<<outside<<" headroom "<<headroom
             <<" errors "<<errors<<'\n';
    check(!errors&&panels==48&&verge>.12f&&guide>.13f&&cycle>.29f&&
          outside>1.f&&headroom>2.20f,"civic corner seating shade or utility bases");
#endif
}

void rankSignalCheck(){
#if __has_include("../../src/mobility/taxi_rank.hpp")
    if(!world.localBuildings)return;
    const mobility::northshops::Lane lane(world);
    const mobility::northshops::TaxiRank r(lane);
    const V n=r.line.u,e=-n.left();
    const V posts[]={r.at(32.40f,-20.49f),r.at(49.56f,.53f),r.at(47.18f,-20.06f),
                     r.at(37.42f,.45f),r.at(47.21f,.66f)};
    const V faces[]={n,-n,e,-e};
    int feet[5]{},pieces[6][3]{},signals=0,errors=0;
    float spare=100,headroom=100,verge=100;
    const float base=world.ground(posts[0]);
    for(const auto& [key,b]:world.batches){
        if(b.detail<0||(b.center-r.at(41,-9)).len()>65)continue;
        for(const auto& v:b.vert){
            V p=v.p.flat();
            float t=r.along(p),d=r.inset(p);
            if(t<30||t>51||d< -21||d>2)continue;
            if(v.color==Paint(0x9a9e9e,Steel).code()||v.color==Paint(0xe1ae37,Metal).code()){
                for(int i=0;i<5;++i)if((p-posts[i]).len()<.27f&&fabsf(v.p.y-world.ground(posts[i])+.042f)<.002f){
                    ++feet[i];
                    spare=min(spare,p.len()-radius);
                    if((t>=37.87f&&t<=46.25f)||(d<0&&d> -19.4f))++errors;
                }
            }
        }
        // Check the material and orientation on the assembled lens fans.
        for(size_t j=0;j<b.idx.size();j+=3){
            const auto& a=b.vert[b.idx[j]];
            // The projected banner edge is clear, but stems behind it can
            // reach into the western pedestal. Check both at their own heights.
            unsigned mat=a.color>>24;
            if((mat==Bark||mat==Sprig||mat==Leaf||mat==Cloth)&&
               (a.p.flat()-posts[0]).len()<3.f){
                P v[]={a.p,b.vert[b.idx[j+1]].p,b.vert[b.idx[j+2]].p};
                if(max(v[0].y,max(v[1].y,v[2].y))<base+.07f||
                   min(v[0].y,min(v[1].y,v[2].y))>base+4.f)continue;
                float r0=min(v[0].y,min(v[1].y,v[2].y))<base+.31f?.24f:.14f;
                for(int m=0;m<3;m++){
                    V q=nearest(posts[0],v[m].flat(),v[(m+1)%3].flat());
                    verge=min(verge,(q-posts[0]).len()-r0);
                }
            }
            if(mat!=Signal)continue;
            const V p=a.p.flat();
            if(r.along(p)<30||r.along(p)>51||r.inset(p)< -21||r.inset(p)>2)continue;
            ++signals;
            int found=0;
            for(int i=0;i<6;++i){
                const int k=i<4?i/2:i-2;
                V face=faces[k];
                float y=world.ground(posts[k]);
                if(i<4){
                    const float arm[]={3.98f,7.95f,3.25f,6.98f};
                    V c=posts[k]+e*(k?-arm[i]:arm[i]);
                    if((p-c).len()>.9f)continue;
                    headroom=min(headroom,a.p.y-world.ground(p)-.23f);
                    int slot=int(roundf(dot(p-c,face.left())/.442f))+1;
                    if(slot<0||slot>2||a.color!=Paint(slot==2?3u:unsigned(slot),Signal).code()||
                       dot(p-c,face)<.15f||fabsf(a.p.y-y-5.588f)>.16f){++errors;continue;}
                    ++pieces[i][slot];
                }else{
                    if((p-posts[k]).len()>.6f)continue;
                    int slot=a.p.y>y+2.833f?0:1;
                    if(a.color!=Paint(12u+slot,Signal).code()||dot(p-posts[k],face)<.38f){++errors;continue;}
                    ++pieces[i][slot];
                }
                ++found;
            }
            if(found!=1||b.detail!=1)++errors;
        }
    }
    for(int i=0;i<5;++i)if(!feet[i])++errors;
    for(int i=0;i<6;++i)for(int j=0;j<(i<4?3:2);++j)if(pieces[i][j]!=16)++errors;
    std::cout<<"Rank signal triangles "<<signals<<" foot spare "<<spare<<" headroom "<<headroom<<" verge "<<verge
             <<" errors "<<errors<<'\n';
    check(!errors&&signals==256&&spare>.08f&&headroom>5.f&&verge>.06f,"north rank signals or approach");
#endif
}

void bankNoticeCheck(){
    using namespace places;
    if(!world.localBuildings)return;
    const auto& f=world.find(116);
    if(!iplaza::matches(world,f)){check(false,"bank notice link");return;}
    V edge=f.pts[2]-f.pts[1],u=edge.unit(),v=-u.left(),p=f.pts[1]+edge*.375f;
    const float width=edge.len()*.25f,y=world.ground(p)+.036f;
    const Front door=layout(width,-1,false,0);
    auto g=std::make_unique<World>();
    g->terrain=world.terrain;
    iplaza::bankNotices({*g,p,u,y},door);
    int errors=0,stock=0,triangles=0,steps=0;
    float gap=100,front=0;
    for(auto& [key,b]:g->batches){
        triangles+=int(b.idx.size()/3);
        auto actual=world.batches.find(key);
        if(actual==world.batches.end()){++errors;continue;}
        for(const auto& t:b.vert){
            V d=t.p.flat()-p;
            float x=dot(d,u),z=dot(d,v),h=t.p.y-y;
            gap=min(gap,max(door.jamb(-1)-x,x-door.jamb(1)));
            front=max(front,z);
            if(fabsf(x)>width*.5f||h<.09f||h>2.415f||z<.18f||!b.detail)++errors;
            if(t.color==Paint(0xd7dce2,Panels).code())++stock;
            const auto& mesh=actual->second.vert;
            if(!std::any_of(mesh.begin(),mesh.end(),[&](const Vertex& a){
                return a.color==t.color&&(a.p-t.p).len()<.002f;
            }))++errors;
        }
    }
    for(int i=-3;i<=3;++i){
        V start=p+u*(door.centre+i*.181f)+v*.57f,prev=start;
        for(int k=1;k<=118;++k){
            V q=start+v*(2.35f*(59-abs(59-k))/59);
            if(!world.clear(q,.30f)||!world.validSpawn(q)||(world.step(prev,q-prev)-q).len()>.003f)++errors;
            prev=q;++steps;
        }
    }
    std::cout<<"Bank notices "<<stock<<" triangles "<<triangles<<" gap "<<gap
             <<" front "<<front<<" steps "<<steps<<" errors "<<errors<<'\n';
    check(!errors&&stock==12&&triangles<160&&gap>.14f&&front<.33f&&steps==826&&g->barriers.empty(),
          "bank notices, fixture depth or door access");
}

void plazaWestCheck(){
    using namespace places;
    if(!world.localBuildings)return;
    const auto& f=world.find(116);
    if(!iplaza::matches(world,f)){check(false,"west shop link");return;}
    V wall=f.pts[2]-f.pts[1],u=wall.unit(),v=-u.left();
    int errors=0,blocked=0,steps=0,tris=0,marks=0,leaves=0;
    float spare=100;
    int cashGlass=0,film=0,behindScreen=0;
    float hood=100,frameGap=100;
    auto walk=[&](V p,V end,int n,float r){
        V d=end-p;
        for(int j=0;j<2*n;++j){
            V q=end-d*(float(abs(n-1-j))/n);
            if(!world.clear(q,r)||!world.validSpawn(q)||(world.step(p,q-p)-q).len()>.003f)++blocked;
            p=q;++steps;
        }
    };
    auto sample=[&](const World& g,auto visit){
        for(auto& [key,b]:g.batches){
            tris+=int(b.idx.size()/3);
            auto it=world.batches.find(key);
            if(it==world.batches.end()){++errors;continue;}
            int k=0;
            for(const auto& t:b.vert){
                visit(t.p);
                if(fabsf(t.n.len()-1.f)>.002f)++errors;
                if(k++%47==0){
                    const auto& mesh=it->second.vert;
                    if(!std::any_of(mesh.begin(),mesh.end(),[&](const Vertex& a){
                        return a.color==t.color&&(a.p-t.p).len()<.002f;
                    }))++errors;
                    ++marks;
                }
            }
        }
    };
    for(int i=0;i<3;++i){
        float width=wall.len()*.25f;
        V base=f.pts[1]+u*(width*(i+.5f));
        Front door=layout(width,-1,false,i==1?0:1);
        for(auto& [key,b]:world.batches){
            if((b.center-base).len()>80)continue;
            for(auto& t:b.vert){
                V p=t.p.flat()-base;
                if(t.color>>24!=Shop||fabsf(dot(p,u))>width*.5f)continue;
                bool leaf=fabsf(dot(p,v)-leafOffset)<=.002f;
                if(!leaf&&fabsf(dot(p,v)-.165f)>.002f)continue;
                unsigned expected=i==0?10u:9u;
                bool inside=i==0&&!leaf&&dot(p,u)<door.centre;
                if(inside)++behindScreen;
#if __has_include("../../src/shop_light.hpp")
                if(i==1||inside)expected|=shopDaylightShade;
#endif
                if((t.color&255u)!=expected)++errors;
                if(i==1)++cashGlass;
                if(!leaf)continue;
                ++leaves;
                if(fabsf(fabsf(dot(p,u)-door.centre)-.955f)>.002f)++errors;
            }
        }
        for(int j=-3;j<=3;++j){
            V origin=base+u*(door.centre+j*.181f);
            walk(origin+v*.57f,origin+v*2.92f,59,.30f);
        }
        auto g=std::make_unique<World>();
        g->terrain=world.terrain;
        iplaza::westShop({*g,base,u,world.ground(base)+.036f},door,width,i);
        if(i==0){
            // Test triangle spans as well as vertices. A wall-sized quad
            // with all four corners outside the opening must still fail.
            int covered=0,hem=0;
            for(const auto& [key,b]:g->batches)for(size_t k=0;k<b.idx.size();k+=3){
                float l=100,r=-100,low=100,high=-100,nearZ=100,farZ=-100;
                for(int j=0;j<3;++j){
                    P p=b.vert[b.idx[k+j]].p;
                    float x=dot(p.flat()-base,u)+1.355f,z=dot(p.flat()-base,v);
                    float h=p.y-world.ground(base)-.036f;
                    l=min(l,x);r=max(r,x);low=min(low,h);high=max(high,h);
                    nearZ=min(nearZ,z);farZ=max(farZ,z);
                }
                if(nearZ>1.10f||farZ<.98f)continue;
                if(l<.93f&&r>-.66f&&low<1.65f&&high>1.01f)++covered;
                if(low<.08f&&high>.58f&&high<.60f)++hem;
            }
            std::cout<<"Red screen hem "<<hem<<" covered "<<covered<<'\n';
            check(!covered&&hem==20,"store screen opening or fabric folds");
            auto furniture=std::make_unique<World>();
            furniture->terrain=world.terrain;
            iplaza::shopFurniture({*furniture,base,u,world.ground(base)+.036f});
            int cart=0,table=0,feet=0,wheels=0,clash=0;
            int seatFeet=0;
            float rear=-10,front=10,left=10,right=-10;
            for(const auto& [key,b]:furniture->batches)for(const auto& t:b.vert){
                V p=t.p.flat(),local=p-base;
                float x=dot(local,u),z=dot(local,v),height=t.p.y-world.ground(p);
                if(x< -width*.5f||x> -2.65f||z<.224f||z>.84f||height<-.012f||
                   height>2.10f||world.clear(p,.29f))++clash;
                auto rgb=t.color&0xffffffu;
                if(rgb==0x2279aa)++cart;
                if(rgb==0x1853aa)++table;
                if(rgb==0xb8b6af&&height<.004f)++seatFeet;
                if(rgb==0xe4dfcd&&height<1.f){
                    if(z<.54f)rear=max(rear,z);
                    else front=min(front,z);
                    left=min(left,x);right=max(right,x);
                }
                if(rgb==0x242634&&height<.01f)++wheels;
                if((rgb==0xb8bbc2||rgb==0xb8b6af)&&height<.012f)++feet;
            }
            std::cout<<"Shop deck film "<<behindScreen<<" cart "<<cart<<" top "<<table
                     <<" caster contacts "<<wheels<<" feet "<<feet<<" conflicts "<<clash<<'\n';
            check(behindScreen==4&&cart&&table&&wheels>=4&&feet>=12&&!clash&&
                  furniture->barriers.empty()&&g->barriers.size()==2,"shop rack, seats or cart clearance");
            int returns=0,joins=0;
            for(const auto& [key,b]:g->batches)for(const auto& t:b.vert){
                if(t.color!=Paint(0x241e23,Steel).code())continue;
                V a=t.p.flat()-base;
                float h=t.p.y-world.ground(base);
                if(dot(a,v)>1.1f){
                    // Four vertical joints in the skirting, below the clear panel.
                    ++joins;
                    if(h>.072f||fabsf(dot(a,v)-1.164f)>.002f)++errors;
                }else{
                    ++returns;
                    if(fabsf(dot(a,u)+1.355f)<1.10f&&h<1.8f)++errors;
                }
            }
            std::cout<<"Deck seat gap "<<front-rear<<" seat contacts "<<seatFeet
                     <<" shaded returns "<<returns<<'\n';
            check(rear>.49f&&front<.60f&&front-rear>.031f&&left> -3.10f&&right< -2.65f&&
                  seatFeet>=8&&returns>0&&joins==16,"rank chair separation or screen shade");
        }
        if(i==1){
            int boards=0;
            float low=100,high=0;
            for(const auto& [key,b]:g->batches)for(const auto& t:b.vert){
                V p=t.p.flat()-base;
                float x=dot(p,u),z=dot(p,v),h=t.p.y-world.ground(t.p.flat());
                if((t.color>>24)==Plank&&t.n.y>.99f&&x< -2.36f&&
                   fabsf(t.p.y-world.ground(base)-.161f)<.002f){
                    ++boards;
                    low=min(low,h);high=max(high,h);
                    if(x< -3.735f||x>door.jamb(-1)-.11f||z>.967f)++errors;
                }
                if(z>1.05f&&x<door.jamb(-1))hood=min(hood,h);
                if((t.color&0xffffffu)==0x153a86u){
                    ++film;
                    if(x<door.jamb(1)+.34f||fabsf(z-.231f)>.002f)++errors;
                }
                if((t.color&0xffffffu)==0x19212eu&&h<2.25f)
                    frameGap=min(frameGap,max(door.jamb(-1)-x,x-door.jamb(1)));
            }
            std::cout<<"Bank deck vertices "<<boards<<" ground range "<<low<<".."<<high<<'\n';
            check(boards==20&&low>.075f&&high<.18f,"bank deck top footprint or height");
        }
        sample(*g,[&](P p){
            float x=dot(p.flat()-base,u);
            if(p.y-world.ground(p.flat())<2.25f)
                spare=min(spare,max(door.jamb(-1)-x,x-door.jamb(1)));
        });
    }
    std::cout<<"Plaza west leaf "<<leaves<<" walk "<<steps<<" blocked "<<blocked<<" spare "<<spare
             <<" tris "<<tris<<" markers "<<marks<<" errors "<<errors<<'\n';
    check(!blocked&&!errors&&leaves==12&&steps==2478&&spare>.04f&&marks>20&&tris<2300,
          "west shops or 365 approach");
    std::cout<<"365 glass "<<cashGlass<<" film "<<film<<" frame "<<frameGap<<" hood "<<hood<<'\n';
    check(cashGlass==12&&film==8&&frameGap>.055f&&frameGap<.08f&&hood>2.3f&&hood<2.8f,
          "365 film, door frame or striped hood");
#if __has_include("../../src/mobility/taxi_rank.hpp")
    const mobility::northshops::Lane lane(world);
    const mobility::northshops::TaxiRank rank(lane);
    steps=0;marks=0;tris=0;
    for(float d:{1.86f,2.5f,3.16f})walk(rank.at(0,d),rank.at(35,d),700,.42f);
    for(float t:{11.57f,13.35f,20.94f,25.68f,28.68f,32.44f})
        for(float shift:{-.09f,0.f,.09f})
            walk(rank.at(t+shift,3.18f),rank.at(t+shift,.197f),60,.30f);
    int trunks=0;
    for(float t:iplaza::rankTrees){
        V p=rank.at(t,.735f);
        for(const Plant& plant:world.grove)if((plant.pose.p.flat()-p).len()<.002f)++trunks;
        check(!world.clear(p,.04f)&&world.pixel(p).asphalt<128,"taxi tree footprint");
    }
    auto g=std::make_unique<World>();
    g->terrain=world.terrain;
    iplaza::beds(*g,rank);
    iplaza::waiting(*g,rank);
    iplaza::endRail(*g,rank);
    int gap=0,opaque=0,edges=0;
    float datum=world.ground(rank.at(30,1.04f));
    for(const auto& [key,b]:g->batches)for(size_t k=0;k<b.idx.size();k+=3){
        float l=100,r=-100,low=100,high=-100;
        for(int j=0;j<3;++j){
            const auto& t=b.vert[b.idx[k+j]];
            float x=rank.along(t.p.flat()),h=t.p.y-datum;
            l=min(l,x);r=max(r,x);low=min(low,h);high=max(high,h);
        }
        if(l<29.26f&&r>28.11f&&low<2.21f&&high>.08f)++gap;
        if(low<1.89f&&high>1.18f&&((l<27.87f&&r>26.45f)||(l<31.24f&&r>29.50f)))++opaque;
        if((b.vert[b.idx[k]].color&0xffffffu)==0x679b98u)++edges;
    }
    std::cout<<"Rank edge triangles "<<edges<<" boarding "<<gap<<" opaque "<<opaque<<'\n';
    check(!gap&&!opaque&&edges>=32,"taxi glass rim, boarding gap or sight line");
    float free=100;
    for(const auto& b:g->barriers){
        float gap=1.86f-max(rank.inset(b.a),rank.inset(b.b))-b.r-.42f;
        free=min(free,gap);
        check(!world.clear((b.a+b.b)*.5f,.02f),"missing rank fixture contact");
    }
    int eye=0;
    sample(*g,[&](P p){
        float t=rank.along(p.flat()),d=rank.inset(p.flat()),h=p.y-world.ground(p.flat());
        if(h<2.29f&&(d<.06f||d>1.42f))++errors;
        if(h>1.18f&&h<1.89f&&t>26.5f&&t<31.21f&&
           fabsf(t-27.986f)>.11f&&fabsf(t-29.383f)>.11f)++eye;
    });
    std::cout<<"Plaza taxi walk "<<steps<<" blocked "<<blocked<<" free "<<free
             <<" trees "<<trunks<<" eye "<<eye<<" tris "<<tris<<" markers "<<marks<<" errors "<<errors<<'\n';
    check(!blocked&&!errors&&steps==6360&&trunks==4&&free>.195f&&!eye&&marks>55&&tris<3200,
          "taxi waiting area or tree bed");
#endif
}

void plazaRackCheck(){
    using namespace places;
    if(!world.localBuildings)return;
    const auto& f=world.find(116);
    check(iplaza::matches(world,f),"I Plaza link");
    if(!iplaza::matches(world,f))return;
    int walk=0,leaves=0,blocked=0,marks=0,errors=0,tris=0;
    float spare=100,arc=100;
    auto step=[&](V& p,V q){
        blocked+=!world.clear(q,.29f)||!world.validSpawn(q)||(world.step(p,q-p)-q).len()>.003f;
        p=q;++walk;
    };
    for(int i:{1,2}){
        V d=f.pts[i+1]-f.pts[i],u=d.unit(),v=-u.left(),mid=f.pts[i]+d*(i==2?.5f:.875f);
        float bay=d.len()/(i==2?1:4);
        auto door=layout(bay,-1,false,i==2?0:1);
        for(auto& [key,b]:world.batches){
            if((b.center-mid).len()>80)continue;
            for(auto& t:b.vert){
                V p=t.p.flat()-mid;
                if(t.color>>24!=Shop||fabsf(dot(p,v)-leafOffset)>.002f||fabsf(dot(p,u))>bay*.5f)continue;
                ++leaves;
                if(fabsf(fabsf(dot(p,u)-door.centre)-.955f)>.002f)++errors;
            }
        }
        for(int j=-3;j<=3;++j){
            V p=mid+u*(door.centre+j*.175f)+v*.56f;
            for(int k=1;k<=110;++k)
                step(p,mid+u*(door.centre+j*.175f)+v*(.56f+.037f*(55-abs(k-55))));
        }
        auto g=std::make_unique<World>();
        g->terrain=world.terrain;
        const services::Wall s{*g,mid,u,world.ground(mid)+.036f};
        if(i==2){
            iplaza::cornerShop(s,bay);
            for(float x:iplaza::rackX)
                check(!world.clear(s.at(x,.559f),.04f),"missing clothes rail contact");
        }else{
            iplaza::snackDisplay(s);
            check(!world.clear(s.at(-1.f,.49f),.04f),"missing timber rail contact");
        }
        iplaza::bankBand(s,bay,i==2?IpBank:-1);
        for(auto& [key,b]:g->batches){
            auto it=world.batches.find(key);
            if(it==world.batches.end()){++errors;continue;}
            tris+=int(b.idx.size()/3);
            int k=0;
            for(auto& t:b.vert){
                V p=t.p.flat();
                float x=dot(p-mid,u);
                if(t.p.y-world.ground(p)<2.26f)
                    spare=min(spare,max(door.jamb(-1)-x,x-door.jamb(1)));
                if(!(fabsf(t.n.len()-1)<.002f))++errors;
                if(k++%41==0){
                    auto& actual=it->second.vert;
                    if(!std::any_of(actual.begin(),actual.end(),[&](const Vertex& a){
                        return a.color==t.color&&(a.p-t.p).len()<.002f;
                    }))++errors;
                    ++marks;
                }
            }
        }
    }
    check(walk==1540&&leaves==8&&!blocked&&spare>.053f,"I Plaza doors or garments");
#if __has_include("../../src/mobility/northshops.hpp")
    auto checkCurve=[&](const auto& lane){
        if constexpr(requires{lane.turn(0.f,0.f);}){
            for(float h:{1.63f,2.1f,2.54f}){
                V p=lane.turn(0,h);
                for(int i=1;i<=480;++i){
                    V q=lane.turn((240-abs(i-240))*(pi/480),h);
                    step(p,q);
                    for(auto& b:world.barriers)
                        if(b.r==.278f||b.r==.286f)
                            arc=min(arc,(nearest(q,b.a,b.b)-q).len()-b.r-.29f);
                }
            }
            check(walk==2980&&arc>.15f&&arc<10&&!blocked,"I Plaza round walk");
        }
    };
    checkCurve(mobility::northshops::Lane(world));
#endif
    std::cout<<"Plaza rack leaves "<<leaves<<" steps "<<walk<<" blocked "<<blocked<<" margin "<<spare
             <<" turn "<<arc<<" triangles "<<tris<<" markers "<<marks<<" errors "<<errors<<'\n';
    check(!errors&&marks>40&&tris<2300,"I Plaza display geometry");
}

void leadersRowCheck(){
    using namespace places;
    if(!world.localBuildings)return;
#if __has_include("../../src/mobility/leaders_bins.hpp")
    constexpr int fixedBins=0;
#else
    constexpr int fixedBins=2;
#endif
    const auto& f=world.find(108);
    V a=f.pts[2],d=f.pts[3]-a,u=d.unit(),v=-u.left();
    auto row=apronRow(world,f,u,d.len());
    if(row.id!=108){check(false,"Leaders south face missing");return;}
    FixtureAudit audit;
    auto& [errors,blocked,steps,tris,marks]=audit;
    auto g=std::make_unique<World>();
    g->terrain=world.terrain;
    g->localBuildings=true;
    float wallGap=100,blue=100,brown=100;
    float coverDepth=0;
    int coverEnds=0;
    int count=0;
    for(int j=1;j<=3;++j){
        float start=row.edge(j,d.len()),bay=row.edge(j+1,d.len())-start;
        V q=a+u*(start+bay*.5f);
        float lo=100,hi=-100;
        int ends=0;
        int surround=0,bladeFront=0,bladeBack=0,paper=0,bowls=0;
        float displayRight=-100,displayOut=0;
        for(auto& [key,b]:world.batches){
            if((b.center-q).len()>80)continue;
            for(const auto& t:b.vert){
                // The ventilated cabinet is in bay 1. Only a flat display
                // belongs on the fixed pane beside the ramp in bay 3.
                if(j==1&&(t.color==Paint(0xcac7b8,Steel).code()||
                          t.color==Paint(0xb2b2ad,Steel).code())){
                    V r=t.p.flat()-(q+u*.967f+v*.42f);
                    float x=dot(r,u),z=dot(r,v),h=t.p.y-world.ground(q)-.036f;
                    if(x>.07f&&x<.662f&&h>.07f&&h<.56f){
                        if(t.color==Paint(0xcac7b8,Steel).code()){
                            if(fabsf(z-.221f)<.0002f)++surround;
                        }else if(fabsf(z-.221f)<.0002f)++bladeFront;
                        else if(fabsf(z-.209f)<.0002f)++bladeBack;
                    }
                }
                if(j==3&&(t.color==Paint(0xd9cfb9,Panels).code()||
                          t.color==Paint(0x373133,Panels).code())){
                    V r=t.p.flat()-q;
                    float x=dot(r,u),z=dot(r,v);
                    if(fabsf(x)<bay*.5f&&fabsf(z-.215f)<.01f){
                        if(t.color==Paint(0xd9cfb9,Panels).code())++paper;
                        else ++bowls;
                        displayRight=max(displayRight,x);
                    }
                }
                if((t.color>>24)!=Shop)continue;
                V offset=t.p.flat()-q;
                float x=dot(offset,u);
                if(fabsf(x)>bay*.5f||fabsf(dot(offset,v)-leafOffset)>.002f)continue;
                ++ends;lo=min(lo,x);hi=max(hi,x);
            }
        }
        if(ends!=4||hi-lo<1.30f){++errors;continue;}
        ++count;
        g->batches.clear();
        leaders::fittings({*g,q,u,world.ground(q)+.036f},bay,j);
        audit.sample(*g,[&](P p){
            float x=dot(p.flat()-q,u),out=dot(p.flat()-q,v);
            float h=p.y-world.ground(p.flat());
            if(h<2.4f)wallGap=min(wallGap,max(lo-x,x-hi));
            if(out>1.06f&&j==1)blue=min(blue,h);
            if(out>1.06f&&j==3)brown=min(brown,h);
            if(j==3&&x<-1.f&&p.y-world.ground(q)<1.2f)displayOut=max(displayOut,out);
            if(j==3&&fabsf(x-bay*.5f+.459f)<.20f&&h<.8f&&out<.38f){
                coverDepth=max(coverDepth,out);
                if(fabsf(out-.374f)<.001f)
                    coverEnds|=x<bay*.5f-.459f?1:2;
            }
            if(x>bay*.5f+.21f||x<-.5f*bay||out>1.37f)++errors;
        });
        if(j==3){
            if(paper!=4||bowls!=54||lo-displayRight<.60f||
               displayOut<.2179f||displayOut>.219f)++errors;
            std::cout<<"Leaders lower strip "<<paper<<" bowls "<<bowls
                     <<" leaf gap "<<lo-displayRight<<" front "<<displayOut<<'\n';
            // At the east end the notice case is the only new blocker.
            // Resolve the clearance against the constructed leaf, not
            // the nominal centre of the shop.
            const V p=f.pts[3]-u*.852f+v*.364f;
            const float caseGap=bay*.5f-1.024f-hi;
            auto notice=std::make_unique<World>();
            notice->terrain=world.terrain;
            leaders::noticeCase({*notice,q,u,world.ground(q)+.036f},bay*.5f-.459f);
            int stops=0,vents=0,menu=0;
            for(const auto& b:world.barriers)
                if((b.a-p+u*.172f).len()<.0002f&&(b.b-p-u*.172f).len()<.0002f&&b.r==0)++stops;
            float loCase=1,hiCase=-1,front=-1;
            for(const auto& [key,b]:notice->batches)for(const auto& t:b.vert){
                V delta=t.p.flat()-p;
                float a=dot(delta,u),z=dot(delta,v);
                if(t.color==Paint(0x494f50,Metal).code())++vents;
                if(t.color==Paint(0xbc8a76,Panels).code())++menu;
                if(t.p.y-world.ground(p)<1.39f&&fabsf(a)>.1722f)++errors;
                front=max(front,z);
                if(fabsf(z)<.0002f){loCase=min(loCase,a);hiCase=max(hiCase,a);}
            }
            if(stops!=1||caseGap<.09f||vents!=24||menu!=4||fabsf(front)>.0002f||
               fabsf(loCase+.172f)>.0002f||fabsf(hiCase-.172f)>.0002f||
               world.clear(p+v*.289f,.29f)||!world.clear(p+v*.291f,.29f))++errors;
            std::cout<<"Leaders notice gap "<<caseGap<<" front error "<<front<<" lines "<<stops
                     <<" vent vertices "<<vents<<" menu "<<menu<<'\n';
            for(int i:{0,1}){
                V p=f.pts[3]-u*(i?.118f:.73f)+v*(i?.72f:.67f);
                int lines=0,lids=0;
                for(const auto& b:world.barriers)
                    if(fabsf(b.r-.265f)<.0001f&&(b.a-p+u*.046f).len()<.001f&&
                       (b.b-p-u*.046f).len()<.001f)++lines;
                const auto top=Paint(i?0x717170u:0xdf9462u,Plain).code();
                for(const auto& [key,mesh]:world.batches){
                    if((mesh.center-q).len()>80)continue;
                    for(const auto& t:mesh.vert)
                        if(t.color==top&&(t.p.flat()-p).len()<.36f)++lids;
                }
                if(lines!=(fixedBins?1:0)||(lids>0)!=(fixedBins!=0))++errors;
            }
        }
        if(j==1){
            if(surround!=16||bladeFront!=18||bladeBack!=18)++errors;
            std::cout<<"Leaders grille rim "<<surround<<" folds "<<bladeFront
                     <<"/"<<bladeBack<<'\n';
            int endsSeen=0;
            for(const auto& [key,mesh]:world.batches){
                if((mesh.center-q).len()>80)continue;
                for(const auto& t:mesh.vert){
                    V offset=t.p.flat()-q;
                    if(t.color!=Paint(0x2664bc,Sunshade).code()||
                       fabsf(dot(offset,v)-1.33f)>.002f||fabsf(dot(offset,u))>bay*.5f)continue;
                    ++endsSeen;
                    blue=min(blue,t.p.y-world.ground(t.p.flat()));
                }
            }
            if(endsSeen<6)++errors;
        }
        for(float shift:{-.30f,0.f,.30f}){
            V centre=q+u*((lo+hi)*.5f+shift);
            audit.walk(centre+v*.76f,centre+v*3.56f,100,.29f);
        }
    }
    for(const auto& b:g->barriers)if(world.clear((b.a+b.b)*.5f,.05f))++errors;
    std::cout<<"Leaders fixed bins "<<fixedBins<<" cover ends "<<coverEnds<<" depth "<<coverDepth<<'\n';
    check(coverEnds==3&&fabsf(coverDepth-.374f)<.001f,"Leaders pier cover lost or moved");
    check(count==3&&g->barriers.size()==3+fixedBins&&g->lights.empty()&&steps==1800,"Leaders leaf count or cases");
#if __has_include("../../src/mobility/northshops.hpp")
    mobility::northshops::Lane lane(world);
    leaders::streetTrees(*g,lane);
    if(g->grove.size()!=2)++errors;
    for(const auto& t:g->grove){
        V p=t.pose.p.flat();
        if(world.clear(p,.08f)||std::count_if(world.grove.begin(),world.grove.end(),[&](const auto& tree){
            return (tree.pose.p.flat()-p).len()<.6f;
        })!=1)++errors;
    }
    float drive=100,spare=100;
    int edges=0;
    for(const auto& c:lane.cuts)if(c.id==108||c.id==103){
        ++edges;
        for(const auto& b:g->barriers)for(V p:{b.a,b.b})
            drive=min(drive,(lane.along(p)-c.s)*(c.id==108?1.f:-1.f)-c.half-b.r);
    }
    for(float z:{1.5f,2.06f,2.94f}){
        audit.walk(lane.kerb(47.96f,1,z),lane.kerb(63.38f,1,z),400,.29f);
        for(auto& b:g->barriers)for(V p:{b.a,b.b})
            spare=min(spare,(lane.kerb(lane.along(p),1,z)-p).len()-b.r-.29f);
    }
    std::cout<<"Leaders lane reserve "<<spare<<" drive "<<drive<<'\n';
    check(edges==2&&drive>.04f&&spare>.32f&&steps==4200,"Leaders kerb trees or bins");
    // The approach to the rear box starts closer to the kerb than
    // the through walk. Derive it from the actual scooter collision hull.
    for(const auto& body:world.barriers){
        if(fabsf(body.r-.2916f)>.001f)continue;
        V axle=(body.a+body.b)*.5f;
        if((axle-lane.kerb(60.f,1)).len()>2.f)continue;
        V axis=(body.b-body.a).unit();
        V wait=axle-axis*.72f+axis.left()*.73f;
        float clearance=10;
        for(const auto& t:g->grove)clearance=min(clearance,(wait-t.pose.p.flat()).len()-.157f-.29f);
        std::cout<<"Leaders rear box spare "<<clearance<<'\n';
        check(world.validSpawn(wait)&&clearance>.05f,"tree beside delivery box");
    }
#endif
    std::cout<<"Leaders leaves "<<count<<" side "<<wallGap<<" blue "<<blue<<" brown "<<brown<<" walk "<<steps
             <<" blocked "<<blocked<<" markers "<<marks<<" tris "<<tris<<" errors "<<errors<<'\n';
    check(!blocked&&!errors&&marks>=16&&tris<2000&&wallGap>.065f&&min(blue,brown)>2.47f&&
          max(blue,brown)<3.f,"Leaders row clearance");
}

void lohasConnectionCheck(){
    using namespace places;
    if(!world.localBuildings)return;
    const auto& f=world.find(85);
    const auto& other=world.find(93);
    V a=f.pts[1],opposite=other.pts[0],u=(a-f.pts[0]).unit(),v=-u.left();
    FixtureAudit audit;
    auto& [errors,blocked,steps,tris,marks]=audit;
    auto g=std::make_unique<World>();
    g->terrain=world.terrain;
    lohasConnections(*g,a,u);
    float drive=100,spare=100;
    int tips[4]{};
    auto row=apronRow(world,f,u,(a-f.pts[0]).len());
    V axis=f.pts[0]+u*row.centre;
    audit.sample(*g,[&](P p){
        float x=dot(p.flat()-a,u),z=dot(p.flat()-a,v),h=p.y-world.ground(p.flat());
        if(x< -1.08f||x>.19f||z<.54f||z>1.13f||h>1.01f||h<-.09f)++errors;
        drive=min(drive,dot(p.flat()-axis,u)-row.half);
        spare=min(spare,1.66f-z-.29f);
        // Count the centre of each cap independently of the adjacent pipe rim.
        for(int i=0;i<4;++i){
            V origin=a+u*(-.923f+.341f*i)+v*.624f;
            if((p.flat()-origin-v*.217f).len()<.001f&&
               fabsf(p.y-world.ground(origin)-.868f)<.001f)++tips[i];
        }
    });
    if(g->barriers.size()!=3||!g->lights.empty())++errors;
    for(auto& b:g->barriers){
        int n=0;
        for(auto& c:world.barriers)
            if((c.a-b.a).len()<.001f&&(c.b-b.b).len()<.001f&&fabsf(c.r-b.r)<.001f)++n;
        if(n!=1||world.clear((b.a+b.b)*.5f,.01f))++errors;
    }
    for(float z:{1.66f,2.12f,2.66f})audit.walk(a+v*z-u*2.83f,a+v*z+u*3.26f,156,.29f);
    for(bool east:{true,false}){
        V p=east?a:opposite,t=((east?f.pts[2]:other.pts.back())-p).unit();
        V n=t.left();
        if(dot(n,(east?opposite:a)-p)<0)n=-n;
        float lo=100,hi=-100;
        int ends=0;
        for(auto& [key,b]:world.batches){
            if((b.center-p).len()>80)continue;
            for(auto& m:b.vert){
                if(m.color>>24!=Shop)continue;
                V d=m.p.flat()-p;
                float x=dot(d,t);
                if(x<.6f||x>4.45f||fabsf(dot(d,n)-leafOffset)>.002f)continue;
                ++ends;lo=min(lo,x);hi=max(hi,x);
            }
        }
        if(ends!=4||fabsf(hi-lo-1.91f)>.006f){++errors;continue;}
        V sill=p+t*((lo+hi)*.5f)+n*leafOffset;
        for(float x:{-.4f,0.f,.4f})audit.walk(sill+n*.56f+t*x,sill+n*1.66f+t*x,40,.29f);
        audit.walk(p+n*.91f-v*3.41f,p+n*.91f+v*1.94f,134,.29f);
    }
    for(int n:tips)if(n!=1)++errors;
    std::cout<<"Valve tips "<<tips[0]<<'/'<<tips[1]<<'/'<<tips[2]<<'/'<<tips[3]
             <<" drive "<<drive<<" spare "<<spare<<" walk "<<steps
             <<" blocked "<<blocked<<" marks "<<marks<<" tris "<<tris<<" errors "<<errors<<'\n';
    check(drive>.91f&&spare>.21f&&steps==1952&&!errors&&!blocked&&marks>12&&tris<1100,
          "paired garage outlets, side doors and through paths");
}

void dinerRailCheck(){
    using namespace places;
    if(!world.localBuildings)return;
    const auto& f=world.find(80);
    V a=f.pts[4],d=f.pts[5]-a,u=d.unit(),v=-u.left();
    auto row=apronRow(world,f,u,d.len());
    V q=a+u*((row.edge(1,d.len())+row.edge(2,d.len()))*.5f);
    auto g=std::make_unique<World>();
    g->terrain=world.terrain;
    dinerRail(*g,q,u);
    FixtureAudit audit;
    float opening=10,mat=10;
    audit.sample(*g,[&](P p){
        V t=p.flat()-q;
        float x=dot(t,u),out=dot(t,v);
        opening=min(opening,dot(p.flat()-a,u)-row.centre-row.half);
        mat=min(mat,-.625f-x);
        if(out<.22f||out>.544f)++audit.errors;
    });
    int print=0,rail=0;
    for(auto& [key,b]:g->batches)for(auto& t:b.vert)
        if(t.color==Paint(0xe5e0d3,Plain).code())++print;
    for(auto& wall:world.barriers)
        if((wall.a-(q-u*1.678f+v*.466f)).len()<.001f&&
           (wall.b-(q-u*.754f+v*.466f)).len()<.001f&&fabsf(wall.r-.073f)<.001f)++rail;
    for(float x:{-.28f,0.f,.28f})
        audit.walk(q+u*x+v*.56f,q+u*x+v*3.6f,76,.29f);
    audit.walk(q-u*2.25f+v*.965f,q+v*.965f,75,.29f);
    std::cout<<"Diner plates "<<print<<" rail "<<rail<<" garage "<<opening<<" mat "<<mat
             <<" steps "<<audit.steps<<" blocked "<<audit.blocked<<" tris "<<audit.tris
             <<" errors "<<audit.errors<<'\n';
    check(!audit.errors&&!audit.blocked&&audit.steps==606&&audit.marks>=6&&audit.tris<580&&
          g->lights.empty()&&rail==1&&print==12&&opening>.44f&&mat>.05f,"diner rail or door gap");
}

// Audit only the new castings, keeping the rail envelope and walk unchanged.
void dinerHydrantCheck(){
    using namespace places;
    if(!world.localBuildings)return;
    const auto& f=world.find(80);
    V a=f.pts[4],d=f.pts[5]-a,u=d.unit(),v=-u.left();
    auto row=apronRow(world,f,u,d.len());
    const V q=a+u*((row.edge(1,d.len())+row.edge(2,d.len()))*.5f);
    const V foot=q-u*1.815f+v*.550f,back=q-u*1.855f+v*.335f,tip=back+v*.152f;
    const float datum=world.ground(foot)+.032f;
    auto g=std::make_unique<World>();
    g->terrain=world.terrain;
    dinerHydrant(*g,q,u);
    FixtureAudit audit;
    float rim=10,front=10,low=10,high=-10;
    int flange=0,curve=0;
    audit.sample(*g,[&](P p){
        V t=p.flat(),r=t-q;
        rim=min(rim,dot(t-a,u)-row.centre-row.half);
        front=min(front,.965f-dot(r,v)-.29f);
        const float body=(t-foot).len(),pipe=(t-nearest(t,back,tip)).len();
        if(body>.1051f&&pipe>.0581f)++audit.errors;
        if(body<.08f){
            low=min(low,p.y-datum);
            high=max(high,p.y-datum);
            if(fabsf(p.y-datum-.012f)<.0002f&&fabsf(body-.071f)<.0002f)++flange;
        }
        if(pipe<.046f&&p.y>world.ground(back)+.68f)++curve;
    });
    int posts=0,bends=0;
    for(auto& b:world.barriers){
        if((b.a-foot).len()<.0002f&&(b.b-foot).len()<.0002f&&fabsf(b.r-.105f)<.0001f)++posts;
        if((b.a-back).len()<.0002f&&(b.b-tip).len()<.0002f&&fabsf(b.r-.058f)<.0001f)++bends;
    }
    const float walk=.965f-dot(foot-q,v)-.105f-.29f;
    bool contact=!world.clear(foot+v*.392f,.29f)&&world.validSpawn(foot+v*.398f);
    std::cout<<"Diner hydrant rim "<<rim<<" front "<<front<<" walk "<<walk
             <<" posts "<<posts<<" bends "<<bends<<" flange "<<flange<<" curve "<<curve
             <<" contact "<<contact<<" tris "<<audit.tris<<" errors "<<audit.errors<<'\n';
    check(!audit.errors&&audit.marks>=8&&audit.tris<650&&g->lights.empty()&&
          posts==1&&bends==1&&g->barriers.size()==2&&contact&&walk>.019f&&
          low<-.032f&&high>.58f&&flange>=12&&curve>=20&&rim>.29f&&front>.019f,
          "diner hydrant support, outline or contact");
}

void passageAlertCheck(){
    using namespace places;
    if(!world.localBuildings)return;
    for(int id:{78,80}){
        const bool high=id==80;
        const auto& f=world.find(id);
        int i=high?4:1;
        V a=f.pts[i],edge=f.pts[(i+1)%f.pts.size()]-a,u=edge.unit(),v=-u.left();
        auto row=apronRow(world,f,u,edge.len());
        float side=high?-1.f:1.f;
        V p=a+u*row.centre,face=p+v*.245f,jamb=face+u*(side*row.half);
        float y=world.ground(p);
        auto g=std::make_unique<World>();
        g->terrain=world.terrain;
        passageAlert(*g,face,u,y,row.half,high);
        FixtureAudit audit;
        auto& [errors,blocked,steps,tris,marks]=audit;
        float projection=0,nearest=10;
        int front=0,flank=0,red=0,lining=0;
        audit.sample(*g,[&](P vertex){
            V d=vertex.flat()-jamb;
            float x=dot(d,u)*side,z=dot(d,v),h=vertex.y-y;
            if(x<.009f||x>.61f||z<0||h<.20f||h>(high?2.15f:1.27f))++errors;
            if(z>.122f)nearest=min(nearest,x);
            projection=max(projection,z);
        });
        for(auto& [key,b]:g->batches)for(const auto& t:b.vert){
            if(t.color==Paint(0xf5f1df,Plain).code()){
                if(dot(t.n.flat(),-v)>.999f)++front;
                if(dot(t.n.flat(),u*side)>.999f)++flank;
            }
            if(t.color==Paint(0x931f29,CarPaint).code())++red;
        }
        V run=(u.left()+u*(high?.0512f:.0594f)).unit();
        for(auto& [key,b]:world.batches){
            if((b.center-p).len()>80)continue;
            for(const auto& t:b.vert){
                if(t.color!=Paint(0x716b6c,Granite).code())continue;
                V d=t.p.flat()-jamb;
                if(dot(d,run)<0||dot(d,run)>.91f||fabsf(dot(d,run.left()))>.1f)continue;
                if(fabsf(dot(d,run.left())*side+.013f)>.001f)++errors;
                ++lining;
            }
        }
        std::cout<<"Alert "<<id<<" text "<<front<<"/"<<flank<<" red "<<red<<" lining "<<lining
                 <<" rim "<<nearest<<" depth "<<projection<<" tris "<<tris
                 <<" marks "<<marks<<" errors "<<errors<<'\n';
        check(!errors&&front>=130&&flank==front&&red>=18&&lining==4&&nearest>(high?.149f:.305f)
              &&fabsf(projection-(high?.361f:.183f))<.001f&&marks>8&&tris<490
              &&g->lights.empty()&&g->barriers.empty(),"paired exit sign, projection or inner lining");
    }
}

void northExitCheck(){
    using namespace places;
    if(!world.localBuildings)return;
    for(int id:{85,93}){
        const auto& f=world.find(id);
        V a=f.pts[0],edge=f.pts[1]-a,u=edge.unit(),v=-u.left();
        auto row=apronRow(world,f,u,edge.len());
        const bool tower=id==93;
        V p=a+u*row.centre,face=p+v*.245f;
        float y=world.ground(p),side=tower?-1.f:1.f;
        auto g=std::make_unique<World>();
        g->terrain=world.terrain;
        departure::northAlert(*g,face,u,y,tower,row.half);
        FixtureAudit audit;
        auto& [errors,blocked,steps,tris,marks]=audit;
        float clear=10,spare=10;
        int front=0,flank=0,red=0,inside=0;
        audit.sample(*g,[&](P vertex){
            V d=vertex.flat()-face;
            float x=dot(d,u)*side-row.half,z=dot(d,v);
            clear=min(clear,x);
            if(x<.009f||x>1.45f||z<-.014f||z>.302f||vertex.y>y+2.99f)++errors;
            if(!tower)spare=min(spare,(vertex.flat()-(f.pts[1]-u*1.44f+v*1.33f)).len());
        });
        for(auto& [key,b]:g->batches)for(const auto& t:b.vert){
            if(t.color==Paint(0xf5f1df,Plain).code()){
                // World::face winds along the lettering axis then up.
                if(dot(t.n.flat(),-v)>.999f)++front;
                if(dot(t.n.flat(),-u)>.999f)++flank;
            }
            if(t.color==Paint(0x9d1827,CarPaint).code())++red;
        }
        // Test the actual reveal, along its splayed run, not a square
        // bounding box. Neither sign face may extend into the opening.
        V jamb=face-u*row.half,along=(u.left()+u*(tower?.0645f:.0453f)).unit();
        for(auto& [key,b]:world.batches){
            if((b.center-p).len()>80)continue;
            for(const auto& t:b.vert){
                if(t.color!=Paint(tower?0x80242eu:0x652737u,Steel).code())continue;
                V d=t.p.flat()-jamb;
                if(fabsf(dot(d,along.left()))>.05f||dot(d,along)<0||dot(d,along)>.91f)continue;
                if(dot(d,along.left())<.004f)++errors;
                ++inside;
            }
        }
        for(float z:{1.66f,2.12f,2.66f})
            audit.walk(p-u*(row.half+.89f)+v*z,p+u*(row.half+.89f)+v*z,150,.29f);
        std::cout<<"Alert "<<id<<" text "<<front<<"/"<<flank<<" red "<<red<<" inside "<<inside
                 <<" rim "<<clear<<" steps "<<steps<<" blocked "<<blocked<<" tris "<<tris
                 <<" marks "<<marks<<" errors "<<errors<<'\n';
        check(!errors&&!blocked&&steps==900&&front>=130&&flank==front&&red>=20&&inside==4&&spare>.88f&&
              marks>14&&tris<530&&g->lights.empty()&&g->barriers.empty(),"garage warning, inner wall or kerb clearance");
    }
}

void pickupFanCheck(){
    using namespace places;
    if(!world.localBuildings)return;
    const auto& f=world.find(103);
    const V a=f.pts[2],edge=f.pts[3]-a,u=edge.unit(),v=-u.left();
    const float bay=edge.len()*.5f;
    const V mid=a+u*(1.5f*bay);
    auto g=std::make_unique<World>();
    g->terrain=world.terrain;
    city::pickupFan({*g,mid,u,world.ground(mid)+.036f},layout(bay,-1,false,1));
    FixtureAudit audit;
    float left=100,right=0,outside=0;
    int hose=0,guard=0,feet=0;
    audit.sample(*g,[&](P p){
        V d=p.flat()-a;
        float x=dot(d,u),z=dot(d,v),h=p.y-world.ground(p.flat())-.071f;
        left=min(left,x);right=max(right,x);outside=max(outside,z);
        if(x<17.76f||x>18.20f||z<.134f||z>.511f||h<-.018f||h>.83f)++audit.errors;
        if(h>.47f&&z<.31f)++hose;
        if(h>.035f&&z>.484f)++guard;
        if(h<.009f){
            if(z<.245f||z>.46f||h>.003f)++audit.errors;
            ++feet;
        }
    });
    int sides=0;
    for(const auto& line:g->barriers){
        int matches=0;
        for(const auto& b:world.barriers)
            if((b.a-line.a).len()<.0002f&&(b.b-line.b).len()<.0002f&&b.r==0)++matches;
        if(matches==1)++sides;
    }
    const V p=a+u*17.9795f;
    bool stop=!world.clear(p+v*.797f,.29f)&&world.validSpawn(p+v*.805f);
    float orange=left-17.432f-.191f,barrel=18.50f-.21f-right;
    std::cout<<"Pickup fan left "<<left<<" right "<<right<<" depth "<<outside<<" crate "<<orange
             <<" barrel "<<barrel<<" feet "<<feet<<" guard "<<guard<<" hose "<<hose<<" stop "<<stop
             <<" sides "<<sides<<" tris "<<audit.tris<<" errors "<<audit.errors<<'\n';
    check(!audit.errors&&g->lights.empty()&&g->barriers.size()==4&&sides==4&&stop&&
          left<17.80f&&right>18.16f&&orange>.136f&&barrel>.09f&&feet>=8&&guard>=32&&hose>=16&&
          audit.tris<370&&audit.marks>=6,"City Plus June fan envelope or access");
}

void cityFrontCheck(){
    using namespace places;
    if(!world.localBuildings)return;
    const auto& f=world.find(103);
    V a=f.pts[2],edge=f.pts[3]-a,u=edge.unit(),v=-u.left();
    float bay=edge.len()*.5f;
    FixtureAudit audit;
    auto& [errors,blocked,steps,tris,marks]=audit;
    int glass=0,hatch=0;
    float crateMargin=10,sillLeft=99,sillRight=0,newGap=10;
    for(int j=0;j<2;++j){
        auto g=std::make_unique<World>();
        g->terrain=world.terrain;
        V mid=a+u*((j+.5f)*bay);
        auto front=layout(bay,-1,false,1);
        if(j){
            front.left+=1.52f;
            front.centre=(front.left+front.right)*.5f;
            front.width=2.32f;
        }
        const services::Wall wall{*g,mid,u,world.ground(mid)+.036f};
        if(j)city::serviceWall(wall,front);
        else city::darkWindows(wall,front);
        if(!g->barriers.empty()||!g->lights.empty())++errors;
        // Check the generating bay's lintel, including the shared pier
        // which projects past the seam between the two bays.
        audit.sample(*g,[&](P p){
            float x=dot(p.flat()-a,u),z=dot(p.flat()-a,v),h=p.y-wall.level;
            if(x<.28f||x>edge.len()-.11f||z>.321f||h>3.111f||h<-.094f)++errors;
            if(j&&x>16.4f&&z>.218f&&h>.99f&&h<1.94f){
                sillLeft=min(sillLeft,x);
                sillRight=max(sillRight,x);
            }
            if(x>16.31f&&fabsf(z-.23f)<.001f)++hatch;
            if(x<9.4f&&fabsf(z-.165f)<.001f)++glass;
        });
        // A long panel can span a whole stack without any vertex inside
        // its footprint. Include every overlapping triangle at full depth.
        for(auto& [key,b]:g->batches)for(size_t k=0;k+2<b.idx.size();k+=3){
            float l=99,r=-99,depth=-99;
            for(int n=0;n<3;++n){
                V d=b.vert[b.idx[k+n]].p.flat()-a;
                l=min(l,dot(d,u));r=max(r,dot(d,u));
                depth=max(depth,dot(d,v));
            }
            if(l<13.36f&&r>11.62f)crateMargin=min(crateMargin,.815f-.136f-depth);
            if(l<17.64f&&r>16.40f)newGap=min(newGap,.677f-.136f-depth);
        }
        int leaf=0;
        for(auto& [key,b]:world.batches)for(const auto& t:b.vert){
            if(t.color>>24!=Shop)continue;
            V delta=t.p.flat()-mid;
            float x=dot(delta,u),z=dot(delta,v);
            if(fabsf(x)>bay*.5f||fabsf(z)>.2f)continue;
            if(fabsf(z-leafOffset)>.002f||fabsf(fabsf(x-front.centre)-front.width*.5f)>.003f)++errors;
            ++leaf;
        }
        if(leaf!=4)++errors;
        V door=mid+u*front.centre;
        if(j)check(fabsf(dot(door-a,u)-15.070f)<.01f&&fabsf(front.width-2.32f)<.001f,
                   "City Plus lobby alignment");
        for(float x:{-.54f,0.f,.54f})
            audit.walk(door+u*x+v*.62f,door+u*x+v*2.72f,70,.29f);
    }
    audit.walk(a+u*10.55f+v*1.86f,a+u*16.92f+v*1.86f,160,.29f);
    audit.walk(a+u*16.92f+v*1.86f,a+u*18.78f+v*1.86f,64,.29f);
    std::cout<<"City pickup "<<sillLeft<<" to "<<sillRight<<" wall "<<newGap<<'\n';
    check(sillLeft>=17.69f&&sillRight<=18.77f&&sillRight-sillLeft>1.03f&&
          sillLeft-17.432f-.191f>.066f&&newGap>.30f&&newGap<1.f&&crateMargin<1.f,
          "City Plus pickup frame and stacks");
    std::cout<<"City front smoked "<<glass<<" hatch "<<hatch<<" crate gap "<<crateMargin
             <<" steps "<<steps<<" blocked "<<blocked<<" tris "<<tris<<" marks "<<marks<<" errors "<<errors<<'\n';
    check(glass>=8&&hatch==4&&crateMargin>.45f&&!errors&&!blocked&&steps==1288&&marks>=8&&
          tris<530,"City Plus fixed glazing, parcel window or door clearance");
}

void pipeCornerCheck(){
    using namespace places;
    if(!world.localBuildings)return;
#if __has_include("../../src/mobility/plaza_bins.hpp")
    constexpr int fixedBins=0;
#else
    constexpr int fixedBins=2;
#endif
    const auto& ip=world.find(116);
    const auto& leaders=world.find(108);
    V a=ip.pts[4],in=(ip.pts[0]-a).unit(),across=-in.left();
    PipeCorner site{a,in};
    FixtureAudit audit;
    auto& [errors,blocked,steps,tris,marks]=audit;
    auto g=std::make_unique<World>();
    g->terrain=world.terrain;
    g->localBuildings=true;
    serviceCorner(*g,site);
    float margin=100,drive=100;
    if(g->barriers.size()!=fixedBins)++errors;
    for(int i:{0,1}){
        const V p=site.bin(i);
        int lines=0,lids=0;
        for(const auto& b:world.barriers)
            if((b.a-p+in*.056f).len()<.001f&&(b.b-p-in*.056f).len()<.001f&&
               fabsf(b.r-.258f)<.0001f)++lines;
        const auto lid=Paint(i?0xd4474cu:0xc48154u,Plain).code();
        for(const auto& [key,b]:world.batches){
            if((b.center-p).len()>80)continue;
            for(const auto& t:b.vert)
                if(t.color==lid&&(t.p.flat()-p).len()<.36f)++lids;
        }
        if(lines!=(fixedBins?1:0)||(lids>0)!=(fixedBins!=0)||
           (fixedBins&&world.clear(p,.04f)))++errors;
    }
    int panels=0;
    for(bool rose:{true,false}){
        const auto& f=rose?ip:leaders;
        int k=rose?3:2;
        V edge=f.pts[k+1]-f.pts[k],u=edge.unit(),v=-u.left();
        auto row=apronRow(world,f,u,edge.len());
        V axis=f.pts[k]+u*row.centre,face=axis+v*.245f;
        if(rose)audit.sample(*g,[&](P p){
            V t=p.flat()-a;
            if(p.y-world.ground(p.flat())<2.4f)
                margin=min(margin,.77f-.29f-dot(t,across));
            drive=min(drive,dot(p.flat()-axis,u)-row.half);
        });
        g->batches.clear();
        pierWear({*g,face,u,world.ground(axis)},row.half,rose);
        audit.sample(*g,[&](P p){
            float x=dot(p.flat()-axis,u)*(rose?1.f:-1.f);
            if(x<row.half+.07f||x>(rose?edge.len()-row.centre:row.centre))++errors;
            ++panels;
        });
    }
    // Match the front of the shoe to the one segment used by moving bins.
    const V edge=a-ip.pts[3],u=edge.unit(),v=-u.left();
    const auto row=apronRow(world,ip,u,edge.len());
    const V axis=ip.pts[3]+u*row.centre;
    const V front=ip.pts[3]+u*(edge.len()*.845f+2.50f+.777f)+v*.297f;
    g->batches.clear();
    plazaMarker({*g,axis+v*.245f,u,world.ground(axis)},row.half);
    float loEdge=1,hiEdge=-1,reach=-1;
    audit.sample(*g,[&](P p){
        V delta=p.flat()-front;
        float x=dot(delta,u),z=dot(delta,v);
        reach=max(reach,z);
        if(fabsf(x)>.1152f||z>.0002f)++errors;
        if(fabsf(z)<.0002f){loEdge=min(loEdge,x);hiEdge=max(hiEdge,x);}
    });
    int lines=0;
    for(const auto& b:world.barriers)
        if((b.a-front+u*.115f).len()<.0002f&&(b.b-front-u*.115f).len()<.0002f&&b.r==0)++lines;
    check(lines==1&&g->barriers.size()==fixedBins+1&&fabsf(reach)<.0002f&&
          loEdge<-.1148f&&hiEdge>.1148f,"I Plaza marker collision or footprint");
    std::cout<<"I Plaza fixed bins "<<fixedBins<<" marker lines "<<lines<<" edges "
             <<loEdge<<" "<<hiEdge<<" front error "<<reach<<'\n';
    // Both door leaves face the service gap. Derive their actual sills
    // from the two sides, not from the locations of the front shops.
    for(bool rose:{true,false}){
        V corner=rose?a:leaders.pts[2],u=rose?in:(leaders.pts[1]-corner).unit();
        V n=u.left()*(rose?-1.f:1.f);
        float lo=100,hi=-100;
        int endpoints=0;
        for(auto& [key,b]:world.batches){
            if((b.center-corner).len()>80)continue;
            for(auto& t:b.vert){
                if((t.color>>24)!=Shop)continue;
                V d=t.p.flat()-corner;
                float x=dot(d,u);
                if(x<.3f||x>6||fabsf(dot(d,n)-leafOffset)>.002f)continue;
                ++endpoints;lo=min(lo,x);hi=max(hi,x);
            }
        }
        if(endpoints!=4||fabsf(hi-lo-1.91f)>.006f){++errors;continue;}
        V sill=corner+u*((lo+hi)*.5f)+n*leafOffset;
        for(float x:{-.4f,0.f,.4f})audit.walk(sill+n*.56f+u*x,sill+n*1.43f+u*x,36,.29f);
    }
    for(float d:{.77f,1.2f,1.65f})audit.walk(a+across*d-in*2.1f,a+across*d+in*5.56f,200,.29f);
    std::cout<<"Between gap "<<margin<<" drive "<<drive<<" walk "<<steps<<" blocked "<<blocked
             <<" panels "<<panels<<" markers "<<marks<<" triangles "<<tris<<" errors "<<errors<<'\n';
    check(margin>.058f&&drive>.55f&&steps==1632&&!blocked&&!errors&&marks>=12&&panels>=96&&tris<1250,
          "paired garage service bins, side doors or trim");
}

void blackShopCheck(){
    using namespace places;
    if(!world.localBuildings)return;
    const auto& f=world.find(93);
    if(!tower::tower93(world,f))return;
    V d=f.pts[1]-f.pts[0],u=d.unit(),v=-u.left();
    auto row=apronRow(world,f,u,d.len());
    float start=row.edge(1,d.len()),bay=row.edge(2,d.len())-start;
    V a=f.pts[0]+u*start;
    auto leaf=EinsteinGlass::layout(bay);
    V door=a+u*(bay*.5f+leaf.centre)+v*(EinsteinGlass::offset+leafOffset);
    FixtureAudit audit;
    auto& [errors,blocked,steps,tris,marks]=audit;
    auto g=std::make_unique<World>();
    g->terrain=world.terrain;
    g->localBuildings=true;
    float y=world.ground(door)+.045f;
    tower::grille({*g,a,u,y},bay);
    int links=0,plate=0,glass=0;
    audit.sample(*g,[&](P p){
        float x=dot(p.flat()-a,u),z=dot(p.flat()-a,v);
        if(x<4.468f){
            if(fabsf(x-4.02f)>.194f||fabsf(z-.723f)>.002f)++errors;
            ++plate;
        }else if(x>bay-.035f||z>.501f)++errors;
        if(fabsf(z-.303f)<.001f)++links;
    });
    for(auto& [key,b]:world.batches){
        if((b.center-a).len()>80)continue;
        for(auto& t:b.vert){
            V p=t.p.flat()-a;
            if((t.color>>24)==Shop&&dot(p,u)>4.45f&&dot(p,u)<bay&&fabsf(dot(p,v))<1)++glass;
        }
    }
    for(float x:{-.29f,0.f,.29f}){
        V p=door+u*x;
        audit.walk(p+v*.59f,p+v*3.9f,110,.29f);
    }
    check(links>=384&&plate==4&&!glass&&marks>=12,"grille missing or phantom shop door");
    // Inspect the rendered vestibule, including the depth break at
    // each jamb. A room panorama behind any pane would light it again.
    g->batches.clear();
    einsteinPanels(*g,a+u*(bay*.5f),u,y,leaf);
    FixtureAudit panels;
    float reserve=10;
    panels.sample(*g,[&](P pt){
        V d=pt.flat()-a;
        float x=dot(d,u),z=dot(d,v);
        if(x<1.279f||x>3.572f||z<.51f||pt.y<y-.015f)++panels.errors;
        reserve=min(reserve,.655f+.093f-z);
    });
    int panes=0,sides=0,shop=0,rail=0,pull=0,expected=0,entryStops=0;
    const auto grip=Paint{0xd8d5ce,Steel}.code();
    for(const auto& [key,b]:g->batches)
        for(const auto& t:b.vert)expected+=t.color==grip;
    for(const auto& [key,b]:world.batches){
        if((b.center-a).len()>80)continue;
        for(const auto& t:b.vert){
            V d=t.p.flat()-a;
            float x=dot(d,u),z=dot(d,v),h=t.p.y-y;
            if(x<1.27f||x>3.56f||z<.50f||z>.75f||h<-.1f||h>3.16f)continue;
            if((t.color>>24)==Shop)++shop;
            if(t.color==Paint{0x303d47,Glass}.code()&&fabsf(z-.528f)<.001f)++panes;
            if(t.color==Paint{0x374752,Glass}.code()&&fabsf(z-.655f)<.001f)++sides;
            if(t.color==Paint{0xd7d3c9,Steel}.code()&&h>.10f&&h<.13f)++rail;
            if(t.color==grip){
                ++pull;
                if(fabsf(x-2.183f)>.023f||fabsf(z-.640f)>.023f||h<.76f||h>1.61f)++panels.errors;
            }
        }
    }
    const EinsteinGlass entry(a+u*(bay*.5f),u,bay);
    for(const auto& b:world.barriers)
        if((b.a-entry.knee).len()<.001f&&(b.b-entry.post).len()<.001f&&b.r==.093f)++entryStops;
    check(!panels.errors&&panels.marks>=4&&panels.tris<200&&reserve>.018f&&g->barriers.empty(),
          "93 vestibule mesh or collision envelope");
    check(panes==4&&sides==8&&!shop&&rail==12&&expected>=16&&pull==expected&&entryStops==1,
          "93 lobby glass, threshold, single pull or original stop");
    std::cout<<"Vestibule panes "<<panes<<"/"<<sides<<" shop "<<shop<<" rail "<<rail
             <<" pull "<<pull<<"/"<<expected<<" reserve "<<reserve<<" stop "<<entryStops
             <<" tris "<<panels.tris<<" errors "<<panels.errors<<'\n';
    g->batches.clear();
    towerPlinth(*g,a,u);
    float frame=10,doorGap=10,stop=10,minRise=10,maxRise=0;
    int feet=0,cap=0;
    const V pier=a+v*.54f;
    const V stopL=pier+u*3.67f,stopR=pier+u*4.34f;
    const float top=world.ground(a+u*4.02f+v*.939f)+.193f;
    audit.sample(*g,[&](P pt){
        V p=pt.flat();
        float x=dot(p-a,u),z=dot(p-a,v),h=pt.y-world.ground(p);
        frame=min(frame,x-3.564f);
        doorGap=min(doorGap,dot(p-door,u)-leaf.width*.5f);
        stop=min(stop,.143f+.29f-(p-nearest(p,stopL,stopR)).len());
        if(z<.684f||x>4.475f||h<-.007f||h>.25f)++errors;
        if(h<.001f){if(fabsf(h+.006f)>.001f)++errors;++feet;}
        if(fabsf(pt.y-top)<.0002f){
            ++cap;minRise=min(minRise,h);maxRise=max(maxRise,h);
        }
    });
    check(feet==6&&cap>=10&&minRise>.14f&&maxRise<.23f&&g->barriers.empty(),
          "tower plinth ground, cap or unexpected barrier");
    check(frame>.02f&&doorGap>.30f&&stop>.01f,"tower plinth beyond pier or across glass");
    std::cout<<"Plinth frame "<<frame<<" door "<<doorGap<<" stop "<<stop
             <<" rise "<<minRise<<"/"<<maxRise<<" feet "<<feet<<'\n';
#if __has_include("../../src/mobility/northshops.hpp")
    namespace ns=mobility::northshops;
    ns::Lane lane(world);
    tower::GrilleVerge verge(lane);
    g->batches.clear();
    tower::vergeFixtures(*g,verge);
    V meter=lane.kerb(38.755f,-1,.65f);
    for(V p:{verge.mast,verge.tree,meter})
        if(world.clear(p,.08f))++errors;
    int lines=0,lids=0,heads=0,flange=0,masts=0,trees=0;
    for(const auto& b:world.barriers){
        if((b.a-verge.bin+verge.u*.074f).len()<.0002f&&
           (b.b-verge.bin-verge.u*.074f).len()<.0002f&&b.r==.273f)++lines;
        if((b.a-verge.mast).len()<.0002f&&(b.b-verge.mast).len()<.0002f&&b.r==.184f)++masts;
        if((b.a-verge.tree).len()<.0002f&&(b.b-verge.tree).len()<.0002f&&b.r==.162f)++trees;
    }
    for(const auto& [key,b]:world.batches){
        if((b.center-verge.mast).len()>80)continue;
        for(const auto& t:b.vert){
            if(t.color==Paint(0xee8f55,Plain).code()&&(t.p.flat()-verge.bin).len()<.49f)++lids;
            float r=(t.p.flat()-verge.mast).len();
            if(r>.20f)continue;
            float h=t.p.y-world.ground(verge.mast);
            if(t.color==Paint(0x877d74,Steel).code()&&fabsf(h-.151f)<.0002f)++heads;
            if(t.color==Paint(0x6e6060,Metal).code()&&fabsf(h-.128f)<.0002f)++flange;
        }
    }
    check(masts==1&&trees==1&&heads==36&&flange==64,"grille mast foot or tree duplicated or missing");
#if __has_include("../../src/mobility/tower_bin.hpp")
    const ns::TowerBin site(lane);
    check(!lines&&!lids&&g->barriers.size()==2&&world.clear(site.bin,.423f),
          "static grille bin left under moving bin");
    // Probe the former footprint and the strip behind it without the
    // moving item. A stray static side or end must still fail the walk.
    int clearSteps=0;
    for(float side:{-.17f,0.f,.17f}){
        V prev=verge.bin+verge.u*side;
        for(int i=0;i<=20;++i){
            V p=verge.bin+verge.u*side+verge.u.left()*(.045f*(10-abs(i-10)));
            if(!world.clear(p,.29f)||(world.step(prev,p-prev)-p).len()>.003f)++errors;
            prev=p;++clearSteps;
        }
    }
    std::cout<<"Grille vacated steps "<<clearSteps<<'\n';
#else
    check(lines==1&&lids==24&&g->barriers.size()==3&&!world.clear(verge.bin,.08f),
          "legacy grille bin or collision missing");
#endif
    std::cout<<"Grille static lines "<<lines<<" lid vertices "<<lids<<" mast bolts "<<heads
             <<" flange "<<flange<<" mast "<<masts<<" tree "<<trees<<'\n';
    check(std::count_if(world.grove.begin(),world.grove.end(),[&](const auto& tree){
        return (tree.pose.p.flat()-verge.tree).len()<.35f;
    })==1,"grille tree count");
    float kerb=100,gap=100,end=0;
    for(auto& c:lane.cuts)if(c.id==93)end=c.s-c.half;
    audit.sample(*g,[&](P p){
        if(p.y>world.ground(p.flat())+2.35f)return;
        float s=lane.along(p.flat());
        float z=dot(lane.kerb(s,-1)-p.flat(),lane.base.u.left());
        kerb=min(kerb,z);gap=min(gap,1.50f-.29f-z);
        if(s>end-.61f||fabsf(s-lane.along(meter))<.37f)++errors;
    });
    check(kerb>.26f&&gap>.20f,"grille verge clearance");
    std::cout<<"Black kerb "<<kerb<<" clear "<<gap<<" drive "<<end-lane.along(verge.bin)<<'\n';
#if __has_include("../../src/mobility/tower_walk.hpp")
    // Measure the actual red cover and nearest guide edge. The square
    // border extends 22 percent beyond the radius of the red disc.
    int red=0;
    float lid=10,guide=10;
    for(const auto& [key,b]:world.batches){
        if((b.center-a).len()>80)continue;
        for(const auto& t:b.vert){
            V p=t.p.flat()-a;
            float x=dot(p,u),z=dot(p,v);
            if(x<0||x>6||z<0||z>8)continue;
            if(t.color==Paint{0xb5453f,Cover}.code()){
                ++red;lid=min(lid,3.588f-x-.22f*.311f);
            }
            if((t.color>>24)==Guide||(t.color>>24)==Tactile)guide=min(guide,z-.956f);
        }
    }
    check(red==4&&lid>.10f&&guide>.29f&&guide<10,"tower plinth cover or guide clearance");
    FixtureAudit passage;
    passage.walk(a+u*2.64f+v*1.32f,a+u*5.34f+v*1.32f,90,.29f);
    check(!passage.blocked&&passage.steps==180,"tower plinth frontage walk");
    std::cout<<"Plinth red "<<red<<" lid "<<lid<<" guide "<<guide
             <<" walk "<<passage.steps<<" blocked "<<passage.blocked<<'\n';
    for(const auto& c:lane.cuts)if(c.id==93){
        ns::TowerWalk walk(world,lane,c);
        auto at=[&](float s){
            return s<walk.end()?walk.guide(s):walk.at(s,ns::apronInset);
        };
        for(float z:{-.52f,0.f,.52f}){
            V shift=lane.base.u.left()*z;
            for(int i=0;i<96;++i){
                float delta=(end-.72f-ns::towerJoin)/96;
                audit.walk(at(ns::towerJoin+i*delta)+shift,at(ns::towerJoin+(i+1)*delta)+shift,6,.29f);
            }
        }
        audit.walk(at(lane.along(door)),door+v*.59f,134,.29f);
    }
    check(steps==4384,"tower three guide lines and lobby walk");
#endif
#endif
    std::cout<<"Black shop links "<<links<<" glass "<<glass<<" steps "<<steps<<" blocked "<<blocked
             <<" marks "<<marks<<" tris "<<tris<<" errors "<<errors<<'\n';
    check(!errors&&!blocked&&tris<1900,"grille fixtures or door clearance");
}

void platinumTrimCheck(){
#if __has_include("../../src/mobility/platinum.hpp")
    if(!world.localBuildings)return;
    namespace pt=mobility::platinum;
    const pt::Site s(world.find(70));
    const V origin=s.gate();
    const float base=world.ground(origin);
    int joints[2]{},lights[2]{},device=0,notice=0,plaque=0;
    const float head=places::platinumHead(world,world.find(70));
    constexpr float rows[]={-.97f,-3.5f,-5.81f};
    int bulbs[2][3]{},panels=0,stones=0,strip=0;
    float lane=10,rail=10,board=10;
    for(const auto& [id,b]:world.batches){
        if((b.center-origin).len()>55.f)continue;
        for(const auto& t:b.vert){
            V p=t.p.flat();
            float x=s.x(p)-pt::centre,d=s.z(p)-s.north,h=t.p.y-base;
            if(d<0&&d> -6.35f&&fabsf(x)<3.3f){
                if(t.color==Paint{0xd2d3c6,Bulb}.code()){
                    for(int i=0;i<3;++i)
                        if(fabsf(d-rows[i])<.076f&&fabsf(fabsf(x)-1.89f)<.556f&&
                           t.p.y>head-.197f&&t.p.y<head-.143f)++bulbs[x>0][i];
                }
                for(unsigned shade:{0xa69f93u,0x8e897fu,0x706e69u})
                    if(t.color==Paint{shade,Plain}.code()&&fabsf(t.p.y-head+.183f)<.001f)++panels;
            }
            if(fabsf(d-.318f)<.001f&&fabsf(x)<3.6f&&
               (t.color==Paint{0xaaa59e,Granite}.code()||t.color==Paint{0xb4aea8,Granite}.code()))++stones;
            if(t.color==Paint{0x336568,Metal}.code()&&x< -3.55f&&x> -3.59f&&
               d< -3.48f&&d> -3.82f)++strip;
            if(fabsf(x)<3.3f||fabsf(x)>4.6f||d< -1.7f||d>.6f)continue;
            int side=x>0;
            if(t.color==Paint{0xe3e1d0,Bulb}.code()&&h>3.12f&&h<3.56f){
                ++lights[side];
                continue;
            }
            if(t.color==Paint{0x20242b,Plain}.code()&&d>.04f&&d<.45f)
                ++joints[side];
            else if(t.color==Paint{0xe2e0d7,Metal}.code()&&x>3.48f&&x<3.58f&&h>2.28f&&h<2.41f)
                ++device;
            else if(t.color==Paint{0xc1c8cd,Plain}.code()&&x< -3.54f&&d<-.30f)
                ++notice;
            else if(t.color==Paint{0x266283,Metal}.code()&&x< -3.98f&&d>.47f)
                ++plaque;
            else if(t.color!=Paint{0xc3c8cb,Steel}.code()&&
                    t.color!=Paint{0x91b3c7,Plain}.code())continue;
            // Project onto the flared drive. At the mouth the east
            // guard starts at .55 m and the island board beyond 2.70 m.
            lane=min(lane,fabsf(x-.061f*max(0.f,d))-1.86f-1.05f);
            if(side)rail=min(rail,.55f-.048f-d);
            board=min(board,2.70f-d);
        }
    }
    check(joints[0]==72&&joints[1]==72&&lights[0]==24&&lights[1]==24,
          "platinum pier courses or existing lights");
    check(device==24&&notice==4&&plaque==4,"platinum fittings missing, mirrored or repeated");
    check(lane>.53f&&rail>.05f&&board>2.2f,"platinum trim intrudes on approach");
    for(auto& bank:bulbs)for(int n:bank)check(n==24,"platinum ceiling light missing or repeated");
    check(panels==72*4&&stones==7*4&&strip==4,"platinum ceiling, lintel or west trim missing");
    FixtureAudit audit;
    auto trim=std::make_unique<World>();
    places::platinumSoffit(*trim,s,head,base);
    float lightGap=10,wallGap=10,noticeGap=10,height=100;
    audit.sample(*trim,[&](P p){
        float x=fabsf(s.x(p.flat())-pt::centre),d=s.z(p.flat())-s.north;
        if(d<0&&x>3.3f){
            wallGap=min(wallGap,x-1.86f-1.05f);
            noticeGap=min(noticeGap,-d-1.572f);
        }else{
            if(d<0){
                for(float z:rows)lightGap=min(lightGap,fabsf(d-z)-.075f);
                if(p.y<head-.184f||p.y>head-.149f)++audit.errors;
            }
            height=min(height,p.y-world.ground(p.flat()));
        }
    });
    check(lightGap>.065f&&wallGap>.64f&&noticeGap>.045f&&height>5.f,
          "platinum liner overlaps a lamp, lane, notice or headroom");
    check(!audit.errors&&audit.tris<1000&&trim->barriers.empty(),"platinum soffit mesh or barrier");
    std::cout<<"Platinum ceiling "<<panels/4<<" panels "<<stones/4<<" stones "<<strip/4
             <<" strip, gaps to lights "<<lightGap<<" lane "<<wallGap<<" notice "<<noticeGap
             <<" height "<<height<<" tris "<<audit.tris<<" errors "<<audit.errors<<'\n';
    std::cout<<"Platinum trim joints "<<joints[0]+joints[1]<<" lamp vertices "<<lights[0]+lights[1]
             <<" device "<<device<<" notices "<<notice+plaque
             <<" lane "<<lane<<" rail "<<rail<<" board "<<board<<'\n';
#endif
}

void towerChamferCheck(){
    using namespace places;
    if(!world.localBuildings)return;
    const auto& f=world.find(93);
    if(!tower::tower93(world,f))return;
    V d=f.pts[2]-f.pts[1],u=d.unit(),v=-u.left(),mid=f.pts[1]+d*.5f;
    auto front=layout(d.len(),-1,false,1);
    int leaves=0,fixed=0,walk=0,blocked=0,errors=0,markers=0,tris=0;
    float margin=100,depth=0,overhead=100;
    for(auto& [key,b]:world.batches){
        if((b.center-mid).len()>80)continue;
        for(auto& t:b.vert){
            V p=t.p.flat()-mid;
            if(t.color>>24!=Shop||fabsf(dot(p,u))>d.len()*.5f)continue;
            float z=dot(p,v);
            if(fabsf(z-leafOffset)<.002f){
                ++leaves;
                if(fabsf(fabsf(dot(p,u)-front.centre)-front.width*.5f)>.002f)++errors;
            }else if(fabsf(z-.165f)<.002f)++fixed;
            else continue;
            unsigned room=9;
#if __has_include("../../src/shop_light.hpp")
            room|=shopDaylightShade;
#endif
            if((t.color&255u)!=room)++errors;
        }
    }
    for(int i=-3;i<=3;++i){
        V start=mid+u*(front.centre+i*.17f),p=start+v*.56f;
        for(int j=1;j<=60;++j){
            V q=start+v*(.56f+.04f*(30-abs(j-30)));
            blocked+=!world.clear(q,.29f)||!world.validSpawn(q)||(world.step(p,q-p)-q).len()>.003f;
            ++walk;p=q;
        }
    }
    auto g=std::make_unique<World>();
    g->terrain=world.terrain;
    tower::phoneChamfer({*g,mid,u,world.ground(mid)+.036f},front,f);
    for(auto& [key,b]:g->batches){
        auto it=world.batches.find(key);
        if(it==world.batches.end()){++errors;continue;}
        tris+=int(b.idx.size()/3);
        int k=0;
        for(auto& t:b.vert){
            V p=t.p.flat();
            float x=dot(p-mid,u),z=dot(p-mid,v),h=t.p.y-world.ground(p);
            if(z>.34f)overhead=min(overhead,h);
            if(h<2.3f){
                margin=min(margin,max(front.jamb(-1)-x,x-front.jamb(1)));
                depth=max(depth,z);
            }
            if(fabsf(t.n.len()-1.f)>.002f)++errors;
            if(k++%13==0){
                auto& actual=it->second.vert;
                if(!std::any_of(actual.begin(),actual.end(),[&](const Vertex& a){
                    return a.color==t.color&&(a.p-t.p).len()<.002f;
                }))++errors;
                ++markers;
            }
        }
    }
    std::cout<<"Tower 93 bevel leaf "<<leaves<<" fixed "<<fixed<<" walk "<<walk<<" blocked "<<blocked
             <<" margin "<<margin<<" depth "<<depth<<" headroom "<<overhead<<" triangles "<<tris
             <<" markers "<<markers<<" errors "<<errors<<'\n';
    check(leaves==4&&fixed==8&&walk==420&&!blocked&&margin>.08f&&depth<.30f&&overhead>2.3f,
          "phone chamfer glazing or clearance");
    check(!errors&&markers>16&&tris<500&&g->barriers.empty(),"phone chamfer mesh or new obstacle");
}

void towerNorthCheck(){
    using namespace places;
    if(!world.localBuildings)return;
    const auto& f=world.find(93);
    if(!tower::tower93(world,f))return;
    V d=f.pts[1]-f.pts[0],u=d.unit(),v=-u.left();
    float span=d.len()*.25f,margin=100;
    int leaves=0,walk=0,blocked=0,tris=0,errors=0,markers=0;
    auto step=[&](V& p,V q){
        blocked+=!world.clear(q,.29f)||!world.validSpawn(q)||(world.step(p,q-p)-q).len()>.003f;
        ++walk;p=q;
    };
    auto g=std::make_unique<World>();
    g->terrain=world.terrain;
    for(int i:{2,3}){
        V mid=f.pts[0]+u*(span*(i+.5f));
        auto front=layout(span,-1,false,i==2?1:0);
        for(auto& [key,b]:world.batches){
            if((b.center-mid).len()>80)continue;
            for(auto& t:b.vert){
                V p=t.p.flat()-mid;
                if(t.color>>24!=Shop||fabsf(dot(p,v)-leafOffset)>.002f||fabsf(dot(p,u))>span*.5f)continue;
                ++leaves;
                if(fabsf(fabsf(dot(p,u)-front.centre)-front.width*.5f)>.002f)++errors;
            }
        }
        for(int j=-3;j<=3;++j){
            V p=mid+u*(front.centre+j*.17f)+v*.56f;
            for(int k=1;k<=200;++k)
                step(p,mid+u*(front.centre+j*.17f)+v*(.56f+.044f*(100-abs(k-100))));
        }
        tower::northShop({*g,mid,u,world.ground(mid)+.036f},front,i==2);
        for(auto& [key,b]:g->batches)for(auto& t:b.vert){
            V p=t.p.flat()-mid;
            float x=dot(p,u);
            if(fabsf(x)>span*.5f||t.p.y-world.ground(t.p.flat())>2.24f)continue;
            margin=min(margin,max(front.jamb(-1)-x,x-front.jamb(1)));
            if(dot(p,v)>.36f)++errors;
        }
    }
    check(leaves==8&&walk==2800&&margin>.078f&&!blocked,"tower north shop fronts");
#if __has_include("../../src/mobility/northshops.hpp")
    mobility::northshops::Lane lane(world);
    tower::NorthVerge pad(lane);
    check(!world.clear(pad.box,.09f)&&!world.clear(pad.trunk,.09f),"missing verge collisions");
    check(std::count_if(world.grove.begin(),world.grove.end(),[&](const auto& tree){
        return (tree.pose.p.flat()-pad.trunk).len()<.35f;
    })==1,"north street tree count");
    tower::cabinet({*g,pad.box,-pad.u,world.ground(pad.box)});
    float kerb=100,gap=100;
    for(auto& [key,b]:g->batches)for(auto& t:b.vert){
        V p=t.p.flat();
        if((p-pad.box).len()>2)continue;
        float z=-dot(p-lane.kerb(lane.along(p),-1),lane.base.u.left());
        kerb=min(kerb,z);gap=min(gap,2.83f-.46f-.29f-z);
    }
    const float edgeGap=gap-(2.37f-1.50f);
    // Include the three avenue walks in addition to the turning guide.
    for(float z:{1.5f,2.12f,2.58f,2.37f,2.83f,3.29f}){
        V p=lane.kerb(18,-1,z);
        for(int j=1;j<=400;++j)step(p,lane.kerb(18+.04f*(200-abs(j-200)),-1,z));
    }
    check(walk==5200&&!blocked&&kerb>.25f&&gap>.58f&&edgeGap>.09f,
          "tower verge, road or tactile path");
    std::cout<<"Tower 93 vent kerb "<<kerb<<" guide spare "<<gap
             <<" edge spare "<<edgeGap
             <<" frontage "<<(f.pts[1]-lane.kerb(lane.along(f.pts[1]),-1)).len()<<'\n';
#endif
    for(auto& [key,b]:g->batches){
        auto it=world.batches.find(key);
        if(it==world.batches.end()){++errors;continue;}
        tris+=int(b.idx.size()/3);
        int k=0;
        for(auto& t:b.vert){
            if(!(fabsf(t.n.len()-1.f)<.002f))++errors;
            if(k++%31==0){
                auto& actual=it->second.vert;
                if(!std::any_of(actual.begin(),actual.end(),[&](const Vertex& a){
                    return a.color==t.color&&(a.p-t.p).len()<.002f;
                }))++errors;
                ++markers;
            }
        }
    }
    std::cout<<"Tower 93 north leaf "<<leaves<<" walk "<<walk<<" blocked "<<blocked<<" margin "<<margin
             <<" triangles "<<tris<<" markers "<<markers<<" errors "<<errors<<'\n';
    check(!errors&&markers>20&&tris<1500,"north shop and vent meshes");
}

void towerRiceCheck(){
    using namespace places;
    if(!world.localBuildings)return;
    const auto& f=world.find(93);
    if(!tower::tower93(world,f))return; // Checked in towerBankCheck.
    V d=f.pts[3]-f.pts[2],u=d.unit(),v=-u.left(),mid=f.pts[2]+d*.25f;
    auto front=layout(d.len()*.5f,-1,false,1);
    int leaves=0,walk=0,blocked=0,errors=0,tris=0,markers=0;
    int shaded=0;
    float margin=100,depth=0,width=100,overhead=100;
    for(auto& [key,b]:world.batches){
        if((b.center-mid).len()>80)continue;
        for(auto& t:b.vert){
            V p=t.p.flat()-mid;
#if __has_include("../../src/shop_light.hpp")
            if((t.color>>24)==Shop&&fabsf(dot(p,u))<d.len()*.25f&&fabsf(dot(p,v))<.30f){
                if((t.color&255u)!=(shopDaylightShade|1u))++errors;
                ++shaded;
            }
#endif
            if(t.color>>24!=Shop||fabsf(dot(p,v)-leafOffset)>.002f||fabsf(dot(p,u))>d.len()*.25f)continue;
            ++leaves;
            if(fabsf(fabsf(dot(p,u)-front.centre)-front.width*.5f)>.002f)++errors;
        }
    }
    for(int i=-3;i<=3;++i){
        V p=mid+u*(front.centre+i*.17f)+v*.56f;
        for(int j=1;j<=60;++j){
            V q=mid+u*(front.centre+i*.17f)+v*(.56f+.04f*(30-abs(j-30)));
            blocked+=!world.clear(q,.29f)||!world.validSpawn(q)||(world.step(p,q-p)-q).len()>.003f;
            ++walk;p=q;
        }
    }
#if __has_include("../../src/mobility/station_drive.hpp")
    const mobility::jiseong::RearDrive drive(world);
#endif
    auto g=std::make_unique<World>();
    g->terrain=world.terrain;
    tower::riceCorner({*g,mid,u,world.ground(mid)+.036f});
    int frame=0,fold=0,header=0,reveal=0;
    for(auto& [key,b]:g->batches){
        auto it=world.batches.find(key);
        if(it==world.batches.end()){++errors;continue;}
        tris+=int(b.idx.size()/3);
        int k=0;
        for(auto& t:b.vert){
            V p=t.p.flat();
            float x=dot(p-mid,u),z=dot(p-mid,v),h=t.p.y-world.ground(p);
            if(z>.34f)overhead=min(overhead,h);
            if(h<2.3f){
                margin=min(margin,max(front.jamb(-1)-x,x-front.jamb(1)));
                depth=max(depth,z);
#if __has_include("../../src/mobility/station_drive.hpp")
                width=min(width,drive.along(p)-drive.bankEdge(drive.offset(p)));
#endif
            }
            if(fabsf(t.n.len()-1)>.002f)++errors;
            bool detail=false;
            if(t.color==Paint(0x33383d,Metal).code()){++frame;detail=true;}
            if(t.color==Paint(0xbec4c9,Panels).code()){++fold;detail=true;}
            if(t.color==Paint(0xc9b6aa,Panels).code()){++header;detail=true;}
            if(t.color==Paint(0x26242c,Plain).code()){++reveal;detail=true;}
            if(k++%23==0||detail){
                auto& actual=it->second.vert;
                if(!std::any_of(actual.begin(),actual.end(),[&](const Vertex& a){
                    return a.color==t.color&&(a.p-t.p).len()<.002f;
                }))++errors;
                ++markers;
            }
        }
    }
    std::cout<<"Rice finishes "<<frame<<"/"<<fold<<"/"<<header<<"/"<<reveal<<" shade "<<shaded<<'\n';
    check(frame==12&&fold==4&&header==4&&reveal==4,"missing rice or mobile shop finish");
#if __has_include("../../src/shop_light.hpp")
    check(shaded==12,"rice and mobile shop daylight panes");
#endif
    std::cout<<"Tower 93 rice leaf "<<leaves<<" walk "<<walk<<" blocked "<<blocked<<" margin "<<margin
             <<" depth "<<depth<<" verge "<<width<<" headroom "<<overhead<<" triangles "<<tris
             <<" markers "<<markers<<" errors "<<errors<<'\n';
    check(leaves==4&&walk==420&&!blocked&&margin>.06f&&depth<.27f&&overhead>2.3f,
          "rice leaf or street clearance");
    check(!errors&&markers>=25&&tris<1200&&width>2.23f,"rice cabinet and canopy mesh");
}

void towerBankCheck(){
    using namespace places;
    if(!world.localBuildings)return;
    const auto& f=world.find(93);
    check(tower::tower93(world,f),"bank building identity");
    if(!tower::tower93(world,f))return;
    float minWidth=100,entrySpare=100,slot=100;
    int leaves=0,samples=0,blocked=0;
#if __has_include("../../src/mobility/station_drive.hpp")
    const mobility::jiseong::RearDrive drive(world);
#endif
    for(int i:{2,3}){
        bool west=i==2;
        V d=f.pts[i+1]-f.pts[i],u=d.unit(),v=-u.left();
        float span=d.len()/(west?2:5);
        V mid=f.pts[i]+u*(span*(west?1.5f:.5f));
        V base=west?mid:f.pts[3];
        float lo=100,hi=-100;
        int shaded=0,finish=0;
        for(auto& [key,b]:world.batches){
            if((b.center-mid).len()>80)continue;
            for(auto& t:b.vert){
                V p=t.p.flat()-mid;
                if(fabsf(dot(p,u))<=span*.5f&&fabsf(dot(p,v))<.32f){
                    finish+=t.color==(west?Paint(0x32569b,Panels):Paint(0x283532,Plain)).code();
#if __has_include("../../src/shop_light.hpp")
                    if((t.color>>24)==Shop&&(t.color&shopDaylightShade)){
                        check((t.color&127u)==(west?1u:9u),"bank room index changed");
                        ++shaded;
                    }
#endif
                }
                if(t.color>>24!=Shop||fabsf(dot(p,v)-leafOffset)>.002f||fabsf(dot(p,u))>span*.5f)continue;
                lo=min(lo,dot(p,u));hi=max(hi,dot(p,u));++leaves;
            }
        }
        check(finish==(west?4:8),"bank film or return transom missing");
#if __has_include("../../src/shop_light.hpp")
        check(shaded==12,"bank daylight must cover only three panes per frontage");
#endif
        std::cout<<"Bank layer "<<i<<" finish "<<finish<<" shade "<<shaded<<'\n';
        check(fabsf(hi-lo-1.91f)<.002f&&fabsf((hi+lo)*.5f+span*.16f)<.002f,"bank door width or position changed");
        if(lo>=hi)continue;
        for(int sample=-3;sample<=3;++sample){
            V p=mid+u*((hi+lo)*.5f+sample*.17f)+v*.56f;
            for(int j=1;j<=40;++j){
                V q=mid+u*((hi+lo)*.5f+sample*.17f)+v*(.56f+.044f*(20-abs(j-20)));
                blocked+=!world.clear(q,.29f)||!world.validSpawn(q)||(world.step(p,q-p)-q).len()>.003f;
                ++samples;p=q;
            }
        }
        auto g=std::make_unique<World>();
        g->terrain=world.terrain;
        services::Wall wall{*g,base,u,world.ground(mid)+.036f};
        if(west)tower::bankCorner(wall);else tower::bankReturn(wall);
        int tested=0,errors=0,tris=0;
        for(auto& [key,b]:g->batches){
            auto it=world.batches.find(key);
            if(it==world.batches.end()){++errors;continue;}
            tris+=int(b.idx.size()/3);
            int n=0;
            for(auto& t:b.vert){
                V p=t.p.flat(),r=p-mid;
                float x=dot(r,u),z=dot(r,v);
                if(t.p.y-world.ground(p)<2.48f){
                    entrySpare=min(entrySpare,max(lo-x,x-hi));
                    if(west&&z>.27f)++errors;
                }
                if(!(fabsf(t.n.len()-1)<.002f))++errors;
#if __has_include("../../src/mobility/station_drive.hpp")
                float along=drive.offset(p);
                if(!west)slot=min(slot,along-drive.farEdge);
                else if(t.p.y-world.ground(p)<2.31f)
                    minWidth=min(minWidth,drive.along(p)-drive.bankEdge(along));
#endif
                if((n++%31)==0){
                    ++tested;
                    auto& actual=it->second.vert;
                    if(!std::any_of(actual.begin(),actual.end(),[&](const Vertex& a){
                        return a.color==t.color&&(a.p-t.p).len()<.002f;
                    }))++errors;
                }
            }
        }
        std::cout<<"Tower 93 bay "<<i<<" markers "<<tested<<" triangles "<<tris<<" errors "<<errors<<'\n';
        check(tested&&tris<1650&&!errors,"tower fittings mismatch");
    }
    check(leaves==8&&entrySpare>.027f&&samples==560&&!blocked,"93 tower leaf or access");
#if __has_include("../../src/mobility/station_drive.hpp")
    int walk=0,car=0;
    for(float d:{.64f,1.374f,1.94f})for(int dir:{1,-1}){
        float first=dir>0?4.56f:21.72f;
        V prev=drive.bank(first,d);
        for(int j=1;j<=343;++j){
            V q=drive.bank(first+.05f*dir*j,d);
            blocked+=!world.clear(q,.29f)||(world.step(prev,q-prev)-q).len()>.003f;
            ++walk;prev=q;
        }
    }
    for(int j=0;j<=250;++j){
        blocked+=!world.clear(drive.at(-7.86f+.05f*j,drive.centre),1.25f);++car;
    }
    check(walk==2058&&car==251&&slot>.09f&&minWidth>2.23f&&!blocked,"bank verge or drive overlap");
    std::cout<<"Tower 93 verge "<<walk<<" approach "<<car<<" clear "<<minWidth<<" lane spare "<<slot<<'\n';
#endif
    std::cout<<"Tower 93 doors "<<leaves/4<<" margin "<<entrySpare<<" steps "<<samples<<" blocked "<<blocked<<'\n';
}

void stationWindowCheck(){
    if(!world.localBuildings)return;
    const auto& wall=world.find(86).pts;
    int panes=0,bars=0,vent=0;
    float low=100;
    for(size_t i:{3u,4u}){
        V a=wall[i],d=wall[i+1]-a,u=d.unit();
        for(auto& [key,b]:world.batches){
            if((b.center-a).len()>80)continue;
            for(auto& v:b.vert){
                V q=v.p.flat();
                float along=dot(q-a,u),depth=dot(q-a,-u.left());
                if(along<.01f||along>d.len()||depth<.02f||depth>.23f)continue;
                if(i==3&&depth>.16f&&depth<.205f&&b.detail==2)++bars;
                if(i==4&&v.color==Paint(0x555759,Metal).code())++vent;
                if(v.color==Paint(0x315059,CarPaint).code()&&fabsf(depth-.085f)<.002f){
                    low=min(low,v.p.y-world.ground(q));
                    ++panes;
                }
            }
        }
    }
    std::cout<<"Station panes "<<panes<<" guards "<<bars<<" vent "<<vent<<" sill "<<low<<'\n';
    check(panes==80&&bars>=44&&vent==4&&low>.91f,"station west window or soil clearance");
}

// A vehicle can obscure the line of sight to a missing wall. Inspect the
// installed mesh vertices themselves, independently of the five sight lines.
void stationHallCheck(V west,V u,float span){
    using namespace places::station;
    int backing[3]{},reflection=0,obsolete=0;
    constexpr float depth=11.35f;
#if __has_include("../../src/mobility/station_cabs.hpp")
    const auto& cabs=mobility::stationCabs::parked;
    static_assert(std::size(cabs)==3);
    int paint[5]{},stripe[3]{},outside=0;
    float front=depth,back=depth;
#endif
    for(const auto& [key,b]:world.batches)for(const auto& t:b.vert){
        V r=t.p.flat()-west;
        float x=dot(r,u),z=dot(r,u.left());
        if(x<0||x>span||z<0||z>depth+.01f)continue;
        if(t.color==Paint(0x14171a,Plain).code()){
            if(fabsf(z-3.42f)<.002f)++obsolete;
            if(fabsf(z-depth)>.002f)continue;
            for(int i=0;i<3;++i){
                const auto& opening=bays[i];
                if(fabsf(x-opening.left*span)<.002f||fabsf(x-opening.right*span)<.002f)
                    ++backing[i];
            }
        }
        if(t.color==Paint(0x505b60,Plain).code()&&fabsf(z-depth+.063f)<.002f&&
           x>bays[2].left*span&&x<bays[2].right*span)++reflection;
#if __has_include("../../src/mobility/station_cabs.hpp")
        if((t.color>>24)==CarPaint){
            int lane=x<span*.195f?0:x<span*.385f?1:x<span*.575f?2:x<span*.77f?3:4;
            ++paint[lane];
            if(lane>0&&lane<4){
                auto truck=cabs[lane-1];
                if(t.color!=Paint(truck.body,CarPaint).code()||
                   fabsf(x-span*truck.station)>truck.width*.5f+.01f)++outside;
                front=min(front,z);back=min(back,depth-z);
            }
        }
        for(int i=0;i<3;++i){
            const auto& cab=cabs[i];
            if(t.color==Paint(0xe6bc49).code()&&fabsf(z-cab.nose-.066f)<.002f&&
               fabsf(x-cab.station*span)<cab.width*.5f)++stripe[i];
        }
#endif
    }
    check(backing[0]==4&&backing[1]==4&&backing[2]==4&&!obsolete&&reflection==4,
          "station backing, old shutter or right reflection");
    std::cout<<"Station rear "<<backing[0]<<"/"<<backing[1]<<"/"<<backing[2]
             <<" old "<<obsolete<<" reflection "<<reflection<<'\n';
#if __has_include("../../src/mobility/station_cabs.hpp")
    check(!paint[0]&&!paint[4]&&!outside&&front>3.14f&&back>.7f,"dispatch lane or body bound");
    for(int i=0;i<3;++i)
        check(paint[i+1]>0&&stripe[i]==4,"missing cab or duplicate installation");
    std::cout<<"Station shell vertices";
    for(int n:paint)std::cout<<" "<<n;
    std::cout<<" bands "<<stripe[0]<<"/"<<stripe[1]<<"/"<<stripe[2]
             <<" front "<<front<<" rear spare "<<back<<" outside "<<outside<<'\n';
#endif
}

void stationCheck(){
    using namespace places;
    if(!world.localBuildings)return;
    const auto& f=world.find(86);
    const bool valid=station::matches(world,f,6)&&station::matches(world,f,7);
    check(valid,"station wall and left return");
    if(!valid)return;
    int found=0;
    for(size_t k=0;k<f.pts.size();++k)found+=station::matches(world,f,k);
    check(found==2,"station wall duplicated on a side street");
    V a=f.pts[7],d=f.pts[8]-a,u=d.unit(),v=-u.left();
    stationHallCheck(a,u,d.len());
    int vehicles=0,walk=0,errors=0,masked=0,frames=0;
    float spare=100.f;
    // These are the five independent guide axes, not the centres of
    // the three sectional doors. Verify the gap in the real triangles.
    for(float t:{.11f,.28f,.49f,.66f,.88f}){
        V p=a+d*t;
        float y=world.ground(p);
        int slot=t<.36f?0:t<.77f?1:2;
        auto bay=station::bays[slot];
        spare=min(spare,d.len()*min(t-bay.left,bay.right-t)-.215f-1.31f);
        // The original 1.26 m sweep starts 1.36 m from the wall.
        // A 1.31 m circle at that very first centre must touch exactly
        // the original 65 mm perimeter, never a window or another prop.
        V contact=p+v*1.36f;
        int touches=0;
        for(const auto& b:world.barriers){
            if((contact-nearest(contact,b.a,b.b)).len()>=1.31f+b.r)continue;
            ++touches;
            check((b.a-a).len()<.001f&&(b.b-f.pts[8]).len()<.001f&&
                  fabsf(b.r-.065f)<.0001f,"station unexpected threshold barrier");
        }
        check(touches==1&&!world.clear(contact,1.31f),"station perimeter contact");
        for(int i=0;i<=90;++i){
            float offset=.1f*i;
            errors+=!world.clear(p+v*(1.36f+offset),1.26f);
            errors+=!world.clear(p+v*(1.41f+offset),1.31f);
            vehicles+=2;
        }
        for(float h:{1.61f,3.49f}){
            masked+=!clearView({p-v*3.14f,v,4.60f,4.33f,-1},y+h);
            masked+=!clearView({p-v*3.14f,v,.10f,4.33f,-1},y+h);
        }
        check(!world.clear(p,.09f)&&!clearView({p-v*11.61f,v,1.f,1.f,-1},y+1.61f),
              "station interior or collision boundary opened");
    }
    for(float t:{.3905f,.767f}){
        V q=a+d*t;
        check(!clearView({q-v*.4f,v,.33f,.9f,-1},world.ground(q)+1.63f),
              "missing pier between station doors");
    }
    // No generic window layer across the face of the three doors.
    for(auto& [key,b]:world.batches)for(auto& vert:b.vert){
        V p=vert.p.flat();
        float x=dot(p-a,u),z=dot(p-a,v);
        if(x<.12f||x>d.len()-.12f||fabsf(z)>.41f)continue;
        unsigned m=vert.color>>24;
        if(m==Tower||m==Shop||m==Facade)++frames;
    }
    V wing=f.pts[7]-f.pts[6],right=wing.unit(),out=-right.left();
    V door=f.pts[6]+wing*station::entry;
    for(float side:{-.36f,0.f,.36f}){
        V p=door+right*side+out*.64f;
        for(int i=1;i<=160;++i){
            V q=door+right*side+out*(.64f+(80-abs(i-80))*.05f);
            errors+=!world.validSpawn(q)||(world.step(p,q-p)-q).len()>.003f;
            ++walk;p=q;
        }
    }
    check(!clearView({door-out*.36f,out,1.3f,.83f,-1},world.ground(door)+1.61f)&&
           clearView({door+out*.25f,out,1.44f,2.52f,-1},world.ground(door)+1.61f),
          "station visitor glazing or approach");
    std::cout<<"Station approaches "<<vehicles<<" return "<<walk<<" errors "<<errors
             <<" masks "<<masked<<"/20 windows "<<frames<<" spare "<<spare<<'\n';
    check(!masked&&!frames&&!errors&&vehicles==910&&walk==480&&spare>.22f,"station entrance clearance");
}

void geumjeongCheck(const Feature& f,const places::ApronRow& row,V a,V u,float span){
    using namespace places;
    const Block& block=*record(f);
    const float start=row.edge(1,span),bay=row.edge(2,span)-start;
    const V v=-u.left(),q=a+u*(start+bay*.5f);
    const float y=world.ground(q)+.036f;
    const float centre=-.675f,jamb=centre+1.16f;
    int digits=0,board=0,leaf=0,vent=0,panes=0,back=0;
    float gap=10,side=10,free=10;
    float left=10,right=-10,lower=10,upper=-10,face=0;
    float textLeft=10,textRight=-10,textLow=10,textHigh=-10,print=10;
    std::map<int,int> labels;
    for(const auto& [key,b]:world.batches){
        if((b.center-q).len()>80)continue;
        for(const auto& t:b.vert){
            V p=t.p.flat()-q;
            float x=dot(p,u),z=dot(p,v),h=t.p.y-y;
            if(x< -start-bay*.5f-.01f||x>bay*.5f+.01f||z< -3.4f||z>.55f)continue;
            if(t.color==Paint{0x242831,Glass}.code()){
                ++panes;
                side=min(side,x+start+bay*.5f-row.centre-row.half);
            }
            if(t.color==Paint{0x272429,Plain}.code()){
                ++back;
                check(z< -3.26f,"77 rear panel shortens garage");
            }
            if(t.color==Paint{0x17181d,Plain}.code()){
                ++vent;gap=min(gap,x-jamb);
                check(h>.40f&&h<1.01f&&z<.25f,"77 low return grille");
            }
            if(t.color==Paint{0x173965,Steel}.code()){
                ++board;
                left=min(left,x);right=max(right,x);
                lower=min(lower,h);upper=max(upper,h);face=max(face,z);
                check(fabsf(x-centre)<.94f&&z>.32f,"77 blue directory above door");
            }
            if((t.color>>24)==Shop&&fabsf(z-leafOffset)<.001f&&fabsf(x-centre)<1.17f){
                ++leaf;
                check(fabsf(fabsf(x-centre)-1.16f)<.001f&&t.uv.x>.001f&&t.uv.x<.999f,
                      "77 original leaf position or crop");
            }
            if((t.color>>24)!=Sign)continue;
            auto matches=[&](int label){
                auto r=labelRect(label);
                return int(t.color&0xffffff)==r.tile&&fabsf(t.uv.x*896-r.x-112)<111&&
                       fabsf((1-t.uv.z)*256-r.y-15)<14;
            };
            if(matches(No18)){
                ++digits;free=min(free,.61f-.29f-z);
                check(x>jamb+.4f&&h>1.79f&&h<2.13f&&fabsf(z-.293f)<.001f,
                      "77 number belongs on the right pier");
            }
            auto text=[&](int label){
                if(!matches(label))return;
                ++labels[label];
                textLeft=min(textLeft,x);textRight=max(textRight,x);
                textLow=min(textLow,h);textHigh=max(textHigh,h);print=min(print,z);
                check(fabsf(z-.343f)<.001f,"77 detached directory row");
            };
            text(block.address);
            for(const auto& item:block.directory)text(item.label);
        }
    }
    check(labels[block.address]==4,"77 directory address missing or doubled");
    for(const auto& item:block.directory)check(labels[item.label]==4,"77 directory row missing or doubled");
    // Measure the blue face. This lobby keeps the head of the original
    // 2.59 m layout even though its operator was subsequently enabled.
    float margin=min(min(textLeft-left,right-textRight),min(textLow-lower,upper-textHigh));
    check(margin>.025f&&print-face>.015f&&lower>2.70f&&upper<3.56f,"77 directory print clearance");
    FixtureAudit audit;
    audit.walk(q+u*(centre-1.16f)+v*.61f,q+u*(bay*.5f-.14f)+v*.61f,90,.29f);
    std::cout<<"Geumjeong leaf "<<leaf<<" number "<<digits<<" rows "<<labels.size()-1
             <<" board "<<lower<<"/"<<upper<<" margin "<<margin<<" offset "<<print-face<<" vent spare "<<gap<<" glass setback "<<side
             <<" approach spare "<<free<<" walk "<<audit.steps<<" blocked "<<audit.blocked<<'\n';
    check(leaf==4&&board==4&&digits==4&&vent==4&&gap>.12f&&free>.02f,
          "77 door, plate, vent or directory");
    check(panes==8&&side>.03f&&back==4&&!audit.blocked,"77 glass, rear or pedestrian route");
}

void jiseongGlazingCheck(int id,V a,V u,float span,places::ApronRow row){
    const V v=-u.left(),p=a+u*row.centre;
    const float start=row.edge(1,span),bay=row.edge(2,span)-start;
    const V q=a+u*(start+bay*.5f);
    const float floor=world.ground(q)+.036f;
    int borders=0,sheets=0,stripes=0,bands=0,eave=0,foot=0;
    float clearance=100;
    for(auto& [key,b]:world.batches)for(auto& t:b.vert){
        V pos=t.p.flat(),d=pos-q;
        float x=dot(d,u),z=dot(d,v),h=t.p.y-floor;
        if(z<-.05f||z>.61f||h<-.6f||h>3.21f)continue;
        if(id==72){
            if(fabsf(x)>bay*.5f)continue;
            if(t.color==Paint(0x8c2529,Panels).code()){
                ++bands;
                clearance=min(clearance,fabsf(x-.15f*bay)-.955f);
                check(fabsf(z-.183f)<.002f&&fabsf(h-.793f)<.063f,"restaurant band depth or height");
            }
            if(t.color==Paint(0x906b55,Steel).code()&&h>3.13f&&z>.54f)++eave;
            continue;
        }
        float garage=dot(pos-p,u);
        if(fabsf(garage)>span)continue;
        if(t.color==Paint(0xddd8c5,Plain).code()){
            ++stripes;
            check(garage>row.half+.023f&&garage<row.half+.169f,"guard on garage opening");
        }
        if(t.color==Paint(0x77777c,Steel).code()&&fabsf(garage+row.half+.42f)<.28f){
            if(t.p.y<world.ground(pos)+.001f)++foot;
        }
        if(fabsf(x)>bay*.5f)continue;
        bool red=t.color==Paint(0x9d2934,Plain).code(),white=t.color==Paint(0xe2ded9,Plain).code();
        if(!red&&!white)continue;
        borders+=red;sheets+=white;
        clearance=min(clearance,dot(pos-a,u)-(span*.75f+.845f+1.16f));
        check(fabsf(z-(red?.166f:.178f))<.002f,"clinic notice depth");
    }
    if(id==72)check(bands==12&&eave==4&&clearance>.10f,"shop band or eave crosses door");
    else check(borders==8&&sheets==8&&stripes==32&&foot>=4&&clearance>.063f,"clinic notices, guard or P base");
    std::cout<<"Glazing "<<id<<" bands "<<bands<<" sheets "<<sheets/4<<" stripes "<<stripes/4
             <<" foot "<<foot<<" leaf gap "<<clearance<<'\n';
}

void jiseongFittingsCheck(){
    using namespace places;
    if(!world.localBuildings)return;
    for(int id:{72,77,79}){
        auto& f=world.find(id);
        int sides=0;
        for(size_t j=0;j<f.pts.size();++j){
            V a=f.pts[j],d=f.pts[(j+1)%f.pts.size()]-a;
            if(d.len()<1)continue;
            V u=d.unit(),v=-u.left();
            auto row=jiseong(world,f,u,d.len());
            if(row.id!=id)continue;
            ++sides;
            if(id==72||id==79)jiseongGlazingCheck(id,a,u,d.len(),row);
            V p=a+u*row.centre;
            float y=world.ground(p),head=id==79?2.94f:id==77?3.02f:3.06f;
            float minHead=100;
            fittingEnvelope(id==72?"72 control":id==77?"77 fittings":"79 ceiling",
                            id==72?76:id==77?540:348,[&](World& m){
                jisHardware(m,p,u,id,row.half,y+head);
            },[&](P pt){
                V delta=pt.flat()-p;
                float x=dot(delta,u),z=dot(delta,v),h=pt.y-y;
                if(z< -3.34f||z>.77f||h<-.01f||h>4.56f)return false;
                if(fabsf(x)<row.half-.001f){
                    minHead=min(h,minHead);
                    if(h<2.86f)return false;
                }
                // Address digits and the blue blade must be legible from
                // either direction at 60 degrees to the street normal.
                if(x>0&&h>=1.80f&&h<=2.19f&&fabsf(x-row.half-.25f)<.22f)return false;
                if(id==77&&h>=.22f&&h<=3.06f&&
                   fabsf(x+row.half+.48f)<.26f+1.733f*max(0.f,z-.464f))return false;
                return x<row.half+.481f&&x> -row.half-1.26f;
            });
            if(id==79){
                std::cout<<"Fittings 79 overhead clearance "<<minHead<<'\n';
                check(minHead>2.86f&&minHead<2.88f,"hospital ceiling clearance");
            }
            if(id==77)geumjeongCheck(f,row,a,u,d.len());
            if(id!=72)continue;
            float l=row.edge(1,d.len()),r=row.edge(2,d.len()),bay=r-l;
            V q=a+u*((l+r)*.5f);
            float floor=world.ground(q)+.036f;
            // The current layout places the restaurant leaf east of the
            // round pier. The mirrored variant must fail these markers.
            float left=.15f*bay-.955f,right=.15f*bay+.955f;
            fittingEnvelope("72 shop",790,[&](World& m){
                samhyunShop({m,q,u,floor},bay,left,right);
            },[&](P pt){
                V delta=pt.flat()-q;
                float x=dot(delta,u),z=dot(delta,v),h=pt.y-floor;
                if(fabsf(x)>bay*.5f-.123f||z>.77f||z<.137f||h>4.73f)return false;
                if(h<2.61f&&x>left-.05f&&x<right+.05f)return false;
                return h<3.25f||h>4.335f;
            });
        }
        check(sides==1,"Jiseong fittings on missing or duplicate wall");
    }
}

void eelForecourtCheck(){
    if(!world.localBuildings)return;
    const auto& pts=world.find(78).pts;
    V corner=pts[4],u=(pts[0]-corner).unit(),v=-u.left();
    V gap=(corner-world.find(71).pts[4]).unit();
    V foot=corner+u*.673f+v*1.227f;
    float floor=world.ground(corner+(pts[0]-corner)*.25f)+.036f;
    float setback=100,leaf=100,bottom=100,top=-100;
    int planted=0,blade=0;
    fittingEnvelope("78 forecourt",1340,[&](World& m){
        places::eelForecourt(m,corner,u,floor);
    },[&](P pt){
        V r=pt.flat()-corner;
        float x=dot(r,u),d=dot(r,v),h=pt.y-world.ground(pt.flat());
        setback=min(setback,dot(r,gap));
        leaf=min(leaf,5.8898f-.955f-x);
        if(d>1.10f){
            float z=pt.y-world.ground(foot);
            bottom=min(bottom,z);top=max(top,z);
            if(z<-.08f&&h<0)++planted;
        }
        return setback>.35f&&leaf>2.f&&d>.18f&&d<1.345f&&h>-.19f&&h<2.76f;
    });
    check(planted>=8&&bottom<-.08f&&top>.676f&&top<.69f,"78 hydrant base and cap");
    auto obstacle=[&](float x,float d,float endX,float endD,float radius){
        V start=corner+u*x+v*d,end=corner+u*endX+v*endD;
        int count=0;
        for(const auto& b:world.barriers)
            if((b.a-start).len()<.001f&&(b.b-end).len()<.001f&&fabsf(b.r-radius)<.001f)++count;
        check(count==1&&!world.clear((start+end)*.5f,.09f),"78 missing or repeated fixture collision");
    };
    obstacle(.544f,1.227f,.802f,1.227f,.098f);
    obstacle(.476f,.604f,1.10f,.604f,.035f);
    obstacle(1.204f,.916f,2.72f,.916f,.03f);
    for(float edge:{1.204f,2.72f})obstacle(edge,.456f,edge,.916f,.03f);
    // The blade remains a single four-letter plaque above the screen.
    for(auto& [key,b]:world.batches)for(auto& t:b.vert){
        if((t.color>>24)!=Sign)continue;
        V r=t.p.flat()-corner;
        if(fabsf(dot(r,u)-1.434f)>.23f||fabsf(dot(r,v)-1.046f)>.002f)continue;
        ++blade;
        check(t.p.y>floor+.94f&&t.p.y<floor+2.49f,"78 blade height");
    }
    check(blade==16,"78 blade duplicate or missing");
    std::cout<<"78 forecourt foot "<<planted<<" blade "<<blade<<" throat "<<setback
             <<" leaf "<<leaf<<" height "<<top<<'\n';
#if __has_include("../../src/mobility/hanbit.hpp")
    mobility::hanbit::Street st(world);
    const auto& arm=st.arms[0];
    float spare=100;
    for(V pos:{V{1.782f,4.907f},V{2.172f,4.286f}}){
        V lid=arm.at(st.hotel+pos.x,1,pos.z);
        // Project the full outlet span, including the nuts on both ends.
        spare=min(spare,(nearest(lid,foot-u*.129f,foot+u*.129f)-lid).len()-.098f-.143f);
        for(const auto& b:world.barriers)
            check((nearest(lid,b.a,b.b)-lid).len()>b.r+.143f,"78 apron cover under a barrier");
    }
    std::cout<<"78 lid to hydrant reserve "<<spare<<'\n';
    check(spare>.048f,"78 hydrant overlaps paving lid");
#endif
}

void hotelFittingsCheck(){
    using namespace places;
    if(!world.localBuildings)return;
    V gap=(world.find(78).pts[4]-world.find(71).pts[4]).unit();
    for(bool left:{true,false}){
        auto& f=world.find(left?71:78);
        V corner=f.pts[4],front=left?corner-f.pts[3]:f.pts[0]-corner;
        V u=front.unit(),v=-u.left();
        float bay=front.len()*.5f,sign=left?-1.f:1.f;
        float span=bay-(left?1.93f:.41f);
        float y=world.ground(corner+u*(sign*bay*.5f))+.036f;
        float spare=100,leaf=100;
        // Project onto the line between the two *different* facades. No
        // new vertex even at lintel height may intrude into the throat.
        fittingEnvelope(left?"71 fixtures":"78 fixtures",left?1020:1490,[&](World& m){
            if(left)worldPlazaFittings(m,corner,u,y,span);
            else greenPlazaFittings(m,corner,u,y,span);
        },[&](P vertex){
            V delta=vertex.flat()-corner;
            float x=dot(delta,u)*sign,z=dot(delta,v),h=vertex.y-y;
            spare=min(spare,dot(delta,gap)*sign);
            if(spare<.016f||z>1.11f||x>bay-.15f)return false;
            if(h<2.56f){
                float jamb=fabsf(x-(left?3.8013f:5.8898f))-(left?1.16f:.955f);
                leaf=min(leaf,jamb);
                if(jamb<.28f||z>(left?.55f:.61f))return false;
            }
            if(left){
                // Keep the directory, the white shop sign and the end
                // panel clear at front and oblique incidence.
                if(h<2.55f&&x+.015f+max(0.f,z-.288f)*1.733f>span+.24f)return false;
                return h<3.28f||h>4.29f;
            }
            // Top of the four vertical letters is at 2.44 m. The low
            // eave fittings fit inside the former 54 mm radius caps.
            if(x>1.78f&&h>1.f&&h<2.30f)
                return x<4.52f&&h>1.07f&&z<.21f&&z>.175f;
            if(z>.586f&&x<1.05f&&h>.49f&&h<2.46f)return false;
            if(z>.375f&&x>1.77f&&h>2.414f&&h<3.056f)return false;
            return true;
        });
        std::cout<<"Fittings J "<<f.id<<" throat setback "<<spare<<" leaf spare "<<leaf<<'\n';
    }
}

void suseongFittingsCheck(){
    using namespace places;
    if(!world.localBuildings)return;
    const auto& f=world.find(92);
    V a=f.pts[3],d=f.pts[4]-a,u=d.unit(),v=-u.left();
    auto row=apronRow(world,f,u,d.len());
    V side=a-f.pts[2],wall=side.unit(),q=a-side*.125f;
    float cell=side.len()*.25f;
    fittingEnvelope("92 plant",700,[&](World& m){
        suseongPlant(m,q,wall,cell,world.ground(q)+.036f);
    },[&](P vertex){
        V r=vertex.flat()-q;
        return fabsf(dot(r,wall))<cell*.5f&&dot(r,-wall.left())<.67f&&
               vertex.y-world.ground(vertex.flat())>2.36f;
    });
    const auto& park=world.find(94);
    auto corner=parkCorner(world,park);
    auto shell=parkShell(park,corner);
    V start=shell[2]+(shell[3]-shell[2]).unit()*(corner.centre+2.008f);
    V run=shell[4]-shell[3],along=run.unit();
    float coping=world.ground(start)+.943f;
    fittingEnvelope("92 divider",410,[&](World& m){
        suseongDivider(m,start,along,coping);
    },[&](P vertex){
        V r=vertex.flat()-start;
        return fabsf(dot(r,along.left()))<.201f&&vertex.y>coping-.001f&&
               dot(r,along)>0&&dot(r,along)<run.len();
    });
    V p=a+u*row.centre;
    // Inspect the artwork without collision proxies, then test the actual
    // installed stops independently. The cabinet belongs to the divider.
    const V right=-along.left(),jamb=p+u*row.half;
    float rampSpace=100,exitSpace=100,leafSpace=100;
    fittingEnvelope("92 notice",1100,[&](World& m){
        suseong::island(m,start,along);
    },[&](P vertex){
        V r=vertex.flat()-start;
        float x=dot(r,right),z=dot(r,-along),h=vertex.y-world.ground(start);
        rampSpace=min(rampSpace,2.008f+x-corner.half);
        exitSpace=min(exitSpace,-dot(vertex.flat()-p,u)-row.half);
        return x>-.212f&&x<1.68f&&z>-.81f&&z<.41f&&h>-.27f&&h<2.12f;
    });
    fittingEnvelope("92 shop return",600,[&](World& m){
        suseong::shopEdge(m,jamb,u);
    },[&](P vertex){
        V r=vertex.flat()-jamb;
        float x=dot(r,u),z=dot(r,v),h=vertex.y-world.ground(jamb+u*1.2f+v);
        leafSpace=min(leafSpace,d.len()*.345f-.955f-row.half-x);
        return x>.06f&&x<2.27f&&z>.31f&&z<2.72f&&h>-.15f&&h<2.15f;
    });
    int faces=0,strokes=0;
    for(const auto& [key,batch]:world.batches)for(const auto& t:batch.vert){
        V r=t.p.flat()-start;
        if(fabsf(dot(r,right)-1.072f)>.52f)continue;
        if(t.color==Paint(0x214c95,Plain).code()&&fabsf(dot(r,-along)-.292f)<.001f)++faces;
        if(t.color==Paint(0xf0f0e5,Plain).code()&&fabsf(dot(r,-along)-.308f)<.001f)++strokes;
    }
    check(faces==4&&strokes>200,"disposal notice or heading missing or duplicated");
    check(rampSpace>.045f&&exitSpace>.45f&&leafSpace>.79f,"92-94 side clearance");
    auto stop=[&](V point,float radius){
        int hits=0;
        for(const auto& b:world.barriers)
            if(fabsf(b.r-radius)<.001f&&(nearest(point,b.a,b.b)-point).len()<.001f)++hits;
        check(hits==1&&!world.clear(point,.09f),"missing or duplicate Suseong stop");
    };
    stop(start-right*.047f-along*.252f,.146f);
    stop(start+right*.12f-along*.025f,.051f);
    stop(start+right*.384f+along*.4f,.052f);
    stop(start+right*1.072f-along*.252f,.06f);
    stop(jamb+u*.545f+v,.041f);
    stop(jamb+u*2.207f+v,.055f);
    stop(jamb+u*1.45f+v*2.308f,.041f);
    stop(jamb+u*.427f+v*1.8f,.065f);
    stop(jamb+u*.202f+v*1.274f,.136f);
    std::cout<<"Suseong side clearance 94/92/shop "<<rampSpace<<"/"<<exitSpace<<"/"<<leafSpace
             <<" notice vertices "<<faces<<" strokes "<<strokes<<'\n';
    float head=world.ground(p)+3.22f;
    fittingEnvelope("92 hoods",220,[&](World& m){
        suseongHoods(m,p,u,head);
    },[&](P vertex){
        float x=fabsf(dot(vertex.flat()-p,u));
        return vertex.y>=head+(x<1.4f?2.41f:2.23f)&&dot(vertex.flat()-p,v)<.74f;
    });
    float x=row.edge(1,d.len()),width=row.edge(2,d.len())-x;
    V shop=a+u*(x+width*.5f);
    float y=world.ground(shop)+.036f;
    fittingEnvelope("92 shade",220,[&](World& m){
        suseongRoller(m,shop,u,width,y);
    },[&](P vertex){
        V r=vertex.flat()-shop;
        return dot(vertex.flat()-p,u)>row.half&&fabsf(dot(r,u))<width*.5f&&
               (vertex.y>y+2.74f||(dot(r,v)<.25f&&dot(r,u)<-1.65f));
    });
}

void passageFittingsCheck(){
    using namespace places;
    if(!world.localBuildings)return;
    for(int id:{78,80}){
        bool high=id==80;
        const auto& f=world.find(id);
        int i=high?4:1;
        V a=f.pts[i],d=f.pts[(i+1)%f.pts.size()]-a;
        V u=d.unit(),v=-u.left();
        auto row=apronRow(world,f,u,d.len());
        V p=a+u*row.centre,face=p+v*.245f;
        float y=world.ground(p);
        float edge=100,depth=0;
        float neck=100,boxGap=100,packing=100;
        int cap=0;
        fittingEnvelope(high?"80 pier":"78 pier",260,[&](World& m){
            passagePier(m,face,u,y,row.half,high);
        },[&](P vertex){
            V delta=vertex.flat()-face;
            float x=(high?-1.f:1.f)*dot(delta,u)-row.half;
            float z=dot(delta,v),h=vertex.y-y;
            edge=min(edge,x);
            depth=max(depth,z);
            if(x<=.036f||x>.76f||z<-.022f||z>.22f||h<0)return false;
            // Allow fasteners on the rim only. Do not cover the P glyph
            // at either oblique, or reach the lower edge of the 3F blade.
            if(!high){
                if(x>.55f&&x<.67f&&h>.95f&&h<1.26f&&z>.10f){
                    // The exposed neck sits outside the alarm text, under
                    // the blade. Keep the bin tilt allowance and no shelf.
                    neck=min(neck,x-.523f);
                    boxGap=min(boxGap,.949f-(.245f+z)-.395f-.022f);
                    packing=min(packing,1.25f-x);
                    if(h>1.18f)++cap;
                }
                return h<1.34f&&z<.134f;
            }
            return h<3.36f&&(z<.196f||h<2.62f||h>3.16f||fabsf(x-.26f)>.198f);
        });
        if(!high){
            std::cout<<"Green rim "<<cap<<" alarm "<<neck<<" bin "<<boxGap<<" pack axis "<<packing<<'\n';
            check(cap>=6&&neck>.041f&&boxGap>.15f&&packing>.57f,"78 warning, bin or packing clearance");
        }
        FixtureAudit route;
        for(float distance:{.70f,1.06f,1.45f}){
            V q=face+v*distance;
            route.walk(q-u*(row.half+.99f),q+u*(row.half+.99f),141,.29f);
        }
        std::cout<<"Pier "<<id<<" edge "<<edge<<" outside "<<depth<<" steps "<<route.steps
                 <<" blocked "<<route.blocked<<'\n';
        check(route.steps==846&&!route.blocked,"paired pillar approach obstructed");
        fittingEnvelope(high?"80 heads":"78 wiring",high?210:330,[&](World& m){
            passageWiring(m,face,u,y,row.half,high);
        },[&](P vertex){
            V delta=vertex.flat()-face;
            float x=dot(delta,u),h=vertex.y-y,z=dot(delta,v);
            // Keep the heads and cable above the lintels and off the
            // 3F blade, the two opposing lane edges and the P panel.
            if(high)return h>3.46f&&fabsf(x)>row.half-.12f&&fabsf(x)<row.half+.25f&&z<.44f;
            // Along both 60 degree sightlines, stay clear of the right edge of 5F.
            const float projected=x-max(0.f,z-.263f)*1.733f;
            return h>3.43f&&projected>1.555f&&x<row.half+.63f&&z<.47f;
        });
        if(high){
            V jamb=face-u*row.half,run=(u.left()+u*.0512f)*3.595f;
            V axis=run.unit();
            fittingEnvelope("80 side unit",540,[&](World& m){
                passagePlant(m,jamb,run,y);
            },[&](P vertex){
                V delta=vertex.flat()-jamb;
                float s=dot(delta,axis),recess=dot(delta,axis.left());
                return recess>.06f&&recess<.59f&&s>run.len()*.5f&&s<run.len()
                    &&vertex.y>y+1.07f&&vertex.y<y+3.46f;
            });
        }else{
            int ribs=0;
            float l=row.edge(2,d.len()),r=row.edge(3,d.len());
            for(const auto& [key,b]:world.batches)if(b.detail==2)for(auto& vert:b.vert){
                if(vert.color!=Paint(0xb1796b,Steel).code())continue;
                V pos=vert.p.flat()-a;
                if(dot(pos,u)<l||dot(pos,u)>r||fabsf(dot(pos,v))>1.4f)continue;
                check(dot(pos,u)<row.centre-row.half-.55f&&
                      vert.p.y-world.ground(vert.p.flat())>2.50f,"low shop fold beside portal");
                ++ribs;
            }
            check(ribs==48*4,"folded metal above timber shop");
        }
    }
}

void plazaHardwareCheck(){
    using namespace places;
    if(!world.localBuildings)return;
    const auto& ip=world.find(116);
    const V corner=ip.pts[4],axis=(ip.pts[0]-corner).unit(),towards=-axis.left();
    fittingEnvelope("116 pipes",850,[&](World& m){
        iPlazaPipes(m,corner,axis,world.ground(corner));
    },[&](P vertex){
        V r=vertex.flat()-corner;
        float x=dot(r,axis);
        return dot(r,towards)<.366f&&x>-.04f&&x<3.55f&&
               (x<1.f||vertex.y>world.ground(vertex.flat())+2.54f);
    });

    for(int id:{108,116}){
        bool rose=id==116;
        const auto& f=world.find(id);
        int i=rose?3:2;
        V start=f.pts[i],d=f.pts[i+1]-start,u=d.unit(),v=-u.left();
        auto row=apronRow(world,f,u,d.len());
        V p=start+u*row.centre,face=p+v*.245f;
        fittingEnvelope(rose?"116 outlet":"108 wire",230,[&](World& m){
            plazaJambHardware(m,face,u,world.ground(p),row.half,rose);
        },[&](P vertex){
            V delta=vertex.flat()-face;
            float x=dot(delta,u)*(rose?1.f:-1.f);
            return x>row.half+.19f&&x<(rose?d.len()-row.centre:row.centre)&&dot(delta,v)<.20f;
        });
        if(rose)continue;
        float mid=(row.edge(1,d.len())+row.edge(2,d.len()))*.5f;
        V q=start+u*mid,cabinet=q+u*.967f+v*.42f;
        fittingEnvelope("108 cabinet",120,[&](World& m){
            fishCabinet(m,cabinet,u,world.ground(q)+.036f);
        },[&](P vertex){
            V r=vertex.flat()-cabinet;
            return fabsf(dot(r,v))<.24f&&fabsf(dot(r,u))<.73f&&dot(vertex.flat()-q,u)>.231f;
        });
    }

    // Follow the gap at three offsets, including the side-door station.
    int errors=0;
    for(float offset:{.77f,1.20f,1.65f}){
        V base=corner+towards*offset-axis*.45f,prev=base;
        for(int i=1;i<=124;i++){
            V next=base+axis*((62-abs(i-62))*.08f);
            if(!world.validSpawn(next)||(world.step(prev,next-prev)-next).len()>.003f)++errors;
            prev=next;
        }
    }
    std::cout<<"Fittings 116/108 gap blocked "<<errors<<"/372\n";
    check(!errors,"plaza service gap or side door approach");
}

void suseongCheck(){
    using namespace places;
    int total=0;
    for(auto& f:world.data)if(f.type=='B'&&!f.pts.empty()){
        V last=f.pts.back();
        for(V b:f.pts){
            V a=last;last=b;
            float span=(b-a).len();
            if(span<1)continue;
            V u=(b-a).unit(),v=-u.left();
            auto row=apronRow(world,f,u,span);
            if(row.id!=92)continue;
            ++total;
            V p=a+u*row.centre;
            check(f.id==92&&f.name=="88-8"&&u.x>.90f&&!mouth(world,f,u,span).width,
                  "wrong Suseong wall or duplicate driveway");
            check(!world.clear(p,.08f),"opened an unverified basement");
            int panes=0,doors=0,blocks=0,blocked=0,shade=0;
            for(const auto& wall:world.barriers){
                V r=nearest(p,wall.a,wall.b)-p;
                if(fabsf(dot(r,v))<.45f&&fabsf(dot(r,u))<row.half+wall.r&&
                   (fabsf(wall.r-.093f)<.001f||fabsf(wall.r-.16f)<.001f))++blocks;
            }
            for(const auto& [key,batch]:world.batches)for(size_t j=0;j+3<batch.vert.size();j++){
                const auto& l=batch.vert[j];const auto& r=batch.vert[j+1];
                if(l.color==Paint(0x9e2632,Sunshade).code()&&dot(l.p.flat()-p,u)>row.half&&
                   dot(l.p.flat()-a,u)<row.edge(2,span)&&fabsf(dot(l.p.flat()-p,v))<1.5f)++shade;
                if((l.color>>24)!=Shop||l.color!=r.color||l.uv.z||r.uv.z||l.uv.x>=r.uv.x)continue;
                V mid=(l.p.flat()+r.p.flat())*.5f;
                float x=dot(mid-p,u),w=(r.p.flat()-l.p.flat()).len();
                if(fabsf(dot(mid-p,v))>.40f||dot((r.p.flat()-l.p.flat()).unit(),u)<.99f)continue;
                if(fabsf(x)<row.half+w*.5f)++panes;
                if(x<row.half||x>row.edge(2,span)-row.centre||l.uv.x<=.001f||r.uv.x>=.999f)continue;
                ++doors;
                check(fabsf(x-span*.345f)<.003f&&fabsf(w-1.91f)<.002f,"red awning door moved");
                for(float side:{-.30f,0.f,.30f}){
                    V prev=mid+u*side+v*.56f;
                    for(int step=1;step<=160;step++){
                        V q=mid+u*side+v*(.56f+.08f*(80-abs(80-step)));
                        if(!world.validSpawn(q)||(world.step(prev,q-prev)-q).len()>.003f)++blocked;
                        prev=q;
                    }
                }
            }
            check(!panes&&!blocks,"shop glass or pier across Suseong");
            check(doors==1&&!blocked&&shade==4,"Suseong shop door, return walk or canopy");
            const float eye=world.ground(p)+1.62f;
            for(float side:{-1.f,1.f}){
                V lane=p+u*(1.7275f*side),edge=p+u*(row.half*side);
                for(float d=1.14f;d<8.5f;d+=.08f)
                    check(world.clear(lane+v*d,1.03f),"Suseong vehicle axis obstructed");
                for(float h:{eye,eye+.83f})
                    check(clearView({lane-v*3.13f,v,3.84f,4.7f,-1},h),"Suseong lane occluded");
                check(!clearView({lane-v*3.55f,v,.36f,4.2f,-1},eye),"Suseong depth stop");
                check(clearView({edge-u*(.12f*side)-v*1.6f,v,.18f,2.34f,-1},eye)&&
                     !clearView({edge+u*(.12f*side)-v*.4f,v,.18f,1.f,-1},eye),"Suseong pier");
            }
            std::cout<<"Suseong panes "<<panes<<" obstructions "<<blocks<<" door "<<doors
                     <<" walk failures "<<blocked<<'\n';
#if __has_include("../../src/mobility/northshops.hpp")
            mobility::northshops::Lane road(world);
            int drains=0;
            for(auto c:road.cuts)if(c.id==92){
                check((road.kerb(c.s,c.side,c.depth)-p).len()<.01f&&row.half<c.half,
                      "Suseong paving alignment");
                for(float side:{-1.f,1.f}){
                    // Locate each built grate by its two long lower corners.
                    float x0=side<0?-c.half+.07f:.23f,x1=side<0?-.23f:c.half-.07f;
                    V l=road.kerb(c.s+x0,c.side,3.14f-.119f),r=road.kerb(c.s+x1,c.side,3.14f-.119f);
                    int matches=0;
                    for(const auto& [k,mesh]:world.batches)for(size_t i=0;i+1<mesh.vert.size();i++)
                        if(mesh.vert[i].color==Paint(0x252629,Metal).code()&&
                           (mesh.vert[i].p.flat()-l).len()<.001f&&
                           (mesh.vert[i+1].p.flat()-r).len()<.001f)++matches;
                    check(matches==1,"missing or doubled Suseong grate");
                    drains+=matches;
                    V start=road.kerb(c.s+(x0+x1)*.5f,c.side),end=p+u*(1.7275f*side);
                    V path=(end-start).unit(),grate=road.kerb(c.s+(x0+x1)*.5f,c.side,3.14f);
                    check((nearest(grate,start,end)-grate).len()<.05f,"driveway misses drain axis");
                    for(float d=0;d<(end-start).len()-1.14f;d+=.08f)
                        check(world.clear(start+path*d,1.03f),"Suseong apron to wall blocked");
                }
            }
            check(drains==2,"Suseong pair not connected to street");
#endif
        }
    }
    check(total==(world.localBuildings?1:0),"Suseong map isolation");
}
// Aprons along Jiseong-ro end at the facade. Do not add them to the
// count of matched, simulated entrances. Test both placement and mesh.
// The clinic keeps the storefront crop on a dark glass leaf. Exclude
// fixed panes by requiring both the crop and the real bottom edge.
bool clinicDoorEdge(const Vertex& a,const Vertex& b){
    return a.color==Paint(0x293744,Glass).code()&&a.color==b.color&&
        a.uv.z==0&&b.uv.z==0&&a.uv.x>.001f&&a.uv.x<b.uv.x&&b.uv.x<.999f&&
        fabsf((b.p-a.p).len()-2.32f)<.002f;
}
#if __has_include("../../src/shop_light.hpp")
// Count by actual glass span on the surveyed frontage. The Hotel J leaves
// share their panorama with two fixed panes. The other two have custom sides.
void shopDaylightCheck(){
    if(!world.localBuildings)return;
    static_assert(shopDaylightShade==0x80u);
    int marked=0;
    for(const auto& [key,b]:world.batches)for(const auto& t:b.vert)
        if((t.color>>24)==Shop&&(t.color&shopDaylightShade))++marked;
    // towerBankCheck and towerRiceCheck independently check the added bays.
    check(marked==32+24+12+12+12+4,"unexpected daylight vertex count");
    for(int id:{71,78,77,72}){
        const auto& f=world.find(id);
        const bool hotel=id==71||id==78;
        int panels=0,doors=0;
        for(size_t k=0;k<f.pts.size();++k){
            V a=f.pts[k],d=f.pts[(k+1)%f.pts.size()]-a;
            float span=d.len();
            if(span<1)continue;
            V u=d.unit();
            float lo=0,hi=span;
            if(hotel){
                if(k!=(id==71?3u:4u))continue;
            }else{
                auto row=places::jiseong(world,f,u,span);
                if(row.id!=id)continue;
                lo=row.edge(1,span);hi=row.edge(2,span);
            }
            for(const auto& [key,b]:world.batches)for(size_t j=0;j+3<b.vert.size();++j){
                const auto& l=b.vert[j];const auto& r=b.vert[j+1];
                if((l.color>>24)!=Shop||!(l.color&shopDaylightShade)||l.uv.z||r.uv.z||l.uv.x>=r.uv.x)continue;
                V mid=(l.p.flat()+r.p.flat())*.5f-a;
                if(dot(mid,u)<lo||dot(mid,u)>hi||fabsf(dot(mid,u.left()))>.42f||
                   dot((r.p.flat()-l.p.flat()).unit(),u)<.999f)continue;
                unsigned room=l.color&127u;
                check(room<=10&&(!hotel||room==2)&&(id!=77||room==9),"daylight panorama index");
                check(r.color==l.color&&b.vert[j+2].color==l.color&&b.vert[j+3].color==l.color,
                      "partial daylight quad");
                ++panels;
                doors+=l.uv.x>.001f&&r.uv.x<.999f;
            }
        }
        std::cout<<"Daylight "<<id<<" panes "<<panels<<" doors "<<doors<<'\n';
        check(panels==(hotel?3:1)&&doors==1,"daylight applied outside surveyed shop");
    }
}
#endif

void jiseongCheck(){
    using namespace places;
    int found=0,leaves=0;
    for(auto& f:world.data)if(f.type=='B'&&!f.pts.empty()){
        V end=f.pts.back();
        for(V b:f.pts){
            V a=end;end=b;
            float span=(b-a).len();
            if(span<1)continue;
            V u=(b-a).unit(),v=-u.left();
            auto row=jiseong(world,f,u,span);
            if(!row.id)continue;
            ++found;
            const V p=a+u*row.centre;
            const float eye=world.ground(p)+1.61f;
            std::cout<<"Jiseong facade "<<row.id<<" clear width "<<row.half*2<<'\n';
            const float reach=row.id==72?9.79f:row.id==77?6.82f:5.49f;
            check(!mouth(world,f,u,span).width,"duplicate garage on matched driveway");
            check(!world.clear(p,.09f),"unknown garage interior is walkable");
            check(clearView({p-v*3.14f,v,2*row.half,4.f,-1},eye)&&
                 !clearView({p-v*3.55f,v,2*row.half,4.f,-1},eye),"missing recess or back wall");
            for(float side:{-1.f,1.f}){
                const V jamb=p+u*(side*row.half);
                check(clearView({jamb-u*(side*.11f)-v*1.42f,v,.16f,2.f,-1},eye)&&
                     !clearView({jamb+u*(side*.14f)-v*.42f,v,.16f,1.f,-1},eye),"Jiseong jamb");
            }
            int blocked=0;
            for(float d=1.14f;d<=reach;d+=.08f){
                for(float side:{-1.f,1.f}){
                    V q=p+v*d+u*(side*(row.id==79?1.11f:.17f));
                    blocked+=!world.clear(q,1.03f);
                }
            }
            check(!blocked,"Jiseong approach obstructed");
            for(const auto& wall:world.barriers){
                V r=nearest(p,wall.a,wall.b)-p;
                if(fabsf(dot(r,v))>.44f||fabsf(dot(r,u))>=row.half+wall.r)continue;
                check(fabsf(wall.r-.093f)>.001f,"glass collision across Jiseong entrance");
                check(fabsf(wall.r-.16f)>.001f,"structural post inside Jiseong garage");
            }
            int doors=0,modules=0;
            for(auto& [key,batch]:world.batches)for(size_t j=0;j+3<batch.vert.size();j++){
                const auto& l=batch.vert[j];const auto& r=batch.vert[j+1];
                bool clinic=row.id==79&&clinicDoorEdge(l,r);
                if((!clinic&&(l.color>>24)!=Shop)||l.color!=r.color||l.uv.z||r.uv.z||l.uv.x>=r.uv.x)continue;
                const V mid=(l.p.flat()+r.p.flat())*.5f;
                float x=dot(mid-a,u),width=(r.p.flat()-l.p.flat()).len();
                if(x<0||x>span||fabsf(dot(mid-a,v))>.35f||dot((r.p.flat()-l.p.flat()).unit(),u)<.99f)continue;
                check(fabsf(x-row.centre)>row.half+width*.5f,"shop mesh through vehicle opening");
                if(l.uv.x<=.001f||r.uv.x>=.999f)continue;
                ++doors;
                for(int k=0;k<row.count();k++)if(x>row.edge(k,span)&&x<row.edge(k+1,span))modules|=1<<k;
                if(row.id==79)check(clinic&&fabsf(x-(span*.75f+.845f))<.002f&&fabsf(width-2.32f)<.002f,
                                     "hospital entrance moved or narrowed");
                if((row.id==72||row.id==79)&&x>row.edge(1,span)&&x<row.edge(2,span)){
                    const float start=row.edge(1,span),bay=row.edge(2,span)-start;
                    float room=bay-.41f-(clinic?1.52f:0.f),lo=x-.5f*width-start-.29f;
                    check(fabsf(l.uv.x-lo/room)<.001f&&fabsf(r.uv.x-(lo+width)/room)<.001f&&
                          fabsf(dot(mid-a,v)-leafOffset)<.002f,"Jiseong door UV or setback");
                    if(!clinic)check(fabsf(x-start-.65f*bay)<.002f&&fabsf(width-1.91f)<.002f,
                                     "restaurant entrance moved or narrowed");
                }
                check(approach(mid+v*.56f,v,1.f,.61f),"Jiseong entrance width");
                for(float side:{-.30f,0.f,.30f}){
                    V q=mid+v*1.56f+u*side;
                    for(int i=1;i<=40;i++){
                        V target=mid+v*(.56f+.05f*abs(i-20))+u*side;
                        check(world.validSpawn(target)&&(world.step(q,target-q)-target).len()<.003f,
                              "Jiseong door return walk");
                        q=target;
                    }
                }
            }
            check(doors==(row.id==72?2:1)&&modules==(row.id==72?3:2),"wrong adjacent pedestrian doors");
            leaves+=doors;
        }
    }
    check(found==(world.localBuildings?3:0),"Jiseong location count");
    std::cout<<"Jiseong recesses "<<found<<" adjoining doors "<<leaves<<'\n';
}
// Match precisely the closed separator in the three paired portals. A
// point can touch multiple barriers. World::clear returning false alone
// cannot tell us whether a second obstacle is hidden inside that island.
bool onlyPayIsland(const vector<Barrier>& barriers,places::Reveal form,V p,V v,V q){
    using places::Reveal;
    if(form!=Reveal::Paragon&&form!=Reveal::Star&&form!=Reveal::HOne)return false;
    const V nearEnd=p+v*.50f,farEnd=p+v*2.38f;
    bool found=false;
    for(const auto& b:barriers){
        if((q-nearest(q,b.a,b.b)).len()>=.09f+b.r)continue;
        if(found||fabsf(b.r-.24f)>.001f)return false;
        auto matches=[&](V a,V z){return (a-nearEnd).len()<=.001f&&(z-farEnd).len()<=.001f;};
        if(!matches(b.a,b.b)&&!matches(b.b,b.a))return false;
        found=true;
    }
    return found;
}

void payIslandCheck(){
    using places::Reveal;
    const V p={1,2},v={.6f,.8f},q=p+v*1.54f;
    const Barrier island{p+v*.50f,p+v*2.38f,.24f},post{q,q,.05f};
    for(auto form:{Reveal::Paragon,Reveal::Star,Reveal::HOne}){
        auto sole=[&](vector<Barrier> b){return onlyPayIsland(b,form,p,v,q);};
        check(sole({island,{p,p,.05f}}),"exact island with remote post");
        check(!sole({island,post})&&!sole({post,island})&&!sole({island,island}),"overlapping island obstacles");
        check(!sole({{island.a,island.b,.242f}})&&!sole({{island.a+v*.002f,island.b,.24f}})&&
              !sole({{island.a,island.b-v*.002f,.24f}}),"island tolerance");
        check(!sole({post})&&!sole({}),"missing island");
    }
    check(!onlyPayIsland({island},Reveal::Stay,p,v,q),"unrelated portal island");
}

// Follow the loaded kerb on both sides of the threshold. Include the
// last stride at the corner, where a tree stake can catch a pedestrian
// even though the full width of the driveway is clear.
void eastFootway(V p,V u,float half){
    const auto& edge=world.find(1593).pts;
    V v=-u.left();
    auto at=[&](float x,float inset){
        float reach=24;
        for(size_t i=1;i<edge.size();++i){
            V a=edge[i-1]-p,d=edge[i]-edge[i-1];
            float length=dot(d,u);
            if(fabsf(length)<.001f)continue;
            float t=(x-dot(a,u))/length;
            if(t<0||t>1)continue;
            float depth=dot(a+d*t,v);
            if(depth>=2.6f)reach=min(reach,depth);
        }
        check(reach<24,"missing east kerb");
        return p+u*x+v*(reach-inset);
    };
    int trees=0,stakes=0;
    for(const auto& b:world.barriers){
        const float x=dot(b.a-p,u),depth=dot(b.a-p,v);
        if(x<half||x>half+4.f||depth<5.f||depth>9.f)continue;
        if(b.r>.19f&&(b.a-b.b).len()<.01f)++trees;
        if(fabsf(b.r-.049f)<.001f&&fabsf((b.a-b.b).len()-.64f)<.01f){
            ++stakes;
            check(dot(b.b-p,u)>half+1.2f,"stake inside footway return");
        }
    }
    check(trees==1&&stakes==2,"missing relocated tree or stake");
    const float end=half+.78f;
    int blocked=0;
    float margin=24;
    for(float sign:{-1.f,1.f})for(float inset:{1.94f,2.70f,3.44f}){
        V prev=at(-sign*end,inset);
        for(int i=1;;++i){
            float t=min(.08f*i,2*end);
            V q=at(sign*(t-end),inset);
            if(!world.validSpawn(q)||(world.step(prev,q-prev)-q).len()>.003f)++blocked;
            for(const auto& b:world.barriers)
                margin=min(margin,(q-nearest(q,b.a,b.b)).len()-b.r-.29f);
            prev=q;
            if(t>=2*end)break;
        }
    }
    std::cout<<"east footway blocked "<<blocked<<" spare "<<margin<<" m\n";
    check(!blocked&&margin>0,"east footway blocked");
}

// At the Stars entrance, three flexible marker posts stand between
// the lanes. A second overlapping object still fails the approach test.
bool onlySeparator(places::Reveal form,V p,V v,V q){
    if(form!=places::Reveal::Stars)return false;
    int count=0;
    for(const auto& b:world.barriers){
        if((q-nearest(q,b.a,b.b)).len()>=.09f+b.r)continue;
        if(fabsf(b.r-.044f)>.0001f||(b.a-b.b).len()>.0002f)return false;
        bool match=false;
        for(float z:{4.73f,6.28f,7.83f})
            if((b.a-(p+v*z)).len()<.001f)match=true;
        if(!match||++count>1)return false;
    }
    return count==1;
}
void portalCheck(){
    payIslandCheck();
    using namespace places;
    int mouths=0,reveals=0;
    for(auto& f:world.data)if(f.type=='B'&&record(f)){
        V a=f.pts.back();
        for(auto b:f.pts){
            V u=(b-a).unit(),v=-u.left();
            float span=(b-a).len();
            auto m=mouth(world,f,u,span);
            V p=a+u*(m.fraction*span);
            a=b;
            if(!m.width)continue;
            ++mouths;
            for(auto& t:world.grove){
                V d=t.pose.p.flat()-p;
                if(dot(v,d)<0||dot(v,d)>m.approach+.66f)continue;
                const float radius=m.form==Reveal::Star?1.03f:.66f;
                check(fabsf(dot(u,d))>m.width*.5f+radius,"tree pit across vehicle approach");
            }
            if(m.form==Reveal::Mirae){
                check(m.fraction>1.f&&approach(p+v*6.f,-v,9.98f,m.width*.5f),"blocked Mirae alley");
                check(!world.clear(p-v*4.44f,.12f),"Mirae gate missing");
                continue;
            }
            if(m.form==Reveal::Valley)continue;
            int blocked=0;
            for(float x=.16f-m.width*.5f;x<m.width*.5f-.1f;x+=.12f)
                for(float d=1.1f;d<m.approach;d+=.12f){
                    V q=p+u*x+v*d;
                    if(!world.clear(q,.09f)&&!onlyPayIsland(world.barriers,m.form,p,v,q)&&
                       !onlySeparator(m.form,p,v,q))++blocked;
                }
            std::cout<<f.name<<" approach obstructions "<<blocked<<'\n';
            check(!blocked,"blocked storefront approach");
            if(m.form==Reveal::Magellan||m.form==Reveal::WeaverSide){
                check(m.bay<0&&m.fraction>1.f&&world.clear(p,1.05f),"northern passage obstructed");
                continue;
            }
            if(m.form==Reveal::Triumph||m.form==Reveal::STown) eastFootway(p,u,m.width*.5f);
            if(m.form==Reveal::Triumph){
                float eye=world.ground(p)+1.64f;
                check(m.bay==-1&&m.fraction==.125f&&fabsf(m.width-span*.25f+.43f)<.001f,
                      "Triumph paired frontage width");
                for(float side:{-1.f,1.f}){
                    V q=p+u*(side*span*.0625f);
                    check(!world.clear(q,.04f),"missing Triumph wall");
                    for(float d=1.13f;d<m.approach;d+=.08f)
                        check(world.clear(q+v*d,1.03f),"Triumph vehicle axis blocked");
                    check(clearView({q-v*1.52f,v,2.8f,2.23f,-1},eye),"blocked Triumph passage");
                    check(!clearView({q-v*1.87f,v,2.8f,2.38f,-1},eye),"missing Triumph backing");
                }
                check(!clearView({p-v*.46f,v,.18f,1.04f,-1},eye),"missing Triumph divider");
                continue;
            }
            if(m.modules){
                float cell=span/m.modules,x=span*m.fraction-cell*m.bay;
                check(min(x,cell-x)>m.width*.5f+.3f,"garage clips structural pier");
            }
            ++reveals;
            float eye=world.ground(p)+1.64f;
            check(!world.clear(p,.1f),"visual parking reveal opened an unmodelled route");
            const bool shutter=m.form==Reveal::Hansol;
            if(shutter){
                check(clearView({p-v*.28f,v,m.width,3.8f,-1},eye),"obscured car lift");
                check(!clearView({p-v*.66f,v,m.width,3.8f,-1},eye),"missing car lift shutter");
            }else check(clearView({p-v*3.14f,v,m.width,4.05f,-1},eye),"front or return through portal");
            check(!clearView({p-v*3.55f,v,m.width,4.12f,-1},eye),"missing portal end");
            for(float side:{-1.f,1.f}){
                float edge=m.width*.5f;
                V inside=p+u*(side*(edge-.12f)),outside=p+u*(side*(edge+.13f));
                check(clearView({inside-v*(shutter?.24f:1.76f),v,.2f,2.47f,-1},eye),"jamb too wide");
                check(!clearView({outside-v*.4f,v,.2f,1.2f,-1},eye),"missing jamb");
            }
            if(m.form==Reveal::GWell)
                check(!clearView({p-v*1.4f,v,.55f,2.12f,-1},eye),"G Well central pier");
        }
    }
    std::cout<<"Parking approaches "<<mouths<<" recessed bays "<<reveals<<"\n";
    check(mouths==(world.localBuildings?50:0)&&reveals==(world.localBuildings?45:0),
          "wrong number of linked approaches / portals");
}

struct DisplayFace {V p,axis;float half,lo,hi;};
void printGaps(const char* name,const vector<DisplayFace>& prints,const vector<DisplayFace>& surfaces){
    float minGap=1.f;
    for(auto print:prints){
        V normal=-print.axis.left();
        float gap=1.f;
        for(auto s:surfaces){
            if(s.hi<print.lo||s.lo>print.hi||fabsf(dot(s.axis,print.axis))<.999f)continue;
            V d=print.p-s.p;
            if(fabsf(dot(d,print.axis))>=s.half+print.half-.001f)continue;
            float depth=dot(d,normal);
            if(depth>=-.001f)gap=min(gap,depth);
        }
        check(gap>.016f&&gap<.05f,"south print flush or detached from backing");
        minGap=min(minGap,gap);
    }
    std::cout<<name<<" printed faces "<<prints.size()<<" min backing gap "<<minGap<<'\n';
}

// Inspect emitted mesh, including the two side faces of the Prime blade.
// A board must not lose its print with a detail cut, or have a backing
// within a few millimetres of its print at oblique viewing angles.
void southDisplays(const Feature& f,bool market){
    size_t k=places::frontage(world,f,{1,0});
    if(k==f.pts.size()){check(false,"east display wall missing");return;}
    V a=f.pts[k],b=f.pts[(k+1)%f.pts.size()],u=(b-a).unit(),v=-u.left();
    float width=(b-a).len();
    vector<DisplayFace> surfaces,prints;
    int floors[2]{},letters[2]{},folds=0;
    float canopy=0;
    for(const auto& [key,batch]:world.batches){
        const auto& ids=batch.idx;
        for(size_t j=0;j+5<ids.size();j+=3){
            if(ids[j]!=ids[j+3]||ids[j+2]!=ids[j+4]||ids[j+5]!=ids[j]+3)continue;
            const auto& l=batch.vert[ids[j]];
            const auto& r=batch.vert[ids[j+1]];
            const auto& top=batch.vert[ids[j+5]];
            if(l.p.y!=r.p.y||l.p.y>=top.p.y)continue;
            V p=(l.p.flat()+r.p.flat())*.5f;
            if((p-nearest(p,a,b)).len()>1.7f)continue;
            float h=l.p.y-world.ground(p);
            if(h<0||h>8.6f)continue;
            V span=r.p.flat()-l.p.flat(),rise=top.p.flat()-l.p.flat();
            if(market&&l.color==Paint(0x912919,Steel).code()&&dot(span,u)>4){
                check(batch.detail==0&&dot(rise,v)>.02f&&fabsf(dot(span,u)-width)<.002f,
                      "market rib detail cut, flat overlay or stepped seam");
                ++folds;
            }
            if(!market&&(l.color>>24)==Cloth&&dot(rise,v)<-1.f&&dot(span,u)>.25f){
                check(batch.detail==0&&h>2.5f&&h<3,"Prime canopy clearance or detail cut");
                canopy+=dot(span,u);
            }
            if(rise.len()>.001f||span.len()<.035f)continue;
            DisplayFace face{p,span.unit(),span.len()*.5f,l.p.y,top.p.y};
            if((l.color>>24)!=Sign){surfaces.push_back(face);continue;}
            int tile=l.color&0xffffff;
            if(market){
                if((tile!=54&&tile!=55)||top.p.y-l.p.y<1.9f)continue;
                check(dot(face.axis,u)>.999f&&h<1.2f&&l.uv.z>=6/256.f&&top.uv.z<=90/256.f,
                      "market print orientation or atlas bleed");
            }else{
                if(h<4.7f||fabsf(dot(face.axis,v))<.99f)continue;
                int side=dot(face.axis,v)>0;
                if(tile==places::Gyodae&&h>7.4f)++floors[side];
                else if(tile==55&&h<7.4f)++letters[side];
                else continue;
            }
            check(batch.detail==0,"primary south sign disappears at detail cut");
            prints.push_back(face);
        }
    }
    if(market){
        int bays=max(1,int(width/6.5f));
        check(int(prints.size())==3*bays&&folds==13,"market food or fold coverage");
        for(const auto& p:prints)
            check(fabsf(p.lo-prints.front().lo)<.001f,"market panel seam");
    }else{
        for(int i=0;i<2;++i)check(floors[i]==1&&letters[i]==5,"Prime projecting sign face");
        check(canopy>width*.25f&&canopy<width*.36f,"Prime awning missing or duplicated");
    }
    printGaps(market?"market":"Prime",prints,surfaces);
}

void southStreet(){
    const auto doors=places::southDoors(world),repeat=places::southDoors(world);
    static World empty;
    check(places::southDoors(empty).empty(),"south cross-world leak");
    check(doors.size()==repeat.size(),"unstable south count");
    size_t linked=0;
    for(size_t i=0;i<min(doors.size(),repeat.size());++i){
        const auto& a=doors[i];const auto& b=repeat[i];
        check((a.centre-b.centre).len()==0&&(a.outward-b.outward).len()==0&&
              a.art==b.art&&a.width==b.width&&a.depth==b.depth,"unstable south door");
        check(a.art==53+int(i),"unexpected south door or order");
    }
    const V start{-14.11f,-10},axis=V{.9f,-40}.unit();
    for(float station:{0.f,11.f,16.4f,22.f,33.f}){
        int trees=0;
        for(auto& tree:world.grove)
            if((tree.pose.p.flat()-start-axis*station).len()<.01f)++trees;
        check(trees==(station==11?0:1),"west parking exit tree station");
    }
    // Read the actual lower edges, not the list of intended assignments.
    // UVs under the shop headers may also encode food panels and arrows.
    for(const auto& f:world.data){
        if(f.type!='B'||(f.name!="103-7"&&f.name!="104-6"))continue;
        const bool market=f.name=="103-7";
        southDisplays(f,market);
        ++linked;
        auto door=std::find_if(doors.begin(),doors.end(),[&](const auto& d){return d.art==(market?53:54);});
        if(door==doors.end()){check(false,"missing south API door");continue;}
        V normal=market?V{0,1}:V{1,0};
        auto k=places::frontage(world,f,normal);
        if(k==f.pts.size()){check(false,"missing surveyed wall");continue;}
        V start=f.pts[k],end=f.pts[(k+1)%f.pts.size()],u=(end-start).unit(),v=-u.left();
        V wait=door->centre+door->outward*(market?.76f:1.19f);
        check((v-door->outward).len()<.0001f&&door->depth>=1.56f&&
              world.clear(wait,.30f)&&world.validSpawn(wait),"south wait clearance");
        check(approach(door->centre+v*.56f,v,door->depth-.56f,door->width*.5f),"south approach width");
        vector<std::pair<float,int>> signs;
        vector<float> leaves;
        bool upper=false;
        for(const auto& [key,b]:world.batches)for(size_t i=0;i+3<b.vert.size();++i){
            const auto& a=b.vert[i];const auto& d=b.vert[i+1];
            if(a.color!=d.color||a.uv.z!=d.uv.z||a.uv.x>=d.uv.x)continue;
            int material=a.color>>24;
            if(material!=Shop&&material!=Sign)continue;
            V p=(a.p.flat()+d.p.flat())*.5f;
            if((nearest(p,start,end)-p).len()>.45f||dot(d.p.flat()-a.p.flat(),u)<.95f)continue;
            if(material==Shop&&a.uv.z==0&&a.uv.x>.001f&&d.uv.x<.999f){
                check(clearView(*door,a.p.y+1.59f),"south visual obstruction");
                leaves.push_back(dot(p-start,u));
                check((door->centre-p).len()<.001f&&fabsf((d.p-a.p).len()-door->width)<.001f,
                      "south API differs from rendered leaf");
                check(!world.clear(p,.29f),"south door missing collision");
                check(approach(p+v*.56f,v,1.f,(d.p-a.p).len()*.5f),"south shop approach");
            }
            if(material==Sign&&(a.color&0xffffff)==55&&a.uv.x>.75f&&d.uv.x>.99f&&
               a.p.y-world.ground(p)>6.5f&&a.p.y-world.ground(p)<8.6f)upper=true;
            if(material==Sign&&a.uv.x<.015f&&d.uv.x>.985f)
                signs.emplace_back(dot(p-start,u),int(a.color&0xffffff));
        }
        std::sort(signs.begin(),signs.end());
        vector<int> order;
        for(auto [x,art]:signs)order.push_back(art);
        check(order==(market?vector<int>{53}:vector<int>{55,54,21}),"south photo order");
        check(upper==!market,"second-floor fascia missing or wrong location");
        check(leaves.size()==1&&!signs.empty()&&
              fabsf(leaves[0]-signs[signs.size()/2].first)<(end-start).len()/6,"south doorway");
        std::cout<<"south art "<<door->art<<" width "<<door->width<<" depth "<<door->depth<<'\n';
    }
    check(doors.size()==linked&&(world.localBuildings||linked==1),"south API count");
}
bool contains(const Feature& f,V p){
    bool inside=false;
    V a=f.pts.back();
    for(V b:f.pts){
        if((a.z>p.z)!=(b.z>p.z)&&p.x<(b.x-a.x)*(p.z-a.z)/(b.z-a.z)+a.x)inside=!inside;
        a=b;
    }
    return inside;
}

bool overlaps(const Feature& f,const Feature& g){
    if(contains(f,g.pts.front())||contains(g,f.pts.front()))return true;
    V a=f.pts.back();
    for(V b:f.pts){
        V c=g.pts.back();
        for(V d:g.pts){
            if(cross(b-a,c-a)*cross(b-a,d-a)<0&&cross(d-c,a-c)*cross(d-c,b-c)<0)return true;
            c=d;
        }
        a=b;
    }
    return false;
}

void valleyWalls(const Feature& f,const places::Elevation& e,float ground){
    check(e.levels==9&&e.base==9,"Water Valley storeys");
    V centre{};
    for(V p:f.pts)centre=centre+p;
    centre=centre*(1.f/f.pts.size());
    // Verify the actual bottom edge of every stepped plate, not just the
    // area helper. A single full-height curtain wall fails this check.
    for(auto [floor,area]:std::map<int,float>{{2,1426.5f},{6,1238.3f},{8,1073.7f},{9,910.f}}){
        float y=ground+e.slab(floor);
        vector<V> expected;
        for(V p:f.pts)expected.push_back(centre+(p-centre)*sqrtf(area/1426.5f));
        for(const auto& [key,b]:world.batches){
            if(expected.empty())break;
            for(auto& a:b.vert){
                if((a.color>>24)!=Facade||fabsf(a.p.y-y)>.002f)continue;
                std::erase_if(expected,[&](V p){return (a.p.flat()-p).len()<.002f;});
            }
        }
        check(expected.empty(),"Water Valley tier corners");
    }
}

void highvillWalls(const Feature& f,const places::Elevation& e,float ground){
    check(e.levels==26&&e.office&&e.base==2&&e.retail==2,"Highvill shop / office boundary");
    // Every perimeter edge must end at a real mesh row, including the
    // transition floors. Check the lower and upper edges of all 24 storeys.
    std::map<int,vector<V>> rows;
    for(int n=3;n<=27;++n)rows[n]=f.pts;
    const float start=ground+e.slab(3),pitch=e.slab(4)-e.slab(3);
    for(const auto& [key,b]:world.batches)for(const auto& a:b.vert){
        if((a.color>>24)!=Hotel)continue;
        int n=3+int(roundf((a.p.y-start)/pitch));
        if(n<3||n>27||fabsf(a.p.y-ground-e.slab(n))>.002f)continue;
        std::erase_if(rows[n],[&](V p){return (a.p.flat()-p).len()<.002f;});
    }
    for(const auto& [floor,missing]:rows)check(missing.empty(),"Highvill office window row");
}

void trimFaces(){
    using namespace places;
    Batch solid;
    auto saved=world.active;
    world.active=&solid;
    V p={1.3f,-.7f},u=V{3,4}.unit();
    Paint finish(0x646464,Steel);
    world.box(p,u,1.7f,.1f,.34f,1.23f,finish);
    auto compare=[&](Fit fit,vector<int> faces){
        Batch trim;
        world.active=&trim;
        mounted(world,p,u,1.7f,.1f,.34f,1.23f,finish,fit);
        check(trim.vert.size()==4*faces.size()&&trim.idx.size()==6*faces.size(),"trim face budget");
        if(trim.idx.size()!=6*faces.size())return;
        for(size_t i=0;i<trim.idx.size();++i){
            const Vertex& a=solid.vert.at(solid.idx.at(faces[i/6]*6+i%6));
            const Vertex& b=trim.vert.at(trim.idx[i]);
            check((a.p-b.p).len()<1e-5f&&(a.n-b.n).len()<1e-5f&&
                  (a.uv-b.uv).len()<1e-5f&&a.color==b.color,"changed exposed trim face");
        }
    };
    compare(Fit::Backed,{0,1,3,4,5});
    compare(Fit::OnSill,{0,1,3,4});
    compare(Fit::BetweenPosts,{0,4,5});
    compare(Fit::BetweenRails,{0,1,3});
    world.active=saved;
}

struct ShopPanel {DisplayFace face; V rise; uint32_t color; int detail;};
using ShopPrints=vector<std::pair<int,DisplayFace>>;
enum class FrontRow { HighvillEast, ValleyNorth };
void shopDisplays(FrontRow,const ShopPrints&,const vector<ShopPanel>&,const vector<V>&);

// Compare both edges of each slanted strip. Area alone would miss a gap
// compensated by an overlap at the other end.
struct PortalRun {
    struct Piece {float a,b,c,d;bool accent;};
    vector<Piece> pieces;
    void verify(float start,float finish,int accents,const char* message){
        std::sort(pieces.begin(),pieces.end(),[](const Piece& a,const Piece& b){return a.a<b.a;});
        float left=start,right=start;
        bool ok=true;
        for(auto p:pieces){
            ok&=fabsf(p.a-left)<.001f&&fabsf(p.b-right)<.001f&&p.c>p.a&&p.d>p.b;
            left=p.c;right=p.d;
            if(p.accent)--accents;
        }
        check(ok&&!accents&&fabsf(left-finish)<.001f&&fabsf(right-finish)<.001f,message);
    }
};

void valleyPrints(const vector<DisplayFace>& prints,const vector<ShopPanel>& panels){
    float minGap=1,minSide=1;
    for(auto p:prints){
        float gap=1,margin=0,vertical=0;
        V v=-p.axis.left();
        for(const auto& panel:panels){
            const auto& s=panel.face;
            if(panel.detail||panel.rise.len()>.001f||dot(p.axis,s.axis)<.999f)continue;
            V delta=p.p-s.p;
            float d=dot(delta,v),side=s.half-fabsf(dot(delta,p.axis))-p.half;
            if(d<-.001f||d>=gap||side<=-2*p.half||s.hi<p.lo||p.hi<s.lo)continue;
            gap=d;margin=side;vertical=min(s.hi-p.hi,p.lo-s.lo);
        }
        check(gap>.020f&&gap<.024f&&margin>.04f&&vertical>.028f,"Valley wayfinding print clearance");
        // Project either outer edge onto the backing at 45 and 60 degrees.
        for(float slope:{1.f,1.732051f})check(margin>gap*slope,"Valley oblique print overhang");
        minGap=min(minGap,gap);minSide=min(minSide,margin);
    }
    check(prints.size()==10,"Valley wayfinding count");
    std::cout<<"Valley entrance prints "<<prints.size()<<" min gap "<<minGap<<" min margin "<<minSide<<'\n';
}

// Use the emitted water faces and trim, including after a distance cut.
void valleyWindows(V a,V u,float bay,vector<DisplayFace> panes,
                   const vector<ShopPanel>& panels,bool closeDetails){
    V v=-u.left();
    auto across=[&](const DisplayFace& f){return dot(f.p-a,u);};
    auto depth=[&](const DisplayFace& f){return dot(f.p-a,v);};
    auto byHeight=[](const DisplayFace& l,const DisplayFace& r){return l.lo<r.lo;};
    auto byStation=[&](const DisplayFace& l,const DisplayFace& r){return across(l)<across(r);};
    vector<DisplayFace> base,rails,posts,vents,mullions,green,orange;
    for(const auto& item:panels){
        const auto& f=item.face;
        float station=across(f)/bay;
        if(item.rise.len()>.001f||dot(f.axis,u)<.999f)continue;
        auto keep=[&](vector<DisplayFace>& group){
            check(!item.detail,"Valley display or stripe lost at distance");
            group.push_back(f);
        };
        if(station>0&&station<.5f){
            if(item.color==Paint(0x24875d,Plain).code())keep(green);
            if(item.color==Paint(0xe68137,Plain).code())keep(orange);
        }
        if(station<=3||station>=4||depth(f)>.22f)continue;
        if(item.color==Paint(0x174872,Panels).code())keep(base);
        if(item.color==Paint(0x547881,Steel).code())keep(posts);
        if(item.color==Paint(0x707a80,Steel).code()&&f.half>1)keep(rails);
        if(item.color==Paint(0x30363a,Steel).code()&&fabsf(f.half-.23f)<.001f)vents.push_back(f);
        if(fabsf(f.half-.026f)<.001f&&f.hi-f.lo>1.5f)mullions.push_back(f);
    }
    check(green.size()==2&&orange.size()==2,"Valley convenience stripe count");
    std::sort(green.begin(),green.end(),byHeight);
    std::sort(orange.begin(),orange.end(),byHeight);
    for(size_t i=0;i<min(green.size(),orange.size());++i){
        auto g=green[i],o=orange[i];
        check(fabsf(g.lo-o.hi-.010f)<.001f&&fabsf(g.half-o.half)<.001f&&
              (g.p-o.p).len()<.001f&&g.half>1,"Valley glass stripe gap or alignment");
    }
    if(panes.size()!=3||posts.size()!=4||rails.size()!=2||base.size()!=1){
        check(false,"Valley three tanks and frame");return;
    }
    std::sort(rails.begin(),rails.end(),byHeight);
    std::sort(posts.begin(),posts.end(),byStation);
    std::sort(panes.begin(),panes.end(),byStation);
    const auto& panel=base.front();
    check(fabsf(panel.hi-rails[0].lo)<.001f,"Valley cabinet rail joint");
    for(const auto& m:mullions)if(fabsf(across(m)-across(panel))<panel.half)
        check(fabsf(m.lo-rails[1].hi)<.001f,"Valley window mullion crosses cabinet");
    check(!closeDetails||!mullions.empty(),"Valley mullions missing above tank");
    int slots[2]{};
    for(auto slot:vents){
        float gap=depth(slot)-depth(panel);
        ++slots[across(slot)>across(panel)];
        check(gap>.018f&&gap<.022f&&depth(slot)<.219f&&
              slot.lo>panel.lo+.015f&&slot.hi<panel.hi-.015f,"Valley vent clearance");
    }
    if(closeDetails||!vents.empty())check(slots[0]==5&&slots[1]==5,"Valley vent rows");
    for(auto post:posts)
        check(fabsf(post.lo-rails[0].hi)<.001f&&fabsf(post.hi-rails[1].lo)<.001f&&
              depth(post)<.219f,"Valley post rail joint");
    for(size_t i=0;i<panes.size();++i){
        auto p=panes[i];
        check(rails[0].hi>p.lo&&rails[1].lo<p.hi&&rails[1].lo-rails[0].hi>.60f&&
              depth(rails[0])>depth(p)&&depth(rails[1])>depth(p),"Valley rail masking");
        for(int j:{0,1}){
            auto post=posts[i+j];
            float d=depth(post)-depth(p),offset=across(p)+(j?1:-1)*p.half-across(post);
            for(float slope:{-1.732051f,-1.f,1.f,1.732051f})
                check(d>0&&fabsf(offset+d*slope)<post.half,"Valley seam visible at oblique angle");
        }
    }
}

void valleyFront(const Feature& f,const vector<V>& glass,bool closeDetails=true){
    using namespace places;
    size_t k=frontage(world,f);
    if(k==f.pts.size()){check(false,"missing Water Valley north frontage");return;}
    V a=f.pts[k],b=f.pts[(k+1)%f.pts.size()],u=(b-a).unit(),v=-u.left();
    float bay=(b-a).len()/5;
    V q=world.localBuildings?a+u*((b-a).len()*.89f):b-u*(bay*.5f);
    check(v.z>.88f&&bay>=6.5f,"Water Valley frontage orientation");
    float eye=world.ground(q)+1.62f;
    check(clearView({q-v*2.92f,v,bay*.64f,4.41f,-1},eye),"portal filled by wall");
    check(!clearView({q-v*3.6f,v,bay*.64f,4.41f,-1},eye),"open back of portal");
    check(!clearView({q-v*.81f,v,bay*.64f,1.41f,-1},eye-.62f),"missing stationary gate");
    for(int j=0;j<5;++j){
        V centre=a+u*(bay*(j+.5f));
        check(!world.clear(centre,.29f),"north collision shell gap");
        check(approach(centre+v*.64f,v,.92f,.96f),"north sidewalk obstruction");
    }
    int leaves=0;
    for(V p:glass)if((p-nearest(p,a,b)).len()<.28f){
        ++leaves;
        float station=dot(p-a,u)/bay;
        check(station>1&&station<2,"unverified shop door on Water Valley north");
        check(approach(p+v*.56f,v,1.f,.85f),"Water Valley common door approach");
    }
    check(leaves==1,"expected one common entrance on Water Valley north");
    int upper=0,glyphs=0,number=0,gold=0,parking=0,blade=0;
    vector<DisplayFace> prints,tanks;
    PortalRun ceiling,returns[2],beam,posts[2];
    struct Notices {int headers=0,lines=0;float area=0;} cards[2];
    float floor=world.ground(q)+.036f,half=world.localBuildings?2.8f:bay*.665f*.5f;
    ShopPrints signs;
    vector<ShopPanel> panels;
    for(const auto& [key,batch]:world.batches){
        const auto& ids=batch.idx;
        for(size_t j=0;j+5<ids.size();j+=3){
            if(ids[j]!=ids[j+3]||ids[j+2]!=ids[j+4]||ids[j+5]!=ids[j]+3)continue;
            const auto &l=batch.vert[ids[j]],&r=batch.vert[ids[j+1]],&t=batch.vert[ids[j+5]];
            V rel=l.p.flat()-q;
            if(fabsf(l.p.y-floor)<3.3f&&dot(rel,rel)<bay*bay){
                const auto& tr=batch.vert[ids[j+2]];
                float x=dot(rel,u),z=dot(rel,v),xr=dot(r.p.flat()-q,u);
                float h=l.p.y-floor;
                if(fabsf(h-3.18f)<.001f&&fabsf(t.p.y-l.p.y)<.001f&&x<0&&xr>0){
                    float end=dot(t.p.flat()-q,v);
                    // Only downward faces. The rails' hidden top is inside the slab.
                    if(end>z)ceiling.pieces.push_back({z,z,end,end,false});
                }
                if(fabsf(fabsf(x)-half)<.001f&&fabsf(xr-x)<.001f&&h<0&&t.p.y>floor+3.1f){
                    float end=dot(r.p.flat()-q,v);
                    returns[x>0].pieces.push_back({min(z,end),min(z,end),max(z,end),max(z,end),false});
                }
                if(fabsf(z+.2285f)<.01f&&fabsf(h-.91f)<.001f&&xr>x&&fabsf(dot(r.p.flat()-q,v)-z)<.001f){
                    beam.pieces.push_back({x,dot(t.p.flat()-q,u),xr,dot(tr.p.flat()-q,u),
                                           l.color==Paint(0xb52e1b,Illuminated).code()});
                    check(!batch.detail,"Valley gate detail cut");
                }
                if(z>.20f&&z<.23f&&fabsf(fabsf(x+.0715f)-half-.073f)<.002f&&fabsf(xr-x-.143f)<.002f){
                    posts[x>0].pieces.push_back({h,r.p.y-floor,t.p.y-floor,tr.p.y-floor,
                                                l.color==Paint(0xe6bd40,Panels).code()});
                    check(!batch.detail,"Valley warning detail cut");
                }
            }
            if(l.p.y!=r.p.y||t.p.y<=l.p.y)continue;
            V mid=(l.p.flat()+r.p.flat())*.5f,span=r.p.flat()-l.p.flat();
            float x=dot(mid-a,u)/bay,d=dot(mid-a,v);
            if(x<0||x>5||d<0||d>1.3f||span.len()<.035f)continue;
            DisplayFace face{mid,span.unit(),span.len()*.5f,l.p.y,t.p.y};
            float h=l.p.y-world.ground(mid);
            bool projecting=x>1&&x<2&&d>.9f&&d<1.2f&&h>3.3f&&h<3.8f&&fabsf(dot(face.axis,v))>.999f;
            if((l.color>>24)!=Sign){
                if((l.color>>24)==Plain&&fabsf(d-.231f)<.001f&&h>1&&h<1.7f&&
                   ((x>.5f&&x<1)||(x>2&&x<3))){
                    auto& card=cards[x>2];
                    card.headers+=l.color==Paint(x>2?0xbd392e:0x633129,Plain).code();
                    card.lines+=l.color==Paint(0x433631,Plain).code();
                    card.area+=span.len()*(t.p.y-l.p.y);
                    check(batch.detail==1&&dot(face.axis,u)>.999f,"Valley paper orientation or distance");
                }
                if(projecting||dot(face.axis,u)>.999f)panels.push_back({face,t.p.flat()-l.p.flat(),l.color,batch.detail});
                continue;
            }
            int art=l.color&0xffffff;
            if(projecting||((art==Valley||art==Parking)&&l.uv.z==194/256.f)
               ||(art==Parking&&l.uv.z==195/256.f)){
                check(!batch.detail&&(projecting||dot(face.axis,u)>.999f),"Valley entrance print cut or direction");
                prints.push_back(face);
                if(projecting)++blade;
                else if(art==Valley)gold|=x>4?2:x>1&&x<2?1:0;
                else if(l.uv.z==194/256.f&&x>4)++parking;
            }
            check((art!=Seafood&&art!=Pub)||l.uv.z!=196/256.f,"emissive Valley window card");
            if(l.uv.z==194/256.f&&art>=Fish&&art<=Mart){
                check(batch.detail==0&&dot(face.axis,u)>.999f,"Water Valley print cut or orientation");
                signs.emplace_back(art,face);
            }
            // The tank and wayfinding crops start one pixel above the header UV.
            if(l.uv.z!=195/256.f||l.uv.z!=r.uv.z||l.uv.x>=r.uv.x)continue;
            check(dot(face.axis,u)>.999f&&d>0&&d<.5f,"Water Valley print direction");
            if(art==Fish&&x>3&&x<4&&d<=.219f&&h<.7f){
                check(!batch.detail,"Valley tank face lost at distance");
                tanks.push_back(face);
            }
            if(art!=Parking)continue;
            if(x>3&&x<4&&h>5&&h<7.4f)++upper;
            if(x>4&&x<5&&h>.5f&&h<2)++glyphs;
            if(x>1&&x<2&&h>2.3f&&h<3)++number;
        }
    }
    valleyWindows(a,u,bay,tanks,panels,closeDetails);
    check(upper==1&&glyphs==3&&number==1,"Water Valley display and wayfinding");
    check(gold==3&&parking==1&&blade==2,"Valley gold names, P and projecting title");
    valleyPrints(prints,panels);
    if(closeDetails)for(auto card:cards)
        check(card.headers==3&&card.lines==9&&fabsf(card.area-3*.276f*.395f)<.001f,
              "Valley window cards or ink missing");
    ceiling.verify(-3.28f,.195f,0,"Valley ceiling gap or overlap");
    for(auto& wall:returns)wall.verify(-3.28f,.195f,0,"Valley return gap or overlap");
    beam.verify(.135f-half,half-.135f,7,"Valley stationary gate stripes");
    for(auto& post:posts)post.verify(0,2.33f,7,"Valley warning stripes");
    shopDisplays(FrontRow::ValleyNorth,signs,panels,glass);
}

// Retain the slope as well as the vertical drop. A ray is evaluated
// against the actual cloth, independently of trees and passing traffic.
void shopDisplays(FrontRow row,const ShopPrints& signs,const vector<ShopPanel>& panels,
                  const vector<V>& glass){
    using namespace places;
    const bool valley=row==FrontRow::ValleyNorth;
    int counts[Mart+1]{};
    float minSide=10.f,minGap=1.f,minBand=1.f;
    for(auto [art,sign]:signs){
        ++counts[art];
        V u=sign.axis,v=-u.left();
        const ShopPanel* nearestPanel=nullptr;
        float gap=1.f,margin=0;
        for(const auto& panel:panels){
            const auto& s=panel.face;
            if(panel.rise.len()>.001f||dot(s.axis,u)<.999f||s.hi<sign.lo||s.lo>sign.hi)continue;
            float side=s.half-fabsf(dot(s.p-sign.p,u))-sign.half;
            float d=dot(sign.p-s.p,v);
            if(side<=-2*sign.half||d<-.001f||d>=gap)continue;
            gap=d;margin=side;nearestPanel=&panel;
        }
        if(!nearestPanel){check(false,"shop sign backing missing");continue;}
        check(nearestPanel->detail==0,"shop sign backing detail cut");
        const auto* backing=&nearestPanel->face;
        check(gap>.020f&&gap<.024f&&margin>.04f&&margin>gap*1.733f,"shop print clearance");
        minGap=min(minGap,gap);minSide=min(minSide,margin);
        if(art==Dance||art==Art)continue;
        for(V door:glass)
            check(fabsf(dot(door-sign.p,u))>backing->half||fabsf(dot(door-sign.p,v))>.5f,
                  "unverified shop door");
        if(art!=Port&&art!=Puff&&art!=Noodles&&!valley)continue;
        check(approach(sign.p+v*.35f,v,.84f,.61f),"shop sidewalk clearance");
        if(art==Mart)continue;
        float floor=backing->lo-3.29f;
        vector<const ShopPanel*> cloth;
        int sill=0,base=0,lower=0,upper=0;
        const bool banded=art==Seafood||art==Pub;
        for(const auto& panel:panels){
            const auto& s=panel.face;
            if(dot(s.axis,u)<.999f||fabsf(dot(s.p-sign.p,u))>backing->half+.015f)continue;
            float d=dot(s.p-sign.p,v);
            if(art==Noodles){
                if(d<-.18f||d>0||s.half<backing->half-.1f)continue;
                if(s.lo>floor+.7f&&s.hi<floor+.85f&&(panel.color>>24)==Steel)++sill;
                else if(s.lo<floor+.2f&&s.hi>floor+.7f&&(panel.color>>24)==Panels)++base;
                else continue;
                check(panel.detail==0&&d<-.08f,"kiosk distance cut or protrusion");
            }else if((panel.color>>24)==Cloth&&d>.4f&&d<1.1f){
                check(panel.detail==0&&s.lo>floor+2.6f,"shop canopy detail cut or low edge");
                cloth.push_back(&panel);
            }else if(banded&&(panel.color>>24)==Steel&&s.half>backing->half-.05f&&
                     s.lo>=backing->lo&&s.hi<=backing->hi&&d>-.04f&&d<.05f){
                float clearance=max(sign.lo-s.hi,s.lo-sign.hi);
                check(panel.detail==0&&clearance>.04f,"Valley band overlaps print or disappears");
                minBand=min(minBand,clearance);
                if(s.hi<sign.lo)++lower;
                if(s.lo>sign.hi)++upper;
            }
        }
        if(banded)check(lower==1&&upper==1,"Valley sign rail pair");
        if(art==Noodles){check(sill==1&&base==1,"kiosk sill or base");continue;}
        // Pair each roof strip with a matching drop. A single backing
        // sheet behind the stripes would also fail the coverage check.
        vector<const ShopPanel*> roof,drop,hem;
        for(auto p:cloth){
            if(dot(p->rise,v)<-.7f)roof.push_back(p);
            else if(p->face.hi-p->face.lo>.1f)drop.push_back(p);
            else hem.push_back(p);
        }
        auto along=[&](const ShopPanel* a,const ShopPanel* b){return dot(a->face.p-b->face.p,u)<0;};
        std::sort(roof.begin(),roof.end(),along);
        std::sort(drop.begin(),drop.end(),along);
        if(roof.size()!=drop.size()||roof.empty()){check(false,"shop canopy incomplete");continue;}
        if(valley){
            const auto& edge=drop.front()->face;
            check(hem.size()==1&&(hem.front()->face.p-edge.p).len()<.001f&&
                  fabsf(hem.front()->face.half-edge.half)<.001f&&fabsf(hem.front()->face.hi-edge.lo)<.001f,
                  "Valley hem missing or detached");
        }
        float edge=-backing->half-.0105f;
        int white=0;
        for(size_t i=0;i<roof.size();++i){
            auto a=roof[i]->face,b=drop[i]->face;
            float x=dot(a.p-sign.p,u);
            check(fabsf(x-a.half-edge)<.001f,"overlapping or missing awning strip");
            check((b.p-a.p).len()<.001f&&fabsf(b.hi-a.lo)<.001f&&fabsf(a.half-b.half)<.001f&&
                  roof[i]->color==drop[i]->color,"broken awning fold");
            edge=x+a.half;
            white+=roof[i]->color==Paint(0xf6f0df,Cloth).code();
        }
        check(fabsf(edge-backing->half-.0105f)<.001f,"shop canopy coverage");
        check(art==Puff?(white>=2&&white*2==roof.size()):(!white&&roof.size()==1),"shop stripe pattern");
        // Both oblique approaches at eye height. The valance hides the
        // fascia foot up close, but never the line centre or far foot.
        auto masked=[&](float side,float distance,float target){
            float slope=(floor+1.56f-target)/distance;
            for(auto p:cloth){
                const auto& s=p->face;
                float d=dot(s.p-sign.p,v),dz=dot(p->rise,v);
                float denom=s.hi-s.lo-slope*dz;
                if(fabsf(denom)<.0001f)continue;
                float t=(target+slope*d-s.lo)/denom;
                if(t<0||t>1)continue;
                float z=d+t*dz,x=dot(s.p-sign.p+p->rise*t,u);
                if(z>0&&z<distance&&fabsf(side*z-x)<s.half+.0001f)return true;
            }
            return false;
        };
        for(float side:{-1.f,1.f}){
            check(masked(side,2.05f,backing->lo+.06f)&&!masked(side,2.05f,(sign.lo+sign.hi)*.5f)
                  &&!masked(side,5.65f,backing->lo+.06f),"shop oblique fascia masking");
        }
    }
    for(int id=valley?Fish:Hair;id<=(valley?Mart:Art);++id)
        check(counts[id]==(id==Dance||id==Art?2:1),"shop print count");
    std::cout<<(valley?"Valley north":"Highvill east")<<" prints "<<signs.size()
             <<" min gap "<<minGap<<" min margin "<<minSide;
    if(valley)std::cout<<" min band "<<minBand;
    std::cout<<'\n';
}

void highvillEntrance(const Feature& f,const vector<V>& glass){
    using namespace places;
    auto k=frontage(world,f);
    if(k>=f.pts.size()){check(false,"missing Highvill north");return;}
    V a=f.pts[k],b=f.pts[(k+1)%f.pts.size()],u=(b-a).unit(),v=-u.left(),mid=(a+b)*.5f;
    float bay=(b-a).len()/7;
    V leaf{};
    int common=0,adjacent=0,opposite=0;
    // Find the built glass, independently of the bay placement code.
    for(V p:glass){
        float x=dot(p-mid,u),d=dot(p-mid,v);
        if(d< -2.f||d>.3f)continue;
        if(fabsf(x)<bay*.5f){leaf=p;++common;}
        if(fabsf(x+bay)<bay*.5f&&fabsf(d-leafOffset)<.005f)++opposite;
        if(fabsf(x-bay)<bay*.5f&&fabsf(d-leafOffset)<.005f){
            ++adjacent;
            check(fabsf(x-8.283f)<.02f,"Highvill separate glass moved");
        }
    }
    check(opposite==1&&adjacent==1,"missing independent glazing either side of Highvill");
    if(common!=1){check(false,"Highvill common leaf missing or duplicated");return;}
    check(fabsf(dot(mid-leaf,v)-highvillDepth+leafOffset)<.005f,"Highvill door depth");
    check(approach(leaf+v*.56f,v,1.84f,1.16f),"Highvill common approach width");
    check(clearView({leaf,v,2.32f,2.4f,-1},world.ground(mid)+1.56f),"Highvill recess filled");
    V p=leaf+v*2.4f;
    for(int i=0;i<60;++i)p=world.step(p,-v*.045f);
    float stop=dot(p-leaf,v);
    check(stop>.42f&&stop<.56f&&fabsf(dot(p-leaf,u))<.02f,"Highvill approach or rear stop");
    for(int i=0;i<44;++i)p=world.step(p,v*.045f);
    check(dot(p-leaf,v)>2.39f,"Highvill exit blocked");

    int panels=0,address=0,shades=0;
    vector<DisplayFace> surfaces,prints;
    ShopPrints east;
    vector<ShopPanel> visible;
    for(const auto& [key,batch]:world.batches){
        if((batch.center-mid).len()>110)continue;
        const auto& ids=batch.idx;
        for(size_t j=0;j+5<ids.size();j+=3){
            if(ids[j]!=ids[j+3]||ids[j+2]!=ids[j+4]||ids[j+5]!=ids[j]+3)continue;
            const auto &l=batch.vert[ids[j]],&r=batch.vert[ids[j+1]],&t=batch.vert[ids[j+5]];
            if(l.p.y!=r.p.y||t.p.y<=l.p.y)continue;
            V at=(l.p.flat()+r.p.flat())*.5f,span=r.p.flat()-l.p.flat(),rise=t.p.flat()-l.p.flat();
            if((at-mid).len()>60||span.len()<.035f)continue;
            if((l.color==Paint(0x694534,Cloth).code()||l.color==Paint(0x242725,Cloth).code())
               &&rise.len()>.7f){
                check(batch.detail==0&&l.p.y-world.ground(at)>2.5f,"Highvill canopy cut or low");
                ++shades;
            }
            DisplayFace face{at,span.unit(),span.len()*.5f,l.p.y,t.p.y};
            bool nojak=(-face.axis.left()).x>.88f;
            if(nojak&&(l.color>>24)!=Sign)visible.push_back({face,rise,l.color,batch.detail});
            if(rise.len()>.001f)continue;
            if((l.color>>24)!=Sign){surfaces.push_back(face);continue;}
            int art=l.color&0xffffff;
            if(nojak&&l.uv.z==194/256.f&&art>=Hair&&art<=Art){
                check(batch.detail==0,"Highvill east print detail cut");
                east.emplace_back(art,face);
            }
            if(l.uv.z!=194/256.f||art<Fire||(art>Brunch&&art!=Number18&&art!=Art))continue;
            bool north=dot(face.axis,u)>.99f;
            if(art==Art&&!north)continue;
            check(batch.detail==0,"Highvill main print detail cut");
            if(art==Fire&&north)++panels;
            if(art==Number18){
                check(north&&fabsf(dot(at-mid,u)-bay*.5f-1.14f)<.004f&&
                      fabsf(l.p.y-world.ground(mid+u*bay)-1.262f)<.004f&&face.half>.55f,
                      "18 plate must be below badge on right pier");
                ++address;
            }
            if(art==Art)check(fabsf(dot(at-mid,u)-8.283f)<.02f&&l.p.y-world.ground(mid)>3.2f,
                              "4B above separate glass on right");
            prints.push_back(face);
        }
    }
    check(panels==4&&address==1&&shades==4,"Highvill north panels, address or corner shades");
    printGaps("Highvill",prints,surfaces);
    shopDisplays(FrontRow::HighvillEast,east,visible,glass);
    std::cout<<"Highvill stop "<<stop<<" panels "<<panels<<" plates "<<address<<" shades "<<shades<<'\n';
}

void streetViews(){
    using namespace places;
    struct HeaderFace {int art; V p,v; float h;};
    vector<HeaderFace> headers;
    vector<V> glass;
    for(const auto& [key,b]:world.batches)for(size_t i=0;i+3<b.vert.size();++i){
        const auto& a=b.vert[i]; const auto& d=b.vert[i+1];
        if(a.color!=d.color||a.uv.x>=d.uv.x||a.uv.z!=d.uv.z)continue;
        V p=(a.p.flat()+d.p.flat())*.5f;
        if((a.color>>24)==Shop&&a.uv.z==0&&a.uv.x>.001f&&d.uv.x<.999f)glass.push_back(p);
        int id=a.color&0xffffff;
        if((a.color>>24)!=Sign||id<Fire||id>Gyodae||a.uv.z!=194/256.f)continue;
        headers.push_back({id,p,-(d.p.flat()-a.p.flat()).unit().left(),a.p.y-world.ground(p)});
    }
    for(auto& f:world.data)if(f.type=='B'){
        if(f.name=="103-7"){
            size_t k=frontage(world,f,{1,0});
            if(k>=f.pts.size()){check(false,"missing market east");continue;}
            for(V p:glass)check((p-nearest(p,f.pts[k],f.pts[(k+1)%f.pts.size()])).len()>.28f,
                                "unverified east market entrance");
        }
        if(f.name!="106-6"&&f.name!="107-2"&&f.name!="104-6")continue;
        auto row=[&](V outward,vector<int> expected){
            vector<std::pair<float,int>> actual;
            for(auto h:headers){
                if(dot(h.v,outward)<.88f||std::find(expected.begin(),expected.end(),h.art)==expected.end())continue;
                bool onWall=false;
                for(size_t j=0;j<f.pts.size();++j){
                    V a=f.pts[j],b=f.pts[(j+1)%f.pts.size()];
                    if((nearest(h.p,a,b)-h.p).len()<.82f&&dot(h.v,-(b-a).unit().left())>.995f)onWall=true;
                }
                if(!onWall)continue;
                if(h.art==Gyodae&&h.h<5)continue;
                bool upper=h.art==Dance||h.art==Brunch||h.art==Gyodae||(h.art==Art&&outward.x>0);
                check(upper?(h.h>5&&h.h<8.5f):(h.h>.55f&&h.h<4.75f),"street sign outside floor");
                actual.emplace_back(dot(h.p,outward.left()),h.art);
            }
            std::sort(actual.begin(),actual.end());
            vector<int> distinct;
            for(auto [x,id]:actual)if(distinct.empty()||distinct.back()!=id)distinct.push_back(id);
            check(distinct==expected,"missing or misplaced Street View frontage");
        };
        if(f.name=="106-6"){
            highvillEntrance(f,glass);
            row({-1,0},{Fire,Agency,Grill});
            row({-1,0},{Brunch});
            row({1,0},{Hair,Ticket,Chicken,Port,Puff,Noodles});
            row({1,0},{Dance,Art});
            row({0,1},{Number18,Art,Fire});
            for(auto h:headers){
                if(h.art!=Agency&&h.art!=Grill&&!(h.art==Fire&&h.v.z>.88f))continue;
                bool found=false;
                for(V p:glass){
                    V delta=h.p-p;
                    if(dot(delta,h.v)>.5f||dot(delta,h.v)<0||fabsf(dot(delta,h.v.left()))>2.6f)continue;
                    found=true;
                    check(approach(p+h.v*.56f,h.v,1.f,.61f),"Highvill approach");
                }
                check(found,"Highvill signed door missing");
            }
        }else if(f.name=="107-2"){
            row({0,1},{Mart,Pub,Valley,Seafood,Fish,Valley,Parking});
            valleyFront(f,glass);
        }
        else row({0,-1},{Gyodae});
    }
}

// Run by atlas.py in an isolated directory containing only fixture tables.
// Exercise the production font, clipping, packing and plaque mesh together.
int atlasTest(int requested){
    using namespace places;
    const auto& data=survey();
    int used=min(requested,labelCount);
    if(int(data.labels.size())!=used||data.rejected!=requested-used||data.streetText!=497)
        return 2;
    for(int i=0;i<int(std::size(streetNames));i++)
        check(data.labels[497+i]==streetNames[i],"street text shifted by appended listings");
    Canvas panel(4*896,16*256);
    panel.signs();
    GdiFlush();
    world.select({});
    for(int i:{-1,labelCount})plaque(world,{},V{1,0},1,0,.2f,i);
    int count=0;
    for(auto& [key,b]:world.batches)count+=int(b.vert.size());
    check(!count,"invalid atlas ID emitted a quad");
    for(int id=legacyLabels;id<used;++id){
        auto r=labelRect(id);
        int j=id-legacyLabels;
        constexpr int tiles[]={60,56,59,27};
        check(r.tile==tiles[j/32]&&r.x==224*(j%4)&&r.y==8+30*(j%32/4),"bank layout");
        if(j<int(std::size(portalNames)))check(data.labels[id]==portalNames[j],"parking caption order");
        else if(id==IconParking+1)check(data.labels[id]=="8~10F   호텔벨라","Bella directory floor span");
        else if(id>=JoTitle&&id<JoTitle+int(std::size(wallNames)))
            check(data.labels[id]==wallNames[id-JoTitle],"wall caption order");
        else check(data.labels[id]=="1F   검증"+std::to_string(id+1),"appended text order");
        int x=r.tile%4*896+r.x,y=r.tile/4*256+r.y;
        int ink=0,bleed=0;
        for(int dy=0;dy<30;dy++)for(int dx=0;dx<224;dx++){
            auto pixel=panel.pixels[(y+dy)*panel.w+x+dx]&0xffffff;
            if(dx<7||dx>=217||dy<2||dy>=28)bleed+=pixel!=0x19232a;
            if((pixel>>16)>128)++ink;
        }
        check(!bleed,"ink crossed cell margin");
        check(ink>90,"empty or faint Hangul crop");
        plaque(world,V{float(j),0},V{1,0},1,0,.2f,id);
    }
    for(auto& [key,b]:world.batches){
        check(b.vert.size()==size_t(used-legacyLabels)*4,"wrong new plaque count");
        for(size_t i=0;i<b.vert.size();i++){
            auto& v=b.vert[i];
            auto r=labelRect(legacyLabels+int(i/4));
            int x=int(v.uv.x*896+.5f),y=int((1-v.uv.z)*256+.5f);
            bool right=i%4==1||i%4==2;
            check(v.color==Paint(r.tile,Sign).code()&&x==r.x+(right?220:4)&&y==r.y+(i%4<2?28:2),
                  "plaque artwork or UV direction");
            check(v.p.x==int(i/4)+(right?.5f:-.5f)&&v.p.y==(i%4<2?0.f:.2f),"plaque winding");
            ++count;
        }
    }
    check(count==(used-legacyLabels)*4,"missing plaque vertices");
    std::cout<<"atlas "<<used<<"/"<<labelCount<<" rejected "<<data.rejected
             <<" extra vertices "<<count<<" failures "<<failures<<'\n';
    return failures?1:0;
}

void surveyedBuildings(){
    streetViews();
    const auto& data=places::survey();
    check(!data.rejected&&!data.blocks.empty(),"invalid or missing survey data");
    check(data.labels.size()<=places::labelCount,"directory atlas overflow");
    std::set<int> expected,seen;
    std::map<int,vector<P>> directoryPanels;
    int buildings=0,scope=0,linked=0;
    vector<const Feature*> inDistrict;
    for(auto& f:world.data)if(f.type=='B'){
        ++buildings;
        bool inRange=false;
        V a=f.pts.back();
        float y=0;
        for(V p:f.pts){
            inRange|=nearest({},a,p).len()<=radius;
            a=p;
            y+=world.ground(p);
        }
        if(inRange){
            for(auto g:inDistrict)
                if(buildings::role(f)!=buildings::Role::Apartment||buildings::role(*g)!=buildings::Role::Apartment)
                    check(!overlaps(*g,f),"overlapping B footprint");
            inDistrict.push_back(&f);
        }
        if(buildings::role(f)==buildings::Role::Apartment){
            check(f.name.empty(),"survey bound to apartment");continue;
        }
        scope+=inRange;
        auto b=places::record(f);
        auto e=places::elevation(f,true);
        if(buildings::role(f)==buildings::Role::Mixed)
            std::cout<<"podium "<<f.id<<" floors "<<e.base<<" top "<<y/f.pts.size()+e.slab(e.base+1)<<'\n';
        if(!b)continue;
        ++linked;
        if(f.name=="107-2")valleyWalls(f,e,y/f.pts.size());
        if(f.name=="106-6")highvillWalls(f,e,y/f.pts.size());
        check(!b->levels||f.levels==b->levels,"wrong surveyed height");
        check(e.retail>=1&&e.retail<=e.base&&e.base<=f.levels,"podium range");
        for(int n=1;n<=f.levels;++n)check(e.slab(n+1)>e.slab(n)+2.9f,"storey pitch");
        for(auto& t:b->directory){
            check(t.floor&&t.floor<=t.through&&t.through<=f.levels,"tenant outside building");
            check(expected.insert(t.label).second,"duplicate listing");
            if(t.art>=0)check(places::frontage(world,f,t.outward)<f.pts.size(),"missing corner");
        }
    }
    int vault=0,discs=0,baseBrick=0;
    int gables=0,transoms=0,vents=0,barred=0,brick=0,bend=0;
    for(auto& [key,b]:world.batches)for(auto& v:b.vert){
        baseBrick+=v.color==Paint(0xa97959,Brick).code();
        vault+=v.color==Paint(0x90999d,Steel).code();
        discs+=v.color==Paint(0x686365,Grate).code();
        gables+=v.color==Paint(0xddae52,Panels).code();
        transoms+=v.color==Paint(0x46797b,CarPaint).code();
        vents+=v.color==Paint(0x34383a,Grate).code();
        barred+=v.color==Paint(0x233139,CarPaint).code();
        brick+=v.color==Paint(0xc7c6bf,Brick).code();
        bend+=v.color==Paint(0x74646a,Sunshade).code();
        unsigned tile=v.color&0xffffff;
        if((v.color>>24)!=Sign)continue;
        auto bank=std::find(std::begin(places::spareTiles),std::end(places::spareTiles),int(tile));
        bool extra=bank!=std::end(places::spareTiles);
        if(!extra&&(tile<32||tile>52))continue;
        int x=int(v.uv.x*896+.5f),y=int((1-v.uv.z)*256+.5f);
        if(!extra&&y>=4&&y<=62){
            check(x>=4&&x<=892,"street header crop");
            continue;
        }
        int top=extra?8:72;
        int first=extra?places::legacyLabels+int(bank-std::begin(places::spareTiles))*places::sparePerTile
                       :(int(tile)-32)*places::labelsPerTile;
        int label=first+(y-top)/places::labelHeight*4+x/places::labelWidth;
        auto cell=places::labelRect(label);
        bool stacked=label==places::DreamTitle||label==places::VehicleEntry;
        int crop=(x-cell.x-35)%32;
        int eel=x-cell.x-51;
        int fromCentre=abs(x-cell.x-112);
        bool validX=stacked?(x>=cell.x+35&&x<=cell.x+189&&(crop==0||crop==26)):
                   label==places::EelTown&&eel>=0&&eel<=122?(eel%32==0||eel%32==26):
                    label==places::Hydrant?fromCentre==36:
                    label==places::DispatchLimit?fromCentre==17:
                    label==places::Enforcement?fromCentre==37:
                    label==places::BestParking?(x==cell.x+101||x==cell.x+123):
                   label==places::GreenBar?(x==cell.x+72||x==cell.x+152):
                   ((label>=places::No14&&label<=places::No20)||(label>=places::CielP&&label<=places::GreenThree))?
                   (x==cell.x+96||x==cell.x+128):
                   (x==cell.x+4||x==cell.x+places::labelWidth-4);
        check(label>=0&&label<int(data.labels.size())&&cell.tile==int(tile)&&validX&&
              (y-cell.y==2||y-cell.y==places::labelHeight-2),"directory crop or full-tile alias");
        seen.insert(label);
        if(expected.count(label)||(label>=data.streetText&&
           label<places::legacyLabels+int(std::size(places::portalNames)))||
           (label>=places::JoTitle&&label<places::JoTitle+int(std::size(places::wallNames)))){
            // Row vertices must stay on the reserved masonry strip, away
            // from the first-floor windows above and the address plate below.
            auto& corners=directoryPanels[label];
            corners.push_back(v.p);
        }
    }
    std::cout<<"alley base vertices "<<baseBrick<<'\n';
    check(baseBrick==(world.localBuildings?4:0),"east brick base missing or misplaced");
    std::cout<<"vault and roundel vertices "<<vault<<' '<<discs<<'\n';
    check(vault==(world.localBuildings?16*4:0),"plaza vault must span exactly one outline");
    check(discs==(world.localBuildings?9*16*3:0),"forest lane roundels missing or duplicated");
    std::cout<<"frontage vertices "<<gables<<' '<<transoms<<' '<<vents<<' '<<barred<<' '<<brick<<' '<<bend<<'\n';
    if(world.localBuildings){
        check(gables==6&&barred==8,"gable pair or barred north windows");
        check(transoms>0&&vents>transoms,"court vent spacing");
        check(brick==4&&bend==42,"east lane or returning canopy");
    }else check(!(gables||barred||vents||transoms||brick||bend),"unlisted fronts in preview");
    // These reproduce observed fascia text, never directory listings
    // or navigable doors. Check the built crop and its actual wall normal.
    check(data.streetText==497&&data.streetText+std::size(places::streetNames)<=data.labels.size(),
          "street text displaced a directory cell");
    constexpr int storeys[]={4,4,4,3,3,2,3};
    static_assert(std::size(storeys)==std::size(places::streetNames));
    int named=0;
    for(int i=0;i<int(std::size(places::streetNames));++i){
        const auto& p=directoryPanels[data.streetText+i];
        if(!world.localBuildings){check(p.empty(),"real street caption in preview");continue;}
        check(p.size()==4,"missing or repeated street caption");
        if(p.size()!=4)continue;
        ++named;
        V u=(p[1].flat()-p[0].flat()).unit(),v=-u.left();
        V mid=(p[1].flat()+p[0].flat())*.5f;
        check((i==5?v.z:i==0||i==3||i==4?v.x:-v.x)>.8f,"street text facing");
        check(p[2].y>p[0].y+.1f&&p[2].y-p[0].y<.7f,"street caption crop height");
        int matched=0;
        for(auto f:inDistrict){
            if(f->levels!=storeys[i]||!f->name.empty())continue;
            float base=0;
            for(auto q:f->pts)base+=world.ground(q);
            base/=f->pts.size();
            V a=f->pts.back();
            for(auto b:f->pts){
                if((nearest(mid,a,b)-mid+v*.206f).len()<.002f){
                    float low=base+(i<5?2.59f:3.65f+3.35f*(storeys[i]-1)-1.46f);
                    check(p[0].y>=low&&p[2].y<=low+.82f,"street text storey");
                    check(dot(p[0].flat()-a,u)>.09f&&dot(b-p[1].flat(),u)>.09f,"street caption side margin");
                    ++matched;
                }
                a=b;
            }
        }
        check(matched==1,"street caption detached from facade");
    }
    for(int i=0;i<int(std::size(places::portalNames));++i){
        int label=places::legacyLabels+i;
        auto& p=directoryPanels[label];
        bool stacked=label==places::DreamTitle;
        check(p.size()==(world.localBuildings?(stacked?20:4):0),"missing or duplicate portal text");
        for(size_t j=0;j+3<p.size();j+=4){
            V v=-(p[j+1]-p[j]).flat().unit().left();
            float facing=label>=places::BellaTitle?-v.x:label==places::CentreTitle?v.z:-v.z;
            check(facing>.93f&&p[j+2].y>p[j].y,"portal text facing");
            if(stacked&&j)check(p[j+2].y<p[j-4].y,"portal text overlaps");
        }
    }
    for(int label=places::JoTitle;label<places::JoTitle+int(std::size(places::wallNames));++label){
        auto& p=directoryPanels[label];
        if(label>=places::Gyeongseong&&label<=places::No20&&world.localBuildings){
            int owner=label==places::No14||label<=places::WithNotice?72:
                      label==places::No18||label==places::VehicleEntry?77:79;
            for(size_t j=0;j+3<p.size();j+=4){
                V axis=(p[j+1]-p[j]).flat().unit();
                V mid=(p[j+1]+p[j]).flat()*.5f;
                const auto& f=world.find(owner);
                V a=f.pts.back();
                bool attached=false;
                for(V b:f.pts){
                    V u=(b-a).unit();
                    if(places::jiseong(world,f,u,(b-a).len()).id==owner&&dot(axis,u)>.9999f&&
                       (mid-nearest(mid,a,b)).len()<.52f)attached=true;
                    a=b;
                }
                check(attached,"Jiseong caption off its measured wall");
            }
        }
        if(label==places::VehicleEntry){
            check(p.size()==(world.localBuildings?20:0),"missing vertical vehicle sign");
            for(size_t j=0;j+3<p.size();j+=4){
                V v=-(p[j+1]-p[j]).flat().unit().left();
                check(v.z<-.90f&&p[j+2].y>p[j].y+.48f&&(!j||p[j+2].y<p[j-4].y),
                      "vertical garage lettering reversed or overlapping");
            }
            continue;
        }
        if(label>=places::HotelJ&&label<=places::EelTown){
            const size_t want=label==places::EelTown?20:4;
            check(p.size()==(world.localBuildings?want:0),"missing/duplicate Hotel J caption");
            if(p.size()!=want)continue;
            const auto& a=world.find(71).pts;
            const auto& b=world.find(78).pts;
            V across=(b.back()-a[4]).unit(),mid=(b.back()+a[4])*.5f;
            V dir=(label==places::HotelJ?across:label==places::Jeongcheol?a[4]-a[3]:b[0]-b[4]).unit();
            for(size_t i=0;i<want;i+=4){
                V edge=(p[i+1]-p[i]).flat();
                check(dot(edge.unit(),dir)>.9999f&&p[i+2].y>p[i].y+.36f,"Hotel J print reversed");
                if(label==places::HotelJ){
                    check(fabsf(dot((p[i]+p[i+1]).flat()*.5f-mid,across))<.005f&&
                          p[i].y-world.ground(mid)>3.6f,"Hotel J overhead sign alignment");
                }else{
                    V inner=label==places::Jeongcheol?p[i+1].flat():p[i].flat();
                    check(dot(inner-mid,across)*(label==places::Jeongcheol?-1.f:1.f)>1.4f,
                          "restaurant sign in Hotel J passage");
                    if(i&&i<16)check(p[i+2].y<p[i-4].y,"eel shop blade overlap");
                }
            }
            continue;
        }
        if(label==places::HighvillBronze){
            bool installed=false;
#if __has_include("../../src/mobility/whitearch.hpp")
            if(world.localBuildings)for(const auto& d:mobility::frontage::locate(world)){
                if(d.id!=44||d.style!=mobility::frontage::Style::Blue)continue;
                installed=true;
                if(p.size()!=4)break;
                V at=d.at(mobility::frontage::blueSide+3.358f,6.86f);
                check(((p[0]+p[1]).flat()*.5f-at).len()<.02f&&
                      dot((p[1]-p[0]).flat().unit(),d.out)>.9999f&&
                      p[0].y-world.ground(at)>1.f,"side plaque off rail or facing Parking");
            }
#endif
            check(p.size()==(installed?4:0),"extra or missing side badge");
            continue;
        }
        if(label>=places::Hydrant&&label<=places::Enforcement){
#if __has_include("../../src/mobility/jiseong.hpp")
            check(p.size()==(world.localBuildings?4:0),"station roadside caption count");
            if(p.size()==4&&world.localBuildings){
                const places::station::Street road(world);
                bool water=label==places::Hydrant,limit=label==places::DispatchLimit;
                float t=water?23.26f:limit?25.54f:26.62f;
                V foot=road.edge(t,water?.72f:limit?.532f:.62f);
                V u=(road.edge(t+.1f)-road.edge(t-.1f)).unit();
                V n=(u*(water?.52f:limit?1.81f:1.78f)-u.left()).unit();
                V mid=foot+n*(water?.099f:limit?.172f:.273f);
                if(water)mid=mid+u*.042f-u.left()*.418f;
                P centre(mid,world.ground(foot)+(water?2.f:limit?3.71f:2.65f));
                check(((p[2]+p[0])*.5f-centre).len()<.003f&&
                      dot((p[1]-p[0]).flat().unit(),n.left())>.9999f&&
                      fabsf((p[1]-p[0]).len()-(water?.282f:limit?.365f:.427f))<.001f&&
                      fabsf(p[2].y-p[0].y-(water?.094f:limit?.27f:.151f))<.001f,
                      "station roadside caption placement");
            }
#else
            check(p.empty(),"unexpected caption without Jiseong verge");
#endif
            continue;
        }
        check(p.size()==(world.localBuildings?4:0),"missing/duplicate lane caption");
        if(p.size()!=4)continue;
        V v=-(p[1]-p[0]).flat().unit().left();
        if(label==places::TowerNumber){
            const auto& f=world.find(93);
            V d=f.pts[1]-f.pts[0],u=d.unit();
            auto row=places::apronRow(world,f,u,d.len());
            V centre=f.pts[0]+u*(row.edge(1,d.len())+4.02f)+v*.723f;
            check(dot(v,-u.left())>.9999f&&
                  (((p[1]+p[0])*.5f).flat()-centre).len()<.002f&&
                  fabsf((p[1]-p[0]).len()-.385f)<.002f,"entry number or pillar");
            continue;
        }
        if(label==places::TowerGrille){
            const auto& f=world.find(93);
            V d=f.pts[1]-f.pts[0],u=d.unit();
            auto row=places::apronRow(world,f,u,d.len());
            float l=row.edge(1,d.len())+5.54f,r=row.edge(2,d.len())-.042f;
            V mid=f.pts[0]+u*((l+r)*.5f);
            check(dot(v,-u.left())>.9999f&&
                  (((p[1]+p[0])*.5f).flat()-mid-v*.418f).len()<.002f&&
                  fabsf((p[1]-p[0]).len()-(r-l-.158f))<.002f&&
                  fabsf(p[2].y-p[0].y-.486f)<.002f,"black storefront print margin");
            continue;
        }
        if(label>=places::CivicCrown&&label<=places::CivicNumber){
            auto& f=world.find(148);
            bool crown=label==places::CivicCrown,door=label==places::CivicEntry;
            size_t k=crown?10:12;
            auto a=f.pts[k],b=f.pts[k+1],u=(b-a).unit();
            V d=(p[0].flat()+p[1].flat())*.5f-(a+b)*.5f;
            check(dot(v,-u.left())>.9999f&&fabsf(dot(d,v)-(crown?.371f:door?.754f:.195f))<.002f&&
                  fabsf(dot(d,u)-(crown?0.f:door?-.212f:2.266f))<.002f&&
                  fabsf((p[1]-p[0]).len()-(crown?(b-a).len()-.24f:door?3.814f:.391f))<.002f,
                  "civic lettering clearance and direction");
            continue;
        }
        if(label>=places::RedName&&label<=places::RedFood){
            const auto& f=world.find(124);
            bool north=label==places::RedSide,food=label==places::RedFood;
            V u=(north?f.pts[1]-f.pts[0]:f.pts[0]-f.pts[3]).unit();
            V rel=(p[1].flat()+p[0].flat())*.5f-f.pts[0];
            check(dot(v,-u.left())>.999f&&fabsf(dot(rel,u)-(food?-6.54f:north?1.5855f:-3.2f))<.003f&&
                  fabsf(dot(rel,v)-(food?.232f:.274f))<.003f&&
                  fabsf(p[0].y-world.ground(f.pts[0])-(food?2.578f:2.491f))<.003f,
                  "red corner label orientation or gap");
            continue;
        }
        if(label>=places::IpMini&&label<=places::IpCash){
            const auto& f=world.find(116);
            bool mini=label==places::IpMini,atm=label==places::IpCash;
            V d=f.pts[2]-f.pts[1],u=d.unit(),mid=f.pts[1]+d*(atm?.375f:.125f);
            V rel=(p[1].flat()+p[0].flat())*.5f-mid;
            float x=atm?1.235f-.16f*d.len()*.25f:mini?-.09f:3.55f;
            check(dot(v,-u.left())>.999f&&fabsf(dot(rel,u)-x)<.003f&&
                  fabsf(dot(rel,v)-(atm?.465f:mini?.414f:.35f))<.003f&&
                  fabsf(p[0].y-world.ground(mid)-.036f-(atm?3.372f:mini?3.429f:1.773f))<.003f,
                  "west shop sign alignment");
            continue;
        }
        if(label>=places::IpClothing&&label<=places::IpBank){
            const auto& f=world.find(116);
            bool bank=label==places::IpBank,snack=label==places::IpSnack;
            int k=snack?1:2;
            V d=f.pts[k+1]-f.pts[k],u=d.unit(),mid=f.pts[k]+d*(snack?.875f:.5f);
            V rel=(p[1].flat()+p[0].flat())*.5f-mid;
            check(dot(v,-u.left())>.999f&&fabsf(dot(rel,u)-(snack?.246f:0.f))<.003f&&
                  fabsf(dot(rel,v)-(snack?.331f:bank?.332f:.354f))<.003f&&
                  fabsf(p[0].y-world.ground(mid)-.036f-(snack?3.457f:bank?7.29f:3.637f))<.003f,
                  "I Plaza caption floor or wall");
            continue;
        }
        if(label==places::TowerPink||label==places::TowerPhone){
            const auto& f=world.find(93);
            V d=f.pts[1]-f.pts[0],u=d.unit();
            bool pink=label==places::TowerPink;
            V ref=f.pts[0]+d*(pink?.625f:.875f);
            V delta=(p[1].flat()+p[0].flat())*.5f-ref;
            check(dot(v,-u.left())>.9999f&&fabsf(dot(delta,u)-(pink?.085f:-.894f))<.002f&&
                  fabsf(dot(delta,v)-.326f)<.002f&&p[0].y>world.ground(ref)+3.3f,"93 north captions");
            continue;
        }
        if(label>=places::TowerMobile&&label<=places::TowerHall){
            const auto& f=world.find(93);
            V d=f.pts[3]-f.pts[2],u=d.unit(),ref=f.pts[2]+d*.25f;
            V delta=(p[1].flat()+p[0].flat())*.5f-ref;
            float x=label==places::TowerMobile?-2.58f:label==places::TowerCake?.359f:2.936f;
            check(dot(v,-u.left())>.9999f&&fabsf(dot(delta,u)-x)<.002f&&
                  fabsf(dot(delta,v)-.32f)<.002f&&p[0].y>world.ground(ref)+3.19f,"93 shop and hall order");
            continue;
        }
        if(label>=places::TowerToast&&label<=places::TowerSide){
            const auto& f=world.find(93);
            bool side=label==places::TowerSide;
            V d=side?f.pts[4]-f.pts[3]:f.pts[3]-f.pts[2];
            V ref=side?f.pts[3]:f.pts[2]+d*.75f,u=d.unit();
            V delta=(p[1].flat()+p[0].flat())*.5f-ref;
            float x=side?3.59f:label==places::TowerToast?-1.71f:1.945f;
            float out=side?.318f:label==places::TowerToast?.325f:.428f;
            check(dot(v,-u.left())>.9999f&&fabsf(dot(delta,u)-x)<.002f&&
                  fabsf(dot(delta,v)-out)<.002f&&p[0].y>world.ground(ref)+2.94f,"93 bank caption order");
            continue;
        }
        if(label==places::BansongName||label==places::BansongOffice||label==places::BansongDoor){
            const auto& f=world.find(86);
            const bool door=label==places::BansongDoor;
            V u=(f.pts[8]-f.pts[7]).unit(),mid=(p[0]+p[1]).flat()*.5f;
            V normal=door?-(f.pts[7]-f.pts[6]).unit():-u.left();
            check(dot(v,normal)>.999f&&p[0].y>world.ground(mid)+2.1f,"station caption direction");
            if(!door){
                float x=(label==places::BansongName?.765f:.803f);
                V axis=f.pts[7]+(f.pts[8]-f.pts[7])*x;
                check((mid-axis-normal*.232f).len()<.003f,"station fascia or name moved");
            }
            continue;
        }
        if(label==places::HighvillSilver){
            const auto& f=world.find(33);
            V bay=(f.pts[2]-f.pts[1])*(1.f/7),u=bay.unit();
            V centre=f.pts[1]+bay*4+u*1.14f-u.left()*.357f;
            check(((p[0]+p[1]).flat()*.5f-centre).len()<.003f&&dot(v,-u.left())>.9999f&&
                  p[0].y-world.ground(centre)>2.1f,"Highvill name over no. 18");
            continue;
        }
        if(label==places::GameLand||label==places::Daegu){
            const auto& f=world.find(27);
            V u=(f.pts[0]-f.pts[3]).unit(),delta=(p[0]+p[1]).flat()*.5f-f.pts[3];
            bool game=label==places::GameLand;
            check(dot(v,-u.left())>.9999f&&fabsf(dot(delta,v)-(game?.392f:.377f))<.003f&&
                  fabsf(dot(delta,u)-(game?3.32f:9.48f))<.06f&&p[0].y-world.ground(f.pts[3])>3.2f,
                  "SM storefront order or backing");
            continue;
        }
        if(label==places::StrikeBoard||label==places::GrillGuide){
            const auto& f=world.find(13);
            V u=(f.pts.front()-f.pts.back()).unit(),delta=p[0].flat()-f.pts.back();
            bool high=label==places::StrikeBoard;
            check(dot(v,-u.left())>.9999f&&fabsf(dot(delta,v)-(high?.301f:.251f))<.002f&&
                  dot(delta,u)>.31f&&dot(p[1].flat()-f.pts.back(),u)<2.94f&&
                  p[2].y>p[0].y+.40f&&fabsf(p[0].y-world.ground(f.pts.back())-(high?1.72f:.15f))<.22f,
                  "ballpark or grill direction on wrong panel");
            continue;
        }
        if(label>=places::ParkShop&&label<=places::CityShop){
            const auto& f=world.find(label==places::CityShop?103:94);
            V u=(f.pts[3]-f.pts[2]).unit();
            V delta=(p[0]+p[1]).flat()*.5f-f.pts[2];
            bool back=label==places::ParkRamp;
            float x=back?16.84f:label==places::CityShop?4.83f:4.005f;
            check(dot(v,-u.left())>.9999f&&p[2].y>p[0].y+.30f&&fabsf(dot(delta,u)-x)<.04f&&
                  (back?dot(delta,v)<-7.f:dot(delta,v)>.3f),"ramp caption alignment");
            continue;
        }
        float facing=(label>=places::EinsteinTitle&&label<=places::GreenBar)?v.z:
                         label==places::SpesName||label==places::TownP?v.x:
                     (label>=places::HyperIn&&label<=places::CityP)?-v.x:
                     label<=places::BlueParking||label==places::StarP||label==places::StayP?-v.x:
                     label==places::PrimeHotel||label==places::GwangjangGarage||
                     (label>=places::MiraeTop&&label<=places::HansolP)||label==places::HOneP?v.z:-v.z;
        check(facing>(label>=places::Gyeongseong?.90f:.93f)&&p[2].y>p[0].y+.3f,"lane caption orientation");
    }
    if(world.localBuildings){
        using namespace places;
        auto& title=directoryPanels[SuseongTitle];
        auto& directions=directoryPanels[SuseongLanes];
        if(title.size()==4&&directions.size()==4){
            const auto& f=world.find(92);
            const V u=(f.pts[4]-f.pts[3]).unit(),centre=f.pts[3]+(f.pts[4]-f.pts[3])*.205f;
            for(const auto* line:{&title,&directions}){
                V l=(*line)[0].flat(),r=(*line)[1].flat();
                check(dot((r-l).unit(),u)>.9999f&&((l+r)*.5f-centre+u.left()*.484f).len()<.003f,
                      "Suseong panel detached or mirrored");
            }
            check(title[0].y>directions[2].y&&directions[0].y>world.ground(centre)+3.1f,
                  "Suseong sign order or head clearance");
        }
        for(int label=CielP;label<=GreenThree;++label){
            const auto& panel=directoryPanels[label];
            if(panel.size()!=4)continue;
            const bool high=label==CielP;
            const auto& f=world.find(high?80:78);
            int k=high?4:1;
            V a=f.pts[k],d=f.pts[k+1]-a,u=d.unit();
            V q=a+d*(high?.15f:.873f);
            float x=dot(panel[0].flat()-q,u);
            check(dot((panel[1]-panel[0]).flat().unit(),u)>.9999f&&
                  fabsf(dot(panel[0].flat()-q,-u.left())-(high?.463f:.508f))<.005f&&
                  fabsf(x-(high?-2.605f:label==GreenThree?1.726f:.973f))<.01f,
                  "parking or floor mark on wrong jamb");
        }
        auto& bar=directoryPanels[GreenBar];
        auto& upper=directoryPanels[GreenFive];
        auto& lower=directoryPanels[GreenFour];
        auto& side=directoryPanels[GreenThree];
        if(bar.size()==4&&upper.size()==4&&lower.size()==4&&side.size()==4){
            V u=(upper[1]-upper[0]).flat().unit();
            check(dot(upper[0].flat()-bar[1].flat(),u)>3.f&&upper[0].y>lower[2].y&&
                  dot(side[0].flat()-lower[1].flat(),u)>.12f,"Green passage shop and floor signs");
        }
        auto& beef=directoryPanels[TaraeBeef];
        auto& notice=directoryPanels[TaraeWarning];
        if(beef.size()==4&&notice.size()==4){
            V u=(beef[1]-beef[0]).flat().unit();
            check(dot(notice[0].flat()-beef[1].flat(),u)>.1f,"restaurant into Tarae garage");
        }
        auto& name=directoryPanels[JoTitle];
        auto& parking=directoryPanels[JoParking];
        auto& digits=directoryPanels[JoDigits];
        auto& shop=directoryPanels[JoRestaurant];
        if(name.size()==4&&parking.size()==4&&digits.size()==4&&shop.size()==4){
            V u=(name[1]-name[0]).flat().unit();
            check(digits[0].y>name[2].y&&name[0].y>parking[2].y,"Jo vertical sign order");
            check(dot(shop[0].flat()-name[1].flat(),u)>1.f,"restaurant must be south of garage");
        }
    }
    std::cout<<"street captions "<<named<<'\n';
    for(int label:expected){
        check(seen.count(label)==1,"missing directory row");
        const auto& p=directoryPanels[label];
        check(p.size()==4,"duplicate directory row");
        if(p.size()!=4)continue;
        check((p[0]-p[1]).len()<1.40f&&p[2].y>p[0].y,"row outside pier");
        for(auto f:inDistrict)for(auto v:p)
            check(!contains(*f,v.flat()),"directory crosses a wall");
        for(auto& [other,q]:directoryPanels){
            if(other<=label||q.size()!=4)continue;
            bool sameColumn=(q[0].flat()-p[0].flat()).len()<.01f;
            check(!sameColumn||q[2].y<p[0].y||p[2].y<q[0].y,"overlapping directory rows");
        }
    }
    std::cout<<"buildings "<<buildings<<" B within 500m "<<scope<<" surveyed "<<linked
             <<" listings "<<expected.size()<<" atlas "<<data.labels.size()<<'\n';
}
}

int main(int argc,char** argv){
    if(argc==2&&std::string(argv[1])=="--atlas-used"){
        std::cout<<places::survey().labels.size()<<'\n';
        return 0;
    }
    if(argc==3&&std::string(argv[1])=="--atlas")return atlasTest(std::stoi(argv[2]));
    trimFaces();
    for(int cm=230;cm<=1300;cm+=5)for(int shop:{0,1,2,3,7,21,32,40})
        for(int k=0;k<3;k++)for(bool display:{false,true}){
            auto f=places::layout(cm*.01f,shop,display,k);
            check(f.left+.17f<f.jamb(-1)&&f.jamb(1)<f.right-.17f,"door clips a pier");
            check(display?f.width==0:f.width>=1.f,"door width");
        }
    planting();
    world.build();
    portalCheck();
    jiseongCheck();
#if __has_include("../../src/shop_light.hpp")
    shopDaylightCheck();
#endif
    jiseongFittingsCheck();
    stationCheck();
    stationWindowCheck();
    towerBankCheck();
    towerRiceCheck();
    platinumTrimCheck();
    towerNorthCheck();
    towerChamferCheck();
    blackShopCheck();
    dinerRailCheck();
    dinerHydrantCheck();
    passageAlertCheck();
    northExitCheck();
    pickupFanCheck();
    cityFrontCheck();
    pipeCornerCheck();
    lohasConnectionCheck();
    leadersRowCheck();
    plazaRackCheck();
    civicCheck();
    civicStairCheck();
    civicShelterCheck();
    redCornerCheck();
    bankNoticeCheck();
    plazaWestCheck();
    rankCrossingCheck();
    rankSignalCheck();
    crossingFurnitureCheck();
    northStopCheck();
#if __has_include("../../src/mobility/jiseong.hpp")
    stationFurnitureCheck();
    stationCornerCheck();
    stationWestCheck();
#endif
    suseongCheck();
    suseongFittingsCheck();
    passageFittingsCheck();
    plazaHardwareCheck();
    plazaPairCheck();
    northPairCheck();
    northFittingsCheck();
    passageCheck();
    rampCheck();
    equipmentCheck();
    hotelJCheck();
    hotelFittingsCheck();
    eelForecourtCheck();
    southWalkCheck();
    plazaWalkCheck();
    terraceWalkCheck();
    terraceFittingsCheck();
    squareEdgeCheck();
    squareFittingsCheck();
#if __has_include("../../src/mobility/jiseong.hpp")
    if(world.localBuildings)jiseongStreetCheck();
#endif
    // Count actual coarse geometry, including the dry/rain shared canopy.
    // A preview building with a matching shape must not acquire these rows.
    std::map<int,int> planted;
    int rows[2]={};
    const auto& road=world.find(1081).pts;
    V start=road[road.size()-2],axis=(road.back()-start).unit();
    V zebra=road.back()-axis*13.92f;
    for(float x:{-1.26f,0.f,1.26f})for(float side:{-1.f,1.f}){
        V step=axis.left()*side;
        V p=zebra+axis*x-step*5.45f;
        for(int j=0;j<109;++j){
            V q=p+step*.1f;
            check(world.validSpawn(q)&&(world.step(p,q-p)-q).len()<.003f,"west market crossing");
            p=q;
        }
    }
    for(const auto& [key,b]:world.batches)if(b.detail==1){
        for(size_t i=0;i+3<b.vert.size();i++){
            auto& a=b.vert[i];
            if(a.color!=Paint(0x484a40,Grate).code()||a.uv.x||a.uv.z)continue;
            auto& c=b.vert[i+2];
            if(fabsf((c.p-a.p).len()-sqrtf(1.06f*1.06f+.78f*.78f))>.001f||a.n.y<.99f)continue;
            V p=(a.p.flat()+c.p.flat())*.5f;
            check(!world.pixel(p).asphalt&&world.pixel(p).path&&!world.clear(p,.1f),"street pit or trunk");
            check(std::any_of(world.grove.begin(),world.grove.end(),[&](const Plant& t){
                return (t.pose.p.flat()-p).len()<.003f;
            }),"street crown");
            float station=dot(p-start,axis),side=cross(axis,p-start);
            if(world.localBuildings&&station>7&&station<(road.back()-start).len()-7&&fabsf(side)<9){
                const auto& edge=world.find(side>0?1596:1597);
                float gap=world.lineDistance(p,edge);
                check(gap>.69f&&gap<1.45f&&world.lineDistance(p-axis.left()*copysignf(.5f,side),edge)<gap,
                      "tree pit not on footway side of market kerb");
                check(fabsf(dot(p-world.find(1449).pts.back(),axis))>=5.99f,"tree at market crossing");
                ++rows[side>0];
            }
            ++planted[11+10*int((500-p.z)/200)+int((500+p.x)/200)];
        }
    }
    if(world.localBuildings){
        std::cout<<"Market kerb trees 1596/1597 "<<rows[1]<<"/"<<rows[0]<<"\n";
        check(rows[0]>=2&&rows[1]>=2,"missing market kerb plantings");
    }
    for(auto [key,count]:planted)std::cout<<"G"<<key<<" tree pits "<<count<<"\n";
    for(int key:{12,13,43,51,52,53,54})check(planted[key]>0,"missing roadside row");
    int vault=0,slots=0,backs=0,apron=0;
    for(const auto& [key,b]:world.batches)if(!b.detail)for(const auto& v:b.vert){
        vault+=v.color==Paint(0xcbbfb4,Panels).code();
        slots+=v.color==Paint(0x33323a,Grate).code();
        backs+=v.color==Paint(0x151920,Plain).code();
        apron+=v.color==Paint(0xa9aeab,Steel).code();
    }
    bool arches=false,deck=false;
    for(const auto& f:world.data)if(world.localBuildings&&f.type=='B'){
        arches|=f.name=="93-3";
        deck|=f.name=="93-7";
    }
    check(vault==(arches?80:0),"single arch soffit");
    check(backs==(deck?8:0)&&slots==(deck?480:0),"twin portals and four rows of grilles");
    check(world.localBuildings?apron>0:apron==0,"arts hall rolled apron");
    int films=0,green=0,red=0,grey=0,condenser=0;
    for(const auto& [key,b]:world.batches)if(!b.detail)for(const auto& v:b.vert){
        films+=v.color==Paint(0xb22b70,CarPaint).code();
        green+=v.color==Paint(0x79a540,CarPaint).code();
        red+=v.color==Paint(0xab3346,Cloth).code();
        grey+=v.color==Paint(0x988d86,Cloth).code();
        condenser+=v.color==Paint(0x575c60,Grate).code();
    }
    bool square=false,valley=false;
    for(const auto& f:world.data)if(world.localBuildings&&f.type=='B'){
        square|=f.name=="104-11";
        valley|=f.name=="107-2";
    }
    check(films==(square?12:0)&&green==films,"square upper glazing");
    check(red==grey&&(square?red>=8:red==0),"square fascia pair");
    check(condenser==(valley?4:0),"square north condenser");
    size_t vertices=0,indices=0;
    for(const auto& [key,batch]:world.batches){
        vertices+=batch.vert.size();
        indices+=batch.idx.size();
    }
    std::cout<<"mesh vertices "<<vertices<<" indices "<<indices<<" raw bytes "
             <<vertices*sizeof(Vertex)+indices*sizeof(uint32_t)<<'\n';
    surveyedBuildings();
    pilotEntrances();
    southStreet();
    // Preserve the required widths, but measure at the current painted centres.
    constexpr float widths[]={5.10f,5.10f,4.50f,2.40f};
    for(size_t i=0;i<std::size(widths);i++){
        const auto& c=mobility::crossings[i];
        check(approach(c.at(c.lo-1.08f),c.u.left(),c.hi-c.lo+2.16f,widths[i]*.5f),
              "crosswalk approach");
    }
    // Walk from the tactile guide through each opening. Verify that the bus
    // itself stops the player and that reversing leads back to the pavement.
    namespace bay=mobility::busBay;
    for(float offset:bay::doors){
        V start{bay::guideX,bay::doorZ(offset)},end{bay::center.x-1.48f,start.z};
        check(approach(start,{1,0},end.x-start.x,bay::halfClearance),"bus door approach");
        V p=start;
        for(int i=0;i<120;i++)p=world.step(p,{.045f,0});
        check(p.x>=end.x&&p.x<bay::center.x-1.39f&&fabsf(p.z-start.z)<.01f,"bus collision");
        for(int i=0;i<100;i++)p=world.step(p,{-.045f,0});
        check(p.x<=start.x&&fabsf(p.z-start.z)<.01f,"bus exit");
    }
    check(!world.clear({64.53f,-34.3f},.29f),"missing rail between bus doors");
    auto path=[](V a,V b,float radius=.29f){
        check(approach(a,(b-a).unit(),(b-a).len(),radius),"pedestrian or guide strip clearance");
    };
    for(float x:{-21.37f,1.37f})path({x,23},{x,54},.32f);
    for(float z:{18.99f,-5.33f})path({7,z},{55.3f,z-.62f},.32f);
    path({-20.97f,20},{.97f,20},.32f);
    for(const auto& walk:mobility::walks)path(walk.a,walk.b);
    path({-23.46f,-12.7f},{-23.46f,-4.67f},.75f);
    check(approach({111,6},{1,0},19,1.1f),"park centre path");
    check(!world.clear({120.6f,11.03f},.29f),"walk-through park railing");
    int doors=0,allDoors=0;
    vector<V> stops;
    // Inspect the built mesh so a forgotten shop or a displaced stop fails even
    // when the layout helper by itself still returns correct dimensions.
    for(const auto& [key,b]:world.batches){
        for(size_t i=0;i+3<b.vert.size();i++){
            const auto& a=b.vert[i];const auto& d=b.vert[i+1];
            if(a.color!=d.color||a.uv.z!=0||d.uv.z!=0||a.uv.x>=d.uv.x)continue;
            V p=(a.p.flat()+d.p.flat())*.5f;
            V outward=-(d.p.flat()-a.p.flat()).unit().left();
            if(a.color==Paint(28,Sign).code()||a.color==Paint(63,Sign).code()){
                stops.push_back(p-outward*1.002f);
                check(approach(p,outward,.6f,.61f),"shelter boarding area");
            }
            bool cropped=(a.color>>24)==Shop&&a.uv.x>.001f&&d.uv.x<.999f;
            if(!cropped&&!towerDoorEdge(a,d)&&!clinicDoorEdge(a,d))continue;
            if(p.len()>radius)continue;
            ++allDoors;
            if(p.x>=-31&&p.x<=55&&p.z>=-16&&p.z<=32)++doors;
            check(approach(p+outward*.56f,outward,1.f,.61f),"shop approach");
        }
    }
    if(!world.localBuildings){
        check(doors>=16,"missing central doors");
        for(auto& f:world.data)if(f.type=='S'&&f.pts[0].len()<=radius)
            check(std::any_of(stops.begin(),stops.end(),[&](V p){return (p-f.pts[0]).len()<4.21f;}),"unserved stop");
    }
    check(doors>0&&!stops.empty(),"missing storefronts or shelters");
    std::cout<<allDoors<<" accessible doors tested, "<<doors<<" central doors, "<<stops.size()<<" shelters, "<<failures<<" failures\n";
    return failures?1:0;
}
