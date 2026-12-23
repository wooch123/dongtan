#pragma once
#include "../world.hpp"

namespace village::mobility {
// Station and height are in metres, relative to the car pivot. Keep the
// original body paint inside the door outlines and inside the filler flap.
template<class Surface,class Emit>
void cabPanels(Surface skin,Emit emit){
    constexpr Paint seam{0x454952,CarPaint},flap{0x4b4f58,CarPaint};
    for(float side:{1.f,-1.f}){
        auto face=[&](P a,P b,P c,P d,Paint paint){
            if(side>0)emit(a,b,c,d,paint);
            else emit(b,a,d,c,paint);
        };
        auto stroke=[&](V a,V b,float width,Paint shade){
            V delta=b-a,n=delta.unit().left()*(width*.5f);
            // The sheet metal curves in much faster below the glass.
            float spacing=max(a.z,b.z)>.94f?.009f:.026f;
            int count=max(1,int(ceilf(delta.len()/spacing)));
            P l=skin(side,a-n,.0034f),r=skin(side,a+n,.0034f);
            for(int i=1;i<=count;++i){
                V t=a+delta*(float(i)/count);
                P p=skin(side,t-n,.0034f),q=skin(side,t+n,.0034f);
                face(l,p,q,r,shade);
                l=p;r=q;
            }
        };
        // The rear door cuts forward before it reaches the wheel arch.
        constexpr V doors[]={{-1.134f,1.009f},{-1.126f,.802f},{-1.109f,.752f},
            {-.999f,.619f},{-.944f,.519f},{-.866f,.325f},{-.838f,.301f},
            {-.799f,.296f},{.903f,.296f},{.946f,.321f},{.988f,.787f},{.958f,.947f}};
        for(size_t i=1;i<std::size(doors);++i)stroke(doors[i-1],doors[i],.0045f,seam);
        stroke({-.149f,.296f},{-.141f,.659f},.005f,seam);
        stroke({-.141f,.659f},{-.144f,.992f},.005f,seam);
        if(side>0){
            constexpr V center{-1.582f,.807f};
            V last;
            // Only the left quarter carries the rounded filler flap.
            for(int i=0;i<=4;++i){
                float angle=(i%4)*pi*.5f;
                V corner=center+V{(i%4==0||i%4==3)?.073f:-.073f,(i%4<2)?.057f:-.057f};
                for(int j=0;j<=(i==4?0:4);++j){
                    float t=angle+j*pi/8;
                    V p=corner+V{cosf(t),sinf(t)}*.023f;
                    if(i||j)stroke(last,p,.005f,flap);
                    last=p;
                }
            }
        }
        stroke({-1.636f,.571f},{-1.830f,.586f},.0037f,seam);
        stroke({-1.830f,.586f},{-1.874f,.604f},.0037f,seam);
        stroke({-1.874f,.604f},{-2.014f,.762f},.0037f,seam);
        // Pulls taper into their mounting pads. A shallow shadow under
        // the grip follows the real panel instead of a flat dark box.
        for(float station:{-.955f,-.012f}){
            float h=station<-.5f?.865f:.861f;
            P previous[6];
            for(int j=0;j<=16;++j){
                float t=(j-8)/8.f;
                float arc=sqrtf(max(0.f,1-t*t));
                float s=station+t*.103f;
                float lift=.005f+.028f*arc;
                float width=.005f+.010f*arc;
                auto sample=[&](float y,float distance){return skin(side,{s,h+y},distance);};
                P row[]={sample(-width,.003f),sample(-width-.002f,lift*.68f),
                         sample(-width*.58f,lift),sample(width*.33f,lift+.001f),
                         sample(width,lift*.78f),sample(width,.003f)};
                constexpr Paint colors[]={{0x383d45,CarPaint},{0x757e88,Steel},{0xbcc5ce,Steel},
                                          {0xe2e5e5,Steel},{0x808994,Steel}};
                if(j)for(int k=0;k<5;++k)
                    face(previous[k],row[k],row[k+1],previous[k+1],colors[k]);
                std::copy(std::begin(row),std::end(row),std::begin(previous));
            }
            P a,b;
            for(int j=0;j<=16;++j){
                float t=(j-8)/8.f,s=station+.072f*t;
                float half=.004f+.039f*sqrtf(max(0.f,1-t*t));
                P c=skin(side,{s,h-half},.0026f),d=skin(side,{s,h+half},.0026f);
                if(j)face(a,c,d,b,{0x636970,CarPaint});
                a=c;b=d;
            }
        }
    }
}
}
