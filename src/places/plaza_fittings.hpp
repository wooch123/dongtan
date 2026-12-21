#pragma once
#include "rolling_bin.hpp"

namespace village::places {

// The reddish finish can be seen in summer and winter. Neither the
// maintenance labels nor the function of either line are inferred.
inline void iPlazaPipes(World& w,V corner,V along,float y){
    using namespace services;
    Wall s{w,corner,along,y};
    const Paint red(0x914c4b,Metal),dark(0x4a4037,Steel),join(0x573d36,Steel),
                zinc(0xb4afa0,Steel);
    w.select(corner,1);
    // A narrow dark return just behind the pipes covers the corner
    // of a generic display. Stop well short of the actual glass leaf.
    s.panel(.541f,.176f,-.18f,.812f,.059f,3.42f,{0x503731,Panels});
    pipe(w,{s.pt(.629f,.281f,-.146f),s.pt(.629f,.281f,3.061f),
            s.pt(.649f,.281f,3.155f),s.pt(.719f,.281f,3.222f),
            s.pt(.825f,.281f,3.241f),s.pt(3.34f,.281f,3.241f),
            s.pt(3.43f,.231f,3.241f),s.pt(3.46f,.071f,3.241f)},.063f,red,10);
    // At the lower end a second, pale branch bends back towards the corner.
    pipe(w,{s.pt(.629f,.281f,1.023f),s.pt(.502f,.281f,1.023f),
            s.pt(.212f,.281f,1.023f),s.pt(.126f,.281f,.984f),
            s.pt(.079f,.281f,.889f),s.pt(.079f,.281f,-.146f)},.061f,zinc,10);
    pipe(w,{s.pt(.343f,.263f,1.784f),s.pt(.343f,.263f,6.47f),
            s.pt(.343f,.216f,6.537f),s.pt(.343f,.049f,6.587f)},.048f,dark,8);
    pipe(w,{s.pt(.343f,.263f,1.842f),s.pt(.343f,.263f,1.74f),
            s.pt(.197f,.277f,1.604f),s.pt(.197f,.278f,1.339f),
            s.pt(.116f,.278f,1.264f),s.pt(.016f,.278f,1.247f),
            s.pt(.016f,.239f,1.207f)},.038f,zinc,8);
    w.select(corner,2);
    for(float h:{.67f,1.175f,1.29f,1.64f,1.97f,2.58f}){
        w.pole(s.pt(.629f,.281f,h),s.pt(.629f,.281f,h+.059f),.079f,join,10);
        s.panel(.629f,.218f,h+.014f,.116f,.072f,.034f,dark);
    }
    for(float h:{1.779f,2.33f,3.06f,4.51f,6.01f}){
        w.pole(s.pt(.343f,.263f,h),s.pt(.343f,.263f,h+.041f),.056f,join,8);
        s.panel(.343f,.129f,h,.072f,.202f,.039f,dark);
    }
    for(float x:{.918f,2.24f,3.251f}){
        w.pole(s.pt(x,.281f,3.241f),s.pt(x+.059f,.281f,3.241f),.071f,join,10);
        s.panel(x+.028f,.163f,3.188f,.058f,.151f,.096f,dark);
    }
    w.select(corner);
}

// Two adjacent bins are visible at the service corner in both seasons.
// Keep only the wall-side row. The other objects move between views.
struct PipeCorner {
    V base,north;
    V bin(int i)const{return base-north*(.739f+.638f*i)-north.left()*(i?.033f:.054f);}
};

inline void serviceCorner(World& w,const PipeCorner& site){
    using namespace services;
#if !__has_include("../mobility/plaza_bins.hpp")
    const BinFinish orange{{0x4f5764,Plain},{0x444855,Plain},{0x454149,Steel},
                           {0xaf6436,Plain},{0xc48154,Plain}};
    const BinFinish red{{0x312e35,Plain},{0x272528,Plain},{0x332f30,Steel},
                        {0xb52e38,Plain},{0xd4474c,Plain}};
    for(int i=0;i<2;++i){
        V p=site.bin(i),u=site.north;
        float y=w.ground(p);
        float trim=i?.127f:0;
        w.block(p-u*.056f,p+u*.056f,.258f);
        wheelBin({w,p,u,y},i?red:orange,trim);
        // Recessed handle on the end facing the street and the
        // bleached patches across the crown. No refuse or printing.
        Wall end{w,p,-u.left(),y-trim};
        w.select(p,2);
        end.panel(0,.289f,.924f,.257f,.043f,.047f,{0x343139,Plain});
        if(!i){
            w.quad(end.pt(-.133f,.116f,1.045f),end.pt(.047f,.085f,1.045f),
                   end.pt(.032f,-.024f,1.045f),end.pt(-.15f,.009f,1.045f),{0xc6b39c,Plain});
            end.panel(.119f,.259f,.784f,.137f,.029f,.054f,{0x747781,Plain});
        }
        for(int j=0;j<4;++j){
            float x=-.163f+j*.077f+i*.017f,z=.218f-j*.006f;
            float span=j==2?.018f:.037f;
            w.quad(end.pt(x,z,1.045f),end.pt(x+span,z+.005f,1.045f),
                   end.pt(x+span+.015f,z-.009f,1.045f),end.pt(x+.012f,z-.015f,1.045f),
                   {i?0xea695fu:0xd5986du,Plain});
        }
    }
#endif
    Wall s{w,site.base,site.north,w.ground(site.base)};
    // Sleeves follow the existing pair of pipes. Larger rings bracket
    // the short raised section, with a clear gap to the lower branch.
    constexpr Paint nut(0x624242,Steel),edge(0x744744,Plain),zinc(0xc7b79f,Plain);
    w.select(site.base,1);
    for(float h:{1.116f,1.385f})
        w.pole(s.pt(.629f,.281f,h),s.pt(.629f,.281f,h+.046f),.094f,nut,10);
    for(float h:{1.733f,2.073f})
        w.pole(s.pt(.343f,.263f,h),s.pt(.343f,.263f,h+.121f),.0515f,zinc,8);
    w.pole(s.pt(.629f,.281f,1.748f),s.pt(.629f,.281f,1.912f),.068f,zinc,10);
    w.select(site.base,2);
    for(float h:{1.139f,1.408f})for(int i=0;i<6;++i){
        float a=i*pi/3,x=.629f+.091f*cosf(a),z=.281f+.091f*sinf(a);
        w.pole(s.pt(x,z,h-.031f),s.pt(x,z,h+.034f),.010f,edge,5);
    }
    for(float h:{1.764f,1.86f,2.711f}){
        s.plate(.629f,.353f,h,.056f,.017f,edge);
        s.plate(.343f,.318f,h,.048f,.022f,{0x786657,Plain});
    }
    s.panel(.12f,.225f,1.461f,.094f,.04f,.22f,{0xaca091,Plain});
    s.plate(.12f,.25f,1.497f,.082f,.068f,{0xa1555a,Plain});
    w.select(site.base);
}

// Dust and discoloured lower joints stay on the masonry and the
// existing corner guards, without widening either return into the cut.
inline void pierWear(const services::Wall& s,float half,bool rose){
    auto& w=s.w;
    const float side=rose?1.f:-1.f,x=side*(half+.104f);
    float span=rose?.678f:.604f;
    w.select(s.base,1);
    s.plate(side*(half+(span+.07f)*.5f),.016f,.032f,span-.10f,.071f,
            {rose?0x795349u:0x685e4fu,Plain});
    w.select(s.base,2);
    for(int j=0;j<8;++j){
        float u=side*(half+.206f+(span-.229f)*j/8);
        float h=.016f*(1+(j*3+2)%5);
        s.plate(u,.024f,.091f,.037f,h,{rose?0x885d55u:0x726857u,Granite});
    }
    constexpr float scuffs[][3]={{.027f,.073f,.021f},{.015f,.115f,.009f},
            {-.011f,.16f,.019f},{-.017f,.184f,.012f},{.014f,.451f,.014f},{.063f,.598f,.018f}};
    for(auto [dx,h,r]:scuffs){
        float a=x+side*dx;
        s.plate(a,.085f,h,r*1.84f,r,{rose?0xa9814au:0xb1945bu,Plain});
    }
    if(rose){
        float a=half+.44f;
        w.quad(s.pt(a,.019f,1.886f),s.pt(a+.113f,.019f,1.859f),
               s.pt(a+.128f,.019f,1.891f),s.pt(a+.008f,.019f,1.941f),{0xb89e8c,Plain});
    }
    w.select(s.base);
}

// The yellow strip and low base recur in both views. Keep the base
// shallow against the jamb. Neither anchors nor lettering are resolved.
inline void plazaMarker(const services::Wall& s,float half){
    auto& w=s.w;
    const float x=half+.777f;
    const float foot=w.ground(s.at(x,.031f))-s.level;
    constexpr Paint frame(0x323039,Metal),cap(0x9b978e,Steel);
    const V front=s.at(x,.052f);
    w.block(front-s.along*.115f,front+s.along*.115f);
    w.select(s.base,1);
    s.panel(x,.025f,foot-.012f,.230f,.054f,.093f,frame);
    s.panel(x,.026f,foot+.081f,.217f,.050f,.036f,cap);
    for(float side:{-1.f,1.f})
        s.panel(x+side*.069f,.026f,foot+.117f,.017f,.024f,.192f,cap);
    s.panel(x,.022f,foot+.309f,.208f,.036f,1.373f,frame);
    s.plate(x,.045f,foot+.588f,.191f,1.083f,{0xe5ac41,Panels});
    w.select(s.base,2);
    services::disc(s,x,.049f,foot+1.565f,.047f,frame,10);
    s.plate(x,.046f,foot+.567f,.19f,.008f,{0x897253,Steel});
    s.plate(x+.011f,.047f,foot+1.655f,.13f,.009f,{0xe9c77e,Panels});
    for(float side:{-1.f,1.f}){
        s.plate(x+side*.091f,.048f,foot+.65f,.005f,.21f,{0xc29551,Panels});
        s.plate(x+side*.075f,.052f,foot+.092f,.033f,.009f,{0x716b62,Steel});
    }
}

inline void plazaJambHardware(World& w,V face,V u,float y,float half,bool rose){
    using namespace services;
    Wall s{w,face,u,y};
    const Paint steel(0x7a7b79,Steel),pale(0xc4c0b3,Steel),dark(0x2d3033,Metal);
    w.select(face,2);
    if(rose){
        // Capped silver outlet on the pink jamb. Keep the return
        // beyond the black and yellow corner guard.
        float x=half+.525f;
        for(float side:{-1.f,1.f}){
            float a=x+side*.066f;
            w.pole(s.pt(a,-.006f,.586f),s.pt(a,.079f,.586f),.068f,{0x772f2a,Steel},10);
            w.pole(s.pt(a,.074f,.586f),s.pt(a,.142f,.586f),.047f,pale,10);
            disc(s,a,.143f,.586f,.047f,steel,10);
        }
        s.panel(x,.013f,1.362f,.272f,.028f,.15f,{0xcac2b1,Metal});
    }else{
        float x=-half-.351f;
        // Conduit is on the pier. Poles and parking controls belong to A.
        s.panel(x,.048f,2.641f,.216f,.091f,.129f,{0x818883,Steel});
        s.panel(x,.096f,2.664f,.146f,.017f,.084f,{0x5d6361,Glass});
        pipe(w,{s.pt(x-.072f,.042f,2.655f),s.pt(x-.172f,.048f,2.598f),
                s.pt(x-.172f,.048f,1.09f),s.pt(x-.14f,.052f,.865f),
                s.pt(x-.19f,.081f,.648f),s.pt(x-.16f,.131f,.559f),
                s.pt(x-.086f,.163f,.425f),s.pt(x-.083f,.154f,.306f),
                s.pt(x-.121f,.084f,.229f),s.pt(x-.127f,.005f,.192f)},.017f,pale,6);
        s.panel(x-.075f,.043f,2.394f,.115f,.074f,.125f,steel);
        w.pole(s.pt(x-.075f,.093f,2.46f),s.pt(x-.075f,.179f,2.449f),.047f,pale,8);
        disc(s,x-.075f,.185f,2.449f,.037f,dark,8);
    }
    w.select(face);
}

// Shop equipment is bounded by the existing white display cabinet.
// No boards, temporary covers, contents or names are added.
inline void fishCabinet(World& w,V cabinet,V u,float y){
    using namespace services;
    Wall s{w,cabinet,u,y};
    Paint frame(0xb2b2ad,Steel),slot(0x4c5255,Grate);
    w.select(cabinet,1);
    s.plate(.366f,.209f,.079f,.571f,.472f,slot);
    s.plate(-.318f,.209f,.079f,.644f,.472f,{0xc3c1bb,Panels});
    s.plate(.015f,.212f,.014f,.017f,.573f,frame);
    w.box(cabinet,u,1.432f,.416f,y+1.057f,.053f,{0xe6e2dd,Steel});
    // Retain the existing grille on the blue-awning display. Its pale
    // surround and folded blades stay inside the old front envelope.
    constexpr Paint lip(0xcac7b8,Steel);
    for(float side:{-1.f,1.f}){
        s.plate(.366f+side*.285f,.221f,.072f,.016f,.486f,lip);
        s.plate(.366f,.221f,.307f+side*.235f,.554f,.016f,lip);
    }
    for(int j=0;j<9;j++){
        const float h=.096f+.052f*j;
        w.quad(s.pt(.089f,.221f,h),s.pt(.643f,.221f,h),
               s.pt(.643f,.209f,h+.025f),s.pt(.089f,.209f,h+.025f),frame);
    }
    w.select(cabinet,2);
    s.panel(-.318f,.227f,.441f,.157f,.017f,.025f,frame);
    w.select(cabinet,1);
    for(float x:{-.68f,0.f,.68f})s.panel(x,.201f,.666f,.024f,.025f,.344f,frame);
}
}
