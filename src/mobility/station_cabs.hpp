#pragma once
#include "../world.hpp"

namespace village::mobility::stationCabs {

// A summer view into building 86. Only the three inner axes have a
// persistent cab silhouette. Keep the two outside axes open. Distances
// are along the wall from the west and positive into the dispatch hall.
struct Cab {
    float station,nose,width,length,height;
    unsigned body;
};
inline constexpr Cab parked[]={
    {.28f,3.46f,2.30f,6.34f,2.87f,0x942522},
    {.49f,3.91f,2.33f,6.53f,2.99f,0x75201f},
    {.66f,3.35f,2.39f,7.16f,3.12f,0x872022}
};

struct Hall {
    V west,u;
    float span,y,slope;
    V at(float x,float d)const{return west+u*x+u.left()*d;}
    float floor(float x)const{return y+slope*x;}
    P point(float x,float d,float h=0)const{return {at(x,d),floor(x)+h};}

    void deck(World& w,float depth)const{
        w.select(west);
        // Continue the crossfall through the bays. The terrain behind
        // the doors falls away towards the street on the other side.
        for(auto [left,right]:{V{.020f,.373f},V{.405f,.748f},V{.791f,.971f}}){
            float l=left*span+.007f,r=right*span-.007f;
            auto sill=[&](float x){
                auto p=at(x,.16f);
                return P{p,w.ground(p)+.018f};
            };
            w.quad(sill(l),sill(r),point(r,1.8f),point(l,1.8f),{0x464648,Plain});
            w.quad(point(l,1.8f),point(r,1.8f),point(r,depth),point(l,depth),{0x373838,Plain});
        }
    }
};

inline void draw(World& w,const Hall& hall,Cab truck){
    const float x=hall.span*truck.station,d=truck.nose,b=truck.width,h=truck.height;
    const V u=hall.u,p=hall.at(x,d);
    const float ground=hall.floor(x);
    auto at=[&](float dx,float z){return hall.at(x+dx,d+z);};
    auto pt=[&](float dx,float z,float y){return P{at(dx,z),ground+y};};
    auto box=[&](float dx,float z,float width,float depth,float base,float height,Paint mat){
        w.box(at(dx,z),u,width,depth,ground+base,height,mat);
    };
    auto plate=[&](float dx,float z,float width,float base,float height,Paint mat){
        w.face(at(dx,z),u,width,ground+base,height,mat);
    };
    constexpr Paint tyre(0x101113),black(0x151619),steel(0x666568,Steel),
        yellow(0xe6bc49),lens(0xd4c8a5),glass(0x213542,Glass),red(0xbd2521);
    const Paint paint(truck.body,CarPaint);
    // Main shapes remain visible through the openings at street range.
    w.select(p);
    box(0,truck.length*.5f,b-.46f,truck.length-.38f,.39f,.49f,black);
    box(0,1.13f,b,2.08f,.85f,.72f,paint);
    box(0,1.24f,b-.086f,1.86f,1.56f,h-1.72f,paint);
    box(0,(truck.length+2.27f)*.5f,b-.032f,truck.length-2.27f,.89f,h-.94f,paint);
    box(0,.13f,b-.034f,.24f,.48f,.36f,paint);
    box(0,1.23f,b-.036f,1.97f,h-.169f,.15f,paint);
    box(0,.75f,b*.72f,.35f,h-.019f,.142f,red);
    const bool tall=h>3.f;
    float r=b*.5f-.117f;
    // The rolled edge of the cab turns the side window towards the
    // sloped windscreen. The raised brow shades the top of the glass.
    float sill=tall?1.51f:1.66f;
    w.quad(pt(-r,.151f,sill),pt(r,.151f,sill),
           pt(r-.049f,.284f,h-.19f),pt(-r+.049f,.284f,h-.19f),glass);
    box(0,.248f,2*r+.108f,.21f,h-.228f,.083f,black);
    w.quad(pt(-r,.068f,1.425f),pt(r,.068f,1.425f),
           pt(r,.151f,sill),pt(-r,.151f,sill),paint);
    plate(0,.066f,b-.077f,1.30f,.15f,yellow);
    float grille=b*(tall?.631f:.506f);
    plate(0,.053f,grille,.858f,.429f,black);
    for(float side:{-1.f,1.f}){
        float edge=side*(b*.5f-.036f);
        w.quad(pt(side*r,.151f,sill),pt(edge,.373f,1.54f),
               pt(edge,.376f,h-.188f),pt(side*(r-.049f),.284f,h-.19f),paint);
        plate(side*(b*.5f-.237f),.052f,.358f,.907f,.343f,black);
        plate(side*(b*.5f-.238f),.043f,.304f,.998f,tall?.087f:.175f,lens);
        plate(side*(b*.5f-.24f),.002f,.228f,.555f,.104f,lens);
        for(float z:{1.29f,truck.length-1.65f}){
            float inner=side*(b*.5f-.305f),outer=side*(b*.5f-.015f);
            // Twelve sections give the tire a bottom vertex at the
            // local floor instead of floating on the high side.
            float y=.451f+hall.slope*((inner+outer)*.5f);
            auto hub=pt(outer,z,y);
            w.pole(pt(inner,z,y),hub,.451f,tyre,12);
            for(int j=0;j<12;++j){
                auto rim=[&](int n){auto a=dir(n*pi/6);
                    return pt(outer,z+a.x*.451f,y+a.z*.451f);};
                w.tri(hub,rim(j),rim(j+1),tyre);
            }
        }
    }
    w.select(p,1);
    if(!tall)plate(0,.001f,.394f,.585f,.134f,{0xaeaa92});
    int slats=tall?3:5;
    for(int j=0;j<slats;++j)plate(0,.039f,grille-.04f,.905f+.39f*j/slats,.024f,steel);
    box(0,.016f,b-.061f,.036f,.801f,.047f,{0x434344,Steel});
    if(tall){
        plate(0,.004f,grille-.12f,.504f,.275f,black);
        plate(0,-.002f,.419f,.584f,.136f,{0xc7bd96});
        box(0,.81f,1.12f,.374f,h+.127f,.077f,steel);
    }else{
        plate(0,.028f,.246f,1.107f,.084f,{0xb8b1a3,Metal});
        box(0,.323f,1.83f,.277f,h-.123f,.106f,paint);
    }
    for(float side:{-1.f,1.f}){
        const float edge=side*b*.5f;
        w.pole(pt(edge,.48f,2.33f),pt(edge+side*.162f,.252f,2.32f),.028f,black,5);
        box(edge+side*.165f,.237f,.129f,.139f,2.04f,.36f,black);
        plate(side*(b*.5f-.238f),.037f,.25f,1.192f,.057f,{0xec7e28});
        if(tall)plate(side*(b*.5f-.238f),.033f,.305f,1.109f,.072f,lens);
        if(h<2.95f)for(int j=0;j<3;++j){
            float z=.00f,start=(.28f+j*.176f)*side;
            w.quad(pt(start,z,.53f),pt(start+.084f*side,z,.53f),
                   pt(start+.192f*side,z,.774f),pt(start+.108f*side,z,.774f),yellow);
        }
        plate(side*.46f,.568f,.193f,h+.02f,.071f,lens);
        // Side glazing and pale roller doors are only visible at an
        // angle from a neighbouring opening. They do not need a light.
        V v=u.left()*side;
        w.face(at(edge-side*.033f,1.14f),v,1.31f,ground+1.65f,h-1.96f,glass);
        w.face(at(edge-side*.008f,(truck.length+2.27f)*.5f),v,
               truck.length-2.63f,ground+1.46f,h-1.75f,{0x535254,Metal});
        w.face(at(edge-side*.007f,(truck.length+2.27f)*.5f),v,
               truck.length-2.46f,ground+1.28f,.127f,yellow);
    }
    w.select(p,2);
    for(float s:{-.52f,.52f}){
        w.pole(pt(s-.29f,.122f,sill+.038f),pt(s+.28f,.145f,sill+.133f),.015f,black,4);
        w.pole(pt(s-.1f,.116f,1.46f),pt(s+.04f,.14f,sill+.093f),.012f,black,4);
    }
}

// Called at the end of the fitted dispatch wall. The original building
// perimeter already stops the player before any of the parked vehicles.
inline void install(World& w,V west,V u,float span,float depth){
    if(!w.localBuildings||span<20.6f||span>20.9f||depth<10.9f)return;
    float y=w.ground(west);
    Hall hall{west,u,span,y+.089f,(w.ground(west+u*span)-y)/span};
    hall.deck(w,depth-.008f);
    for(auto cab:parked)draw(w,hall,cab);
    w.select(west);
}

}
