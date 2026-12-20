#include "district.hpp"
#include "streets.hpp"
#include "frontage.hpp"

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
void stripeRoad(World& w,int id,bool divided,const vector<frontage::Drive>& sites){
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
