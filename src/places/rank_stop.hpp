#pragma once
#if __has_include("../mobility/taxi_rank.hpp")
#include "../mobility/taxi_rank.hpp"

namespace village::places::iplaza {
// Only the visible lower shaft beside the rack. The top is out of frame.
inline void rackPost(World& w,const mobility::northshops::TaxiRank& r){
    V p=r.at(58.34f,-19.80f),n=r.line.u;
    if(p.len()<=radius+.25f)return;
    float y=w.ground(p);
    constexpr Paint boot(0x443738,Steel),shaft(0x888787,Steel),rim(0xaba9a1,Metal);
    w.select(p,1);
    auto ring=[&](float a,float b,float rad,Paint tint,float taper=1.f){
        w.pole({p,y+a},{p,y+b},rad,tint,10,taper);
    };
    ring(-.016f,.077f,.165f,boot);
    ring(.077f,.18f,.142f,boot,.79f);
    ring(.18f,1.747f,.112f,boot,.92f);
    ring(1.747f,1.796f,.111f,rim);
    ring(1.796f,6.58f,.093f,shaft,.67f);
    for(float h:{1.99f,2.43f}){
        ring(h,h+.032f,.10f,rim);
        w.pole({p-n*.207f,y+h+.015f},{p+n*.207f,y+h+.015f},.014f,rim,6);
    }
}

// The shelter runs along R1407, not the slightly different taxi kerb.
// Roof level is common; the slope is taken up by individual supports.
inline void northStop(World& w){
    auto& line=w.find(1407).pts;
    if(line.size()<3)return;
    auto road=mobility::district::line(line[1],line[2]);
    V c=road.at(19.65f,-12.125f),n=road.u;
    if(c.len()<=radius+4.f)return;
    auto at=[&](float z,float d){return road.at(z,-d);};
    float roof=w.ground(c)+2.65f;
    constexpr Paint ink(0x20282b,Steel),cap(0x374043,Steel),glint(0x87a6a7,Metal);
    constexpr Paint frame(0x252e30,Metal),tint(0x20434a,CarPaint);
    auto box=[&](float z,float d,float level,float width,float depth,float h,Paint color){
        w.box(at(z,d),n,width,depth,level,h,color);
    };
    w.select(c,1);
    box(19.65f,12.125f,roof,7.64f,1.45f,.163f,ink);
    box(19.65f,12.125f,roof+.163f,7.68f,1.48f,.048f,cap);
    box(19.65f,11.392f,roof+.133f,7.53f,.022f,.019f,glint);
    auto post=[&](float z,float d,float width){
        V q=at(z,d);
        float base=w.ground(q)-.025f;
        box(z,d,base,width,.129f,roof-base,ink);
        box(z,d,base,width+.028f,.166f,.128f,cap);
    };
    for(float z:{16.05f,17.99f,19.92f,21.73f,23.25f})post(z,12.724f,.152f);
    // Opaque rendering: dark glass at the edges and a clear central
    // sightline, including the tactile approach at the north end.
    for(float z:{16.05f,23.25f}){
        post(z,11.53f,.067f);
        float sill=w.ground(at(z,12.127f))+.213f;
        constexpr Paint edge(0x427175,CarPaint);
        box(z,12.127f,sill,.061f,1.078f,.052f,ink);
        box(z,12.127f,sill+.052f,.032f,1.078f,.376f,tint);
        box(z,12.127f,roof-.34f,.032f,1.078f,.34f,tint);
        float clear=roof-.34f-(sill+.428f);
        box(z,11.663f,sill+.428f,.032f,.15f,clear,tint);
        box(z,12.55f,sill+.428f,.032f,.232f,clear,tint);
        box(z,11.618f,sill+.061f,.036f,.031f,roof-sill-.07f,edge);
        box(z,12.479f,sill+.061f,.036f,.026f,roof-sill-.07f,edge);
        box(z,12.127f,sill+.428f,.038f,1.078f,.016f,edge);
        box(z,12.127f,roof-.189f,.059f,1.081f,.066f,frame);
    }
    // Black fascia and red end inlays. No route names or text.
    box(19.65f,11.434f,roof-.185f,7.45f,.066f,.185f,{0x151b22,Steel});
    for(float z:{17.03f,22.27f})
        box(z,11.394f,roof-.118f,1.80f,.018f,.029f,{0xb13929,Metal});

    // A two-sided display hangs from the southern return. Its coloured
    // strokes represent light groups, with no glyphs or additional lights.
    constexpr Paint housing(0x211f28,Steel),screen(0x0c1b21,CarPaint);
    for(float d:{11.77f,12.45f})
        box(16.274f,d,roof-.104f,.074f,.063f,.104f,frame);
    box(16.274f,12.11f,roof-.532f,.174f,1.032f,.428f,housing);
    for(float side:{-1.f,1.f}){
        box(16.274f+side*.09f,12.11f,roof-.493f,.012f,.95f,.352f,screen);
        for(int i=0;i<3;++i){
            float level=roof-.43f+.092f*i;
            float z=16.274f+side*.10f;
            box(z,11.805f,level,.011f,.218f+.036f*i,.027f,{0xaac9bc,Plain});
            box(z,12.131f,level,.011f,.178f,.027f,{i==1?0xdd9254u:0x56bf90u,Plain});
            box(z,12.405f,level,.011f,.211f-.028f*i,.027f,{0x83baba,Plain});
        }
    }
    box(19.65f,12.73f,roof-.245f,7.21f,.114f,.171f,frame);
    box(17.02f,12.692f,roof-1.95f,1.78f,.091f,1.705f,frame);
    box(17.02f,12.641f,roof-1.768f,1.58f,.024f,1.428f,{0xc7cebc,Metal});
    box(17.02f,12.624f,roof-.536f,1.57f,.019f,.119f,{0x76949a,Metal});
    box(17.43f,12.624f,roof-1.68f,.57f,.019f,.96f,{0xabc4c5,Metal});
    // Short seat sections follow the grade without a floating outer leg.
    for(float z:{18.955f,20.825f}){
        float seat=w.ground(at(z,12.29f))+.437f;
        for(float side:{-.616f,.616f}){
            V foot=at(z+side,12.314f);
            float base=w.ground(foot)-.027f;
            w.box(foot,n,.087f,.283f,base,seat-base,frame);
            box(z+side,12.481f,seat-.043f,.065f,.365f,.043f,frame);
            box(z+side,12.65f,seat,.05f,.036f,.26f,frame);
        }
        for(int i=0;i<3;++i)
            box(z,12.146f+.147f*i,seat,1.69f,.137f,.053f,{0x866349,Wood});
        box(z,12.637f,seat+.25f,1.69f,.064f,.154f,{0x795843,Wood});
    }
}

// Only the booth next to the northern planter. No letters or tenant ID.
inline void northBooth(World& w,const mobility::northshops::TaxiRank& r){
    V c=r.at(44.83f,5.51f),n=r.line.u,east=-n.left();
    if(c.len()<=radius+1.70f)return;
    float y=w.ground(c);
    auto box=[&](float a,float d,float h,float width,float depth,float height,Paint m){
        w.box(c+n*a+east*d,n,width,depth,y+h,height,m);
    };
    constexpr Paint frame(0x9e998d,Metal),panel(0x746e62,Steel),lip(0xe0d4ac,Metal);
    constexpr Paint pane(0x353638,Glass);
    w.select(c,1);
    box(0,0,-.09f,2.032f,2.197f,.238f,{0x5b5953,Steel});
    box(0,0,.148f,2.024f,2.184f,1.955f,panel);
    box(0,0,2.103f,2.181f,2.341f,.219f,lip);
    box(0,0,2.322f,2.244f,2.465f,.049f,{0xbdb9a9,Metal});
    for(float a:{-.99f,.99f})for(float d:{-1.077f,1.077f})
        box(a,d,.112f,.076f,.067f,1.991f,frame);
    // The south return faces the gap between the two stalls. Its four
    // brown panels are distinct from the west-facing service window.
    constexpr Paint sash(0xc6bcab,Metal),upper(0x4f3d37,CarPaint),lower(0x766258,Steel);
    for(int i=0;i<4;++i){
        float d=(i-1.5f)*.50f;
        box(-1.018f,d,.194f,.016f,.468f,.833f,lower);
        box(-1.018f,d,1.060f,.016f,.468f,.993f,upper);
    }
    for(int i=-2;i<=2;++i)
        box(-1.037f,i*.50f,.157f,.053f,.049f,1.946f,sash);
    for(float h:{.144f,1.014f,2.043f})
        box(-1.043f,0,h,.061f,2.06f,.059f,sash);
    box(-1.061f,0,.116f,.044f,2.07f,.028f,{0x948c80,Metal});
    box(-1.092f,0,2.105f,.028f,2.316f,.026f,frame);
    box(-.077f,-1.105f,1.013f,1.63f,.039f,.875f,pane);
    box(-.077f,-1.147f,.968f,1.71f,.127f,.045f,frame);
    box(-.077f,-1.148f,1.884f,1.777f,.158f,.084f,frame);
    for(float a:{-.913f,.759f})box(a,-1.116f,.152f,.044f,.052f,1.81f,frame);
    box(-.434f,-1.128f,1.014f,.039f,.028f,.87f,frame);
}
}
#endif
