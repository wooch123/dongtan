#include "frontage.hpp"

namespace village::mobility::frontage {
namespace {
// All offsets below are local to a facade or to the measured kerb.
// Following the kerb keeps the paving continuous at the bend opposite Star.
struct Forecourt {
    World& w;
    const Drive& d;
    V wall(float x,float z)const{return d.door+d.u*x+d.out*z;}
    P top(V q,float y)const{return {q,w.ground(q)+y};}
    void paint(V a,V b,float width,uint32_t color,float y=.035f)const{
        V l=(b-a).unit().left()*(.5f*width);
        w.select(a,1);
        w.quad(top(a-l,y),top(b-l,y),top(b+l,y),top(a+l,y),{color,RoadPaint},(b-a).len(),width);
    }
    void post(V q)const{
        if(!w.clear(q,.34f))return;
        w.select(q,1);
        Paint body(0x29292a,Metal);
        float r=.072f;
        w.pole(top(q,-.02f),top(q,.066f),r+.047f,body,8);
        w.pole(top(q,.061f),top(q,.746f),r,body,8);
        for(float y:{.47f,.61f})
            w.pole(top(q,y),top(q,y+.061f),r+.003f,{0xf0bf4bu,CarPaint},8);
        w.block(q,q,r);
    }
    void band(float l,float r,float outer,float inner,Paint mat)const{
        if(r<=l)return;
        int n=int(ceilf((r-l)/1.38f));
        for(int i=0;i<n;i++){
            float a=l+(r-l)*i/n,b=l+(r-l)*(i+1)/n;
            auto p=[&](float x,float z){return top(d.at(x,z),.016f);};
            w.select(d.at(a,outer),1);
            w.quad(p(a,outer),p(b,outer),p(b,inner),p(a,inner),mat,b-a,inner-outer,a,outer);
        }
    }
    void walk()const{
        // The grey tree strip and the darker footway sit behind the kerb.
        // Leave a hole in both layers for the flared end of the driveway.
        const bool east=d.style==Style::Spes||d.style==Style::Triumph||d.style==Style::STown;
        const bool exit=d.style==Style::HyperionOut;
        float edge=exit?1.68f:east?.95f:1.28f;
        float depth=east?3.70f:4.49f;
        for(float side:{-1.f,1.f}){
            float l=side>0?d.half+.52f:d.lo,r=side>0?d.hi:-d.half-.52f;
            if(r<=l)continue;
            float mid=(depth+.1f)*.5f;
            w.roadMask(d.at(l,mid),d.at(r,mid),mid-.07f,3,.32f);
            band(l,r,.11f,edge,{east?0x877d73u:0x918776u,BrickGrey});
            band(l,r,edge,edge+.16f,{0xb2a58d,Granite});
            band(l,r,edge+.16f,depth-.28f,{east?0x8c7569u:0x887875u,BrickGrey});
            band(l,r,depth-.28f,depth,{0xb59e6b,Granite});
            if(!east)band(l,r,depth,depth+.72f,{0xbcb3a6,BrickGrey});
        }
    }
    void ramp()const{
        // Taper only near the mouth, leaving the piers clear at the wall.
        bool setts=d.style==Style::Spes||d.style==Style::STown||d.style==Style::City;
        bool out=d.style==Style::HyperionOut;
        Paint centre(d.style==Style::City?0xb0a699:setts?0x89878a:out?0xaca293:0x6e6d70,setts?BrickGrey:Granite);
        Paint border(out?0x8c937d:0xada498,Granite);
        int n=int(ceilf(d.depth/.88f));
        auto inset=[&](float t,float r){
            float x=r*(d.half+.52f*max(0.f,1.f-3.f*t));
            return d.at(x,.1f+t*(d.distance(x)-.22f));
        };
        w.roadMask(d.at(0,d.half),wall(0,d.half),d.half,3,.24f);
        for(int i=0;i<n;i++){
            float a=float(i)/n,b=float(i+1)/n;
            for(int j=-4;j<4;j++){
                float left=j*.25f,right=left+.25f;
                auto point=[&](float t,float x){return top(inset(t,x),.022f);};
                w.select(inset(a,left),1);
                w.quad(point(a,left),point(a,right),point(b,right),point(b,left),
                       centre,.25f*d.half,d.depth/n,left*d.half,a*d.depth);
            }
            for(float q:{-1.f,1.f}){
                V p=inset(a,q),r=inset(b,q);
                w.select(p,1);
                V v=d.u*(q*.133f);
                w.quad(top(p,.028f),top(r,.028f),top(r-v,.028f),top(p-v,.028f),border,(r-p).len(),.133f);
            }
        }
        V g=wall(0,.77f);
        w.select(g,1);
        for(int i=-3;i<3;i++){
            float width=(d.half-.21f)/3;
            V p=g+d.u*((i+.5f)*width);
            w.box(p,d.u,width-.014f,.18f,w.ground(p)-.014f,.05f,{0x494843,Grate});
        }
    }
    // White crossing stripes in front of the two Triumph openings.
    // The utility cover occludes the middle stripe.
    void twin()const{
        constexpr uint32_t white=0xe2e0dc;
        for(int i=0;i<8;i++){
            float x=(i-3.5f)*.848f;
            for(int j=0;j<3;j++)
                paint(d.at(x,.38f+j*.95f),d.at(x,1.33f+j*.95f),.405f,white);
        }
        V cover=d.at(-.42f,1.41f);
        w.select(cover,1);
        w.pole(top(cover,.01f),top(cover,.042f),.318f,{0x514d4d,Metal},18);
        w.pole(top(cover,.042f),top(cover,.048f),.289f,{0x4a4846,Cover},18);
        for(float s:{-1.f,1.f}){
            V p=d.at(-4.f,-1.98f+s*.52f);
            for(float t:{-1.f,1.f})paint(p,d.at(-4.f+t*1.47f,-1.98f),.112f,white,.024f);
        }
    }
    // Yellow and white pavement bands are worn at the veterinary clinic.
    // They mark a crossing and do not add a step to the walking surface.
    void bars(int count,float from,float to,bool faded=false)const{
        float pitch=2*(d.half-.08f)/count;
        for(int i=0;i<count;i++){
            float x=pitch*(i-.5f*(count-1));
            uint32_t ink=i%2?(faded?0x9f8d5b:0xd1a53e):(faded?0xaaa7a4:0xe1dfd5);
            for(float z=from;z<to;z+=.86f)
                paint(d.at(x,z),d.at(x,min(to,z+.86f)),pitch-.022f,ink);
        }
    }
    // Reflective flex posts occupy the painted island outside the
    // crossing, on the kerb side of the traffic lane.
    void guide(float first,int count)const{
        V tip=d.at(first-1.29f,-.25f);
        V a=d.at(first,-.98f);
        paint(tip,a,.108f,0xe6b536);
        for(int i=0;i<count;i++){
            float x=first+i*1.37f;
            V p=d.at(x,-.73f);
            paint(d.at(x-.37f,-.29f),d.at(x+.29f,-.98f),.103f,0xe6b536);
            if(!w.clear(p,.42f))continue;
            w.select(p,1);
            Paint red(0xb34324,CarPaint);
            w.pole(top(p,.004f),top(p,.063f),.121f,red,9);
            w.pole(top(p,.054f),top(p,.719f),.046f,red,9);
            for(float h:{.41f,.5f,.59f})
                w.pole(top(p,h),top(p,h+.045f),.048f,{0xe3e1cc,CarPaint},9);
            w.block(p,p,.048f);
        }
        paint(a,d.at(first+(count-1)*1.37f+.48f,-.98f),.107f,0xe6b536);
    }
    void wellCrossing()const{
        for(int i=-4;i<=4;i++){
            float x=i*.769f;
            for(int j=0;j<3;j++)
                paint(d.at(x,.91f+j*.97f),d.at(x,1.88f+j*.97f),.391f,0xe9e8dc);
        }
        // The left-hand side merges northbound, to the left of the
        // incoming lane. Follow the local kerb even at the painted nose.
        constexpr uint32_t gold=0xd4a435;
        V tip=d.at(-6.3f,-1.73f);
        paint(d.at(-3.06f,-1.73f),tip,.144f,0xe6e4de);
        for(float s:{-1.f,1.f})
            paint(tip,d.at(-5.53f,-1.73f+s*.46f),.128f,0xe6e4de);
        V a=d.at(.37f,.86f);
        for(int i=1;i<=12;i++){
            float t=i/12.f;
            V b=d.at(.37f-3.2f*t*t,.86f-3.94f*t);
            paint(a,b,.123f,gold);
            a=b;
        }
        paint(a,d.at(4.28f,-.46f),.116f,gold);
        for(int j=0;j<2;j++)post(d.at(-d.half-1.05f-j*1.55f,.58f));
        guide(d.half+1.37f,4);
        V lid=d.at(-3.05f,-.93f);
        w.select(lid,1);
        w.pole(top(lid,-.015f),top(lid,.031f),.34f,{0x4c4846,Cover},16);
    }
    void city()const{
        for(float s:{-1.f,1.f})
            for(int i=0;i<(s<0?2:3);i++)
                post(d.at(s*(d.half+1.02f+1.22f*i),.57f));
        V lid=d.at(-.16f,-1.86f);
        w.select(lid,1);
        w.pole(top(lid,-.015f),top(lid,.027f),.365f,{0x494643,Metal},16);
        w.pole(top(lid,.027f),top(lid,.033f),.321f,{0x3e3a39,Cover},16);
        V drain=d.at(-1.49f,-.24f);
        w.box(drain,d.u,.51f,.37f,w.ground(drain)-.033f,.063f,{0x4a4947,Grate});
    }
    void outLane()const{
        // Short protected merge on the OUT side. Keep all delineators
        // on the pavement side of the kerb and outside the exit sweep.
        bars(7,3.86f,6.1f);
        guide(d.half+1.26f,3);
        for(float s:{-1.f,1.f})for(int j=0;j<3;j++)
            post(d.at(s*(d.half+1.1f+j*1.92f),.58f));
        constexpr uint32_t gold=0xd8ac3d;
        for(float side:{-1.f,1.f}){
            V a=d.at(side*(d.half+.12f),5.56f);
            for(int i=1;i<=12;i++){
                float t=i/12.f;
                V b=d.at(side*(d.half+.12f+(side<0?2.26f:1.f)*t*t),5.56f-5.24f*t);
                paint(a,b,.102f,gold,.041f);
                a=b;
            }
        }
    }
};
}

void northApproach(World& w,const Drive& d){
    Forecourt f{w,d};
    f.walk();
    f.ramp();
    switch(d.style){
    case Style::Triumph:
        f.twin();
        break;
    case Style::STown:{
        f.post(d.at(d.half+1.01f,.54f));
        V lid=d.at(1.08f,2.03f);
        w.select(lid,1);
        w.box(lid,d.u,.82f,.46f,w.ground(lid)-.013f,.051f,{0x494846,Cover});
        break;
    }
    case Style::HyperionOut:
        f.outLane();
        break;
    case Style::HyperionWest:
        f.bars(6,.27f,3.54f,true);
        for(int j=0;j<4;j++)f.post(d.at(d.half+1.4f+1.39f*j,.64f));
        break;
    case Style::Gwell:
        f.wellCrossing();
        break;
    case Style::City:
        f.city();
        break;
    default:break;
    }
    if(d.style==Style::Spes||d.style==Style::Triumph||d.style==Style::STown||d.style==Style::City){
        for(float x=-d.half;x<d.half;x+=2.18f)
            w.marking(d.at(x,-.31f),d.at(min(d.half,x+1.2f),-.31f),.105f,0xdfb24c);
    }
}
}
