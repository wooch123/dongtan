#pragma once
#include "autos.hpp"

namespace village::mobility {
// These faces sit on the parked saloon's existing tyres. Keep the original
// tread, wheel mask, and suspension contact points. seatOnGround applies
// the same tilt to the castings and the body after this pass.
inline void cabWheels(World& w,V p,V u,float base,int id){
    constexpr auto car=cars[0];
    constexpr Paint graphite{0x202229,CarPaint},rubber{0x292b30,CarPaint};
    constexpr Paint rim{0xbfc4c7,Steel},cut{0xe0e2de,Steel},alloy{0x989fa6,Steel};
    constexpr Paint bevel{0x646b73,Steel},recess{0x393e45,CarPaint};
    constexpr int n=30;
    for(float axle:{-car.rear,car.front})for(float side:{-1.f,1.f}){
        V pivot=p+u*(axle*car.length/4.69f);
        V tangent=u*side,out=u.left()*side;
        float phase=.17f*(id%7)+(axle<0?.31f:.87f);
        auto point=[&](float angle,float radius,float x){
            return P{pivot+tangent*(radius*cosf(angle))+out*x,base+.338f+radius*sinf(angle)};
        };
        auto strip=[&](float a,float b,float r,float x,float next,float y,Paint color){
            w.quad(point(a,r,x),point(a,next,y),point(b,next,y),point(b,r,x),color);
        };
        // Recessed barrel, polished lip and a raised tyre bead. A few
        // short arcs retain road dust and scuffs, not a uniform whitewall.
        for(int j=0;j<n;++j){
            float a=phase+j*2*pi/n,b=phase+(j+1)*2*pi/n;
            int wear=(j*13+id*3+(axle<0?7:0))%n;
            strip(a,b,.057f,.836f,.104f,.836f,recess);
            strip(a,b,.104f,.836f,.150f,.838f,j%4?Paint{0x484d54,Steel}:Paint{0x40464d,Steel});
            strip(a,b,.150f,.838f,.155f,.838f,{0x646367,Steel});
            strip(a,b,.155f,.838f,.201f,.844f,graphite);
            strip(a,b,.201f,.844f,.212f,.854f,bevel);
            strip(a,b,.212f,.854f,.225f,.856f,wear<3?alloy:rim);
            strip(a,b,.225f,.856f,.231f,.851f,wear<3?bevel:cut);
            strip(a,b,.231f,.851f,.247f,.850f,graphite);
            strip(a,b,.247f,.850f,.275f,.852f,rubber);
            strip(a,b,.275f,.852f,.293f,.849f,graphite);
            if(wear==1||wear==7||wear==16){
                strip(a,a+.129f,.255f,.853f,.261f,.854f,{0x54504c,CarPaint});
                strip(a+.04f,b,.264f,.854f,.267f,.854f,{0x423f3d,CarPaint});
            }
        }
        // The stationary, dark caliper stays in the same place when the
        // wheel phase changes. Keep it below the front of the spokes.
        float start=side>0?2.46f:.04f;
        for(int k=0;k<6;++k){
            float a=start+.106f*k;
            float neck=k==0||k==5?.013f:0.f;
            strip(a,a+.106f,.113f+neck,.841f,.16f-neck,.844f,{0x525357,CarPaint});
            strip(a,a+.106f,.16f-neck,.844f,.171f-neck,.842f,{0x757678,Steel});
        }
        strip(phase+.592f,phase+.657f,.185f,.852f,.214f,.854f,{0x393b40,CarPaint});
        strip(phase+.583f,phase+.666f,.182f,.853f,.191f,.853f,{0x66676a,Steel});
        // Five swept arms. The outside shoulders turn down into the
        // barrel; the machined ridge runs off-centre along each face.
        struct Section {float r,angle,halfWidth,depth;};
        constexpr Section profile[]={{.055f,0,.48f,.847f},{.115f,-.021f,.239f,.853f},
                                     {.178f,.024f,.176f,.858f},{.218f,.074f,.199f,.856f}};
        for(int i=0;i<5;++i){
            float a=phase+2*pi*i/5;
            P prev[6];
            for(const auto& s:profile){
                auto edge=[&](float t,float offset){
                    return point(a+s.angle+s.halfWidth*t,s.r,s.depth+offset);
                };
                P row[]={edge(-1,-.013f),edge(-.82f,-.002f),edge(-.45f,.001f),
                         edge(.24f,.005f),edge(.86f,.001f),edge(1,-.013f)};
                constexpr Paint face[]={bevel,alloy,rim,cut,bevel};
                if(s.r>profile[0].r)for(int k=0;k<5;++k)
                    w.quad(prev[k],row[k],row[k+1],prev[k+1],face[k]);
                std::copy(std::begin(row),std::end(row),std::begin(prev));
            }
            P hub=point(a+pi/5,.047f,.855f);
            auto lug=[&](int j,float r,float depth){
                float t=pi*j/3;
                return hub+P{tangent*(r*cosf(t))+out*depth,r*sinf(t)};
            };
            for(int j=0;j<6;++j){
                w.quad(lug(j,.007f,.004f),lug(j,.013f,0),lug(j+1,.013f,0),lug(j+1,.007f,.004f),graphite);
                w.tri(hub+P{out*.005f,0},lug(j,.007f,.004f),lug(j+1,.007f,.004f),j<3?alloy:rim);
            }
        }
        P center=point(0,0,.858f);
        for(int j=0;j<20;++j){
            float a=phase+pi*j/10,b=phase+pi*(j+1)/10;
            w.tri(center,point(a,.025f,.857f),point(b,.025f,.857f),bevel);
            strip(a,b,.025f,.857f,.030f,.856f,cut);
            strip(a,b,.030f,.856f,.061f,.853f,alloy);
            strip(a,b,.061f,.853f,.067f,.844f,bevel);
        }
    }
}
}
