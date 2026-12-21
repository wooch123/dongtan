#pragma once
#include "../world.hpp"

namespace village::places::station {
// Small sprays are local to the bed. Do not advance the global tree RNG.
inline void sprayFan(World& w,P root,float height,float width,int count,int seed,bool red,V normal={}){
    for(int j=0;j<count;++j){
        float a=seed*.73f+j*2.4f;
        V u=dir(a);
        float reach=width*(.54f+.42f*sinf(j*1.59f+seed));
        float h=height*(.963f-.331f*reach/width+.092f*cosf(j*.91f+seed));
        // The little tree spreads primarily along the narrow earth strip.
        V sideDir=u.left();
        if(red){
            u=u-normal*(.59f*dot(u,normal));
            sideDir=sideDir-normal*(.59f*dot(sideDir,normal));
        }
        P foot=root+P(u*(reach*(red?.19f:.58f)),0);
        P tip=root+P(u*reach,h);
        P side(sideDir*(width*.468f),h*.124f*sinf(j*1.412f));
        unsigned tint=red?(j%3==0?0xff657du:j%3==1?0xdb4165u:0xf6877cu):
                          (j%3==0?0xb5c384u:j%3==1?0x91af6bu:0xbac87bu);
        w.quad(tip-side,tip+side,foot+side,foot-side,{tint,red?Sprig:Twig},1,1);
    }
}
}
