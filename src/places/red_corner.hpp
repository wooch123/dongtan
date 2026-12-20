#pragma once
#include "services.hpp"
#include "portals.hpp"

namespace village::places::redcorner {
using services::Wall;
inline constexpr Paint red(0xb92e31,Panels),dark(0x343332,Steel),edge(0xafafa5,Steel),
                       stone(0xd7c8b9,Granite),dust(0x8f7467,Granite),smoke(0x475453,Glass);

// The inventory covers the whole development. Only this unlinked low
// street building has been checked, not the tower or the garage beyond.
inline bool matches(const World& w,const Feature& f){
    return w.localBuildings&&f.id==124&&f.name.empty()&&f.type=='B'&&
           f.use==3999&&f.levels==1&&f.pts.size()==4;
}

// Origin at the shared red corner. Face the road (negative run to
// the south) or the side walk (positive run towards the garage).
inline V run(const Feature& f,bool north){
    V c=f.pts[0];
    return (north?f.pts[1]-c:c-f.pts[3]).unit();
}
inline Wall side(World& w,const Feature& f,bool north){
    return {w,f.pts[0],run(f,north),w.ground(f.pts[0])};
}

inline void courses(const Wall& s,float start,float end,float cap){
    auto& w=s.w;
    const float len=end-start,mid=(end+start)*.5f;
    w.select(s.base);
    s.plate(mid,.024f,-.44f,len,cap+.44f,stone);
    // Carry the stone facing over the existing grey edge capping.
    w.box(s.at(mid,.103f),s.along,len,.174f,s.level+3.338f,cap-3.338f,stone);
    s.panel(mid,.097f,cap,len,.216f,.069f,edge);
    int n=max(3,int(roundf(len/.815f)));
    float pitch=len/n;
    w.select(s.base,1);
    for(int i=0;i<n;++i){
        float x=start+(i+.5f)*pitch;
        if(i)s.plate(x-pitch*.5f,.201f,3.352f,.014f,cap-3.354f,dust);
        for(float h=3.589f+(i%2)*.36f;h<cap-.02f;h+=.72f)
            s.plate(x,.201f,h,pitch-.022f,.014f,dust);
    }
    for(int i=0;i<=n;i+=3)
        s.panel(start+.045f+(len-.09f)*i/n,.076f,cap+.054f,.034f,.036f,.264f,edge);
    s.panel(mid,.076f,cap+.292f,len,.045f,.044f,edge);
}

inline void office(const Wall& s,float width,bool north){
    auto& w=s.w;
    float x=width*(north?.5f:-.5f),pane=width-.568f;
    w.select(s.base);
    s.panel(x,.103f,-.304f,width,.147f,1.104f,red);
    s.panel(x,.127f,2.35f,width,.238f,.988f,red);
    s.panel(x,.172f,2.318f,width,.137f,.056f,dark);
    s.plate(x,.082f,.794f,pane,1.527f,smoke);
    for(float sign:{1.f,-1.f})
        s.panel(x+sign*(width*.5f-.142f),.102f,.787f,.284f,.159f,1.573f,red);
    // Only the painted name. No phone or advertising text.
    float label=x-(north?.25f:.67f);
    plaque(w,s.at(label,.274f),s.along,1.474f,s.level+2.491f,.661f,
           north?RedSide:RedName);
    w.select(s.base,1);
    for(int i=-1;i<=1;++i){
        float p=x+i*pane*.25f;
        s.panel(p,.124f,.793f,.036f,.082f,1.55f,dark);
        if(!i&&!north){
            s.panel(p,.187f,.08f,.018f,.034f,.73f,{0x672128,Steel});
            for(float k:{-.083f,.083f})s.panel(p+k,.217f,.674f,.023f,.069f,.406f,edge);
        }
    }
    for(float h:{.789f,2.284f})s.panel(x,.133f,h,pane,.064f,.047f,dark);
    s.panel(x,.13f,-.289f,width,.169f,.359f,dust);
    w.select(s.base,2);
    for(int i=0;i<4;++i){
        float p=x+pane*(i-1.5f)*.25f;
        s.plate(p,.102f,.986f,pane*.128f,.083f,{0xbeb7a6,Panels});
        s.plate(p,.107f,.954f,pane*.13f,.012f,{0x9f9883,Steel});
    }
    // Irregular darker paint along the sill and two short drip edges.
    for(int i=0;i<19;++i){
        float p=x+width*((i+.5f)/19-.5f);
        s.plate(p,.188f,.074f,width*.051f,.024f+.027f*(i%4),{i%3?0x912e2du:0x993636u,Panels});
    }
    for(float k:{-1.f,1.f})s.plate(x+k*(width*.5f-.099f),.19f,1.813f,.061f,.493f,
                                  {0x9e2927,Panels});
}

// The two runs do not meet at a right angle. Join the outer skins
// at their actual intersection without laying another sheet over either.
inline void fold(const Wall& s,V returning,float roof){
    auto& w=s.w;
    w.select(s.base);
    V a=-s.along.left(),b=-returning.left();
    auto cap=[&](float d,float bottom,float top,Paint m){
        float lo=s.level+bottom,hi=s.level+top;
        V p=s.base+a*d,q=s.base+b*d,tip=s.base+(a+b)*(d/(1+dot(a,b)));
        w.quad({p,lo},{tip,lo},{tip,hi},{p,hi},m);
        w.quad({tip,lo},{q,lo},{q,hi},{tip,hi},m);
        w.quad({p,hi},{tip,hi},{q,hi},{s.base,hi},m);
    };
    cap(.177f,-.304f,.8f,red);
    cap(.182f,.8f,2.318f,red);
    cap(.241f,2.318f,2.35f,dark);
    cap(.246f,2.35f,3.338f,red);
    cap(.190f,3.338f,roof,stone);
    cap(.205f,roof,roof+.069f,edge);
}

inline void east(const Wall& s,float span,float roof){
    auto& w=s.w;
    courses(s,-span,0,roof);
    office(s,5.06f,false);
    // Fixed panes only. The foliage and pavement clutter do not establish
    // another usable entrance, or a particular legal floor or unit.
    constexpr float widths[]={2.78f,3.26f,4.76f};
    float right=-5.15f;
    for(int j=0;j<4;++j){
        float len=j<3?widths[j]:span+right-.077f;
        float x=right-len*.5f;
        right-=len+.077f;
        w.select(s.base);
        s.panel(x,.086f,-.289f,len,.137f,.497f,dust);
        s.plate(x,.061f,.202f,len-.276f,2.272f,j<2?smoke:Paint(0x576267,Glass));
        for(float sign:{-1.f,1.f})
            s.panel(x+sign*(len*.5f-.066f),.07f,.105f,.14f,.131f,2.403f,stone);
        s.panel(x,.11f,2.447f,len,.183f,.891f,j==3?dark:j==2?stone:Paint(0xe8e3da,Panels));
        if(j==0)plaque(w,s.at(x,.232f),s.along,2.359f,s.level+2.578f,.657f,RedFood);
        if(j==1)s.panel(x,.195f,2.956f,len-.192f,.081f,.195f,dark);
        w.select(s.base,1);
        int count=j<2?2:3;
        for(int i=1;i<count;++i)s.panel(x+len*(float(i)/count-.5f),.105f,.196f,
                                       .047f,.071f,2.263f,j==2?edge:dark);
        if(j<2){
            float half=(len-.113f)*.5f;
            Paint cloth(j?0xd8565cu:0x7d4247u,Sunshade);
            w.quad(s.pt(x-half,.214f,2.521f),s.pt(x-half,.898f,2.359f),
                   s.pt(x+half,.898f,2.359f),s.pt(x+half,.214f,2.521f),cloth,half*2,.704f);
            s.panel(x,.899f,2.262f,half*2,.033f,.109f,cloth);
            for(float side:{-1.f,1.f}){
                float a=x+side*(half-.048f);
                w.pole(s.pt(a,.18f,2.101f),s.pt(a,.89f,2.284f),.018f,dark,6);
            }
        }else if(j==2){
            for(float side:{-1.f,1.f})s.plate(x+side*.938f,.149f,1.171f,.747f,.432f,
                                               {0xd7d1bb,Panels});
        }else{
            s.panel(x,.145f,.028f,len-.274f,.092f,.642f,{0x43535b,Panels});
            s.plate(x,.22f,2.832f,len*.57f,.246f,{0xb04a41,Panels});
        }
    }
}

// Pale returns on the first bay beside the corner window. The conduits
// turn into the wall. They do not continue over the neighbouring entrance.
inline void northSide(const Wall& s,float span,float roof){
    auto& w=s.w;
    courses(s,0,span,roof);
    office(s,3.671f,true);
    w.select(s.base,1);
    s.panel(4.55f,.08f,-.22f,1.732f,.103f,.422f,dust);
    for(int i=0;i<6;++i){
        float x=3.881f+i*.241f,top=2.58f+.083f*(i%2);
        services::pipe(w,{s.pt(x,.03f,top),s.pt(x,.203f,top),
            s.pt(x,.264f,top-.082f),s.pt(x,.264f,.617f),
            s.pt(x,.213f,.54f),s.pt(x,.029f,.54f)},.045f,{i%3?0xd1c9aeu:0xb6b79eu,Metal},7);
    }
    for(float h:{.814f,2.27f})s.panel(4.48f,.171f,h,1.694f,.069f,.068f,dark);
    float len=span-5.682f,x=5.46f+len*.5f;
    s.plate(x,.065f,.103f,len,2.322f,smoke);
    for(int i=-2;i<=2;++i)s.panel(x+i*(len*.25f),.104f,.038f,.06f,.056f,2.447f,edge);
    s.panel(x,.107f,2.421f,len,.129f,.64f,{0x988d7f,Granite});
    s.panel(x,.092f,-.267f,len,.156f,.404f,dust);
    w.select(s.base,2);
    for(float k:{-.33f,0.f,.33f}){
        P tip=s.pt(x+len*k,.393f,2.79f);
        w.pole(s.pt(x+len*k,.122f,3.014f),tip,.018f,dark,6);
        w.pole(tip,tip+P{0,-.127f,0},.049f,edge,7,2.06f);
    }
}
}
