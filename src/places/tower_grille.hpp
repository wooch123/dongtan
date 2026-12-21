#pragma once
#include "portals.hpp"
#include "services.hpp"
#if __has_include("../mobility/northshops.hpp")
#include "../mobility/northshops.hpp"
#endif

namespace village::places::tower {
using services::Wall;

// Wall measured from the start of the folded lobby bay. Keep the
// original closed collision line even where the screen looks transparent.
inline void grille(const Wall& s,float bay){
    auto& w=s.w;
    constexpr Paint iron(0x222029,Steel),black(0x171820,Panels),hinge(0x545159,Steel),
                    rim(0x403f47,Steel),smoke(0x384149,Glass),stone(0x776958,Granite);
    constexpr float start=4.47f,jamb=5.54f;
    float width=bay-jamb-.042f,c=jamb+width*.5f;
    w.select(s.base);
    plaque(w,s.at(4.02f,.723f),s.along,.385f,s.level+1.404f,.247f,TowerNumber);
    // The name is over the dark reveal, not over the shop grille.
    s.panel((start+jamb)*.5f,.146f,-.248f,jamb-start,.224f,4.846f,{0x17171f,Plain});
    s.panel((start+jamb)*.5f,.35f,3.161f,jamb-start,.251f,1.437f,{0x262738,Steel});
    plaque(w,s.at((start+jamb)*.5f,.496f),s.along,1.04f,s.level+3.653f,.354f,EinsteinTitle);
    s.panel(c,.144f,-.248f,width,.202f,4.846f,black);
    s.panel(c,.266f,3.108f,width,.179f,1.49f,iron);
    s.panel(c,.356f,3.512f,width-.117f,.083f,.648f,black);
    plaque(w,s.at(c,.418f),s.along,width-.158f,s.level+3.591f,.486f,TowerGrille);
    // Three lights of glazing, with concertina bars in front of the
    // two outside panes. The centre is a fixed reflective pane.
    float pitch=(width-.165f)/3;
    for(int i=0;i<3;++i){
        float x=c+(i-1)*pitch;
        s.plate(x,.253f,.257f,pitch-.16f,2.158f,i==1?smoke:Paint(0x202631,Glass));
        s.plate(x,.255f,2.476f,pitch-.16f,.31f,{0x37383a,Panels});
    }
    for(int i=0;i<4;++i)s.panel(c+(i-1.5f)*pitch,.285f,-.24f,.165f,.108f,3.348f,iron);
    w.select(s.base,1);
    s.panel(c,.34f,3.031f,width,.112f,.077f,rim);
    s.panel(c,.284f,.084f,width,.081f,.124f,rim);
    for(int i=0;i<4;++i){
        float x=c+(i-1.5f)*pitch;
        s.panel(x,.368f,1.907f,.121f,.081f,.36f,hinge);
        for(float h:{1.889f,2.267f})s.panel(x,.375f,h,.151f,.12f,.027f,black);
        s.panel(x,.343f,.069f,.146f,.011f,.098f,stone);
    }
    for(float sign:{-1.f,1.f}){
        float x=c+pitch*sign,span=pitch-.19f;
        for(int j=0;j<=8;++j)
            s.plate(x+span*(j/8.f-.5f),.28f,.23f,.016f,2.192f,rim);
        for(float h:{.223f,2.405f})s.panel(x,.284f,h,span+.016f,.047f,.026f,hinge);
    }
    w.select(s.base,2);
    for(float sign:{-1.f,1.f}){
        float x=c+pitch*sign,dx=(pitch-.19f)/8;
        for(int i=0;i<8;++i)for(int j=0;j<6;++j){
            float a=x+(i-4)*dx,b=a+dx,h=.291f+j*.337f;
            auto link=[&](float l,float r,float z){
                w.quad(s.pt(l-.007f,z,h),s.pt(l+.007f,z,h),
                       s.pt(r+.007f,z,h+.337f),s.pt(r-.007f,z,h+.337f),hinge);
            };
            link(a,b,.292f);link(b,a,.303f);
        }
    }
    for(int i=0;i<4;++i){
        float x=c+(i-1.5f)*pitch;
        for(float a:{-.048f,0.f,.048f})s.plate(x+a,.415f,1.907f,.009f,.36f,black);
        w.tri(s.pt(x-.075f,.427f,2.294f),s.pt(x+.075f,.427f,2.294f),
              s.pt(x,.372f,2.352f),hinge);
    }
    // Dull vertical seams in the return and discoloured cill edges.
    for(float x:{4.64f,5.34f})s.plate(x,.264f,.13f,.015f,2.974f,rim);
    s.plate((start+jamb)*.5f,.265f,.126f,jamb-start,.032f,stone);
    for(int i=0;i<3;++i)s.plate(c-pitch,.318f,.397f+.117f*i,.505f,.087f,{0xa09a97,Panels});
}

#if __has_include("../mobility/northshops.hpp")
// Ground all three pieces on the south kerb. A supplies the blue meter,
// its guard, the edge strip and the tactile turn in front of the door.
struct GrilleVerge {
    V bin,mast,tree,u;
    explicit GrilleVerge(const mobility::northshops::Lane& lane):
        bin(lane.kerb(39.73f,-1,.644f)),mast(lane.kerb(37.78f,-1,.559f)),
        tree(lane.kerb(33.54f,-1,.692f)),u(-lane.frame(38.755f).u){}
};

inline void wheelBin(const Wall& s){
    auto& w=s.w;
    constexpr Paint body(0x565961,Plain),shadow(0x424657,Plain),lip(0x898f97,Steel),
                    lid(0xdf7840,Plain),rubber(0x25252a,Plain);
    w.select(s.base,1);
    auto corner=[&](int i,bool top){
        return s.pt((i==0||i==3?-1:1)*(top?.267f:.202f),
                    (i<2?1:-1)*(top?.26f:.197f),top?.91f:.124f);
    };
    for(int i=0;i<4;++i){
        int j=(i+1)%4;
        w.quad(corner(i,false),corner(j,false),corner(j,true),corner(i,true),i%2?shadow:body);
    }
    auto box=[&](float h,float span,float depth,float height,Paint m){
        w.box(s.base,s.along,span,depth,s.level+h,height,m);
    };
    box(.896f,.576f,.579f,.067f,lip);
    box(.963f,.551f,.56f,.052f,lid);
    box(1.015f,.477f,.486f,.026f,{0xee8f55,Plain});
    for(float sign:{-1.f,1.f}){
        V wheel=s.at(sign*.229f,.141f);
        float h=w.ground(wheel)+.128f;
        V axis=s.along*sign;
        w.pole({wheel-axis*.034f,h},{wheel+axis*.034f,h},.108f,rubber,10);
        Wall hub{w,wheel,axis.left(),h};
        services::disc(hub,0,.034f,0,.108f,rubber,10);
        services::disc(hub,0,.036f,0,.044f,lip,8);
    }
    w.select(s.base,2);
    s.panel(0,.294f,.933f,.447f,.03f,.048f,shadow);
    for(float side:{-1.f,1.f}){
        s.panel(.172f*side,.286f,.94f,.049f,.069f,.064f,lid);
        s.plate(.17f*side,.325f,.941f,.019f,.009f,lip);
    }
    // A worn sticker, without the small address or any identifying text.
    w.quad(s.pt(-.141f,.242f,.651f),s.pt(.103f,.242f,.651f),
           s.pt(.103f,.256f,.815f),s.pt(-.141f,.256f,.815f),{0xb9bab8,Panels});
}

inline void flutedPost(const Wall& s){
    auto& w=s.w;
    constexpr Paint brown(0x433236,Steel),dark(0x292126,Metal),cap(0x756467,Metal),
                    shaft(0xacaeb2,Metal);
    auto rod=[&](float lo,float hi,float r,Paint m){
        w.pole(s.pt(0,0,lo),s.pt(0,0,hi),r,m,10);
    };
    w.select(s.base);
    rod(.139f,1.973f,.111f,brown);
    rod(1.936f,7.76f,.072f,shaft);
    w.pole(s.pt(0,0,7.21f),s.pt(0,1.954f,7.937f),.042f,dark,7);
    w.box(s.at(0,2.191f),s.along,.275f,.674f,s.level+7.918f,.092f,dark);
    w.box(s.at(0,2.191f),s.along,.226f,.562f,s.level+7.902f,.016f,shaft);
    w.select(s.base,1);
    w.box(s.base,s.along,.401f,.404f,s.level-.09f,.174f,{0x747065,Granite});
    rod(.084f,.151f,.171f,dark);
    rod(.151f,.195f,.139f,cap);
    rod(1.937f,1.997f,.145f,dark);
    rod(1.997f,2.043f,.125f,cap);
    rod(3.89f,3.967f,.093f,shaft);
    for(float side:{-1.f,1.f}){
        w.pole(s.pt(0,0,3.928f),s.pt(side*.845f,0,3.928f),.013f,shaft,5);
        w.pole(s.pt(0,.025f,2.764f),s.pt(side*.169f,.066f,2.94f),.019f,shaft,5);
    }
    w.select(s.base,2);
    for(int j=0;j<12;++j){
        V foot=s.at(.112f*cosf(j*pi/6),.112f*sinf(j*pi/6));
        w.pole({foot,s.level+.195f},{foot,s.level+1.937f},.009f,cap,4);
    }
    s.plate(0,.08f,2.105f,.102f,.142f,{0xbec7cd,Steel});
    s.plate(0,.084f,2.107f,.1f,.027f,{0x285477,Steel});
}

inline void grilleStreet(World& w){
    mobility::northshops::Lane lane(w);
    GrilleVerge verge(lane);
    w.block(verge.bin-verge.u*.074f,verge.bin+verge.u*.074f,.273f);
    w.block(verge.mast,verge.mast,.184f);
    w.block(verge.tree,verge.tree,.162f);
    wheelBin({w,verge.bin,verge.u,w.ground(verge.bin)});
    flutedPost({w,verge.mast,verge.u,w.ground(verge.mast)});
    Pose m;
    m.x={verge.u*5.7f,0};m.y={0,7.42f,0};m.z={verge.u.left()*5.37f,0};
    m.p={verge.tree,w.ground(verge.tree)-.021f};m.shade=.96f;m.tint=1.035f;
    w.grove.push_back({m,0});
}
#endif
}
