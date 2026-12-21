#pragma once
#include "services.hpp"
#include "portals.hpp"
#include "sprays.hpp"

namespace village::places::townhall {
using services::Wall;
inline constexpr Paint silver(0xc2c5c5,Steel), ink(0x343b40,Steel), zinc(0x848b8c,Metal),
        wall(0xd5d5d2,Panels), stone(0xcac4b9,Granite), seam(0x8f9293,Steel),
        aqua(0x628f96,CarPaint), deep(0x24414b,CarPaint), pipe(0xc2bca6,Metal);
inline constexpr size_t screen=4, garden=8, centre=10, entrance=12, bench=14;

inline bool matches(const World& w,const Feature& f){
    return w.localBuildings&&f.id==148&&f.name.empty()&&f.type=='B'&&
           f.use==3101&&f.levels==3&&f.pts.size()==18;
}
inline bool dressed(const World& w,const Feature& f,size_t k){
    if(k<screen||k>bench||!matches(w,f))return false;
#if !__has_include("../mobility/civic_gate.hpp")
    // The older approach has one usable leaf where A21 places the arm.
    if(k==screen)return false;
#endif
    return true;
}
inline Wall frame(World& w,const Feature& f,size_t k){
    V a=f.pts[k],b=f.pts[k+1],p=(a+b)*.5f;
    return {w,p,(b-a).unit(),w.ground(p)};
}

// Satin panels and a mix of clear and blue-green spandrel glass. No
// reflected street signs, printed banners or synthetic shop interiors.
inline void curtain(const Wall& s,float x,float width,float base,float top,int n,int rows){
    auto& w=s.w;
    float left=x-width*.5f,pitch=width/n,h=(top-base)/rows;
    w.select(s.base);
    s.plate(x,.084f,base,width,top-base,deep);
    for(int i=0;i<rows;++i){
        float y=base+h*i;
        s.plate(x,.093f,y+.022f,width-.04f,h-.042f,i%3==1?aqua:Paint(0x34606d,CarPaint));
        s.panel(x,.115f,y,width,.057f,.056f,silver);
    }
    s.panel(x,.115f,top-.056f,width,.057f,.056f,silver);
    for(int j=0;j<=n;++j){
        float a=left+j*pitch;
        s.panel(a,.135f,base,j==0||j==n?.096f:.061f,.067f,top-base,silver);
    }
    w.select(s.base,1);
    for(int i=0;i<rows;++i){
        float y=base+h*i;
        for(int j=0;j<n;++j){
            float a=left+(j+.5f)*pitch;
            unsigned tint=(i+2*j)%5;
            if(tint==4||tint==0)
                s.plate(a,.106f,y+.065f,pitch-.068f,h-.082f,
                        {i%3==1?0x7dabadu:tint?0x375361u:0x274755u,CarPaint});
        }
        s.panel(x,.129f,y+.063f,width,.043f,.014f,ink);
        if(i%3==0)s.panel(x,.111f,y+h*.28f,width,.049f,.046f,silver);
    }
}

inline void slats(const Wall& s,float x,float width,float bottom,float top,int count){
    auto& w=s.w;
    w.select(s.base);
    s.plate(x,.082f,bottom,width,top-bottom,{0x233f47,Grate});
    float dy=(top-bottom)/count;
    for(int j=0;j<count;++j){
        float h=bottom+j*dy;
        s.panel(x,.188f,h,width,.194f,.066f,silver);
        w.select(s.base,1);
        float half=width*.5f;
        w.quad(s.pt(x-half,.28f,h),s.pt(x+half,.28f,h),
               s.pt(x+half,.085f,h+.157f),s.pt(x-half,.085f,h+.157f),{0x476366,Metal});
        w.select(s.base);
    }
}

inline void garageScreen(const Wall& s,float span,float top,bool closed){
    auto& w=s.w;
    // On sloping ground the wall datum can lie below the lip of A's
    // garage canopy. Support the beam above the higher approach.
    float base=3.66f;
    for(float k:{-.42f,0.f,.42f})
        base=max(base,w.ground(s.at(k*span,2.34f))-s.level+3.61f);
    slats(s,0,span-.28f,base,top+.16f,25);
    for(float side:{-1.f,1.f}){
        float x=side*(span*.5f-.339f);
        s.panel(x,.329f,base-.19f,.574f,.512f,top*.73f-base+1.05f,wall);
        s.panel(x,.54f,top*.73f-.33f,.682f,.531f,.665f,silver);
    }
    for(float h:{base-.17f,top*.73f-.27f})s.panel(0,.343f,h,span+.023f,.603f,.518f,wall);
    w.select(s.base,1);
    for(int i=-2;i<=2;++i)s.panel(i*.92f,.107f,base,.045f,.055f,top-base,zinc);
    // The dark backing ends at the building. A's arched canopy, warning
    // bar, drains, pillars and closed gate are all in front of this plane.
    w.select(s.base);
    if(closed)s.plate(0,.064f,-.32f,span-.27f,base+.32f,{0x333635,Grate});
}

inline void pine(const Wall& s,float x,float out,float scale){
    auto& w=s.w;
    P p=s.pt(x,out,.52f);
    w.select(p.flat(),1);
    Paint bark(0x65463a,Bark);
    P apex=p+P{.05f,4.671f*scale,.12f};
    w.pole(p,apex,.092f,bark,7,.42f);
    for(int i=0;i<10;++i){
        float t=.41f+i*.054f;
        V a=dir(i*2.41f);
        a=a-s.along.left()*(.54f*dot(s.along.left(),a));
        P mid=p+(apex-p)*t;
        P branch=mid+P(a*(scale*(1.96f-t*1.56f)),.29f*scale);
        w.pole(mid,branch,.029f,bark,5,.51f);
        station::sprayFan(w,branch,.705f*scale,.572f*scale,10,i+56,false);
    }
}

// The planter and rail end on the building side of the marked parking
// stalls. The ramp along the wall is shown only in elevation.
inline void planters(const Wall& s,float span){
    auto& w=s.w;
    w.select(s.base);
    s.panel(0,.712f,-.339f,span-.07f,1.261f,1.049f,wall);
    s.panel(0,.712f,.71f,span-.06f,1.316f,.07f,stone);
    s.plate(0,.647f,.79f,span-.1f,.491f,{0x455629,Plain});
    w.select(s.base,1);
    for(int j=0;j<21;++j){
        float x=(span-.56f)*(float(j)/20-.5f);
        P p=s.pt(x,.961f,.759f);
        station::sprayFan(w,p,.62f+.08f*sinf(float(j)),.366f,15,j+73,false);
        if(j%3==0)s.plate(x,1.352f,.18f,.16f,.29f+.141f*sinf(float(j)),{0xc5c1b6,Panels});
    }
    pine(s,-1.62f,.698f,1.11f);
    pine(s,.984f,.694f,.867f);
}

inline void rail(const Wall& s,P a,P b,int posts,float h){
    auto& w=s.w;
    P z{0,h,0};
    w.pole(a+z,b+z,.032f,silver,7);
    for(int i=0;i<=posts;++i){
        P p=a+(b-a)*(float(i)/posts);
        w.pole(p,p+z,.024f,silver,6);
    }
}

inline void returnRail(const Wall& s,float span){
    // The first end is close to the accessible transfer zone. Taper the
    // ledge and rail with the skew in the original facade.
    float l=-span*.5f+.094f,r=span*.5f-.136f;
    auto p=s.pt(l,.363f,.42f),q=s.pt(r,1.075f,.884f);
    auto& w=s.w;
    w.select(s.base);
    w.quad(p-P{0,.899f,0},q-P{0,1.38f,0},q,p,wall);
    w.quad(p,q,s.pt(r,.062f,.884f),s.pt(l,.062f,.42f),stone);
    w.quad(q-P{0,1.38f,0},s.pt(r,.062f,-.496f),s.pt(r,.062f,.884f),q,stone);
    rail(s,p,q,5,.506f);
    w.select(s.base,1);
    w.pole(p+P{0,.233f,0},q+P{0,.233f,0},.019f,zinc,6);
    // Muted discolouration at the base of the tapered white wall.
    w.quad(s.pt(l,.379f,-.173f),s.pt(r,1.091f,-.173f),
           s.pt(r,1.091f,.061f),s.pt(l,.379f,.034f),{0xb2afa7,Panels});
}

// The fixed head track is on the glass facade, not the street fence.
// The sheets change with the season. Preserve the June silhouettes and
// colour blocks only, with a clear gap above the return handrail.
inline void notices(const Wall& s,float width,float head){
    const float rail=head+.552f,bottom=2.63f,drop=rail-bottom;
    const float span=width-.56f,step=span/7.5f;
    auto& w=s.w;
    w.select(s.base);
    s.panel(0,.287f,rail,span+.16f,.105f,.096f,zinc);
    constexpr unsigned cloth[]={0xeeeae1,0x9fcfdb,0xc4dfdc,0xe3ebe5,0xe0e792,0x94c1a6};
    constexpr unsigned dye[]={0xb66f51,0x537590,0xb47286,0x528977,0x7f7895,0x376854};
    for(int i=0;i<6;++i){
        float x=(i?i-1.75f:-2.5f)*step;
        float size=(i?step:2.5f*step)-.042f;
        w.select(s.base);
        s.plate(x,.303f,bottom,size,drop,{cloth[i],Panels});
        if(i==0){
            s.plate(x,.322f,bottom+drop*.765f,size*.83f,drop*.068f,{0x577ba2,Panels});
            for(int j=0;j<3;++j)
                s.plate(x+size*(j-1)*.221f,.322f,bottom+drop*(.405f+.019f*j),
                        size*.126f,drop*.251f,{j?dye[i]:0x6c87aa,Panels});
        }else{
            s.plate(x,.322f,bottom+drop*.56f,size*.67f,drop*.321f,{0xd6e2db,Panels});
            s.plate(x,.34f,bottom+drop*.588f,size*.36f,drop*(i==4?.206f:.245f),{dye[i],Panels});
        }
        w.select(s.base,1);
        float band=bottom+drop*(i==0?.255f:i==5?.306f:.362f);
        s.plate(x,.322f,band,size*.87f,drop*.052f,{dye[i],Panels});
        if(i>0)
            for(float shift:{.072f,.142f})
                s.plate(x,.322f,band-drop*shift,size*.68f,drop*.024f,
                        i==5?wall:Paint(0x979d97,Panels));
        s.plate(x,.327f,bottom-.036f,size+.016f,.059f,seam);
        s.plate(x,.352f,rail+.005f,.116f,.083f,i==2||i==5?ink:silver);
    }
}

inline void upperName(const Wall& s,float span,float h){
    auto& w=s.w;
    w.select(s.base);
    s.panel(0,.189f,h,span-.12f,.309f,.807f,{0x4a5158,Metal});
    plaque(w,s.at(0,.371f),s.along,span-.24f,s.level+h+.041f,.727f,CivicCrown);
    for(int i=-2;i<=2;++i)
        s.panel(i*(span-.624f)/4,.125f,h+.79f,.13f,.287f,1.002f,silver);
}

// Roll a shallow metal frame over a translucent-looking green awning.
inline void archedRoof(const Wall& s,float x,float out,float width,float run,float bottom,float bow,Paint m){
    auto& w=s.w;
    auto pt=[&](float t,float d){
        float a=2.f*t/width;
        return s.pt(x+t,d,bottom+bow*sqrtf(max(0.f,1.f-a*a)));
    };
    w.select(s.base);
    for(int i=0;i<10;++i){
        float a=-cosf(pi*i/10)*width*.5f,b=-cosf(pi*(i+1)/10)*width*.5f;
        P p=pt(a,out),q=pt(b,out),r=pt(b,out+run),z=pt(a,out+run);
        w.quad(p,z,r,q,m);
        w.quad(q,r,z,p,{0x566967,Metal});
        for(int j=0;j<=3;++j){
            float d=out+run*j/3;
            w.pole(pt(a,d),pt(b,d),.028f,silver,5);
        }
    }
    for(float d:{-.5f,.5f})w.pole(pt(d*width,out),pt(d*width,out+run),.043f,seam,6);
}

// June frontage, beyond the walking circle. Keep the feet on the
// forecourt, independent of the higher datum of the steps.
inline void stairDetails(const Wall& s){
    auto& w=s.w;
    w.select(s.base,1);
    auto bowl=[&](float x,float out,float r,int seed){
        const V p=s.at(x,out);
        const float h=w.ground(p)+.016f;
        const Paint clay(0x93513b,Granite),rim(0xac664a,Granite);
        const P crown{p,h+r*1.37f};
        // Flared foot and rounded shoulder. Close the top beneath the
        // foliage so the silhouette holds up between the leaf clusters.
        auto ring=[&](int i){
            float a=2*pi*i/10;
            return V{cosf(a),-sinf(a)}*r;
        };
        auto foot=[&](V v){
            V q=p+v*.49f;
            return P{q,w.ground(q)-.006f};
        };
        for(int i=0;i<10;++i){
            V a=ring(i),b=ring((i+1)%10);
            P l{p+a*.855f,h+.32f*r},m{p+b*.855f,h+.32f*r};
            P u{p+a,h+.815f*r},v{p+b,h+.815f*r};
            w.quad(foot(a),foot(b),m,l,clay);
            w.quad(l,m,v,u,rim);
            w.tri(crown,u,v,{i%3?0x626038u:0x74533bu,Plain});
        }
        for(int i=0;i<7;++i){
            V d=dir(seed+2.4f*i);
            float reach=i==0?0.f:.56f;
            P root{p+d*(reach*r),h+.74f*r};
            P side{d.left()*(r*.51f),0};
            P tip=root+P{d*(.13f*r),r*(i==0?1.01f:.79f+.078f*sinf(i*2.2f+seed))};
            w.quad(tip-side,tip+side,root+side,root-side,
                   {i%3==1?0xc69773u:i%3?0x939342u:0xabb65du,Twig},1,1);
        }
    };
    bowl(-2.63f,3.05f,.312f,17);
    bowl(2.19f,2.883f,.274f,42);

    // Two visible tones below the end of the rail. Only the sloping
    // outlines are known. No inferred label, contents or interaction.
    for(bool pale:{false,true}){
        const V p=s.at(-2.694f,pale?2.216f:1.793f);
        const float h=w.ground(p)+.016f;
        Paint body(pale?0xcccac3u:0x676b71u,Metal);
        Paint top(pale?0xe2dfd6u:0x494751u,Steel);
        auto ring=[&](int j){
            float a=2*pi*j/7;
            return s.along*cosf(a)-s.along.left()*sinf(a);
        };
        auto foot=[&](V v){
            V q=p+v*.174f;
            return P{q,w.ground(q)-.006f};
        };
        for(int i=0;i<7;++i){
            V a=ring(i),b=ring((i+1)%7);
            P l{p+a*.119f,h+.341f},m{p+b*.119f,h+.341f};
            auto lid=[&](V v){return P{p+v*.163f,h+.495f+.033f*dot(v,s.along.left())};};
            P u=lid(a),v=lid(b);
            w.quad(foot(a),foot(b),m,l,body);
            w.quad(l,m,v,u,pale?zinc:ink);
            w.tri({p,h+.495f},u,v,top);
        }
    }
}

inline void entry(const Wall& s,float span,float top){
    auto& w=s.w;
    constexpr float x=-.212f,sill=.904f,edge=2.064f;
    curtain(s,x,3.68f,4.963f,top-.61f,5,6);
    w.select(s.base);
    // Fixed glazing with a contrasting safety band, rail and top sensor.
    s.panel(x,.097f,sill,3.63f,.103f,3.205f,{0x293737,Metal});
    for(int i=-2;i<=1;++i){
        float mid=x+(i+.5f)*.787f;
        s.plate(mid,.161f,sill+.051f,.755f,2.264f,
                {i==-1||i==0?0x182b31u:0x2d4147u,CarPaint});
        s.plate(mid,.177f,sill+1.104f,.755f,.087f,{0xe1e2dd,Panels});
    }
    s.panel(x,.177f,sill+2.316f,3.313f,.094f,.221f,zinc);
    s.panel(x,.234f,sill+2.38f,.203f,.053f,.067f,ink);
    s.plate(x,.158f,sill+2.537f,3.171f,.555f,deep);
    for(float sign:{-1.f,1.f}){
        float a=x+sign*1.84f;
        s.panel(a,.273f,sill,.493f,.46f,3.311f,stone);
        s.panel(a,.51f,1.313f,.354f,.027f,1.692f,{0xe0ded6,Panels});
        s.panel(a,.24f,4.098f,.582f,.421f,.864f,silver);
        s.panel(x+sign*1.589f,.182f,sill,.061f,.096f,2.32f,zinc);
    }
    s.panel(x,.393f,4.154f,3.898f,.666f,.804f,silver);
    plaque(w,s.at(x,.754f),s.along,3.814f,s.level+4.347f,.588f,CivicEntry);
    archedRoof(s,x,.106f,4.889f,1.697f,3.723f,.308f,{0x86a8a0,Metal});
    // Both stair cheeks and the shelter lie beyond the walking circle.
    // Keep this a facade, without a walkable stair or indoor route.
    w.select(s.base);
    s.panel(x,.582f,-.369f,edge*2,1.084f,sill+.369f,stone);
    for(int i=0;i<6;++i){
        float h=sill*(6-i)/6,d=1.263f+i*.287f;
        s.panel(x,d,-.453f,edge*2,.293f,h+.453f,stone);
        s.panel(x,d+.013f,h-.039f,edge*2+.024f,.313f,.04f,{0x9e998f,Granite});
    }
    float a=x-edge-.087f;
    s.panel(a,.988f,-.305f,.177f,1.891f,1.356f,wall);
    rail(s,s.pt(a,.228f,1.051f),s.pt(a,1.913f,1.051f),8,.768f);
    w.select(s.base,1);
    services::pipe(w,{s.pt(1.618f,.535f,3.799f),s.pt(2.191f,.301f,3.614f),
        s.pt(2.473f,.302f,3.621f),s.pt(2.518f,.224f,3.541f),s.pt(2.518f,.224f,-.361f)},.043f,pipe,7);
    for(float h:{.646f,1.627f,3.413f})s.panel(2.517f,.164f,h,.151f,.212f,.082f,zinc);
    P arm=s.pt(2.26f,.621f,3.676f);
    w.pole(s.pt(2.331f,.082f,3.52f),arm,.04f,zinc,6);
    w.pole(arm,arm+P{-s.along*.286f,-.082f},.081f,silver,8);
    // Outer handrail below the pickets, with three short wall brackets.
    w.pole(s.pt(a-.164f,.182f,.898f),s.pt(a-.164f,1.872f,.898f),.027f,silver,6);
    for(float d:{.229f,1.06f,1.831f})
        w.pole(s.pt(a-.087f,d,.823f),s.pt(a-.164f,d,.89f),.018f,seam,5);
    // Small building number and anonymous notices, without their contents.
    s.plate(x-1.84f,.542f,2.784f,.241f,.151f,{0x9c9d97,Metal});
    s.plate(x-1.84f,.542f,1.451f,.121f,.353f,{0x689578,Panels});
    s.plate(x+1.84f,.543f,1.352f,.317f,.244f,{0xc17543,Panels});
    s.panel(2.266f,.123f,1.707f,.422f,.105f,.396f,{0x344866,Panels});
    plaque(w,s.at(2.266f,.195f),s.along,.391f,s.level+1.758f,.261f,CivicNumber);
    // Winter and summer views both show this pale wall fitting above
    // the number. The freestanding receptacles are not part of it.
    s.panel(2.266f,.14f,2.215f,.379f,.165f,.293f,{0xd7d5d1,Panels});
    s.panel(2.266f,.146f,2.508f,.405f,.197f,.029f,silver);
    s.plate(2.269f,.232f,2.401f,.276f,.019f,seam);
    s.panel(2.469f,.19f,2.316f,.045f,.029f,.042f,zinc);
    s.plate(x-1.84f,.542f,2.349f,.298f,.347f,{0xb17034,Panels});
    s.plate(x-1.84f,.542f,1.914f,.287f,.211f,{0x4c7589,Panels});
    for(float j:{.159f,.507f,1.236f})s.plate(x+j,.195f,2.24f,.212f,j<.2f?.33f:.202f,wall);
    stairDetails(s);
}

// Road view from the south hides the short bench behind the side panel.
// Both backed seats run along the planter side, facing the centre aisle.
inline void shelterSeat(Wall s,float x,float d,float length,bool backed){
    auto& w=s.w;
    float foot[2][2];
    s.level=w.ground(s.at(x,d));
    for(int i=0;i<2;++i)for(int j=0;j<2;++j){
        foot[i][j]=w.ground(s.at(x+(i?1:-1)*.171f,d+(j?1:-1)*(length*.5f-.083f)));
        s.level=max(s.level,foot[i][j]-.075f);
    }
    constexpr Paint railMetal(0x736860,Steel), boards(0x62453a,Wood);
    w.select(s.base);
    w.box(s.at(x,d),s.along,.433f,length,s.level+.397f,.064f,backed?boards:Paint(0xa0846e,Wood));
    w.select(s.base,1);
    for(float off:{-.08f,.08f})
        w.box(s.at(x+off,d),s.along,.013f,length-.014f,s.level+.46f,.004f,{0x453633,Wood});
    if(backed){
        for(int i=0;i<2;++i)
            w.box(s.at(x+.192f+i*.014f,d),s.along,.046f,length,s.level+.532f+.148f*i,.14f,boards);
    }
    for(int j=0;j<2;++j){
        float z=d+(j?1:-1)*(length*.5f-.083f);
        for(int i=0;i<2;++i){
            float a=x+(i?1:-1)*.171f;
            float end=backed?(i?.846f:.642f):.409f;
            w.pole({s.at(a,z),foot[i][j]-.018f},s.pt(a,z,end),.027f,railMetal,4);
        }
        if(backed)w.pole(s.pt(x-.192f,z,.633f),s.pt(x+.18f,z,.633f),.027f,railMetal,5);
    }
}

inline void shelterBed(Wall s){
    auto& w=s.w;
    // Small raised bed beside the shelter, separate from the street
    // planting and from the island between the garage openings.
    constexpr float x=1.56f,d=1.95f;
    s.level=w.ground(s.at(x,d));
    for(float z:{.51f,d,3.4f})for(float a:{.95f,2.21f})
        s.level=max(s.level,w.ground(s.at(a,z))-.1f);
    w.select(s.base);
    w.box(s.at(x,d),s.along,1.43f,3.11f,s.level-.71f,1.04f,{0xd5d4cc,Granite});
    w.box(s.at(x,d),s.along,1.215f,2.92f,s.level+.326f,.021f,{0x515437,Plain});
    w.select(s.base,1);
    for(int i=0;i<5;++i){
        float a=x-.48f+.189f*i;
        s.plate(a,d+1.564f,.018f,.139f,.044f+.019f*(i%3),{0xb7ad9f,Granite});
    }
    // Compact, clipped crown. No extra tree instance or road barrier.
    V centre=s.at(x+.102f,d+.61f);
    w.pole({centre,s.level+.335f},{centre,s.level+1.02f},.077f,{0x544131,Bark},6);
    w.oval({centre,s.level+1.848f},.772f,1.052f,.75f,{0x395428,Plain},10,7);
    for(int i=0;i<28;++i){
        float a=i*2.4f,b=.074f*(i-13);
        P leaf=P{centre,s.level+1.848f+1.04f*sinf(b)}+P{dir(a)*(.751f*cosf(b)),0};
        P r{dir(a).left()*.184f,0},h{0,.255f,0};
        w.quad(leaf-r-h,leaf+r-h,leaf+r+h,leaf-r+h,{i%3?0x628c41u:0x73904bu,Twig},1,1);
    }
    for(int i=0;i<5;++i)
        station::sprayFan(w,s.pt(x,d-1.14f+.559f*i,.345f),.241f,.518f,6,i+24,false);
}

inline void waiting(Wall s){
    auto& w=s.w;
    constexpr float left=-1.978f,right=.752f,rear=.344f,front=3.507f;
    constexpr float turn=right-.603f,shoulder=1.835f;
    constexpr Paint aged(0xa49a8e,Steel),green(0x327772,CarPaint),light(0x458985,CarPaint);
    s.level=w.ground(s.at(-.613f,2.773f));
    // Retain the front line. The roof curls down at the north end
    // only. Curved ribs run from the high screen to the low eave.
    auto arc=[&](int k,float z){
        if(!k)return s.pt(left,z,2.438f);
        float a=pi*(k-1)/10.f;
        return s.pt(turn+.603f*sinf(a),z,shoulder+.603f*cosf(a));
    };
    w.select(s.base);
    for(int k=0;k<6;++k){
        P a=arc(k,rear),b=arc(k,front),c=arc(k+1,front),e=arc(k+1,rear);
        w.quad(a,b,c,e,light);
        w.quad(e,c,b,a,green);
        for(int i=0;i<=4;++i){
            float z=rear+(front-rear)*i*.25f;
            w.pole(arc(k,z),arc(k+1,z),i==0||i==4?.031f:.021f,i==4?aged:zinc,4);
        }
    }
    w.pole(arc(0,rear),arc(0,(rear+front)*.5f),.029f,zinc,4);
    w.pole(s.pt(left,rear,1.873f),arc(0,rear),.029f,zinc,4);
    w.pole(s.pt(left,.036f,1.873f),s.pt(left,rear,1.873f),.028f,zinc,4);
    for(float x:{left,right}){
        float low=x==left?1.03f:.934f,high=x==left?2.438f:shoulder;
        float start=x==left?(rear+front)*.5f:rear;
        const float mid=(start+front)*.5f;
        V along=s.along.left();
        const float gap=front-start;
        w.box(s.at(x,mid),along,gap,.023f,s.level+low,high-low,x==left?light:green);
        for(float z:{start,mid,front}){
            bool leg=z!=mid;
            V p=s.at(x,z);
            float h=w.ground(p);
            w.pole({p,leg?h-.023f:s.level+low},s.pt(x,z,high),leg?.031f:.022f,aged,4);
            if(leg){
                w.box(p,s.along,.129f,.115f,h-.013f,.052f,{0x605c55,Metal});
                w.pole({p,h+.039f},{p,h+.215f},.034f,{0x73655a,Steel},5);
            }
        }
        for(float h:{low,(low+high)*.5f,high})
            w.pole(s.pt(x,start,h),s.pt(x,front,h),.024f,aged,4);
    }
    shelterSeat(s,-1.632f,2.725f,1.269f,false);
    for(float d:{1.06f,2.644f})shelterSeat(s,.402f,d,1.307f,true);
    shelterBed(s);
}

inline bool elevation(World& w,const Feature& f,size_t k,float width,float ledge){
    if(!matches(w,f)||k<screen||k>bench)return false;
    auto s=frame(w,f,k);
    float top=ledge-s.level;
    float low=dressed(w,f,k)?-.64f:3.63f;
    w.select(s.base);
    s.plate(0,.037f,low,width,top-low,wall);
    w.select(s.base,1);
    for(float h=low+1.318f;h<top;h+=1.318f)s.plate(0,.048f,h,width,.021f,seam);
    w.select(s.base);
    if(k==screen){
        garageScreen(s,width,top,dressed(w,f,k));
    }else if(k==screen+1){
        slats(s,0,width-.439f,3.811f,top-.118f,22);
    }else if(k==garden||k==centre){
        float head=top-2.184f;
        curtain(s,0,width-.459f,.733f,head,5,7);
        w.select(s.base);
        s.panel(0,.138f,head+.148f,width,.201f,.502f,silver);
        if(k==garden)planters(s,width);
        else{
            upperName(s,width,head+.697f);
            notices(s,width,head);
            returnRail(s,width);
        }
    }else if(k==entrance){
        entry(s,width,top);
    }else if(k==bench){
        slats(s,0,width-.429f,3.14f,top-.58f,24);
        waiting(s);
    }else if(k==centre+1){
        w.select(s.base,1);
        for(int i=0;i<6;++i)
            s.plate(-width*.5f+.37f+i*.28f,.053f,.296f,.053f,.482f+.21f*cosf(i*4.f),
                    {0xaea699,Panels});
    }
    w.select(s.base);
    return true;
}
}
