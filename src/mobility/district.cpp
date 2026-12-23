#include "district.hpp"
#include "streets.hpp"
#include "frontage.hpp"
#include "station_drive.hpp"
#include "taxi_rank.hpp"
#include "median_rail.hpp"
#include "median_bed.hpp"
#include "north_mouth.hpp"

namespace village::mobility::district {
// Break the paving at terrain grid intervals, including curved cycle tracks.
// The lower layer stays below the paint and the tactile strip.
void surface(World& w,V a,V b,float width,uint32_t rgb,float y){
    V u=(b-a).unit(),v=u.left();
    float length=(b-a).len();
    int strips=max(1,int(ceilf(width/1.38f))),n=max(1,int(ceilf(length/1.4f)));
    auto point=[&](int i,int j){
        V p=a+(b-a)*(float(i)/n)+v*(width*(float(j)/strips-.5f));
        return P{p,w.ground(p)+y};
    };
    for(int i=0;i<n;i++){
        w.select(a+(b-a)*((i+.5f)/n),1);
        for(int j=0;j<strips;j++)
            w.quad(point(i,j),point(i+1,j),point(i+1,j+1),point(i,j+1),{rgb,RoadPaint});
    }
}

void railing(World& w,V a,V b,bool mesh){
    const Paint frame(mesh?0xb9c4c8:0x272c30,Steel);
    int n=max(1,int(roundf((b-a).len()/(mesh?2.42f:2.06f))));
    V prev=a;
    for(int j=0;j<=n;++j){
        V p=a+(b-a)*(float(j)/n);
        float h=w.ground(p);
        w.select(p,1);
        w.pole({p,h-.02f},{p,h+(mesh?1.16f:.97f)},mesh?.063f:.047f,frame,6);
        if(!mesh)for(float y:{.31f,.79f})
            w.pole({p,h+y},{p,h+y+.057f},.051f,{amber,CarPaint},6);
        if(j){
            for(float y:{.27f,.57f,mesh?1.14f:.87f})
                w.pole({prev,w.ground(prev)+y},{p,h+y},mesh?.043f:.021f,frame,5);
            if(mesh){
                w.select(p,2);
                for(int k=1;k<=7;++k){
                    V q=prev+(p-prev)*(k*.125f);
                    w.pole({q,w.ground(q)+.26f},{q,w.ground(q)+1.14f},.016f,frame,4);
                }
            }
        }
        prev=p;
    }
    w.block(a,b,.061f);
}
namespace {
void diamond(World& w,Axis road){
    for(float side:{-1.f,1.f})for(float end:{-1.f,1.f})
        w.marking(road.at(0,side*.64f),road.at(end*1.85f),.14f,ivory);
}
void fifty(World& w,Axis r){
    auto pen=[&](float x,float y,float xx,float yy){
        w.marking(r.at(y,-x),r.at(yy,-xx),.125f,ivory);
    };
    pen(-.81f,1.32f,-.13f,1.32f);pen(-.75f,1.35f,-.78f,.13f);
    pen(-.81f,.14f,-.28f,.14f);pen(-.28f,.14f,-.16f,-.11f);
    pen(-.16f,-.08f,-.16f,-1.13f);pen(-.16f,-1.09f,-.26f,-1.3f);
    pen(-.23f,-1.3f,-.73f,-1.3f);pen(-.7f,-1.3f,-.81f,-1.03f);
    for(int i=0;i<16;i++){
        float a=i*pi/8,b=(i+1)*pi/8;
        pen(.46f+.336f*cosf(a),1.32f*sinf(a),.46f+.336f*cosf(b),1.32f*sinf(b));
    }
}
}
void hump(World& w,Axis r,float width){
    // Worn alternating diagonals clipped to the two edges of the pad.
    auto pos=[&](float x,float z){
        V p=r.at(z,clamp(x,-width*.5f,width*.5f));
        return P{p,w.ground(p)+.026f};
    };
    for(int i=-1;i<int(ceilf(width/.72f));i++){
        float x=i*.72f-width*.5f;
        w.select(r.p,1);
        w.quad(pos(x,-1.38f),pos(x+.72f,-1.38f),pos(x+1.44f,1.38f),pos(x+.72f,1.38f),
               {i%2?amber:ivory,RoadPaint});
    }
}
namespace {
void busway(World& w){
    const auto& east=w.find(1367).pts;
    for(size_t i=1;i<east.size();i++){
        V a=east[i-1],b=east[i],u=(b-a).unit();
        if(nearest({},a,b).len()>508||b.z> -300)continue;
        V v=u.left()*-3.39f;
        surface(w,a+v,b+v,3.16f,0xa64c46);
        if(i%2==0)arrow(w,(a+b)*.5f+v,u,0,true,.89f);
    }
    // Both independent centre-running bus lanes of Dongtan Jungang-ro.
    // The median station platforms belong to the street-furniture layer.
    for(int id:{1308,1359,1361}){
        const auto& path=w.find(id).pts;
        for(size_t i=1;i<path.size();++i){
            V a=path[i-1],b=path[i];
            if(nearest({},a,b).len()>505)continue;
            if(a.z>b.z)std::swap(a,b);
            for(auto range:{V{-350,-12},V{33,375}}){
                if(a.z>=range.z||b.z<=range.x)continue;
                V u=(b-a).unit();
                if(u.z<.2f)continue;
                V start=a+u*max(0.f,(range.x-a.z)/u.z);
                V end=b-u*max(0.f,(b.z-range.z)/u.z);
                if((end-start).len()<.15f)continue;
                surface(w,start,end,3.44f,0x9e3e48);
                for(float s:{-1.f,1.f}){
                    V v=u.left()*(s*1.692f);
                    w.marking(start+v,end+v,.118f,0xf1cf86);
                }
                if(id!=1308)continue;
                for(float d=2;d<(end-start).len();d+=3.22f){
                    V p=start+u*d-u.left()*1.76f;
                    if(!w.pixel(p).asphalt)continue;
                    float y=w.ground(p);
                    w.select(p,1);
                    w.pole({p,y},{p,y+.71f},.042f,{0xc94927,CarPaint},6);
                    for(float h:{.44f,.58f})w.pole({p,y+h},{p,y+h+.048f},.045f,{ivory},6);
                    w.block(p,p,.042f);
                }
            }
        }
    }
}
// R1418 widens on the approach to the fire station. The median sits
// east of the mapped centreline, leaving two northbound lanes and three
// southbound ones. Positive offsets point to the station side.
void banseok(World& w,const vector<frontage::Drive>& sites){
    const auto& pts=w.find(1418).pts;
    if(pts.size()!=4)return;
    float bend=(pts[1]-pts[0]).len(),gate=bend+(pts[2]-pts[1]).len();
    Axis a=line(pts[0],pts[1]),b=line(pts[1],pts[2]),c=line(pts[2],pts[3]);
    auto normal=[](V u,V v){return -(u+v).left()*(1/(1+dot(u,v)));};
    V joint=normal(a.u,b.u),end=normal(b.u,c.u);
    auto at=[&](float z,float d){
        if(z<bend)return a.at(z)+(-a.u.left()+(joint+a.u.left())*(z/bend))*d;
        if(z<gate)return b.at(z-bend)+(joint+(end-joint)*((z-bend)/(gate-bend)))*d;
        float t=z-gate;
        return c.at(t)+(end-(end+c.u.left())*min(1.f,t/15))*d;
    };
    auto strip=[&](float from,float to,float l,float r,Paint paint,float lift){
        int across=int(ceilf((r-l)/.48f));
        for(float z=from;z<to;z+=.48f){
            float next=min(to,z+.48f);
            auto pt=[&](float t,float x){
                V p=at(t,x);
                return P{p,w.ground(p)+lift};
            };
            w.select(at(z,l),1);
            for(int i=0;i<across;++i){
                float x=l+(r-l)*i/across,y=l+(r-l)*(i+1)/across;
                w.quad(pt(z,x),pt(z,y),pt(next,y),pt(next,x),paint,y-x,next-z,x,z);
            }
        }
    };
    // Dark patch along the far kerb. White stripes and arrows sit above
    // the repair and a pale seam remains along its inside edge.
    strip(6.52f,27.71f,-9.32f,-5.74f,{0x434349,Granite},.009f);
    strip(6.52f,27.71f,-5.74f,-5.70f,{0x696769,Granite},.011f);
    constexpr float bar=13.84f,median=1.76f;
    surface(w,at(bar,-9.27f),at(bar,median-.37f),.39f,ivory,.031f);
    auto stroke=[&](float z,float last,float d,float width,unsigned color){
        if(z<bend&&last>bend){
            w.marking(at(z,d),at(bend,d),width,color);
            z=bend;
        }
        w.marking(at(z,d),at(last,d),width,color);
    };
    for(float s:{-1.f,1.f}){
        stroke(12.85f,gate,median+s*.37f,.125f,amber);
        float d=s*9.32f;
        float last=s>0?48.52f:gate;
        frontage::edgeLine(w,sites,at(13.78f,d),at(bend,d),.124f,amber);
        frontage::edgeLine(w,sites,at(bend,d),at(last,d),.124f,amber);
    }
    for(float d:{-5.66f,-2.14f}){
        stroke(bar+.20f,27.6f,d,.135f,ivory);
        for(float z=30.72f;z<gate;z+=6.46f)stroke(z,min(z+2.94f,gate),d,.135f,ivory);
    }
    for(float z=14.87f;z<gate;z+=6.46f)stroke(z,min(z+2.94f,gate),5.67f,.135f,ivory);
    // The parked row on the east side starts beyond the mouth of
    // Jungsimsangga 2-gil. Leave both the zebra and the turn unpainted.
    float parking=4.1f;
    bool bank=jiseong::RearDrive::available(w);
    if(bank){
        jiseong::RearDrive rear(w);
        V origin=c.at(0,-9.32f);
        parking=(41.3f-rear.offset(origin))/dot(c.u,rear.axis.u.left());
        frontage::edgeLine(w,sites,at(gate+4.1f,9.32f),rear.bank(21.36f,-.47f),.12f,amber);
    }
    for(float s:{-1.f,1.f}){
        w.marking(at(gate,median+s*.37f),at(gate+15,s*.125f),.125f,amber);
        w.marking(at(gate+15,s*.125f),pts[3]-c.u.left()*(s*.125f),.125f,amber);
        float start=s>0?parking:0;
        if(start>=(pts[3]-pts[2]).len())continue;
        frontage::edgeLine(w,sites,at(gate+start,s*9.32f),pts[3]-c.u.left()*(s*9.32f),.12f,amber);
    }
    for(auto [x,y]:{std::pair{-5.66f,-6.28f},std::pair{-2.14f,-3.18f},std::pair{5.67f,3.18f}}){
        w.marking(at(gate,x),at(gate+15,y),.135f,ivory,6.3f);
        w.marking(at(gate+15,y),pts[3]-c.u.left()*y,.135f,ivory,6.3f);
    }
    if(parking<(pts[3]-pts[2]).len())
        w.marking(at(gate+parking,bank?6.28f:7.42f),pts[3]-c.u.left()*6.28f,.135f,ivory);
    for(float x:{3.9f,7.42f})fifty(w,{at(23.49f,x),b.u});
    arrow(w,at(41.8f,7.42f),b.u,1,true,.98f);
    arrow(w,at(20.5f,-.38f),-b.u,-1,false,.94f);
    arrow(w,at(20.5f,-3.9f),-b.u,0,true,.94f);
    arrow(w,at(20.5f,-7.43f),-b.u,1,true,.94f);
    for(float x:{-.38f,-3.9f,-7.43f})diamond(w,{at(33.82f,x),-b.u});
    auto lid=[&](float z,float x,float r){
        V p=at(z,x);
        w.select(p,1);
        for(float h:{.026f,.029f}){
            auto pt=[&](float u,float v){
                V q=p+b.u*(u*r)+b.u.left()*(v*r);
                return P{q,w.ground(q)+h};
            };
            w.quad(pt(-1,-1),pt(1,-1),pt(1,1),pt(-1,1),
                   {h<.028f?0x423d3au:0x745d50u,Cover},2,2,-1,-1);
            r-=.033f;
        }
    };
    lid(28.1f,4.31f,.31f);
    lid(46.9f,8.42f,.284f);
    lid(17.17f,-8.01f,.29f);
    // Narrow three-rail divider on bolted shoes, with paired reflective
    // bands on each post. End before the crossing and follow the bend.
    constexpr float first=14.76f;
    strip(first-.1f,gate,median-.3f,median+.3f,{0x827f74,Granite},.01f);
    Paint metal{0x303432,Steel},yellow{0xe4b33b,CarPaint};
    V prev{};
    for(int i=0;i<=18;++i){
        float z=first+(gate-first)*i/18;
        V p=at(z,median);
        float y=w.ground(p);
        w.select(p,1);
        w.pole({p,y},{p,y+.875f},.056f,metal,8);
        for(float h:{.27f,.65f})w.pole({p,y+h},{p,y+h+.059f},.059f,yellow,8);
        if(i){
            float low=w.ground(prev);
            for(float h:{.157f,.46f,.782f}){
                w.pole({prev,low+h},{p,y+h},.023f,metal,5);
                w.pole({prev,low+h+.017f},{p,y+h+.017f},.013f,yellow,5);
            }
            w.block(prev,p,.074f);
        }
        w.select(p,2);
        w.box(p,b.u,.204f,.173f,y+.004f,.026f,{0x625d57,Steel});
        for(float dx:{-.065f,.065f})for(float dz:{-.073f,.073f}){
            V q=p+b.u*dz+b.u.left()*dx;
            w.pole({q,y+.03f},{q,y+.046f},.014f,{0x999182,Steel},5);
        }
        prev=p;
    }
}
// The amber inserts sit on the faded stripe. Spacing follows the paint,
// not the paired rail posts. Some of the lenses appear dark in June.
static void medianStripe(World& w,V a,V b,unsigned seed){
    constexpr uint32_t faded[]={0xe8cf88,0xdbbe75,0xc2a76a,0xf2db9a};
    northshops::TaxiRank::wornMark(w,a,b,.116f,seed,false,faded,.16f);
    int n=int((b-a).len()/.955f+.5f);
    for(int i=0;i<n;++i){
        V center=a+(b-a)*((i+.5f)/n);
        w.select(center,2);
        bool dark=(i*7+seed)%13<2;
        Paint edge{dark?0x51423au:0xb0742bu,CarPaint};
        Paint lens{dark?0x735b48u:0xf6b646u,CarPaint};
        auto sample=[&](V d,float radius,float height){
            V p=center+d*radius;
            return P{p,w.ground(p)+height};
        };
        auto ring=[&](int k){
            V d=dir(k*(2*pi/10));
            return std::array<P,4>{sample(d,.048f,.019f),sample(d,.043f,.029f),
                                   sample(d,.035f,.030f),sample(d,.027f,.038f)};
        };
        P peak=sample({},0,.041f);
        auto prev=ring(0);
        for(int k=1;k<=10;++k){
            auto next=ring(k);
            w.quad(next[0],prev[0],prev[1],next[1],{0x716454,Steel});
            w.quad(next[1],prev[1],prev[2],next[2],{0xbaab93,Steel});
            w.quad(next[2],prev[2],prev[3],next[3],edge);
            w.tri(peak,next[3],prev[3],lens);
            prev=next;
        }
    }
}
void rankDivider(World& w,Axis axis,float first,float last,int spans,bool nearRank){
    auto at=[&](float t,float d){return axis.at(t,-d);};
    constexpr float center=0;
    surface(w,at(first,center),at(last,center),.72f,0x615e4b,.015f);
    for(float side:{-1.f,1.f})
        surface(w,at(first,center+.35f*side),at(last,center+.35f*side),.13f,0xa09b8e,.024f);
    for(float side:{-1.f,1.f})
        medianStripe(w,at(first,center+.52f*side),at(last,center+.52f*side),
                     (nearRank?157u:513u)+(side>0?43u:0u));
    // Close the two longitudinal stripes at the crossing without
    // drawing a second coat over their ends.
    float tip=nearRank?last+.062f:first-.062f;
    constexpr uint32_t yellow[]={0xeacb76,0xe1bd6a,0xc5a460,0xf1d58c};
    northshops::TaxiRank::wornMark(w,at(tip,-.578f),at(tip,.578f),.124f,
                                   nearRank?1723u:531u,false,yellow,.16f);
    float span=(last-first)/spans;
    float beginBed=first+(nearRank?2*span:.81f),endBed=last-(nearRank?1.05f:span);
    medianBed(w,axis,beginBed,endBed,nearRank);
    V previous{};
    for(int i=0;i<=spans;++i){
        float t=first+i*((last-first)/spans);
        V p=at(t,center);
        if(i){
            medianRail(w,previous,p,axis.u,-axis.u.left(),i==1,i==spans);
            // Continue the west kerb through the unplanted spans at
            // the outer end. The same envelope protects both edges.
            if(nearRank?i<=2:i==spans){
                auto kerb=[&](V q,float x,float h){
                    V v=q+axis.u.left()*x;
                    return P{v,w.ground(v)+h};
                };
                for(float x:{.212f,.355f}){
                    V a=previous,b=p;
                    if(x<.3f)std::swap(a,b);
                    w.quad(kerb(a,x,.012f),kerb(b,x,.012f),kerb(b,x,.129f),kerb(a,x,.129f),
                           {0x928e87,Granite});
                }
                w.quad(kerb(previous,.355f,.129f),kerb(p,.355f,.129f),
                       kerb(p,.212f,.129f),kerb(previous,.212f,.129f),{0xb8b6b0,Granite});
                if(i==1||i==spans){
                    V q=i==1?previous:p;
                    float a=i==1?.212f:.355f,b=i==1?.355f:.212f;
                    w.quad(kerb(q,a,.012f),kerb(q,b,.012f),kerb(q,b,.129f),kerb(q,a,.129f),
                           {0x928e87,Granite});
                }
            }
            if(nearRank)w.block(previous,p,.367f);
        }
        previous=p;
    }
}
// On this side of the junction the curb lane becomes a taxi queue.
// North of the bus bay the kerb lane becomes a separate turn pocket.
// The camera can see the painted table but cannot reach this part of R1407.
static void northTurnPocket(World& w,Axis road){
    auto at=[&](float z,float d){return road.at(z,-d);};
    for(float d:{3.52f,6.60f}){
        w.marking(at(30.03f,d),at(36.67f,d),.123f,ivory,4.82f);
        w.marking(at(41.65f,d),at(51.1f,d),.123f,ivory,5.73f);
    }
    for(float d:{9.087f,9.337f})
        surface(w,at(29.49f,d),at(52.18f,d),.115f,0xe3b642,.023f);
    arrow(w,at(33.85f,1.98f),road.u,-1,true,.98f);
    arrow(w,at(33.85f,5.04f),road.u,0,true,.98f);
    // Interrupted tail and cross on the right-turn arrow. Keep the
    // blank space between strokes visible from the centre lane.
    auto stroke=[&](float t,float d,float s,float e,float width){
        surface(w,at(t,d),at(s,e),width,0xece9df,.023f);
    };
    stroke(31.76f,7.78f,32.57f,7.78f,.215f);
    for(float s:{-1.f,1.f})stroke(32.81f,7.78f+s*.54f,33.61f,7.78f-s*.54f,.147f);
    stroke(33.87f,7.78f,34.68f,7.78f,.218f);
    stroke(34.62f,7.78f,35.27f,8.17f,.22f);
    V tip=at(35.27f,8.95f),heel=at(35.27f,8.095f);
    auto point=[&](V p){return P{p,w.ground(p)+.023f};};
    w.select(heel,1);
    for(float s:{-1.f,1.f})w.tri(point(tip),point(heel+road.u*(s*.553f)),
                                point(at(35.27f,8.214f)),{0xece9df,RoadPaint});

    // Follow the rise instead of projecting long stripes through the
    // terrain. The observed bands do not establish a physical height.
    for(int j=0;j<4;++j){
        auto edge=[&](int i,int k){
            float d=.49f+.535f*i;
            if(i&&i<16)d+=.082f*(k-2);
            V p=at(37.41f+k*.905f,d);
            return P{p,w.ground(p)+.026f};
        };
        for(int i=0;i<16;++i){
            w.select(edge(i,j).flat(),1);
            w.quad(edge(i,j),edge(i,j+1),edge(i+1,j+1),edge(i+1,j),
                   {i%2?0xe6b43du:0xd6d3c9u,RoadPaint});
        }
    }
    diamond(w,{at(46.14f,5.04f),road.u});
    for(float t:{47.4f,49.23f}){
        auto rim=[&](float r,float h,Paint m){
            auto p=[&](float z,float d){V q=at(z,d);return P{q,w.ground(q)+h};};
            w.select(at(t,7.86f),1);
            w.quad(p(t-r,7.86f-r),p(t+r,7.86f-r),p(t+r,7.86f+r),p(t-r,7.86f+r),
                   m,2,2,-1,-1);
        };
        rim(.36f,.023f,{0x393737,Cover});
        rim(.326f,.027f,{0x5b4d49,Cover});
    }
}
// The centre of the crossing is outside the walking limit. Lay out both
// carriageways in the same frame so the short break lines up at the lid.
static void rankCrossing(World& w,const northshops::TaxiRank& rank){
    constexpr float middle=-9.69f,seam=41.68f;
    for(float side:{-1.f,1.f})for(int i=0;i<11;++i){
        float d=middle+side*(.52f+.828f*i);
        surface(w,rank.at(37.87f,d),rank.at(seam-.22f,d),.45f,0xe6e2d6,.025f);
        surface(w,rank.at(seam+.22f,d),rank.at(46.25f,d),.45f,0xe6e2d6,.025f);
    }
    // The round cast-iron cover overlaps the ends of the innermost
    // eastern stripe. Follow the road crown and mask only the disc.
    auto lid=[&](float r,float h,unsigned color){
        auto corner=[&](float x,float z){
            V p=rank.at(seam+x,middle+.52f+z);
            return P{p,w.ground(p)+h};
        };
        w.quad(corner(-r,-r),corner(r,-r),corner(r,r),corner(-r,r),
               {color,Cover},2,2,-1,-1);
    };
    w.select(rank.at(seam,middle+.52f),1);
    lid(.375f,.030f,0x473c37);
    lid(.347f,.034f,0x725749);
    for(float t:{seam-1.24f,seam+1.24f}){
        V p=rank.at(t,middle);
        float h=w.ground(p);
        w.select(p,1);
        // A flared orange foot, three grey sleeves and a closed top.
        w.pole({p,h+.010f},{p,h+.035f},.125f,{0xb17239,CarPaint},12,.944f);
        w.pole({p,h+.035f},{p,h+.058f},.118f,{0xe79846,CarPaint},12,.46f);
        w.pole({p,h+.054f},{p,h+.773f},.054f,{0xd57a39,CarPaint},12,.86f);
        for(float y:{.416f,.546f,.676f}){
            float r=.055f-.0105f*(y-.054f);
            w.pole({p,h+y},{p,h+y+.069f},r,{0xaaa59c,CarPaint},12,.986f);
        }
        w.oval({p,h+.773f},.0466f,.016f,.0466f,{0xf6a74c,CarPaint},12,4);
        w.select(p,2);
        for(int j=0;j<4;++j){
            V q=p+dir(.43f+j*pi*.5f)*.089f;
            w.oval({q,h+.046f},.009f,.005f,.009f,{0x635747,Steel},6,3);
        }
    }
}
// Continue two lanes along the full row, across the short map links.
void rankApproach(World& w){
    northshops::Lane lane(w);
    northshops::TaxiRank rank(lane);
    auto at=[&](float t,float d){return rank.at(t,d);};
    constexpr float first=-10.91f,last=36.7f;
    for(float d:{-6.f,-2.99f})
        w.marking(at(first,d),at(35.15f,d),.119f,ivory,5.45f);
    for(float t:{-6.4f,14.63f})for(float d:{-7.53f,-4.45f})
        diamond(w,{at(t,d),rank.line.u});
    // The left through lane also turns left. The stop line is beyond
    // the last cab. Both bands end before the side street to the east.
    arrow(w,at(32.36f,-7.53f),rank.line.u,-1,true,.94f);
    arrow(w,at(32.36f,-4.45f),rank.line.u,0,true,.94f);
    surface(w,at(35.46f,-9.03f),at(35.46f,-.49f),.387f,ivory,.024f);
    rankCrossing(w,rank);
    constexpr float center=-9.69f;
    rankDivider(w,{at(0,center),rank.line.u},first,last,20,true);
    const auto& link=w.find(1407).pts;
    if(link.size()<3)return;
    auto road=line(link[1],link[2]);
    rankDivider(w,road,-2.06f,50.38f,22,false);
    for(float x:{-3.52f,-6.6f,3.53f,6.57f}){
        float end=x==-6.6f?6.4f:x==-3.52f?29.35f:51.1f;
        w.marking(road.at(.44f,x),road.at(end,x),.123f,ivory,5.73f);
    }
    surface(w,road.at(-1.48f,.66f),road.at(-1.48f,9.12f),.38f,ivory,.024f);
    for(float x:{-2.04f,-5.05f}){
        arrow(w,road.at(.35f,x),road.u,x>-3?-1:0,true,.73f);
        diamond(w,{road.at(10.57f,x),road.u});
    }
    northTurnPocket(w,road);
    NorthMouth(w).paint(w);
    // The kerbside bay has a solid taper and two pairs of elongated
    // Hangul characters. Paint the strokes on the same grid as the bay.
    auto pen=[&](float t,float d,float s,float e,float width=.119f){
        surface(w,road.at(t,-d),road.at(s,-e),width,0xe3dfd0,.023f);
    };
    pen(6.8f,9.16f,9.72f,6.6f);
    pen(9.72f,6.6f,29.42f,6.6f);
    pen(29.42f,6.6f,29.42f,9.16f);
    pen(6.8f,9.16f,29.42f,9.16f);
    for(float s:{10.84f,22.93f}){
        for(float x:{7.25f,7.94f,8.54f})pen(s+3.17f,x,s+5.51f,x);
        for(float t:{3.23f,4.31f})pen(s+t,7.25f,s+t,7.94f);
        pen(s+4.36f,7.94f,s+4.36f,8.54f);
        pen(s,7.17f,s,8.6f);
        for(float x:{7.26f,8.52f})pen(s+.49f,x,s+2.35f,7.89f,.145f);
    }
}
void stripeRoad(World& w,int id,bool divided,const vector<frontage::Drive>& sites){
    if(id==1418&&w.localBuildings){banseok(w,sites);return;}
    if(id==1408&&w.localBuildings)rankApproach(w);
    auto& feature=w.find(id);
    auto& path=feature.pts;
    for(size_t j=1;j<path.size();++j){
        V a=path[j-1],b=path[j],u=(b-a).unit();
        if(nearest({},a,b).len()>510)continue;
        if(id==1115){
            if(a.z>=-122)continue;
            if(b.z> -122)b=a+u*((-122-a.z)/u.z);
        }
        if(id==1069){
            if(w.localBuildings&&j>4)continue;
            if(b.z> -146)continue;
            if(a.z> -146)a=a+u*((-146-a.z)/u.z);
        }
        if(w.localBuildings){
            // Leave the signed A ramp junction open in both directions.
            if(id==1312&&j+1==path.size())b=b-u*3.55f;
            if(id==1124&&j==1)a=a+u*22.76f;
        }
        laneRuns(a,b,w.localBuildings,[&](V p,V q){
            if(w.localBuildings&&(id==1408||(id==1407&&j==1))){
                // Paint the opposite carriageway only. The outbound
                // markings and central barrier use the common tangent.
                V v=u.left();
                for(float d:{3.18f,6.28f})w.marking(p+v*d,q+v*d,.135f,ivory,6.3f);
                // The west kerb is set back across both entrances.
                // Resume the yellow edge after the far return on C1533.
                if(id==1407){
                    float gap=3.58f-dot(p-path.front(),u);
                    if(gap<(q-p).len())frontage::edgeLine(w,sites,p+u*max(0.f,gap)+v*9.32f,
                                                         q+v*9.32f,.12f,amber);
                }
                return;
            }
            for(float s:{-1.f,1.f}){
                V v=u.left()*s;
                w.marking(p+v*.125f,q+v*.125f,.127f,amber);
                if(divided)for(float x:{3.18f,6.28f})w.marking(p+v*x,q+v*x,.135f,ivory,6.3f);
                if(feature.name=="동탄지성로")w.marking(p+v*2.39f,q+v*2.39f,.121f,ivory,5.63f);
                float edge=feature.width*.5f-.38f;
                frontage::edgeLine(w,sites,p+v*edge,q+v*edge,.12f,amber);
            }
        });
    }
}
void turnSet(World& w,Axis a){
    for(int lane=0;lane<3;lane++){
        float x=-(1.65f+3.03f*lane);
        arrow(w,a.at(0,x),a.u,lane==0?-1:lane==2?1:0,true,.83f);
        diamond(w,{a.at(-7.5f,x),a.u});
    }
}
void plazaWalks(World& w){
    // The two circles along the east-west footpath have distinct paving
    // patterns. The northern half of the west plaza fans out to the paths.
    V west{-313.8f,166.5f},east{-218,190};
    auto arc=[&](V c,float radius,float width,float a,float b,uint32_t color){
        int n=int(ceilf(radius*(b-a)/1.57f));
        for(int i=0;i<n;i++){
            V u=dir(a+(b-a)*i/n),v=dir(a+(b-a)*(i+1)/n);
            V p=c+u*radius,q=c+v*radius;
            if(w.pixel(p).asphalt||w.pixel(q).asphalt)continue;
            w.roadMask(p,q,width*.5f+.03f,3,.23f);
            if(!color)continue;
            w.select(p,1);
            auto pt=[&](V axis,float d){
                V x=c+axis*(radius+width*.5f*d);
                return P{x,w.ground(x)+.019f};
            };
            w.quad(pt(u,-1),pt(u,1),pt(v,1),pt(v,-1),{color,RoadPaint});
        }
    };
    w.roadMask(west,west,17.9f,3,.34f);
    arc(west,11.4f,3.48f,0,2*pi,0x647d67);
    arc(west,15.78f,.69f,0,2*pi,0xb8b4a3);
    arc(west,22.75f,10.15f,.15f,pi-.37f,0);
    for(float radius:{18.f,21.8f,25.7f})arc(west,radius,1.12f,.15f,pi-.37f,0x9b9f95);
    for(float a:{.42f,1.21f,1.68f,2.55f})
        w.roadMask(west+dir(a)*26,west+dir(a)*51,1.97f,3,.28f);
    w.roadMask({-347,178},{-249,160},3.5f,3,.36f);
    w.roadMask({-291,176},{-249,166},6.1f,3,.36f);
    w.roadMask({-249,166},{-184,166},6.3f,3,.33f);
    arc(east,21.9f,13.f,0,2*pi,0);
    arc(east,22.1f,.44f,0,2*pi,0x827969);
    for(int j=0;j<10;j++){
        float start=j*pi/5;
        arc(east,23.8f,3.1f,start+.058f,start+pi/5-.058f,j%2?0xac7c5d:0xc39671);
        arc(east,21.9f,7.06f,start-.056f,start+.056f,0x857968);
    }
    for(int j=0;j<8;j++){
        V p=east+dir(pi*j/4)*12.5f;
        w.roadMask(p,east+dir(pi*j/4)*18,1.84f,3,.25f);
    }
}
void nojakMedian(World& w){
    auto& path=w.find(1373).pts;
    V last{};
    for(size_t i=2;i<=8;i++){
        V p=path[i],u=(path[i+1]-path[i-1]).unit();
        V centre=p+u.left()*6.46f;
        if(i>2){
            V side=(centre-last).unit().left();
            surface(w,last,centre,1.54f,0x637443,.045f);
            for(float s:{-1.f,1.f}){
                V margin=side*(s*.76f);
                int n=int(ceilf((centre-last).len()/1.67f));
                for(int j=0;j<n;j++){
                    V q=last+(centre-last)*((j+.5f)/n)+margin;
                    w.select(q,1);
                    w.box(q,side.left(),(centre-last).len()/n,.17f,w.ground(q)-.044f,.24f,{0xa9a79a,Granite});
                }
            }
            railing(w,last,centre);
        }
        last=centre;
    }
}
}
void routes(World& w){
    plazaWalks(w);
    nojakMedian(w);
    busway(w);
    auto sites=frontage::locate(w);
    for(int id:{1115,1066,1397,1418,1408,1407})stripeRoad(w,id,true,sites);
    for(int id:{1069,1345,1343,1312,1124})stripeRoad(w,id,false,sites);
    if(!w.localBuildings)for(int id:{1018,1344})stripeRoad(w,id,false,sites);
    // Lane markings at both ends of Changjo Bridge.
    for(float s:{-1.f,1.f})for(int j=0;j<3;j++)
        fifty(w,{creative.at(s<0?62.f:9.f,-s*(1.69f+j*3.06f)),creative.u*s});
    for(float s:{-1.f,1.f}){
        diamond(w,{center.at(36,-s*2.24f),center.u*s});
        hump(w,{center.at(s<0?20.f:23.f,-s*4.05f),center.u*s},7.38f);
    }
    // Keep breaks at the three estate gates and at the pedestrian crossings.
    railing(w,{-468,9.89f},{-431,9.65f});
    if(w.localBuildings){
        // Start beyond the left turn out of the B block garage.
        auto& mouth=w.find(1105).pts;
        V a{-399,9.45f},b{-327,9.0f};
        railing(w,nearest(mouth.front(),a,b)+(b-a).unit()*16.44f,b);
    }else railing(w,{-399,9.45f},{-327,9.0f});
    railing(w,{-167.3f,-80},{-164.2f,-106});
    railing(w,{-160.4f,-139},{-156.8f,-162});
    railing(w,culture.at(47),culture.at(103));
    railing(w,culture.at(157),culture.at(266));
    railing(w,culture.at(333),culture.at(392));
    if(!w.localBuildings)railing(w,{-22,346.5f},{30,326.1f});
    railing(w,{93,-161},{105,-209});
    turnSet(w,{culture.at(271),culture.u});
    turnSet(w,{culture.at(326),-culture.u});
    turnSet(w,{{-231,8.38f},{1,-.006f}});
    turnSet(w,{{-277,8.63f},{-1,.006f}});
    turnSet(w,{{-117.1f,345.4f},V{.294f,1}.unit()});
    turnSet(w,{{-142.4f,-238.2f},V{.25f,-1}.unit()});
    turnSet(w,{{-99,-376},V{-.364f,1}.unit()});
}
}
