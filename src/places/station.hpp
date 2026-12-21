#pragma once
#include "services.hpp"
#include "portals.hpp"
#if __has_include("../mobility/station_cabs.hpp")
#include "../mobility/station_cabs.hpp"
#endif

namespace village::places::station {
using services::Wall;

inline bool matches(const World& w,const Feature& f,size_t k){
    if(!w.localBuildings||f.type!='B'||f.id!=86||f.use!=3104||f.levels!=2||
       f.pts.size()!=9||(k!=6&&k!=7))return false;
    V d=f.pts[8]-f.pts[7],wing=f.pts[7]-f.pts[6];
    return d.len()>20.6f&&d.len()<20.9f&&d.unit().x>.93f&&d.unit().z<-.27f&&
           wing.len()>9.3f&&wing.len()<9.7f&&wing.unit().z>.90f;
}

// Fractions measured from the west end of the dispatch face. One jamb
// between pairs of vehicles, never a post between two uses of one door.
struct Opening {float left,right;};
inline constexpr Opening bays[]={{.020f,.373f},{.405f,.748f},{.791f,.971f}};
inline constexpr float entry=.694f;
// Visual depth shared with the sloping deck. The threshold stays closed.
inline constexpr float hallDepth=11.35f;
inline constexpr Paint stone(0xbab6b1,Panels),zinc(0x92989b,Steel),
                       slate(0x3b4753,Steel),seal(0x333539,Metal);

inline float foot(const Wall& s,float x,float z=0){
    return s.w.ground(s.at(x,z))-s.level;
}

inline void drain(const Wall& s,float x,float top){
    auto& w=s.w;
    const float low=foot(s,x,.17f)+.11f;
    s.panel(x,.147f,top-.16f,.25f,.264f,.242f,zinc);
    services::pipe(w,{s.pt(x,.218f,top-.154f),s.pt(x,.218f,low+.166f),
                   s.pt(x,.244f,low+.094f),s.pt(x,.335f,low)},.069f,{0xb4b2a9,Steel});
    w.select(s.base,2);
    for(float t:{.12f,.51f,.86f}){
        float y=low+(top-low)*t;
        s.panel(x,.165f,y,.184f,.148f,.04f,seal);
        w.pole(s.pt(x,.218f,y),s.pt(x,.218f,y+.04f),.077f,zinc,8);
    }
    w.select(s.base,1);
}

// A pale rectangle is visible behind the right lane in June. Keep the
// opaque wall behind it. Neither rear access nor parked cars are implied.
inline void rearReflection(const Wall& s,float mid,float width){
    const float y=foot(s,mid)+.29f,r=width*.368f;
    constexpr float back=-hallDepth;
    s.plate(mid,back+.032f,y,r*2,2.53f,{0x232c2a,Plain});
    s.plate(mid,back+.063f,y+.16f,r*1.88f,1.31f,{0x505b60,Plain});
    s.plate(mid,back+.063f,y+1.51f,r*1.88f,.76f,{0x414a3e,Plain});
    s.w.select(s.base,1);
    s.plate(mid,back+.087f,y+1.18f,r*1.84f,.22f,{0x919a99,Plain});
    s.plate(mid-r*.22f,back+.093f,y+.37f,r*1.41f,.08f,{0x656e70,Plain});
    s.plate(mid,back+.087f,y+1.87f,r*1.87f,.067f,{0x31372e,Plain});
    s.w.select(s.base);
}

// The closed winter fronts show red sectional doors. Model the summer
// position: narrow guides at each jamb and sections tucked overhead.
inline void portal(const Wall& s,float l,float r,float head,int bay){
    auto& w=s.w;
    constexpr float rear=-hallDepth;
    const float mid=(l+r)*.5f,width=r-l;
    const float low=min(min(foot(s,l),foot(s,r)),min(foot(s,l,rear),foot(s,r,rear)))-.48f;
    w.select(s.base);
    s.plate(mid,rear,low,width,head-low,{0x14171a,Plain});
    if(bay==2)rearReflection(s,mid,width);
    w.quad(s.pt(l,.061f,head),s.pt(r,.061f,head),s.pt(r,rear,head),s.pt(l,rear,head),seal);
    for(float side:{-1.f,1.f}){
        float x=mid+side*width*.5f;
        V facing=-s.along.left()*side;
        // Keep the reveals brighter than the back of the hall without
        // adding light sources in front of the windscreens.
        constexpr float split=-3.85f;
        w.face(s.at(x,(.061f+split)*.5f),facing,.061f-split,s.level+low,head-low,{0x5c5a55,Panels});
        w.face(s.at(x,(split+rear)*.5f),facing,split-rear,s.level+low,head-low,{0x333337,Plain});
        Wall post{w,s.at(x,split),facing,s.level};
        post.panel(0,.052f,low,.37f,.122f,head-low,{0x55524e,Panels});
        post.plate(0,.129f,low,.365f,foot(s,x)+.49f-low,{0x373636,Plain});
        post.plate(0,.13f,head-.239f,.365f,.19f,seal);
        s.panel(x-side*.037f,.014f,low,.075f,.106f,head-low,{0x853832,Steel});
        w.select(s.base,1);
        float a=x-side*.070f;
        s.panel(a,-.129f,low,.081f,.19f,head-low,seal);
        for(int i=1;i<6;++i){
            float y=head-.58f*i;
            if(y>foot(s,x)+.13f)s.panel(a,-.052f,y,.097f,.085f,.065f,zinc);
        }
        w.select(s.base);
    }
    w.select(s.base,1);
    if(bay==0){
        // The paired colour strips are visible on the left reveal.
        Wall side{w,s.at(l,-1.812f),s.along.left(),s.level};
        float h=foot(s,l)+1.05f;
        side.plate(0,.012f,low,3.16f,h-low,{0x847957,Panels});
        side.plate(0,.014f,h,3.16f,.067f,{0x8c3832,Panels});
        side.plate(0,.014f,h+.075f,3.16f,.086f,{0x26465f,Panels});
        side.plate(0,.023f,low,3.16f,h-.88f-low,{0x363832,Plain});
        // Only the dark silhouette and small patches above the colour bands
        // are clear. Do not model a second door into the building.
        side.plate(.39f,.048f,low,.82f,h+1.11f-low,{0x1d2021,Plain});
        for(float x:{-1.22f,-.91f,-.54f})
            side.plate(x,.034f,h+.293f,.212f,.307f,{0x333539,Plain});
        Wall inner{w,s.at(l,-5.64f),s.along.left(),s.level};
        inner.plate(0,.017f,low,3.2f,h-low,{0x514c38,Plain});
        inner.plate(0,.017f,h,3.2f,.067f,{0x582b26,Plain});
        inner.plate(0,.017f,h+.075f,3.2f,.086f,{0x223242,Plain});
    }
    // Recessed cross rails and narrow ceiling lenses, all non-emissive.
    for(float z:{-3.85f,-7.37f}){
        s.panel(mid,z,head-.134f,width-.244f,.208f,.134f,{0x26282b,Metal});
        s.panel(mid,z+.072f,head-.14f,width-.242f,.052f,.022f,{0x504f49,Steel});
    }
    for(float z:{-4.92f,-8.58f}){
        s.panel(mid,z,head-.068f,width*.53f,.143f,.068f,seal);
        w.quad(s.pt(mid-width*.244f,z+.042f,head-.077f),s.pt(mid+width*.244f,z+.042f,head-.077f),
               s.pt(mid+width*.244f,z-.042f,head-.077f),s.pt(mid-width*.244f,z-.042f,head-.077f),
               {0x787b77,Plain});
    }
    for(int i=0;i<4;++i){
        float z=-.30f-i*.378f;
        w.box(s.at(mid,z),s.along,width-.22f,.365f,s.level+head-.129f,.101f,
              {i==0?0x893833u:0x593334u,Steel});
    }
    w.select(s.base,2);
    for(float dx:{-.263f,.263f}){
        V point=s.at(mid+width*dx,-2.107f);
        w.pole({point,s.level+head-.089f},{point,s.level+head},.091f,zinc,8,.62f);
        w.pole({point,s.level+head-.089f},{point,s.level+head-.103f},.091f,
               {0xd5d4c7,Steel},8,.07f);
    }
    for(float x:{l+.19f,r-.19f}){
        services::pipe(w,{s.pt(x,-.086f,head-.64f),s.pt(x,-.086f,head-.33f),
                      s.pt(x,-.118f,head-.245f),s.pt(x,-.22f,head-.177f),
                      s.pt(x,-1.81f,head-.177f)},.025f,zinc,6);
    }
}

// Raised, slanted numerals. Keep the small horizontal gaps in the feet
// as geometry rather than spending another atlas cell or a light.
inline void digits(const Wall& s,float start,float z,float base,float scale){
    auto& w=s.w;
    auto pt=[&](float x,float y,float d){
        return s.pt(start+scale*(x+.37f*y),z+scale*d,base+y*scale);
    };
    const Paint red(0xc72b32,Panels),edge(0x7f2028,Steel);
    auto bar=[&](float x,float y,float dx,float dy){
        float r=x+dx,t=y+dy;
        w.quad(pt(x,y,0),pt(r,y,0),pt(r,t,0),pt(x,t,0),red);
        w.quad(pt(x,y,-.087f),pt(r,y,-.087f),pt(r,y,0),pt(x,y,0),edge);
        w.quad(pt(x,t,0),pt(r,t,0),pt(r,t,-.087f),pt(x,t,-.087f),edge);
        w.quad(pt(x,y,-.087f),pt(x,y,0),pt(x,t,0),pt(x,t,-.087f),edge);
        w.quad(pt(r,y,0),pt(r,y,-.087f),pt(r,t,-.087f),pt(r,t,0),edge);
    };
    for(float x:{0.f,.397f,1.365f}){
        for(int i=0;i<3;++i)bar(x,i*.067f,.328f,.049f);
        if(x<1)bar(x,.201f,.328f,.425f);
    }
    auto circle=[&](int i,float radius,float depth){
        float a=2*pi*i/18;
        return pt(1.253f+cosf(a)*radius,.589f+.913f*sinf(a)*radius,depth);
    };
    for(int i=0;i<18;++i){
        w.quad(circle(i,.44f,0),circle(i+1,.44f,0),circle(i+1,.129f,0),circle(i,.129f,0),red);
        for(float r:{.129f,.44f})w.quad(circle(i,r,0),circle(i,r,-.087f),
            circle(i+1,r,-.087f),circle(i+1,r,0),edge);
    }
    // Sloping lower stroke of the nine behind the ring.
    w.quad(pt(1.365f,.201f,-.012f),pt(1.693f,.201f,-.012f),
           pt(1.693f,.59f,-.012f),pt(1.365f,.388f,-.012f),red);
}

inline void crest(const Wall& s,float x,float z,float h,float r){
    const Paint brass(0xc2963a,Steel);
    services::disc(s,x,z,h,r,{0x8f672a,Metal},12);
    services::disc(s,x,z+.019f,h,r*.78f,brass,10);
    for(float side:{-1.f,1.f})for(int i=0;i<3;++i){
        float y=h+(.13f+.225f*i)*r;
        P a=s.pt(x+side*r*.47f,z,y),b=s.pt(x+side*r*(1.56f+.29f*i),z,y+r*.43f);
        s.w.quad(a,b,b+P{0,r*.16f,0},a+P{0,r*.165f,0},brass);
    }
}

inline void dispatch(const Wall& s,float span,float roof){
    auto& w=s.w;
    // One level head across the three doorways. Follow the highest
    // threshold so the grade never cuts into the west opening.
    float high=foot(s,0);
    for(int i=1;i<=20;++i)high=max(high,foot(s,span*i/20));
    float head=high+3.92f;
    const float cap=max(roof+.36f,head+2.12f),band=cap-head;
    w.select(s.base);
    // Return the top to the old roof line. Its standard fascia would
    // sit just 2 mm in front of the blue panels and bury the top rib.
    w.box(s.at(span*.5f,-.224f),s.along,span,.18f,s.level+roof-.071f,cap-roof+.062f,stone);
    float end=0;
    for(int i=0;i<4;++i){
        float next=i==3?span:bays[i].left*span;
        float bottom=min(foot(s,end),foot(s,next))-.58f;
        s.panel((end+next)*.5f,-.031f,bottom,next-end,.184f,head-bottom,
                i==3?slate:stone);
        w.select(s.base,1);
        for(float y=head-.72f;y>bottom;y-=.72f)
            s.plate((end+next)*.5f,.074f,y,next-end,.014f,{0x655f5c,Metal});
        if(i==1||i==2){
            const float x=(end+next)*.5f;
            s.plate(x,.089f,bottom,next-end-.012f,foot(s,x)+.175f-bottom,{0x726f6a,Panels});
            s.plate(x,.098f,foot(s,x)+.175f,next-end-.012f,.018f,{0x565657,Metal});
        }
        if(i==3)break;
        end=bays[i].right*span;
        portal(s,next,end,head,i);
        w.select(s.base);
    }
    w.select(s.base);
    s.panel(span*.5f,-.04f,head,span,.202f,band,stone);
    // The left edge of the blue-grey cladding slopes down to the right.
    auto split=[&](float t){return span*(.48f-.078f*t);};
    auto edge=[&](float t,float x,float z){return s.pt(x,z,head+band*t);};
    w.quad(edge(0,split(0),.153f),edge(0,span,.153f),edge(1,span,.153f),edge(1,split(1),.153f),slate);
    w.quad(edge(0,split(0),.061f),edge(0,split(0),.153f),edge(1,split(1),.153f),edge(1,split(1),.061f),seal);
    w.quad(edge(1,split(1),.153f),edge(1,span,.153f),edge(1,span,.061f),edge(1,split(1),.061f),slate);
    w.quad(edge(0,span,.153f),edge(0,span,.044f),edge(1,span,.044f),edge(1,span,.153f),seal);
    for(int i=0;i<7;++i)
        s.panel(span*(.047f+i*.055f),.082f,head+band*.379f,.174f,.088f,band*.375f,slate);
    float logo=min(1.36f,.46f*band);
    digits(s,span*.465f,.314f,head+.452f*band,logo);
    float h=min(.515f,.168f*band),line=head+.505f*band;
    plaque(w,s.at(span*.765f,.232f),s.along,4.07f,s.level+line,h,BansongName);
    plaque(w,s.at(span*.803f,.232f),s.along,2.497f,s.level+line+h+.032f,h*.89f,BansongOffice);
    crest(s,span*.924f,.23f,line+.67f*h,min(.45f,.143f*band));
    w.select(s.base,1);
    for(int i=1;i<12;++i){
        float t=i/12.f,x=split(t);
        s.panel((span+x)*.5f,.158f,head+t*band,span-x,.052f,.024f,{0x53606c,Steel});
    }
    for(int i=1;i<=8;++i){
        float x=i*span*.053f;
        s.plate(x,.07f,head,.013f,band,{0x827e7b,Metal});
    }
    for(float t:{.29f,.8f})s.plate(span*.234f,.075f,head+t*band,span*.468f,.012f,zinc);
    for(float t:{.176f,.478f,.785f}){
        float x=t*span,y=head+.196f*band;
        s.panel(x,.224f,y,.329f,.311f,.122f,seal);
        s.plate(x,.39f,y+.022f,.253f,.065f,{0xc7d4cf,Steel});
    }
    drain(s,span*.3905f,head+.232f*band);
    drain(s,span*.010f,head+.224f*band);
#if __has_include("../mobility/station_cabs.hpp")
    mobility::stationCabs::install(w,s.base,s.along,span,hallDepth);
#endif
}

// The small entrance is on the return, facing across the yard, not
// a fourth red door on the dispatch face. Its canopy turns up in a roll.
inline void returnWall(const Wall& s,float span,float roof){
    auto& w=s.w;
    float x=entry*span,y=foot(s,x,.184f);
    float base=min(min(foot(s,.04f),foot(s,x)),foot(s,span))-.58f;
    float crown=min(roof-.40f,y+3.81f),spring=crown-.574f;
    const Paint glass(0x18373b,CarPaint),inox(0xa5aaac,Steel);
    w.select(s.base);
    s.plate(span*.5f,.0f,base,span,roof-base,stone);
    for(int i=0;i<2;++i){
        float a=i?x:span*.21f;
        float bottom=max(crown+.23f,roof-1.82f);
        if(roof-bottom<.53f)continue;
        float width=i?1.39f:2.39f;
        s.panel(a,.051f,bottom,width,.112f,roof-.35f-bottom,inox);
        s.plate(a,.12f,bottom+.06f,width-.114f,roof-.477f-bottom,glass);
        s.plate(a,.131f,bottom+.36f,width-.114f,.048f,inox);
        for(int j=1;j<(i?2:4);++j)
            s.plate(a+width*(float(j)/(i?2:4)-.5f),.133f,bottom+.05f,.047f,.32f,inox);
    }
    // Segmented green-grey glazing below the lower roof of the wing.
    float broad=span*.233f,low=foot(s,broad)+.275f,wide=span*.379f;
    float rise=max(2.42f,spring-low-.38f);
    s.panel(broad,.061f,low,wide,.131f,rise,glass);
    for(int i=0;i<=3;++i)
        s.panel(broad+wide*(i/3.f-.5f),.136f,low,.082f,.048f,rise,inox);
    for(int i=0;i<=5;++i)
        s.panel(broad,.137f,low+rise*i/5-.04f,wide,.054f,.082f,inox);
    const float l=x-1.036f,r=span-.18f;
    s.panel(x,.089f,y-.18f,1.713f,.176f,2.567f,seal);
    s.plate(x,.192f,y+.017f,1.552f,2.286f,glass);
    for(float side:{-.786f,0.f,.786f})
        s.panel(x+side,.207f,y,.041f,.046f,2.305f,zinc);
    s.panel(x,.211f,y+2.012f,1.60f,.033f,.042f,zinc);
    float win=x+1.724f;
    s.panel(win,.088f,y+.49f,1.395f,.191f,1.866f,seal);
    s.plate(win,.196f,y+.582f,1.238f,1.643f,glass);
    s.panel(win,.194f,y+.49f,1.396f,.179f,.055f,inox);

    const Paint cover(0x727b82,Cladding);
    float back=spring-.21f;
    for(auto [a,b]:{std::pair{l,x-.855f},std::pair{x+.857f,win-.699f},std::pair{win+.699f,r}}){
        float footY=min(foot(s,a),foot(s,b))-.31f;
        s.panel((a+b)*.5f,.092f,footY,b-a,.303f,back-footY,cover);
    }
    // The rolled eave has a distinct front return and side ribs.
    auto bend=[&](float t,float at,float radius){
        return s.pt(at,.161f+radius*cosf(t),spring+radius*sinf(t));
    };
    for(int i=0;i<8;++i){
        float a=i*pi/16,b=(i+1)*pi/16;
        w.quad(bend(a,l,.574f),bend(a,r,.574f),bend(b,r,.574f),bend(b,l,.574f),zinc);
        for(float edge:{l,r})
            w.quad(bend(a,edge,.494f),bend(a,edge,.574f),bend(b,edge,.574f),bend(b,edge,.494f),cover);
    }
    w.box(s.at((l+r)*.5f,.42f),s.along,r-l,.60f,s.level+back,spring-back,cover);
    // The red header is on the street-facing end, perpendicular to the
    // side glass. Keep the lower opening free under the projecting hood.
    const Wall end{w,s.at(l,.54f),-s.along.left(),s.level};
    float title=back-.414f;
    end.panel(0,.012f,title,1.067f,.113f,.419f,{0xe7dfd4,Panels});
    end.panel(0,.006f,back,1.067f,.127f,.209f,cover);
    plaque(w,end.at(0,.091f),end.along,1.032f,s.level+title+.016f,.388f,BansongDoor);
    w.select(s.base,1);
    for(float side:{-.084f,.084f})
        w.pole(s.pt(x+side,.257f,y+.875f),s.pt(x+side,.257f,y+1.339f),.016f,inox,6);
    for(int j=0;j<=8;++j){
        float at=l+(r-l)*j/8;
        for(int i=0;i<8;++i)w.quad(bend(i*pi/16,at-.009f,.583f),bend(i*pi/16,at+.009f,.583f),
            bend((i+1)*pi/16,at+.009f,.583f),bend((i+1)*pi/16,at-.009f,.583f),seal);
    }
    for(int j=1;j<7&&base+.848f*j<roof;++j)s.plate(l*.5f,.016f,base+.848f*j,l,.015f,zinc);
}
}
