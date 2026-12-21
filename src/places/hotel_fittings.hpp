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

// The blade stands over the screen, leaving the fluted doors visible
// between the lettering and the two outlets on the return pier.
constexpr float eelBladeX=1.434f;

struct EelApron {
    V hydrant,cabinet,screen;
    explicit EelApron(const services::Wall& wall):
        hydrant(wall.at(.673f,1.227f)),cabinet(wall.at(.788f,.438f)),screen(wall.at(1.962f,.683f)){}
};

// Only the ground fixtures are solid. Keep these out of the visual
// passes, which are also used to inspect the isolated detail mesh.
inline void eelObstacles(World& w,V corner,V u){
    EelApron a({w,corner,u,0});
    services::Wall c{w,a.cabinet,u,0},s{w,a.screen,u,0};
    w.block(a.hydrant-u*.129f,a.hydrant+u*.129f,.098f);
    w.block(c.at(-.312f,.166f),c.at(.312f,.166f),.035f);
    w.block(s.at(-.758f,.233f),s.at(.758f,.233f),.03f);
    for(float side:{-1.f,1.f})
        w.block(s.at(.758f*side,-.227f),s.at(.758f*side,.233f),.03f);
}

inline void alleyHydrant(const services::Wall& wall,V foot){
    auto& w=wall.w;
    V u=wall.along;
    services::Wall s{w,foot,u,w.ground(foot)};
    const Paint paint(0x922e2d,Steel),oxide(0x693738,Steel),rim(0x8c7462,Metal);
    const Paint iron(0x39373b,Metal),cap(0x5f6564,Steel);
    auto ring=[&](float y,float top,float r,Paint m,float taper=1){
        w.pole(s.pt(0,0,y),s.pt(0,0,top),r,m,12,taper);
    };
    w.select(foot,1);
    ring(-.085f,.076f,.089f,oxide);
    ring(.076f,.112f,.112f,paint);
    ring(.112f,.538f,.085f,paint);
    ring(.538f,.588f,.098f,oxide,.66f);
    ring(.588f,.636f,.065f,paint,.65f);
    ring(.636f,.682f,.030f,iron);
    for(float side:{-1.f,1.f}){
        auto outlet=[&](float x,float end,float r,Paint m){
            w.pole(s.pt(side*x,0,.426f),s.pt(side*end,0,.426f),r,m,8);
        };
        outlet(.042f,.121f,.064f,paint);
        outlet(.121f,.167f,.057f,iron);
        outlet(.167f,.195f,.047f,cap);
        outlet(.195f,.217f,.024f,iron);
    }
    w.select(foot,2);
    ring(.106f,.123f,.102f,rim);
    ring(.204f,.241f,.091f,cap);
    ring(.523f,.541f,.103f,rim);
    ring(.581f,.596f,.071f,rim);
    ring(.629f,.643f,.043f,cap);
    // Broken light edges in the faded paint. No invented lettering.
    for(int i=0;i<6;++i){
        float h=.133f+.056f*i,x=.021f*sinf(i*4.f);
        s.plate(x,.089f,h,i%2?.023f:.038f,.009f,{0xb68b72,Steel});
    }
}

