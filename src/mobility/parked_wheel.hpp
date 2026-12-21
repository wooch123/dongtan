#pragma once
#include "../world.hpp"

namespace village::mobility {
// x is the axle station. Both wheels inherit the bicycle's contact plane.
template<class Local>
void parkedWheel(World& w,Local at,float x,float r,Paint guard,Paint alloy){
    const Paint tyre{0x252733,Plain},dark{0x393a40,Metal};
    auto rim=[&](float a,float rad,float z){return at(x+sinf(a)*rad,z,r-cosf(a)*rad);};
    for(int i=0;i<24;++i){
        float a=2*pi*i/24,b=2*pi*(i+1)/24;
        w.quad(rim(a,r,-.018f),rim(a,r,.018f),rim(b,r,.018f),rim(b,r,-.018f),tyre);
        for(float side:{-.018f,.018f}){
            w.quad(rim(a,r,side),rim(b,r,side),rim(b,r-.037f,side),rim(a,r-.037f,side),tyre);
            w.quad(rim(a,r-.037f,side),rim(b,r-.037f,side),
                   rim(b,r-.051f,side),rim(a,r-.051f,side),alloy);
        }
        if(i>=7&&i<=(x==0?12:16))
            w.quad(rim(a,r+.033f,-.033f),rim(b,r+.033f,-.033f),
                   rim(b,r+.033f,.033f),rim(a,r+.033f,.033f),guard);
    }
    w.pole(at(x,-.058f,r),at(x,.058f,r),.033f,dark,8);
}
}
