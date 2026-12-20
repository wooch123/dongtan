#pragma once
#include "services.hpp"

namespace village::places {

// Opaque white globes with one vertex per pole. Keep the hardware visible
// in the middle band without adding a light or lighting the sign texture.
inline void hotelGlobe(World& w,P centre,float radius,int sides){
    auto& b=*w.active;
    uint32_t base=uint32_t(b.vert.size());
    auto vertex=[&](P n){
        b.vert.push_back({centre+n*radius,n,{radius*n.x,radius*n.y},Paint(0xe5e1d9,Steel).code()});
    };
    vertex({0,-1,0});
    vertex({0,1,0});
    for(int i=0;i<sides;++i){
        float a=i*(2*pi/sides),x=cosf(a),z=sinf(a);
        constexpr float r=.70710678f;
        vertex({x*r,-r,z*r});
        vertex({x,0,z});
        vertex({x*r,r,z*r});
        uint32_t l=base+2+3*i,k=base+2+3*((i+1)%sides);
        b.idx.insert(b.idx.end(),{base,l,k,l,l+1,k,k,l+1,k+1,l+1,l+2,k+1,k+1,l+2,k+2,base+1,k+2,l+2});
    }
}

// The left-hand window has a tall case with two separate banks of
// louvers. Fit the recess between the existing directory and the leaf.
inline void alleyCooler(const services::Wall& wall,float x){
    using namespace services;
    auto& w=wall.w;
    V foot=wall.at(x,.35f);
    Wall s{w,foot,wall.along,w.ground(foot)};
    const Paint pale(0xcacbc9,Steel),trim(0xaba9a5,Steel),slot(0x494949,Grate);
    w.select(foot,1);
    for(float t:{-.346f,.346f})
        w.box(s.at(t,0),s.along,.158f,.272f,s.level-.127f,.23f,{0x968679,Granite});
    w.box(foot,s.along,1.028f,.242f,s.level+.103f,1.47f,pale);
    for(float h:{.257f,.91f}){
        s.plate(-.164f,.13f,h,.637f,.542f,slot);
        for(int i=0;i<5;++i){
            float z=h+.016f+.103f*i;
            w.quad(s.pt(-.478f,.184f,z),s.pt(.15f,.184f,z),
                   s.pt(.15f,.134f,z+.078f),s.pt(-.478f,.134f,z+.078f),pale);
        }
    }
    w.select(foot,2);
    for(float t:{-.498f,.166f})
        for(float h:{.253f,.906f})s.panel(t,.148f,h,.031f,.063f,.557f,trim);
    for(float h:{.321f,.713f,1.026f})s.plate(.343f,.13f,h,.313f,.012f,trim);
    s.panel(.365f,.13f,.14f,.216f,.018f,.143f,trim);
    s.plate(.365f,.145f,.148f,.196f,.125f,pale);
    s.plate(.337f,.139f,.748f,.069f,.019f,slot);
    for(float t:{-.346f,.346f}){
        w.box(s.at(t,0),s.along,.092f,.243f,s.level+.056f,.055f,trim);
        for(float d:{-.04f,.04f})s.plate(t+d,.14f,.013f,.036f,.023f,slot);
    }
}

inline void worldPlazaFittings(World& w,V corner,V u,float y,float span){
    using namespace services;
    auto* saved=w.active;
    Wall s{w,corner,u,y};
    const Paint satin(0xb9bab5,Steel),white(0xeee8dc,Panels),dark(0x292930,Metal);
    alleyCooler(s,-span+.91f);
    // Five round shades above the white fascia. The old cylinders are
    // replaced, not covered. Keep all stems above the print.
    w.select(corner,1);
    for(int i=-2;i<=2;++i){
        float x=-.33f-span*.5f+i*span*.21f;
        w.pole(s.pt(x,.337f,4.48f),s.pt(x,.638f,4.713f),.021f,satin,6);
        w.pole(s.pt(x,.638f,4.722f),s.pt(x,.638f,4.564f),.027f,dark,6);
        hotelGlobe(w,s.pt(x,.638f,4.465f),.143f,8);
    }
    // Narrow white return with a jog in the surface conduit at knee height.
    s.panel(-.113f,.241f,-.28f,.136f,.099f,2.36f,white);
    w.select(corner,2);
    pipe(w,{s.pt(-.113f,.308f,2.061f),s.pt(-.113f,.308f,1.836f),
            s.pt(-.152f,.308f,1.758f),s.pt(-.152f,.308f,.373f),
            s.pt(-.064f,.308f,.327f),s.pt(-.064f,.308f,.135f)},.011f,satin,6);
    for(float h:{.636f,1.454f})s.panel(-.152f,.305f,h,.048f,.053f,.021f,dark);
    for(float x:{-.518f,-.701f}){
        float h=x<-.61f?2.909f:2.701f;
        s.panel(x,.238f,h-.058f,.113f,.104f,.144f,satin);
        w.pole(s.pt(x,.277f,h),s.pt(x,.383f,h-.039f),.051f,white,8);
        disc(s,x,.406f,h-.04f,.039f,dark,8);
    }
    w.active=saved;
}

// Two elbows above the red blade, running back under the edge tiles.
// The trim rings sit across the seams of each bend.
inline void eelElbows(const services::Wall& s){
    using namespace services;
    auto& w=s.w;
    const Paint foil(0xbec4c8,Steel),crimp(0x767c80,Metal);
    w.select(s.base,1);
    s.panel(.747f,.221f,2.554f,1.002f,.111f,.593f,{0x333337,Metal});
    for(int i=0;i<2;++i){
        float h=2.711f+i*.223f,x=.44f-i*.17f,z=.701f-i*.11f;
        P start=s.pt(x,.26f,h-.036f),bend=s.pt(x,z-.175f,h-.036f);
        P a=s.pt(x+.055f,z-.058f,h),b=s.pt(x+.17f,z,h+.044f);
        P c=s.pt(.915f,z,h+.045f),d=s.pt(1.038f,z-.052f,h+.023f);
        P e=s.pt(1.097f,z-.142f,h),end=s.pt(1.097f,.258f,h);
        pipe(w,{start,bend,a,b,c,d,e,end},.092f,foil,10);
        w.select(s.base,2);
        auto ring=[&](P p,P axis){
            P delta=axis.unit()*.011f;
            w.pole(p-delta,p+delta,.099f,crimp,10);
        };
        ring((bend+a)*.5f,a-bend);
        ring((a+b)*.5f,b-a);
        ring((b+c)*.5f,c-b);
        ring((c+d)*.5f,d-c);
        ring((d+e)*.5f,e-d);
        w.select(s.base,1);
    }
}

inline void greenPlazaFittings(World& w,V corner,V u,float y,float span){
    using namespace services;
    auto* saved=w.active;
    Wall s{w,corner,u,y};
    const Paint steel(0x8b8986,Steel),plate(0x6e6964,Metal),dark(0x282729,Metal);
    const Paint red(0x842b32,Steel),silver(0xb5b7b5,Steel);
    eelElbows(s);
    // Use the street face of the existing corner, never the side of
    // the alley. The ground hydrant and parking hardware are omitted.
    s.panel(.228f,.242f,-.17f,.388f,.109f,1.536f,{0x8e7f6d,Granite});
    s.panel(.228f,.272f,1.366f,.401f,.149f,.049f,steel);
    s.panel(.228f,.313f,.571f,.318f,.043f,.383f,dark);
    for(float x:{.138f,.322f}){
        w.pole(s.pt(x,.292f,1.16f),s.pt(x,.325f,1.16f),.081f,plate,10);
        w.pole(s.pt(x,.32f,1.16f),s.pt(x,.442f,1.16f),.058f,steel,10);
        disc(s,x,.447f,1.16f,.061f,plate,10);
        disc(s,x,.454f,1.16f,.044f,red,8);
    }
    w.pole(s.pt(.203f,.30f,1.394f),s.pt(.203f,.30f,2.078f),.045f,silver,8);
    w.pole(s.pt(.203f,.30f,2.03f),s.pt(.203f,.30f,2.127f),.063f,red,8);
    for(int i=0;i<10;i++){
        float x=.29f+span*(.5f+(i-4.5f)*.095f);
        w.pole(s.pt(x,1.04f,3.154f),s.pt(x,1.04f,3.125f),.023f,plate,5);
        hotelGlobe(w,s.pt(x,1.04f,3.105f),.047f,6);
    }

    w.select(corner,2);
    s.plate(.228f,.34f,.641f,.246f,.012f,plate);
    for(float x:{.084f,.375f})for(float h:{.61f,.91f})disc(s,x,.342f,h,.01f,steel,5);
    for(float x:{.138f,.322f}){
        w.pole(s.pt(x,.411f,1.16f),s.pt(x,.444f,1.16f),.065f,silver,10);
        s.panel(x,.46f,1.151f,.071f,.021f,.018f,red);
    }
    s.panel(.204f,.257f,1.416f,.141f,.096f,.049f,plate);
    pipe(w,{s.pt(.292f,.148f,1.439f),s.pt(.292f,.292f,1.439f),
            s.pt(.328f,.301f,1.491f),s.pt(.328f,.298f,2.13f),
            s.pt(.355f,.229f,2.179f),s.pt(.36f,.157f,2.19f)},.014f,steel,6);
    // The drop shade sits behind the two fixed mullions. Keep air
    // between the slats; leave the red glass band and the doorway clear.
    for(int i=0;i<9;++i){
        float h=1.085f+.133f*i;
        for(auto [l,r]:{std::pair{1.876f,3.35f},std::pair{3.421f,4.514f}}){
            w.quad(s.pt(l,.198f,h),s.pt(r,.198f,h),s.pt(r,.18f,h+.088f),
                   s.pt(l,.18f,h+.088f),{i%3==1?0x785a42u:0x654d39u,Wood});
        }
    }
    for(float x:{1.953f,3.228f,3.535f,4.434f})
        s.plate(x,.204f,1.089f,.013f,1.166f,{0x49423b,Steel});
    // Cable channel, camera and a short, fixed sill frame; no pavement
    // props, portable banners, food photographs or extra tenants.
    for(float h:{.441f,2.47f})s.plate(.731f,.597f,h,.535f,.029f,silver);
    s.panel(1.196f,.251f,2.216f,.181f,.108f,.164f,plate);
    w.pole(s.pt(1.196f,.3f,2.317f),s.pt(1.196f,.472f,2.296f),.064f,silver,8);
    disc(s,1.196f,.481f,2.295f,.049f,dark,8);
    for(float x:{1.136f,2.814f,4.496f}){
        w.box(s.at(x,.325f),u,.047f,.056f,y+.025f,.742f,dark);
        s.panel(x,.336f,.749f,.068f,.069f,.118f,steel);
        s.plate(x,.376f,.768f,.052f,.083f,{0xcebfa1,Plain});
    }
    for(float h:{.136f,.572f})
        w.box(s.at(2.816f,.325f),u,3.412f,.043f,y+h,.036f,dark);
    w.active=saved;
}
}
