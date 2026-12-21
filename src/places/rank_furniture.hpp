#pragma once
#if __has_include("../mobility/taxi_rank.hpp")
#include "../mobility/taxi_rank.hpp"
#include "plaza_corner.hpp"
#include "station_west.hpp"

namespace village::places::iplaza {
using mobility::northshops::TaxiRank;

// Follow the planted gaps in the rebuilt taxi queue. No second road
// mask, kerb, ground cover or random calls from the furniture pass.
inline constexpr float rankTrees[]={1.09f,8.45f,16.37f,24.68f};
inline constexpr float rankLamps[]={2.36f,22.135f};
struct Border { float a,b; int count; };
inline constexpr Border borders[]={{1.61f,9.18f,21},{14.84f,19.96f,15},{22.89f,23.06f,2}};

inline void beds(World& w,const TaxiRank& r){
    for(auto [a,b,n]:borders){
        w.block(r.at(a,.731f),r.at(b,.731f),.337f);
        for(int j=0;j<n;++j){
            float t=a+(b-a)*j/(n-1);
            V p=r.at(t,.731f+.021f*sinf(2.3f*j));
            w.select(p,1);
            float h=.835f+.036f*sinf(t*3.16f);
            if(n==2)h-=.24f;
            station::sprayFan(w,{p,w.ground(p)-.023f},h,.362f,18,j+11,false);
        }
    }
    int i=0;
    for(float t:rankTrees){
        V p=r.at(t,.735f);
        float h=w.ground(p);
        V a=dir(1.42f*i);
        Pose m;
        m.x={a*(i?6.41f:5.79f),0};m.y={0,7.04f+.22f*(i%3),0};m.z={a.left()*6.08f,0};
        m.p={p,h-.025f};m.shade=.965f+.017f*i;m.tint=1.05f-.04f*(i%3);
        w.grove.push_back({m,0});
        w.block(p,p,.166f);
        w.select(p,2);
        // Faded ties, close to the trunk, no guy wires across the walk.
        if(i==0||i==3)for(float z:{.938f,1.002f})
            w.pole({p,h+z},{p,h+z+.027f},.168f,{0xb1ac94,Cloth},9);
        ++i;
    }
    const V u=r.line.u;
    for(float t:rankLamps){
        V p=r.at(t,.744f);
        float h=w.ground(p);
        w.block(p,p,.157f);
        w.select(p,1);
        w.pole({p,h-.02f},{p,h+6.04f},.101f,iron,9,.71f);
        w.pole({p,h-.012f},{p,h+.247f},.149f,iron,8,.95f);
        V arm=p+u.left()*1.177f;
        w.pole({p,h+5.767f},{arm,h+6.032f},.051f,iron,6);
        w.box(arm,u.left(),.763f,.346f,h+5.991f,.106f,iron);
        w.box(arm,u.left(),.571f,.294f,h+5.973f,.022f,{0xe2dece,Panels});
        w.select(p,2);
        for(float z:{.219f,1.216f,1.809f})
            w.pole({p,h+z},{p,h+z+.029f},.109f,silver,8);
    }
}

// South end of the waiting shelter. The dipped rail stays in the
// tree strip and stops short of the paved access to the fifth taxi.
inline void endRail(World& w,const TaxiRank& r){
    constexpr float a=23.418f,b=25.105f,d=.361f;
    w.block(r.at(a,d),r.at(b,d),.045f);
    w.select(r.at(a,d),1);
    auto h=[&](float t,float y){
        V p=r.at(t,d);
        return P(p,w.ground(p)+y);
    };
    for(float t:{a,b})w.pole(h(t,0),h(t,1.017f),.041f,iron,6);
    for(float z:{.126f,.791f})w.pole(h(a,z),h(b,z),.025f,iron,6);
    P last=h(a,1.f);
    for(int j=1;j<=12;++j){
        float t=a+(b-a)*j/12;
        float peak=max(0.f,1.f-fabsf(t-(a+b)*.5f)*2.22f);
        P next=h(t,1.f+.192f*peak*peak*(3-2*peak));
        w.pole(last,next,.023f,iron,6);
        last=next;
    }
    for(int j=1;j<9;++j){
        float t=a+(b-a)*j/9;
        w.pole(h(t,.126f),h(t,.792f),.013f,iron,5);
    }
    Wall face{w,r.at((a+b)*.5f,d),-r.line.u,w.ground(r.at((a+b)*.5f,d))};
    services::disc(face,0,.028f,.975f,.166f,iron,14);
    services::disc(face,0,.035f,.975f,.151f,{0x8c9698,Metal},18);
    services::disc(face,0,.043f,.975f,.134f,{0xd4d9d6,Panels},18);
    w.select(face.base,2);
    for(float x:{-.116f,.116f})
        services::disc(face,x,.049f,.975f,.009f,iron,6);
}

inline void waiting(World& w,const TaxiRank& r){
    constexpr Paint black(0x34383a,Steel),lip(0xb28668,Metal),tint(0x6c9c9c,CarPaint);
    V u=r.line.u;
    const float datum=w.ground(r.at(30,1.04f));
    auto box=[&](float t,float d,float y,float len,float depth,float height,Paint ink){
        w.box(r.at(t,d),u,len,depth,datum+y,height,ink);
    };
    w.select(r.at(30),0);
    box(30,.753f,2.608f,7.87f,1.407f,.139f,black);
    box(30,.753f,2.747f,7.914f,1.432f,.066f,lip);
    for(float t:{26.33f,27.986f,29.383f,31.36f,33.67f}){
        V p=r.at(t,1.075f);
        float y=w.ground(p);
        w.box(p,u,.156f,.166f,y-.012f,datum+2.625f-y,black);
        w.block(p,p,.112f);
    }
    w.select(r.at(30),1);
    box(30,1.075f,2.247f,7.37f,.143f,.191f,black);
    // Recessed longitudinal rails under the existing roof ribs.
    for(float d:{.175f,.933f}){
        box(30,d,2.483f,7.46f,.052f,.061f,{0x485354,Steel});
        box(30,d-.027f,2.486f,7.46f,.014f,.012f,{0x819392,Metal});
    }
    // The window shader is opaque. Carry the glass edges and reflective
    // plinth but leave eye level open. Keep the middle boarding gap.
    for(auto [a,b]:{std::pair{26.33f,27.986f},std::pair{29.383f,31.36f}}){
        w.block(r.at(a,1.075f),r.at(b,1.075f),.054f);
        float c=(a+b)*.5f,len=b-a-.146f;
        box(c,1.075f,.146f,len,.074f,.173f,black);
        box(c,1.075f,.319f,len,.025f,.311f,tint);
        box(c,1.075f,.63f,len,.036f,.021f,silver);
        box(c,1.075f,2.123f,len,.027f,.124f,tint);
        // The narrow return on each post catches the sky. Keep the
        // central opening and both glazed sight lines free of solid panes.
        for(float t:{a+.089f,b-.089f}){
            box(t,1.071f,.651f,.018f,.025f,1.472f,{0x679b98,CarPaint});
            box(t,1.055f,.651f,.009f,.007f,1.472f,{0xacc9c1,Metal});
        }
        box(c,1.055f,2.094f,len-.034f,.012f,.023f,{0x8fb6ab,CarPaint});
        box(c,1.054f,.667f,len-.034f,.014f,.019f,{0x619a93,CarPaint});
        w.select(r.at(c),2);
        for(float z:{.709f,.746f,2.041f})box(c,1.075f,z,len,.018f,.011f,tint);
        for(int k=1;k<6;++k)box(a+(b-a)*k/6,1.048f,2.151f,.032f,.032f,.059f,silver);
        w.select(r.at(30),1);
    }
    // Bench is on the road side of the screen. Two ends and the middle
    // opening provide access without stepping through a panel.
    for(float t:{29.69f,31.06f}){
        V p=r.at(t,.726f);
        float y=w.ground(p);
        w.box(p,u,.087f,.389f,y,datum+.451f-y,black);
    }
    constexpr uint32_t grain[]={0xac8150,0xbd985c,0xb79055,0xb18c54};
    for(int j=0;j<4;++j)
        box(30.376f,.546f+.112f*j,.437f,1.759f,.099f,.073f,{grain[j],Plank});
    box(30.376f,.711f,.392f,1.613f,.312f,.045f,iron);
    w.block(r.at(29.681f,.72f),r.at(31.071f,.72f),.225f);
    // Road-facing colour blocks only. The southern notice sits below
    // standing eye height. The second one fits on the bench-end post.
    box(26.692f,1.061f,.853f,.446f,.016f,.222f,{0xe0e1da,Panels});
    box(26.692f,1.045f,.872f,.408f,.012f,.131f,{0x284951,Panels});
    box(26.692f,1.038f,.983f,.398f,.008f,.009f,{0x80a29e,Metal});
    box(31.36f,.981f,1.327f,.191f,.028f,.247f,{0xe4ded0,Panels});
    box(31.36f,.962f,1.37f,.157f,.01f,.051f,{0x995852,Panels});
    box(33.67f,1.075f,1.276f,.405f,.227f,.658f,{0xe3e0d1,Panels});
    box(33.67f,1.075f,1.281f,.414f,.24f,.139f,{0xb65c37,Steel});
    w.select(r.at(30),2);
    for(float t:{29.69f,31.06f})for(int j=0;j<4;++j)
        box(t,.546f+.112f*j,.51f,.015f,.015f,.005f,{0x665342,Metal});
    for(float t:{26.33f,27.986f,29.383f,31.36f,33.67f}){
        V p=r.at(t,1.075f);
        w.box(p,u,.188f,.205f,w.ground(p),.102f,black);
        box(t,.605f,2.544f,.107f,1.022f,.064f,black);
    }
}

inline void rankFurniture(World& w){
    if(!w.localBuildings||!matches(w,w.find(116)))return;
    const mobility::northshops::Lane lane(w);
    const TaxiRank r(lane);
    beds(w,r);
    endRail(w,r);
    waiting(w,r);
}
}
#endif
