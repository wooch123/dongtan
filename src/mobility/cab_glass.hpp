#pragma once
#include "../world.hpp"

namespace village::mobility {
// Coordinates are stations along the saloon and heights above its datum.
// A continuous sweep around the quarter light avoids gaps at the tight turn.
template<class Side,class Rear,class Emit>
void cabGlass(Side skin,Rear rear,Emit emit){
    constexpr V surround[]={{.575f,.961f},{.466f,.969f},{.301f,.978f},{.092f,.986f},{-.14f,.993f},
        {-.52f,1.002f},{-.94f,1.009f},{-1.226f,1.014f},{-1.25f,1.019f},
        {-1.265f,1.033f},{-1.307f,1.127f},{-1.31f,1.147f},{-1.303f,1.16f},
        {-1.27f,1.184f},{-1.166f,1.241f},{-1.047f,1.288f},{-.906f,1.325f},
        {-.756f,1.351f},{-.585f,1.369f},{-.404f,1.377f},{-.235f,1.38f},
        {-.052f,1.376f},{.092f,1.366f},{.181f,1.351f},{.27f,1.324f},
        {.35f,1.293f},{.459f,1.24f},{.585f,1.16f},{.64f,1.119f}};
    constexpr Paint gasket{0x1d252d,CarPaint},lip{0xd1d7dc,Steel},edge{0x89969e,Steel};
    for(float side:{1.f,-1.f}){
        auto face=[&](P a,P b,P c,P d,Paint paint){
            if(side>0)emit(a,b,c,d,paint);
            else emit(b,a,d,c,paint);
        };
        P old[4];
        for(size_t i=1;i<std::size(surround);++i){
            V a=surround[i-1],b=surround[i],dir=(b-a).unit();
            V before=i>1?(a-surround[i-2]).unit():dir;
            V after=i+1<std::size(surround)?(surround[i+1]-b).unit():dir;
            V n0=(dir+before).unit().left(),n1=(dir+after).unit().left();
            int count=int(ceilf((b-a).len()/.018f));
            for(int j=i==1?0:1;j<=count;++j){
                float t=float(j)/count;
                V p=a+(b-a)*t,n=(n0*(1-t)+n1*t).unit();
                float w=.006f+.004f*clamp((p.z-1.04f)*10,0.f,1.f);
                P row[]={skin(side,p-n*(w+.008f),.0035f),skin(side,p-n*w,.006f),
                         skin(side,p+n*(w*.59f),.007f),skin(side,p+n*w,.0038f)};
                if(j){
                    face(old[0],row[0],row[1],old[1],gasket);
                    face(old[1],row[1],row[2],old[2],lip);
                    face(old[2],row[2],row[3],old[3],edge);
                }
                std::copy(std::begin(row),std::end(row),std::begin(old));
            }
        }
        // Split B-pillar and the tapered divider ahead of the fixed glass.
        auto pillar=[&](V base,V top,float foot,float cap,Paint color){
            P a,b;
            for(int j=0;j<=24;++j){
                float t=j/24.f;
                V p=base+(top-base)*t,d={foot+(cap-foot)*t,0};
                P c=skin(side,p+d,.0036f),e=skin(side,p-d,.0036f);
                if(j)face(a,c,e,b,color);
                a=c;b=e;
            }
        };
        pillar({-.186f,1.001f},{-.23f,1.365f},.039f,.03f,{0x202832,CarPaint});
        pillar({-.108f,1.001f},{-.16f,1.365f},.034f,.036f,{0x171e28,CarPaint});
        pillar({-1.096f,1.02f},{-.98f,1.291f},.041f,.014f,{0x242c35,CarPaint});
    }
    // Follow the curved rear screen. The bus bars end below the roof aerial.
    constexpr Paint filament{0x977869,CarPaint},bus{0x544844,CarPaint};
    auto glass=[&](float x,float t,float offset){
        return rear({x,1.139f+.184f*t-.045f*x*x},offset);
    };
    for(int j=0;j<=12;++j){
        float t=j/12.f,width=.532f-.047f*t;
        P a,b;
        for(int k=0;k<=36;++k){
            float x=width*(k/18.f-1);
            P c=glass(x,t-.0018f,.006f),d=glass(x,t+.0018f,.006f);
            if(k)emit(a,c,d,b,filament);
            a=c;b=d;
        }
    }
    for(float side:{-1.f,1.f}){
        P a,b;
        for(int k=0;k<=32;++k){
            float t=k/32.f,x=(.532f-.047f*t)*side;
            P c=glass(x+.003f,t,.008f),d=glass(x-.003f,t,.008f);
            if(k)emit(a,c,d,b,bus);
            a=c;b=d;
        }
    }
}
}
