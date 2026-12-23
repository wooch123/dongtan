#pragma once
#include "../world.hpp"

namespace village::mobility::northshops {
// The source kerb runs south, with the channel on its right. Join each
// pair of blocks at a recessed joint that continues around both bevels.
inline void rankKerb(World& w,V p,V q,float yp,float yq,int index){
    V along=(q-p).unit(),road=-along.left();
    float length=(q-p).len();
    constexpr uint32_t tones[]={0xa9acac,0xa1a5a6,0xa3a7a9,0xabaead,0x9fa4a5};
    const Paint stone{tones[(index*7+index/4)%5],Granite};
    auto section=[&](float x,float inset){
        V a=p+along*x;
        float top=yp+(yq-yp)*(x/length);
        V side=road*(.099f-inset),rim=road*(.083f-inset*.5f);
        return std::array<P,8>{P{a-side,top-.21f},P{a-side,top-.016f},
            P{a-rim,top-inset},P{a+rim,top-inset},P{a+side,top-.016f},
            P{a+side,top-.072f+.006f*sinf(index+6*x)},P{a+side,top-.10f},
            P{a+side,top-.21f}};
    };
    w.select(p,1);
    auto last=section(0,0);
    auto span=[&](float x,float inset,bool joint){
        auto row=section(x,inset);
        for(int k=0;k<7;++k){
            Paint finish=joint?Paint{0x524f48,Granite}:k==5?Paint{0x8d8e89,Granite}:
                         k==6?Paint{0x66645e,Granite}:stone;
            w.quad(last[k],row[k],row[k+1],last[k+1],finish);
        }
        last=row;
    };
    // A steep notch is ignored by loose-item floor sampling. Keep the
    // shoulder shallow enough to support a parcel across the whole joint.
    span(.008f,.0023f,false);
    span(.016f,.0023f,true);
    span(.024f,0,false);
    span(length,0,false);
    w.roadMask(p+road*.26f,q+road*.26f,-.095f,2,.76f);

    // Narrow mineral streaks on the exposed face. Cut a few of the
    // expansion joints across the channel up to the edge of the paint.
    w.select(p,2);
    auto wall=[&](float x,float drop){
        return P{p+along*x+road*.1005f,yp+(yq-yp)*(x/length)-drop};
    };
    for(int i=0;i<5;++i){
        float x=.041f+i*.096f+.02f*sinf(index*2+i*3.f);
        float width=.005f+.004f*((index+2*i)%4);
        float h=.024f+.006f*((index*3+i)%8);
        w.quad(wall(x,h),wall(x+width,h+.002f),wall(x+width*.74f,h+.021f),
               wall(x+.002f,h+.014f),{(i+index)%3?0x838580u:0xbabbafu,Granite});
    }
    if(index%4!=2)return;
    auto seam=[&](float d,float x){
        V a=p+road*d+along*x;
        return P{a,w.ground(a)+.0144f};
    };
    P a=seam(.100f,.008f),b=seam(.100f,.016f);
    for(int i=1;i<=7;++i){
        float d=.100f+i*.030f,x=.012f+.007f*sinf(i*2.38f+index);
        P c=seam(d,x-.004f),e=seam(d,x+.006f);
        w.quad(a,b,e,c,{0x484640,Granite});
        a=c;b=e;
    }
}
}