inline void eelForecourt(World& w,V corner,V u,float floor){
    auto* saved=w.active;
    services::Wall wall{w,corner,u,0};
    const EelApron apron(wall);
    alleyHydrant(wall,apron.hydrant);
    const Paint frame(0x6b6056,Steel),groove(0x393537,Metal),lip(0x988a7c,Steel);
    V centre=apron.cabinet;
    services::Wall c{w,centre,u,w.ground(centre)};
    w.select(centre,1);
    for(float side:{-1.f,1.f})
        c.panel(.267f*side,0,-.071f,.059f,.289f,.196f,groove);
    c.panel(0,0,.11f,.672f,.357f,1.881f,frame);
    for(float h:{.109f,1.948f})c.panel(0,.014f,h,.698f,.389f,.052f,lip);
    c.panel(0,.184f,.16f,.024f,.052f,1.785f,groove);
    w.select(centre,2);
    for(int i=-5;i<=5;i++)if(i)c.plate(.059f*i,.186f,.164f,.008f,1.78f,groove);
    for(float side:{-1.f,1.f}){
        c.panel(.161f*side,.193f,1.058f,.29f,.031f,.052f,lip);
        c.panel(.042f*side,.221f,1.064f,.028f,.044f,.03f,groove);
    }
    c.plate(-.187f,.195f,1.291f,.151f,.265f,{0xc7c0ae,Panels});
    c.plate(-.07f,.196f,1.304f,.061f,.177f,{0xb9b6af,Panels});

    // Keep the window rail behind this low return. The June crate and
    // pot sit within its footprint and have no separate collision lines.
    V base=apron.screen;
    services::Wall s{w,base,u,w.ground(base)};
    const Paint wood(0x49382e,Wood),ink(0x211f24,Steel),blue(0x192d62,Panels);
    w.select(base,1);
    s.panel(0,0,-.069f,1.576f,.51f,.194f,ink);
    s.panel(-.76f,0,.117f,.052f,.51f,.51f,wood);
    s.panel(0,.23f,.123f,1.556f,.05f,.488f,wood);
    s.panel(0,.244f,.608f,1.58f,.067f,.037f,ink);
    s.panel(0,-.02f,.375f,1.509f,.407f,.052f,groove);
    // Open top, raised rim and a dark handhold on the blue case.
    s.panel(-.209f,-.039f,.427f,.364f,.321f,.313f,blue);
    s.plate(-.209f,.128f,.655f,.124f,.038f,ink);
    for(float side:{-1.f,1.f}){
        s.panel(-.209f,.147f*side-.039f,.737f,.348f,.027f,.043f,blue);
        s.panel(-.183f*side-.209f,-.039f,.737f,.018f,.328f,.043f,blue);
    }
    w.box(s.at(-.209f,-.039f),u,.32f,.238f,s.level+.739f,.006f,ink);
    auto pot=[&](float y){return s.pt(.531f,-.025f,y);};
    w.pole(pot(.427f),pot(.698f),.096f,{0x863b33,Panels},9,1.34f);
    w.pole(pot(.68f),pot(.716f),.136f,{0x6d3029,Panels},9);
    w.pole(pot(.71f),pot(1.233f),.018f,wood,6);
    for(int i=0;i<4;++i){
        float x=i%2?.132f:-.108f,h=.944f+.092f*i;
        w.pole(pot(h-.123f),s.pt(.531f+x,-.025f,h),.009f,wood,5);
        for(int j=0;j<5;++j){
            float a=j*1.257f+i*.74f,dx=.117f*cosf(a),dz=.101f*sinf(a);
            float px=.531f+x,pz=-.025f;
            w.quad(s.pt(px,pz,h),s.pt(px+dx*.6f-dz*.31f,pz+dz*.6f+dx*.31f,h+.034f),
                   s.pt(px+dx,pz+dz,h-.047f),s.pt(px+dx*.54f+dz*.31f,pz+dz*.54f-dx*.31f,h+.022f),
                   {j%2?0x355439u:0x537447u,Plain});
        }
    }
    w.select(base,2);
    services::Wall mount{w,corner,u,floor};
    for(float h:{.902f,2.51f}){
        mount.panel(eelBladeX,.55f,h,.049f,.68f,.044f,groove);
        mount.plate(eelBladeX,1.043f,h,.535f,.029f,lip);
    }
    for(int i=-4;i<=4;i++)s.plate(i*.17f,.262f,.139f,.012f,.462f,ink);
    for(int i=0;i<4;++i)s.panel(-.209f,.125f,.497f+.071f*i,.369f,.014f,.014f,blue);
    w.active=saved;
}

inline void greenPlazaFittings(World& w,V corner,V u,float y,float span){
    using namespace services;
    auto* saved=w.active;
    Wall s{w,corner,u,y};
    const Paint steel(0x8b8986,Steel),plate(0x6e6964,Metal),dark(0x282729,Metal);
    const Paint red(0x842b32,Steel),silver(0xb5b7b5,Steel);
    eelElbows(s);
    // Keep both wall outlets independent of the standpipe on the paving.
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
