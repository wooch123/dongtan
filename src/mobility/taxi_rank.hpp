#pragma once
#include "northshops.hpp"
#include "street_grade.hpp"
#include "autos.hpp"

namespace village::mobility::northshops {
// East side of Banseok-ro. Distances run north from the tangent of
// the shop corner. Positive inset is towards the shop windows.
struct TaxiRank {
    district::Axis line;
    static constexpr float spacing=5.72f,first=.12f,end=first+6*spacing;
    static constexpr float curbLine=-.37f,outer=-2.61f;
    explicit TaxiRank(const Lane& lane)
        :line{lane.turn(1.57079633f),(lane.base.u.left()-lane.base.u*.02013f).unit()}{}
    V at(float t,float inset=0)const{return line.at(t,-inset);}
    float along(V p)const{return dot(p-line.p,line.u);}
    float inset(V p)const{return dot(p-line.p,-line.u.left());}
    void grade(World& w)const{
        // The terrain grid rises sharply at the playable boundary.
        // Use a shallow crown on the road and drain the walk to the
        // same channel. Ease back onto the grid beyond both facades.
        float base=w.ground(at(4,.5f));
        auto smooth=[](float x){x=clamp(x,0.f,1.f);return x*x*(3-2*x);};
        gradeLand(w,at(23),86,[&](V p,float& h){
            float t=along(p),d=inset(p);
            float blend=smooth((t+5)/11)*smooth((87-t)/44)*
                        smooth((d+36)/20)*smooth((31-d)/21);
            if(blend<=0)return;
            float crown=clamp(-d,0.f,10.f)*.011f+max(d,0.f)*.012f;
            float target=base+.018f*(t-4)+crown;
            h+=(target-h)*blend;
        });
    }
    void walk(World& w,const Lane& lane)const{
        auto vertex=[&](float t,float d,float lift){
            V p=at(t,d);return P{p,w.ground(p)+lift};
        };
        // Trim the final course against the angled west facade.
        const auto& wall=w.find(116).pts;
        if(wall.size()<4)return;
        auto edge=[&](float t){
            V v=wall[2]-wall[1];
            float den=dot(v,line.u);
            if(fabsf(den)<1)return 5.f;
            return clamp(inset(wall[1]+v*((t-along(wall[1]))/den)),4.7f,6.f);
        };
        auto panel=[&](float t,float next,float left,float right,float h,Paint paint){
            float a=min(right,edge(t)),b=min(right,edge(next));
            if(a<=left||b<=left)return;
            w.quad(vertex(t,left,h),vertex(next,left,h),vertex(next,b,h),vertex(t,a,h),
                   paint,next-t,right-left,t,left);
        };
        float guide=inset(lane.base.at(12,11.8f));
        for(int j=0;j<118;++j){
            float t=j*.30f,next=t+.30f;
            w.select(at(t),1);
            bool soil=(t>=.6f&&t<9.6f)||(t>=14.4f&&t<20.4f)||(t>=21.6f&&t<25.2f);
            panel(t,next,-.40f,-.11f,.012f,{j%13?0x96928au:0x858178u,Granite});
            panel(t,next,.11f,.26f,.015f,{0x928f8c,Granite});
            if(soil){
                panel(t,next,.26f,1.22f,.016f,{j%9?0x675547u:0x6c5544u,Granite});
                panel(t,next,1.22f,1.32f,.019f,{0x938e84,Granite});
                // Dirt stays darker beside the edging. Scatter loose
                // stone chips only in the recessed tree beds.
                panel(t,next,.26f,.32f,.019f,{0x483d34,Granite});
                panel(t,next,1.17f,1.22f,.019f,{0x504637,Granite});
                w.select(at(t),2);
                for(int k=0;k<4;++k){
                    unsigned hash=(unsigned(j*4+k)+119u)*2654435761u;
                    float x=t+.016f+.001f*(hash&255),d=.34f+.003f*((hash>>12)&255);
                    float size=.014f+.003f*((hash>>9)&7);
                    w.tri(vertex(x,d,.023f),vertex(x+size,d+.006f,.022f),
                          vertex(x+.004f,d+size,.025f),{hash%3?0x968675u:0x504439u,Granite});
                }
                w.select(at(t),1);
            }else panel(t,next,.26f,1.32f,.015f,{0xb7b6b4,BrickGrey});
            for(int k=0;k<16;++k){
                float d=1.32f+.30f*k;
                unsigned color=(j+2*k)%12==1?0x82838au:(j+4*k)%13==2?0xd7d4c9u:
                               (j+3*k)%9==1?0xa4a19bu:0xbab7b3u;
                panel(t,next,d,d+.30f,.015f,{color,BrickGrey});
            }
            // Begin at the exact centre of the guide across the bend.
            panel(t,next,guide-.15f,guide+.15f,.033f,{0xe4b43c,Guide});
        }
        // Two cast frames and recessed slots in the open gutter.
        for(float t:{-.81f,20.89f}){
            w.select(at(t),1);
            panel(t-.429f,t+.429f,-.373f,-.115f,.023f,{0x413f39,Steel});
            panel(t-.393f,t+.393f,-.354f,-.134f,.026f,{0x242629,Steel});
            for(int j=-6;j<=6;++j){
                float x=t+j*.06f;
                panel(x-.012f,x+.012f,-.358f,-.13f,.031f,{0x60605c,Steel});
            }
        }
    }
    void queue(World& w)const{
        auto stripe=[&](float a,float d,float b,float e,float width){
            w.marking(at(a,d),at(b,e),width,district::ivory);
        };
        for(float d:{curbLine,outer})stripe(-2.64f,d,end,d,.11f);
        stripe(-2.64f,curbLine,-2.64f,outer,.11f);
        for(int i=0;i<=6;++i){
            float t=first+i*spacing;
            stripe(t,curbLine,t,outer,.105f);
        }
        // Long white Hangul strokes run in the direction of travel.
        for(float t:{-1.26f,10.18f,21.62f}){
            stripe(t-1.01f,-1.04f,t+1.01f,-1.04f,.12f);
            stripe(t-.96f,-1.95f,t+.89f,-1.56f,.14f);
            stripe(t-.96f,-1.32f,t+.24f,-1.69f,.14f);
            float x=t+2.69f;
            for(float r:{.1f,.53f,.96f})stripe(x+r,-1.99f,x+r,-1.61f,.113f);
            stripe(x+.09f,-1.99f,x+.96f,-1.99f,.115f);
            for(float d:{-1.42f,-1.06f})stripe(x+.04f,d,x+1.05f,d,.11f);
            stripe(x+.58f,-1.42f,x+.58f,-1.06f,.11f);
            stripe(x-.23f,-1.94f,x-.23f,-1.06f,.12f);
            stripe(x-.23f,-1.06f,x-.93f,-1.06f,.12f);
        }
        constexpr int model[]={0,2,0,0,1,0};
        constexpr float shift[]={-.04f,.13f,-.10f,.04f,.04f,-.13f};
        for(int j=0;j<6;++j){
            float t=first+(j+.5f)*spacing+shift[j];
            V p=at(t,-1.46f+(j%3-1)*.052f);
            auto car=cars[model[j]];
            bool clear=w.clear(p,1.13f);
            for(float sign:{-1.f,1.f})for(float side:{-1.f,1.f}){
                V q=p+line.u*(sign*car.length*.5f)+line.u.left()*(side*car.width*.5f);
                if(w.pixel(q).asphalt<128||!w.clear(q,.23f))clear=false;
            }
            constexpr uint32_t tint[]={0xffffff,0xfdfbf8,0xf9fbff,0xbabfc6,0xffffff,0xe1e2df};
            if(clear)parkTaxi(w,p,line.u,model[j],tint[j]);
        }
    }
};
}
