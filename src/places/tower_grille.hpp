#pragma once
#include "portals.hpp"
#include "rolling_bin.hpp"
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
// A supplies the blue meter, its guard and the tactile turn. Retain the
// former bin position as a reference when the wheeled prop takes over.
struct GrilleVerge {
    V bin,mast,tree,u;
    explicit GrilleVerge(const mobility::northshops::Lane& lane):
        bin(lane.kerb(39.73f,-1,.644f)),mast(lane.kerb(37.78f,-1,.559f)),
        tree(lane.kerb(33.54f,-1,.692f)),u(-lane.frame(38.755f).u){}
};

inline void postFoot(const Wall& s){
    auto& w=s.w;
    constexpr Paint iron(0x30282a,Metal),face(0x6e6060,Metal),collar(0x413538,Steel);
    w.select(s.base,1);
    w.box(s.base,s.along,.401f,.404f,s.level-.09f,.174f,{0x747065,Granite});
    // Close the exposed horizontal annuli. The old pair of open tubes
    // showed the stone through both steps of the flange when seen above.
    auto band=[&](float outer,float inner,float low,float high,Paint side,Paint top){
        auto point=[&](int j,float r,float h){
            float a=j*(2*pi/16);
            return s.pt(r*cosf(a),r*sinf(a),h);
        };
        for(int i=0;i<16;++i){
            int j=(i+1)%16;
            P a=point(i,outer,high),b=point(j,outer,high);
            w.quad(point(i,outer,low),point(j,outer,low),b,a,side);
            w.quad(a,b,point(j,inner,high),point(i,inner,high),top);
        }
    };
    band(.184f,.121f,.084f,.128f,iron,face);
    band(.127f,.104f,.128f,.195f,collar,iron);
    w.select(s.base,2);
    // Only the two fasteners on the street side can be distinguished.
    for(float x:{-.109f,.109f}){
        const P head=s.pt(x,.11f,.151f);
        for(int i=0;i<6;++i){
            auto edge=[&](int j){
                float a=(j%6)*pi/3;
                return s.pt(x+.018f*cosf(a),.11f+.018f*sinf(a),.151f);
            };
            const P a=edge(i),b=edge(i+1),rise{0,.023f,0};
            w.quad(a-rise,b-rise,b,a,iron);
            w.tri(head,a,b,{0x877d74,Steel});
        }
    }
    // Uneven light patches on the collar and moss in the slab seam.
    for(int i:{2,3,5,6}){
        float a=i*pi/8.f;
        auto mark=[&](float t,float h){return s.pt(.129f*cosf(t),.129f*sinf(t),h);};
        w.tri(mark(a-.12f,.153f),mark(a+.111f,.146f),mark(a+.031f,.179f),
              {0x887e76,Metal});
    }
    for(float side:{-1.f,1.f})
        w.tri(s.pt(.178f*side,.188f,.086f),s.pt(.064f*side,.191f,.086f),
              s.pt(.168f*side,.118f,.086f),{0x4c5031,Plain});
    for(int j=0;j<5;++j){
        const float x=.017f*(j-2),h=j%2?.103f:.078f;
        P root=s.pt(x,.211f,.014f),tip=s.pt(2*x,.221f+.009f*(j%3),h);
        P d{s.along*.027f,.008f};
        w.quad(tip-d,tip+d,root+d,root-d,{j%2?0x86a755u:0x5b813au,Twig},1,1);
    }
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
    postFoot(s);
    w.select(s.base,1);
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

inline void vergeFixtures(World& w,const GrilleVerge& verge){
#if !__has_include("../mobility/tower_bin.hpp")
    w.block(verge.bin-verge.u*.074f,verge.bin+verge.u*.074f,.273f);
    services::wheelBin({w,verge.bin,verge.u,w.ground(verge.bin)},
                       {{0x565961,Plain},{0x424657,Plain},{0x898f97,Steel},
                        {0xdf7840,Plain},{0xee8f55,Plain}});
#endif
    w.block(verge.mast,verge.mast,.184f);
    w.block(verge.tree,verge.tree,.162f);
    flutedPost({w,verge.mast,verge.u,w.ground(verge.mast)});
}

inline void grilleStreet(World& w){
    mobility::northshops::Lane lane(w);
    GrilleVerge verge(lane);
    vergeFixtures(w,verge);
    Pose m;
    m.x={verge.u*5.7f,0};m.y={0,7.42f,0};m.z={verge.u.left()*5.37f,0};
    m.p={verge.tree,w.ground(verge.tree)-.021f};m.shade=.96f;m.tint=1.035f;
    w.grove.push_back({m,0});
}
#endif
}
