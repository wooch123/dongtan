#pragma once
#include "services.hpp"
#include "storefront.hpp"
#include "portals.hpp"

namespace village::places::tower {
using services::Wall;
inline constexpr Paint dark(0x323236,Steel),silver(0x999da0,Metal),jade(0x789e9a,Sunshade),
                       post(0x669251,Steel),tile(0xaaa3a0,Granite),wood(0x443536,Plank);

inline bool tower93(const World& w,const Feature& f){
    return w.localBuildings&&f.id==93&&f.name=="91-1"&&f.pts.size()==5;
}

inline void shade(const Wall& s,float x,float width,float reach,Paint m){
    auto& w=s.w;
    w.select(s.base,1);
    float left=x-width*.5f,right=x+width*.5f;
    auto point=[&](float a,int j){
        float t=j*.2f;
        return s.pt(a,.232f+(reach-.232f)*sinf(t*1.39f),3.232f-.384f*(1-cosf(t*1.39f)));
    };
    for(int j=0;j<5;++j)
        w.quad(point(left,j),point(left,j+1),point(right,j+1),point(right,j),m);
    w.pole(point(left,5),point(right,5),.028f,silver,6);
    w.select(s.base,2);
    int n=int(ceilf(width/1.61f));
    for(int i=0;i<=n;++i){
        float a=left+width*i/n;
        for(int j=0;j<5;++j)w.pole(point(a,j),point(a,j+1),.016f,silver,5);
    }
}

inline void pot(const Wall& s,float x,float size,Paint ceramic){
    auto& w=s.w;
    // A shallow section of the terrace survives outside the shop glass.
    // Keep the full depth of the walking route in the narrower game frontage.
    auto p=[&](float dx,float z,float h){return s.pt(x+dx*size,.197f+z*.051f,h*size+.082f);};
    w.select(s.base,1);
    auto rim=[&](int j,float k,float h){return p(k*cosf(j*pi/6),k*sinf(j*pi/6),h);};
    for(int i=0;i<12;++i){
        w.quad(rim(i,.72f,0),rim(i+1,.72f,0),rim(i+1,1,2.32f),rim(i,1,2.32f),ceramic);
        w.tri(rim(i,1,2.32f),rim(i+1,1,2.32f),p(0,0,2.32f),wood);
    }
    w.pole(p(0,.66f,2.31f),p(.16f,.66f,4.63f),.014f,wood,6,.73f);
    for(int i=0;i<19;++i){
        float r=sinf(i*2.4f),y=4.48f+.476f*cosf(3.31f*i),z=.71f+.17f*cosf(i*.52f);
        w.quad(p(r*1.45f-.418f,z,y),p(r*1.45f+.418f,z,y),
               p(r*.47f+.29f,z-.13f,3.14f),p(r*.47f-.29f,z-.13f,3.14f),
               {i%2?0x97be64u:0xc0d178u,Sprig},1,1);
    }
}

// West window film. The overlapping sweeps are colour only, not a sign
// texture. Keep the return glazing, eaves and fence on separate planes.
inline void bankFilm(const Wall& s){
    auto& w=s.w;
    w.select(s.base,1);
    s.plate(.883f,.211f,.146f,1.077f,2.136f,{0x112e2b,Plain});
    s.plate(.883f,.226f,1.13f,1.061f,.082f,{0x216048,Steel});
    s.plate(.883f,.239f,1.199f,1.061f,.014f,{0x819889,Metal});
    s.plate(.883f,.224f,1.392f,.248f,.304f,{0x447372,Panels});
    s.plate(2.341f,.226f,.188f,1.744f,2.096f,{0x719dc3,Panels});
    auto sheet=[&](float x,float h){return s.pt(x,.239f,h);};
    w.quad(sheet(1.47f,2.28f),sheet(3.21f,2.28f),sheet(2.93f,1.59f),
           sheet(1.88f,1.38f),{0x32569b,Panels});
    w.quad(sheet(1.47f,.19f),sheet(3.21f,.19f),sheet(3.21f,.83f),
           sheet(2.73f,.334f),{0x46936c,Panels});
    w.select(s.base,2);
    w.quad(s.pt(1.47f,.249f,2.28f),s.pt(2.01f,.249f,2.28f),
           s.pt(2.1f,.249f,2.137f),s.pt(1.47f,.249f,2.137f),{0x79a065,Plain});
    w.quad(s.pt(2.52f,.249f,.247f),s.pt(3.21f,.249f,.858f),
           s.pt(3.21f,.249f,.764f),s.pt(2.72f,.249f,.257f),{0x8cae66,Plain});
    for(float x:{.324f,1.445f,3.237f}){
        s.plate(x,.252f,.105f,.045f,2.21f,silver);
        s.plate(x-.017f,.261f,.105f,.009f,2.21f,{0xced0c7,Steel});
    }
    for(float h:{.091f,2.284f})s.plate(1.78f,.251f,h,2.934f,.058f,silver);
    s.plate(1.78f,.261f,.15f,2.934f,.021f,dark);
    s.plate(1.78f,.25f,2.357f,2.934f,.32f,{0x211c26,Plain});
}

// West face, left to right from the pavement. One existing shop door is
// retained. The adjacent automatic service sign does not create a new door.
inline void bankCorner(const Wall& s){
    auto& w=s.w;
    w.select(s.base);
    s.panel(-1.71f,.171f,3.121f,3.95f,.255f,1.46f,{0xe8e4dc,Panels});
    s.panel(1.965f,.171f,3.121f,3.40f,.255f,1.46f,tile);
    s.panel(1.945f,.334f,3.41f,3.25f,.132f,.568f,{0x153e4e,Steel});
    plaque(w,s.at(-1.71f,.325f),s.along,3.75f,s.level+3.477f,.73f,TowerToast);
    plaque(w,s.at(1.945f,.428f),s.along,3.16f,s.level+3.446f,.495f,TowerAuto);
    w.select(s.base,1);
    s.panel(.262f,.205f,-.063f,.11f,.078f,3.235f,silver);
    s.panel(3.465f,.198f,-.124f,.481f,.075f,3.262f,tile);
    bankFilm(s);
    for(int i=0;i<6;++i)
        s.plate(3.465f,.24f,.164f+.516f*i,.476f,.012f,{0x6c6662,Metal});
    // Teal and midnight-blue eaves have different projections.
    shade(s,1.91f,3.17f,.927f,{0x293748,Sunshade});
    w.select(s.base,1);
    for(float z:{.33f,1.008f})s.panel(-1.69f,z,z<.5f?3.164f:2.807f,3.79f,.057f,.121f,dark);
    for(float side:{-1.f,1.f}){
        P l=s.pt(-3.586f,.33f,3.273f),r=s.pt(.204f,.33f,3.273f);
        if(side<0)w.quad(l,s.pt(-3.586f,1.01f,2.923f),s.pt(.204f,1.01f,2.923f),r,
                          {0x252838,Sunshade});
        float x=-1.69f+1.821f*side;
        w.pole(s.pt(x,.33f,2.72f),s.pt(x,.987f,2.868f),.018f,dark,6);
    }
    s.panel(-2.906f,.206f,-.069f,1.36f,.102f,.155f,wood);
    s.panel(-3.49f,.218f,.058f,.091f,.084f,.749f,dark);
    pot(s,-3.19f,.153f,{0xbebbb4,Steel});
    pot(s,-2.81f,.19f,{0x393b40,Steel});
    pot(s,-2.488f,.118f,{0xb5b5ad,Steel});
    w.select(s.base,2);
    s.plate(-1.69f,1.047f,2.816f,3.78f,.018f,{0x686774,Steel});
    s.plate(-1.69f,1.047f,2.899f,3.78f,.012f,{0x464657,Steel});
    s.plate(-2.299f,.226f,.154f,.088f,2.059f,{0x751e28,Panels});
    s.plate(-2.25f,.239f,.154f,.013f,2.059f,silver);
    for(int i=0;i<4;++i){
        float h=-.058f+i*.035f;
        s.plate(-2.906f,.261f,h,1.352f,.027f,{i%2?0x513b31u:0x352926u,Plank});
        s.plate(-3.14f+.14f*i,.268f,h+.014f,.548f,.006f,{0x76594b,Plain});
    }
}

inline constexpr float rails[][2]={{.19f,1.075f},{3.84f,6.84f}};
inline void bankBarrier(World& w,V start,V u){
    for(auto& range:rails)
        w.block(start+u*range[0]-u.left()*.622f,start+u*range[1]-u.left()*.622f,.097f);
}

inline void bankFence(const Wall& s){
    auto& w=s.w;
    auto spot=[&](float x,float z,float h){
        V q=s.at(x,z);
        return P(q,w.ground(q)+h);
    };
    // The gate and painted line are separate mobility fixtures. The
    // interrupted screen stops either side of the pre-existing glass leaf.
    for(auto& range:rails){
        float a=range[0],b=range[1];
        int n=int(ceilf((b-a)/1.55f));
        w.select(s.at(a,.622f),1);
        for(float z:{.531f,.713f})
            w.quad(spot(a,z,-.078f),spot(b,z,-.078f),spot(b,z,.476f),spot(a,z,.476f),
                   {0x7e736a,BrickGrey});
        w.quad(spot(a,.531f,.476f),spot(b,.531f,.476f),spot(b,.713f,.476f),spot(a,.713f,.476f),tile);
        for(int i=0;i<=n;++i){
            float x=a+(b-a)*i/n;
            w.pole(spot(x,.622f,.449f),spot(x,.622f,1.534f),.044f,post,7);
        }
        for(float y:{.556f,1.456f})
            w.pole(spot(a,.622f,y),spot(b,.622f,y),.023f,post,5);
        for(float x:{a,b})
            w.quad(spot(x,.531f,-.078f),spot(x,.713f,-.078f),spot(x,.713f,.476f),spot(x,.531f,.476f),tile);
        w.select(s.base,2);
        for(float x=a+.071f;x<b-.03f;x+=.077f)
            w.quad(spot(x,.622f,.556f),spot(x+.011f,.622f,.556f),spot(x+.011f,.622f,1.456f),spot(x,.622f,1.456f),post);
        for(float y:{.69f,.84f,1.04f,1.273f})
            w.quad(spot(a,.633f,y),spot(b,.633f,y),spot(b,.633f,y+.012f),spot(a,.633f,y+.012f),post);
    }
    Wall end{w,s.at(.67f,.39f),s.along,w.ground(s.at(.67f,.39f))};
    w.select(end.base,1);
    end.panel(0,0,-.038f,.612f,.235f,1.37f,{0xbdbdb5,Steel});
    end.panel(0,.119f,.081f,.527f,.015f,1.18f,{0x979d95,Steel});
    end.panel(0,0,1.332f,.652f,.262f,.044f,silver);
    // Face the backboard towards the pavement. No names, prices or numbers.
    Wall board{w,s.at(.183f,.439f),-s.along.left(),w.ground(s.at(.183f,.439f))};
    board.panel(0,0,.04f,.506f,.069f,1.328f,{0x504744,Steel});
    board.plate(0,.044f,.147f,.444f,1.165f,{0xb9ad90,Panels});
    w.select(end.base,2);
    for(int i=0;i<5;++i){
        end.plate(.153f,.131f,.154f+i*.042f,.151f,.018f,dark);
        board.plate(0,.053f,.216f+i*.089f,.38f,.05f,{0x484747,Steel});
    }
}

inline void bankReturn(const Wall& s){
    auto& w=s.w;
    w.select(s.base);
    s.panel(3.59f,.168f,3.123f,6.985f,.241f,1.44f,tile);
    plaque(w,s.at(3.59f,.318f),s.along,5.173f,s.level+3.497f,.801f,TowerSide);
    shade(s,3.599f,6.679f,.889f,jade);
    // The return has a high continuous transom, with its lower mullions
    // behind the two existing rail sections. Leave the door gap untouched.
    w.select(s.base,1);
    for(auto& range:rails){
        float a=range[0]+.133f,b=range[1]-.094f;
        s.plate((a+b)*.5f,.217f,1.963f,b-a,.055f,{0x827d70,Metal});
        s.plate((a+b)*.5f,.215f,2.031f,b-a,.566f,{0x283532,Plain});
        s.plate((a+b)*.5f,.216f,.159f,b-a,.108f,dark);
        for(float x:{a,b})s.plate(x,.23f,.162f,.038f,2.443f,{0x575552,Steel});
    }
    s.plate(5.287f,.229f,.162f,.034f,2.443f,{0x575552,Steel});
    s.plate(3.59f,.229f,2.611f,6.596f,.062f,{0x827d70,Metal});
    bankFence(s);
}

// The existing north bay contains two shop fronts and the shaded return
// beside the rice shop. Keep the original leaf and the through walk clear.
inline void shopShade(const Wall& s,float a,float b,float reach,Paint cloth){
    auto& w=s.w;
    w.select(s.base,1);
    auto p=[&](float x,float t){return s.pt(x,.29f+(reach-.29f)*t,3.157f-.397f*t);};
    w.quad(p(a,0),p(a,1),p(b,1),p(b,0),cloth,b-a,1);
    s.panel((a+b)*.5f,reach,2.661f,b-a,.041f,.108f,cloth);
    w.select(s.base,2);
    for(float x:{a+.044f,b-.044f}){
        w.pole(p(x,0),p(x,1),.018f,silver,6);
        w.pole(s.pt(x,.248f,2.564f),p(x,.91f),.017f,dark,6);
    }
    s.plate((a+b)*.5f,reach+.029f,2.667f,b-a-.02f,.016f,{0x483e40,Steel});
}

inline void riceDisplay(const Wall& s){
    auto& w=s.w;
    const Paint shell(0xaaaeb0,Steel),paper(0xf3f2ee,Panels);
    // Shallow relief against the existing plinth. The visible condenser
    // has a square wire guard and a hose curling back against the jamb.
    w.select(s.base,1);
    s.panel(-.866f,.204f,-.19f,1.92f,.09f,.261f,wood);
    s.panel(-1.407f,.199f,.161f,.802f,.052f,.732f,shell);
    s.plate(-1.376f,.231f,.197f,.644f,.655f,{0x222633,Steel});
    for(float x:{-1.704f,-1.1f})s.panel(x,.224f,.07f,.081f,.031f,.094f,silver);
    s.panel(-.409f,.219f,.709f,.879f,.079f,.044f,silver);
    s.panel(-.396f,.224f,.753f,.364f,.06f,.321f,paper);
    s.plate(-.409f,.264f,.712f,.876f,.018f,{0x4b5157,Metal});
    s.plate(-.396f,.258f,.755f,.351f,.308f,{0xe6e5dc,Plain});
    // Folded carton corner and rolled rim. The contents aren't identifiable.
    w.quad(s.pt(-.57f,.263f,.756f),s.pt(-.493f,.263f,.756f),
           s.pt(-.525f,.263f,1.065f),s.pt(-.57f,.263f,1.065f),{0xbec4c9,Panels});
    s.plate(-.396f,.265f,1.047f,.361f,.027f,paper);
    // Bent cover edge and the two returns around the dark condenser grille.
    s.panel(-1.407f,.202f,.878f,.82f,.067f,.029f,{0x868e98,Steel});
    for(float x:{-1.714f,-1.039f})
        s.plate(x,.237f,.184f,.021f,.688f,{0x737e86,Metal});
    w.select(s.base,2);
    services::disc(s,-1.376f,.235f,.524f,.284f,{0x30353e,Steel},18);
    services::disc(s,-1.376f,.239f,.524f,.067f,{0x434751,Steel},10);
    for(int i=-3;i<=3;++i){
        s.plate(-1.376f+i*.089f,.246f,.197f,.01f,.654f,{0x676e74,Metal});
        s.plate(-1.376f,.252f,.524f+i*.089f,.642f,.009f,{0x626972,Metal});
    }
    services::pipe(w,{s.pt(-1.753f,.237f,.485f),s.pt(-1.753f,.237f,.32f),
                      s.pt(-1.674f,.239f,.194f),s.pt(-1.47f,.241f,.135f),
                      s.pt(-1.075f,.238f,.134f),s.pt(-.959f,.214f,.204f)},.018f,dark,6);
    w.pole(s.pt(-1.679f,.239f,.197f),s.pt(-1.596f,.24f,.174f),.025f,{0xc6c4bb,Steel},7);
    s.plate(-1.762f,.232f,.756f,.056f,.024f,dark);
    s.plate(-.456f,.266f,.731f,.084f,.018f,dark);
    for(float side:{-1.f,1.f}){
        float x=-.409f+side*.385f;
        services::pipe(w,{s.pt(x,.188f,.716f),s.pt(x,.188f,.105f),s.pt(x,.199f,.082f),
                          s.pt(x,.237f,.082f),s.pt(x,.248f,.105f),s.pt(x,.248f,.716f)},.012f,silver,6);
        w.pole(s.pt(x,.243f,.486f),s.pt(x-side*.152f,.243f,.705f),.008f,silver,5);
        services::disc(s,x,.263f,.688f,.019f,{0x62656b,Steel},8);
    }
    pot(s,-.916f,.069f,{0xc7ccc2,Steel});
}

inline void riceWindows(const Wall& s){
    auto& w=s.w;
    w.select(s.base,1);
    // Thin metal grid under the phone shop canopy. Show the colour blocks
    // of the notices without carrying across the advertising or its text.
    for(float x:{-3.553f,-2.765f,-1.97f}){
        s.plate(x,.223f,.105f,.041f,2.50f,{0x33383d,Metal});
        s.plate(x-.012f,.232f,.105f,.009f,2.50f,{0x989998,Steel});
    }
    for(float h:{.101f,2.58f})s.plate(-2.76f,.23f,h,1.62f,.067f,dark);
    s.plate(-3.151f,.202f,1.375f,.611f,.605f,{0x354058,Panels});
    s.plate(-3.151f,.214f,1.408f,.555f,.271f,{0x99b0b6,Panels});
    s.plate(-3.151f,.215f,1.71f,.555f,.073f,{0xc4bea3,Panels});
    s.plate(-3.151f,.206f,.943f,.637f,.407f,{0xcfc9bf,Panels});
    s.plate(-2.365f,.201f,1.037f,.679f,.646f,{0xd9d7cf,Panels});
    s.plate(-2.365f,.212f,1.292f,.66f,.056f,{0x985562,Plain});
    s.plate(-2.38f,.215f,1.475f,.484f,.067f,{0x464353,Plain});
    // Frosted lower pane and warm header on the fixed display, ending
    // before the active leaf. No new light sources behind the glass.
    s.plate(-.594f,.19f,.153f,1.366f,.544f,{0x91a4ae,Panels});
    s.plate(-.594f,.192f,2.137f,1.366f,.437f,{0xc9b6aa,Panels});
    for(float h:{.692f,2.082f,2.566f})
        s.plate(-.594f,.222f,h,1.366f,.044f,{0x887255,Metal});
    for(float x:{-1.258f,.070f})
        s.plate(x,.222f,.11f,.038f,2.504f,{0x594232,Metal});
    s.plate(-.167f,.206f,1.374f,.333f,.434f,{0xc8c5b8,Panels});
    s.plate(-.524f,.209f,1.282f,.273f,.174f,{0xc7d0cd,Panels});
    w.select(s.base,2);
    for(float x:{-.44f,-.154f})
        services::disc(s,x,.212f,1.91f,.05f,{0xe7dfc6,Plain},10);
    s.plate(-.167f,.215f,1.742f,.303f,.04f,{0x808f97,Plain});
    s.plate(-.594f,.215f,2.148f,1.366f,.022f,{0x695246,Plain});
}

inline void riceCorner(const Wall& s){
    auto& w=s.w;
    const Paint cream(0xe3ded8,Panels),slate(0x2b2b36,Panels),coffee(0x5a4135,Sunshade);
    w.select(s.base);
    s.panel(-2.58f,.163f,3.12f,2.211f,.25f,1.46f,slate);
    s.panel(.359f,.163f,3.12f,3.64f,.25f,1.46f,cream);
    s.panel(2.936f,.163f,3.12f,1.493f,.25f,1.46f,tile);
    plaque(w,s.at(-2.58f,.32f),s.along,1.994f,s.level+3.407f,.656f,TowerMobile);
    plaque(w,s.at(.359f,.32f),s.along,3.476f,s.level+3.399f,.714f,TowerCake);
    plaque(w,s.at(2.936f,.32f),s.along,1.39f,s.level+3.266f,.32f,TowerHall);
    // Screen the unbroken stock display beyond the door. This marks
    // the return in shadow, without introducing a second doorway.
    s.panel(2.935f,.201f,-.29f,1.44f,.066f,3.43f,{0x14141b,Plain});
    w.select(s.base,1);
    for(float x:{2.338f,3.542f}){
        s.panel(x,.22f,-.269f,.215f,.07f,3.389f,tile);
        for(int i=0;i<5;++i)s.plate(x,.261f,.091f+.567f*i,.214f,.011f,{0x635b56,Granite});
    }
    s.panel(2.939f,.218f,2.83f,1.078f,.062f,.283f,{0x55515a,Granite});
    // Preserve the near edge of the dark reveal at a grazing angle.
    for(float x:{2.483f,3.376f})s.plate(x,.243f,-.246f,.068f,3.073f,{0x3c3740,Granite});
    s.plate(2.938f,.246f,2.319f,.845f,.511f,{0x1c1c26,Plain});
    s.plate(2.938f,.255f,2.305f,.845f,.026f,{0x433b3a,Metal});
    w.quad(s.pt(2.523f,.245f,-.182f),s.pt(2.709f,.245f,.185f),
           s.pt(2.709f,.245f,2.127f),s.pt(2.523f,.245f,2.305f),{0x26242c,Plain});
    s.panel(-1.653f,.197f,.08f,.53f,.061f,3.047f,cream);
    riceWindows(s);
    shopShade(s,-3.67f,-1.49f,1.129f,{0x555666,Sunshade});
    shopShade(s,-1.45f,2.137f,.978f,coffee);
    s.plate(-2.58f,1.157f,2.733f,2.166f,.016f,{0x93959a,Metal});
    // Two small abrasions on the folded edge, no repeated decal.
    for(float x:{-.235f,-.096f})s.plate(x,1.006f,2.725f,.049f,.019f,{0xbfa897,Sunshade});
    Wall display{s.w,s.base,s.along,w.ground(s.at(-.83f,.22f))+.03f};
    riceDisplay(display);
}
}
