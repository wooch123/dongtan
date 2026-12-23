#pragma once
#include "district.hpp"

namespace village::mobility::northshops {
// Stations along the second section of the arterial. The narrow opening
// in the fence and the red kerb share the same hydrant centre.
inline constexpr float hydrantStation=46.16f;
inline void northVerge(World& w,const district::Axis& road){
    auto at=[&](float t,float d){return road.at(t,-d);};
    auto pt=[&](float t,float d,float h){
        V p=at(t,d);return P{p,w.ground(p)+h};
    };
    constexpr float front=10.04f;
    const Paint frame{0x302e32,Steel},post{0x28272e,Steel};
    // Soil between the four tree trunks slopes down towards the pavers.
    for(int i=0;i<45;++i){
        float a=25.83f+.60f*i,b=a+.60f;
        w.select(at(a,front),1);
        w.quad(pt(a,9.795f,.118f),pt(b,9.795f,.118f),pt(b,9.91f,.103f),pt(a,9.91f,.103f),
               {0x84796c,Granite},.60f,.115f,a,0);
        w.quad(pt(a,9.91f,.103f),pt(b,9.91f,.103f),pt(b,11.43f,.061f),pt(a,11.43f,.061f),
               {i%7?0x514435u:0x584837u,Granite},.60f,1.52f,a,0);
        V edge=at(a+.30f,11.46f);
        w.box(edge,road.u,.595f,.066f,w.ground(edge)-.031f,.106f,{0x887f74,Granite});
        if(!i||i==44){
            V end=at(i?b:a,10.615f);
            w.box(end,road.u,.075f,1.64f,w.ground(end)-.032f,.135f,{0x918578,Granite});
        }
        // Low, sparse growth leaves the valve and tree stems visible.
        float t=a+.285f+.089f*sinf(i*2.32f);
        if(fabsf(t-hydrantStation)<.86f||i%6==1)continue;
        float d=10.66f+.277f*cosf(i*1.64f);
        if(d>10.43f&&min(min(fabsf(t-27.5f),fabsf(t-34.8f)),
                           min(fabsf(t-42.15f),fabsf(t-49.84f)))<.49f)continue;
        float h=.43f+.185f*sinf(i*2.12f);
        w.pole(pt(t,d,.046f),pt(t+.073f,d,h),.021f,{0x554432,Wood},5,.42f);
        for(int j=0;j<6;++j){
            P tip=pt(t,d,.067f)+P{dir(j*2.4f+i)*.127f,.02f*j};
            P side{dir(j*1.92f+i)*.274f,0},up{0,h+.063f*cosf(j*1.2f),0};
            w.quad(tip-side,tip+side,tip+side+up,tip-side+up,
                   {j%2?0x618035u:0x496a2eu,Sprig},1,1);
        }
    }
    auto fence=[&](float start,float end,int count){
        auto rail=[&](float z,float y){return pt(z,front,y);};
        float span=(end-start)/count;
        for(int i=0;i<=count;++i){
            float t=start+i*span;
            w.select(at(t,front),1);
            w.pole(rail(t,.073f),rail(t,1.006f),.035f,post,7);
            w.oval(rail(t,1.006f),.046f,.034f,.046f,{0x514b48,Steel},7,2);
            w.pole(rail(t,.095f),rail(t,.176f),.055f,frame,7);
            if(i==count)break;
            float mid=t+span*.5f;
            w.pole(rail(t,.58f),rail(t+span,.58f),.026f,frame,6);
            // The black loops are paired back to back at each post.
            for(float s:{-1.f,1.f}){
                float z=s<0?t:t+span;
                float x=mid+s*.057f;
                w.pole(rail(x,.414f),rail(x,.754f),.021f,frame,5);
                for(float k:{-1.f,1.f}){
                    float y=.584f+k*.298f;
                    w.pole(rail(z,y),rail(x+s*.118f,y),.021f,frame,5);
                    w.pole(rail(x+s*.118f,y),rail(x+s*.032f,y-k*.038f),.021f,frame,5);
                    w.pole(rail(x+s*.032f,y-k*.038f),rail(x,y-k*.135f),.021f,frame,5);
                }
            }
            w.box(at(mid,front-.025f),road.u,.88f,.042f,rail(mid,.486f).y,.196f,{0x392e49,Steel});
            w.box(at(mid,front-.051f),road.u,.076f,.017f,rail(mid,.548f).y,.072f,{0xb8ab8b,Steel});
        }
    };
    fence(25.96f,hydrantStation-.51f,8);
    fence(hydrantStation+.51f,52.73f,3);
    const Paint barrel{0xb64338,Steel},iron{0x383437,Steel};
    auto valve=[&](float h,float offset=0.f){return pt(hydrantStation+offset,10.18f,h);};
    w.select(at(hydrantStation,10.18f),1);
    w.pole(valve(.068f),valve(.483f),.088f,barrel,10);
    for(float y:{.139f,.404f})w.pole(valve(y),valve(y+.037f),.115f,iron,10);
    w.pole(valve(.39f,-.17f),valve(.39f,.17f),.067f,barrel,8);
    w.oval(valve(.481f),.109f,.057f,.109f,iron,10,3);
    w.box(at(hydrantStation,10.18f),road.u,.53f,.167f,valve(.56f).y,.061f,iron);
    for(float side:{-.184f,.184f})
        w.box(at(hydrantStation+side,10.18f),road.u,.085f,.172f,valve(.556f).y,.069f,{0xe7b348,CarPaint});
    V stem=at(hydrantStation,10.94f);
    float base=w.ground(stem);
    w.pole({stem,base+.033f},{stem,base+2.63f},.038f,{0x817875,Steel},7);
    auto sign=[&](float d){return P{at(hydrantStation,d),base+2.36f};};
    w.pole(sign(10.92f),sign(10.839f),.305f,{0xb43d3b,Steel},22);
    // Flat faces, with the diagonal picked out on the road side.
    for(int i=0;i<22;++i){
        auto edge=[&](int n,float r){float a=n*2*pi/22;return P{road.u*(r*cosf(a)),r*sinf(a)};};
        P f=sign(10.839f),b=sign(10.92f);
        w.tri(b,b+edge(i,.305f),b+edge(i+1,.305f),{0x787878,Steel});
        w.tri(f,f+edge(i+1,.246f),f+edge(i,.246f),{0x384982,Steel});
        w.quad(f+edge(i,.246f),f+edge(i+1,.246f),f+edge(i+1,.305f),f+edge(i,.305f),
               {0xb43d3b,Steel});
    }
    w.pole(sign(10.822f)-P{road.u*.19f,.19f},sign(10.822f)+P{road.u*.19f,.19f},
           .025f,{0xbd3933,Steel},5);
}
}
