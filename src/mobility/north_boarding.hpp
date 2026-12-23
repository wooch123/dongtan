#pragma once
#include "district.hpp"

namespace village::mobility::northshops {
// The bus apron is beyond the walk limit. Fit the visible paving to the
// existing kerb without regrading the road or lifting the shelter posts.
inline void northBoarding(World& w,const district::Axis& road){
    auto at=[&](float t,float d){return road.at(t,-d);};
    if(at(12.9f,14.6f).len()<radius+2)return;
    // The building setback and the entrance beside the display window
    // share a paved surface. Join the three existing path strips without
    // extending the street mask into the pedestrian entrance.
    w.roadMask(at(5.1f,15.62f),at(33.3f,15.62f),2.03f,3,.36f);
    w.roadMask(at(14.79f,17.64f),at(14.79f,26.34f),4.07f,3,.38f);
    auto point=[&](float t,float d,float lift){
        V p=at(t,d);
        float fade=clamp(min(t-12.9f,26.7f-t)/1.8f,0.f,1.f);
        float height=.120f-.026f*(min(d,13.7f)-9.8f);
        float tail=clamp((14.6f-d)/.9f,0.f,1.f);
        return P{p,w.ground(p)+fade*tail*height+lift};
    };
    auto strip=[&](float t,float len,float a,float b,float h,Paint m){
        w.select(at(t,a),1);
        w.quad(point(t,a,h),point(t+len,a,h),point(t+len,b,h),point(t,b,h),
               m,len,b-a,t,a-9.8f);
    };
    // One row in from either tree bed. Carry the slope in small panels
    // so joints and repair stones follow the longitudinal rise.
    for(int i=0;i<46;++i){
        float t=12.9f+.30f*i;
        for(int j=0;j<8;++j){
            float a=9.794f+.60f*j,b=a+.60f;
            strip(t,.30f,a,b,.001f,{(i+j*3)%13?0x8e8e8bu:0x858481u,BrickGrey});
        }
        if(i>5&&i<39){
            int k=(i*17+3)%11;
            if(k<3){
                float d=10.45f+.29f*k;
                strip(t+.036f,.211f,d,d+.148f,.006f,{0xb4afa5,BrickGrey});
            }
        }
    }
    // The guide passes behind the shelter. At the north end it turns
    // through the opening in front of the bench and ends at the kerb.
    for(int i=0;i<96;++i){
        float t=4.5f+.30f*i;
        if(i<59||i>61)strip(t,.30f,13.40f,13.70f,.014f,{0xc19e4f,Guide});
        else strip(t,.30f,13.1f,13.70f,.014f,{0xcaa652,Tactile});
    }
    for(int i=0;i<10;++i){
        float d=13.10f-.3f*i;
        w.select(at(22.5f,d),1);
        w.quad(point(22.5f,d,.014f),point(22.5f,d-.30f,.014f),
               point(22.8f,d-.30f,.014f),point(22.8f,d,.014f),
               {0xcfaa55,Guide},.30f,.30f);
    }
    strip(22.20f,.90f,9.80f,10.10f,.014f,{0xcca758,Tactile});
    // Drain inset into the gutter and the single intermediate paint
    // stroke across the two elongated bus legends.
    auto patch=[&](float t,float end,float a,float b,float h,Paint m){
        auto p=[&](float z,float d){V q=at(z,d);return P{q,w.ground(q)+h};};
        w.select(at(t,a),1);
        w.quad(p(t,a),p(end,a),p(end,b),p(t,b),m,end-t,b-a);
    };
    patch(20.25f,20.94f,9.255f,9.588f,.019f,{0x615e57,Steel});
    for(int i=0;i<10;++i){
        float t=20.284f+.064f*i;
        patch(t,t+.037f,9.28f,9.561f,.025f,{0x302f2b,Steel});
    }
    patch(18.18f,18.279f,6.66f,9.10f,.023f,{0xd1ccba,RoadPaint});
}
}
