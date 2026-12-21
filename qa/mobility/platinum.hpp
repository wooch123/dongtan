#pragma once
#include "../../src/mobility/platinum.hpp"
#include "../../src/mobility/hanbit.hpp"
#include "../../src/mobility/hanbitlot.hpp"
#include "../../src/mobility/northshops.hpp"
#include "../../src/mobility/levels.hpp"
#include <iostream>

namespace village::mobility::platinum {
inline bool inspect(const World& w){
    if(!w.localBuildings)return true;
    Site s(w.find(70));
    int bad=0,trips=0,steps=0,tests=0;
    auto fail=[&](const char* why,V p){
        if(++bad<18)std::cout<<"Platinum "<<why<<" x "<<s.x(p)<<" z "<<s.z(p)<<"\n";
    };
    // A passable crossing can still have a severe grade discontinuity.
    // Check the complete landing, all four sides and the adjacent lot so
    // a fix cannot simply push the rise onto the next street.
    int samples=0;
    float longitudinal=0,transverse=0;
    auto profile=[&](V a,V b){
        int count=int(ceilf((b-a).len()/.10f));
        V side=(b-a).unit().left()*.20f;
        V p=a;
        for(int i=1;i<=count;i++){
            V q=a+(b-a)*(float(i)/count);
            float grade=fabsf(w.ground(q)-w.ground(p))/(q-p).len();
            float across=fabsf(w.ground(q+side)-w.ground(q-side))/.4f;
            if(!(grade<.055f&&across<.045f))fail("street grade",q);
            longitudinal=max(longitudinal,grade);
            transverse=max(transverse,across);
            ++samples;
            p=q;
        }
    };
    northshops::Lane lane(w);
    for(float offset:{-8.f,-6.f,-3.f,0.f,3.f,6.f,8.f})
        profile(lane.base.at(154,offset),lane.base.at(196,offset));
    for(float x:{-32.f,32.f})profile(s.at(x,-33),s.at(x,20));
    for(float z:{-33.f,20.f})profile(s.at(-32,z),s.at(32,z));
    hanbitlot::Site lot(w);
    for(float offset:{-6.f,0.f,5.f,18.f,29.f})profile(lot.at(1,offset),lot.at(104,offset));
    hanbit::Street street(w);
    for(auto& arm:street.arms)for(float offset:{-5.5f,0.f,5.5f})
        profile(arm.road.at(0,offset),arm.road.at(arm.finish,offset));
    auto& exit=street.arms[3].road;
    for(int i=0;i<5;i++){
        V post=exit.at(10.33f+i*1.948f,-2.08f);
        int found=0;
        for(auto& f:w.barriers)
            if((post-nearest(post,f.a,f.b)).len()<.08f+f.r)++found;
        if(found!=1||w.clear(post,.04f))fail("shoulder post",post);
    }
    for(int i=0;i<=180;i++){
        float x=6.f+.10f*i;
        for(float shift:{-.50f,0.f,.50f}){
            V p=exit.at(x,shift);
            if(!w.clear(p,1.04f))fail("shoulder clearance",p);
        }
    }
    std::cout<<"Platinum and Hanbit profiles "<<samples<<" grade "<<longitudinal*100
             <<"% cross "<<transverse*100<<"% shoulder checks 543\n";
    auto walk=[&](V a,V b){
        int n=int(ceilf((b-a).len()/.061f));
        for(float side:{-1.f,1.f}){
            V p=side>0?a:b;
            for(int i=0;i<n;i++){
                V q=p+(b-a)*(side/n);
                if(!w.validSpawn(q)||(w.step(p,q-p)-q).len()>.002f)fail("walk",q);
                if(w.pixel(q).path<128||w.pixel(q).asphalt>=128)fail("path",q);
                p=q;
                steps++;
            }
            trips++;
        }
    };
    for(float d:{-.64f,0.f,.64f}){
        walk(s.at(-32.26f+d,19.61f),s.at(-32.26f+d,-33.8f));
        walk(s.at(-32.2f,-33.03f+d),s.at(31.84f,-33.03f+d));
        walk(s.at(31.84f+d,-33),s.at(31.84f+d,18));
        walk(s.at(-32.31f,westDoor+d),s.at(west+.87f,westDoor+d));
        walk(s.at(southDoor+d,-33.08f),s.at(southDoor+d,south+4.84f));
        walk(s.at(-31.95f,20.34f+d),s.at(-14.09f,20.34f+d));
        walk(s.at(-1.84f,20.34f+d),s.at(31.84f,20.34f+d));
    }
    walk(s.at(-32.28f,westDoor+2.77f),s.at(west+.54f,westDoor+2.77f));
    for(V p:{s.at(west+2,0),s.at(22,-22),s.at(east-1,0),s.at(-14,south+2)})
        if(w.validSpawn(p))fail("wall interior",p);
    for(float side:{-1.f,1.f}){
        for(float d=1.24f;d<=5.72f;d+=.044f){
            V p=s.gate(d,side*1.86f);
            if(!w.clear(p,1.05f))fail("lane",p);
            for(float k:{-1.05f,0.f,1.05f}){
                V q=p+s.axis.u*k;
                if(w.pixel(q).asphalt<128)fail("paving",q);
                ++tests;
            }
        }
        if(w.clear(s.gate(0,side*1.86f),.11f))fail("boundary",s.gate(0));
    }
    ShopStairs stairs(s);
    using levels::Layer;
    // Check the entire flat strip in addition to the three through
    // paths. It must stay outside the cheeks and off the first stair.
    int bypass=0;
    float narrow=10;
    for(int i=0;i<=80;i++){
        float t=25.7f+i*.05f;
        float mid=street.walkDepth(3,-1,t,1.93f);
        for(int j=-4;j<=4;j++){
            float d=mid+j*.038f;
            V p=street.arms[3].at(t,-1,d);
            if(d<.40f||!w.clear(p,.33f)||!w.validSpawn(p)||
               fabsf(levels::floor(w,Layer::street,p)-w.foot(p))>.002f)fail("stair bypass",p);
            narrow=min(narrow,(p-nearest(p,stairs.at(4.55f,1.63f),stairs.at(7.46f,1.63f))).len());
            ++bypass;
        }
    }
    if(narrow<.38f)fail("stair clearance",stairs.at(4.55f,1.63f));
    std::cout<<"Platinum bypass "<<bypass<<" nose clearance "<<narrow<<"\n";
    int climbs=0;
    float biggest=0;
    for(float x:{5.02f,6.f,6.93f}){
        for(int hz:{30,60,120}){
            Layer layer=Layer::street;
            V start=stairs.at(x,2.07f),end=stairs.at(x,.41f),p=start;
            int n=int(ceilf((end-start).len()*hz/1.72f));
            float y=levels::floor(w,layer,p),bottom=y;
            for(int i=1;i<=2*n;i++){
                V q=start+(end-start)*(1.f-fabsf(float(i-n)/n));
                p=levels::step(w,layer,p,q-p);
                float h=levels::floor(w,layer,p);
                if(layer!=Layer::street||!w.validSpawn(p)||(p-q).len()>.002f)fail("stair approach",q);
                biggest=max(biggest,fabsf(h-y));
                if(fabsf(h-y)>.04f)fail("step jump",q);
                if(i==n&&(h-bottom<.54f||h-bottom>.61f))fail("landing",q);
                y=h;
                ++climbs;
            }
            if(fabsf(y-bottom)>.001f)fail("stair return",p);
        }
        if(w.clear(stairs.at(x,.015f),.29f))fail("shop glass",stairs.at(x,0));
    }
    for(float x:{ShopStairs::left,ShopStairs::right}){
        V edge=stairs.at(x,.75f);
        if(w.clear(edge,.025f))fail("stair side",edge);
        V p=stairs.at(x+(x>6?.4f:-.4f),.75f);
        if(fabsf(levels::floor(w,Layer::street,p)-w.foot(p))>.001f)fail("raised sidewalk",p);
    }
    std::cout<<"Platinum stair steps "<<climbs<<" peak "<<biggest<<"\n";
    int lips=0;
    // The board runs along the painted island, parallel to the traffic.
    // Probe both ends, the eastern guardrail and the old mirrored sites.
    for(float depth:{2.87f,3.43f,4.01f}){
        if(w.clear(s.gate(depth,-.055f),.028f))fail("missing island board",s.gate(depth));
        for(float side:{-1.f,1.f})
            if(!w.clear(s.gate(depth,.67f*side),.18f))fail("board across lane",s.gate(depth));
    }
    // The worn finish sits between the base asphalt and the remaining
    // yellow stripe. Probe the generated mesh, including the fixings.
    int edge=0,pale=0,tar=0,bolts=0,feet=0,stones=0;
    int stripes=0,noEntry=0,nosings[4]{};
    float stairBase=w.ground(stairs.at(6.005f,1.63f))+.019f;
    float low=1,high=-1;
    for(auto& [id,b]:w.batches){
        if((b.center-s.gate(3.6f)).len()>50.f)continue;
        for(auto& a:b.vert){
            V p=a.p.flat();
            float d=s.z(p)-s.north,x=s.x(p)-centre-.061f*max(0.f,d);
            auto is=[&](uint32_t c,int mat=RoadPaint){return a.color==Paint{c,mat}.code();};
            if(d<0&&d>-2&&fabsf(x)<3.6f){
                if(is(0xbd272c,CarPaint))++stripes;
                if(is(0xc62b30,Plain)&&x>1.f&&x<1.4f)++noEntry;
            }
            if(x<-4.5f&&x>-7.7f&&is(0xbdbcb5,Stone)){
                for(int i=0;i<4;i++)
                    if(fabsf(d-(1.63f-i*.279f))<.014f&&fabsf(a.p.y-stairBase-(i+1)*.137f)<.003f)
                        ++nosings[i];
            }
            if(d<.3f||d>4.91f||fabsf(x)>3.8f)continue;
            float h=a.p.y-w.ground(p);
            if(fabsf(x)<2.95f&&h>.004f&&h<.012f)
                for(int i=0;i<4;i++)if(is(0xbcb5a9+i*0x030303,Granite))++stones;
            if(is(0x9a8164,Steel)&&fabsf(x+.055f)<.1f&&fabsf(h-.063f)<.003f)++bolts;
            if((is(0xd45038,Plain)||is(0xac514b,Plain))&&fabsf(h-.011f)<.004f)++feet;
            if(fabsf(x)>.79f)continue;
            if(is(0x494643))++tar;
            else if(is(0xb6a269)||is(0xe1c563)||is(0xdcbf56))++edge;
            else if(is(0xc8c7c0)||is(0xbcbcb5)){
                ++pale;
                if(x<.26f||x>.64f||d<4.06f||d>4.79f)fail("pale patch",p);
            }else continue;
            low=min(low,h);
            high=max(high,h);
        }
    }
    for(int n:nosings)if(n!=12)fail("stair nosing",stairs.at(6,1.63f));
    if(stripes!=48||noEntry!=48)fail("arm markers",s.gate(-1.f));
    if(stones||edge<36||pale!=48||tar!=16||feet<90||bolts!=96||low<.014f||high>.023f)
        fail("gate finish",s.gate(4.4f));
    std::cout<<"Platinum edge "<<edge<<" patch "<<pale<<" seam "<<tar<<" feet "<<feet
             <<" anchors "<<bolts<<" stones "<<stones<<" height "<<low<<"/"<<high<<"\n";
    if(w.clear(s.gate(1.53f,3.90f),.037f))fail("east rail",s.gate(1.53f,3.9f));
    if(!w.clear(s.gate(1.52f,3.58f),.13f))fail("old board",s.gate(1.52f,3.58f));
    if(!w.clear(s.gate(2.27f,-4.16f),.10f))fail("old rail",s.gate(2.27f,-4.16f));
    for(float x:{-.226f,.226f})if(w.clear(s.gate(.68f,x),.027f))fail("gate post",s.gate(.68f,x));
    for(float x:{-.284f,.284f})if(w.clear(s.gate(4.59f,x),.027f))fail("island post",s.gate(4.59f,x));
    // This curb also runs along the hotel row hundreds of metres north.
    // Sample the continuous return at the actual vehicle approach.
    const auto& line=w.find(1582).pts;
    for(size_t i=1;i<line.size();i++){
        V a=line[i-1],b=line[i];
        if((nearest(s.gate(2.6f),a,b)-s.gate(2.6f)).len()>5.5f)continue;
        int n=int(ceilf((b-a).len()/.062f));
        for(int j=0;j<n;j++){
            V p=a+(b-a)*((j+.5f)/n);
            if(fabsf(s.x(p)-centre)>half||s.z(p)<s.north||s.z(p)>s.north+5.5f)continue;
            if(s.drop(p)>.009f)fail("lip",p);
            ++lips;
        }
    }
    std::cout<<"Platinum foot "<<trips<<" steps "<<steps<<" drive "<<tests
             <<" lips "<<lips<<" errors "<<bad<<"\n";
    return bad==0&&trips==44&&steps>20000&&tests>600&&lips>=108;
}
}
