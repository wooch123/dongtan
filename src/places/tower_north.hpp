#pragma once
#include "services.hpp"
#include "storefront.hpp"
#include "portals.hpp"
#if __has_include("../mobility/northshops.hpp")
#include "../mobility/northshops.hpp"
#endif

namespace village::places::tower {
using services::Wall;

// Only the bevel between the two surveyed rows. Keep the shop's own
// moving glass, pulls and sill clear of the wraps on the fixed panes.
inline void phoneChamfer(const Wall& s,const Front& f,const Feature& building){
    auto& w=s.w;
    const float edge=(building.pts[2]-building.pts[1]).len()*.5f;
    constexpr Paint coal(0x292831,Steel),rim(0xaaa69b,Metal),cloth(0x555666,Sunshade);
    w.select(s.base);
    s.panel(0,.16f,3.12f,2*edge,.26f,1.46f,{0x272934,Panels});
    s.panel(0,.305f,3.759f,2*edge-.13f,.072f,.212f,{0x383d4b,Steel});
    s.panel(-edge+.419f,.158f,.118f,.822f,.217f,3.002f,coal);
    // The paving falls away toward the north. Follow the slope below
    // the fixed light, ending short of the moving leaf and threshold.
    float left=-edge+.01f,right=f.jamb(-1)-.106f;
    float bottom=min(w.ground(s.at(left,.286f)),w.ground(s.at(right,.286f)))-s.level-.075f;
    bottom=min(bottom,-.23f);
    s.panel(left+.429f,.202f,bottom,.858f,.17f,.118f-bottom,{0x403636,Wood});
    float inner=left+.858f;
    s.panel((inner+right)*.5f,.18f,bottom,right-inner,.142f,.015f-bottom,coal);
    s.panel(edge-.084f,.172f,-.28f,.15f,.179f,3.40f,coal);
    // Shadow glass above the recessed door and narrow metal returns.
    s.plate(f.centre,.223f,2.684f,f.width,.424f,{0x2a3537,Panels});
    for(float side:{-1.f,1.f}){
        float x=f.jamb(side)+side*.109f;
        s.panel(x,.228f,.036f,.040f,.04f,3.076f,rim);
    }
    // A folded corner joins the existing west shade at its own sill
    // elevation. End at the seam instead of overlapping the west fabric.
    V west=building.pts[3]-building.pts[2],u=west.unit();
    V mid=building.pts[2]+west*.25f;
    Wall end{w,mid-u*3.67f,u,w.ground(mid)+.036f};
    auto fold=[&](const Wall& a,float x,const Wall& b,float y){
        P l=a.pt(x,1.129f,2.76f),r=b.pt(y,1.129f,2.76f);
        w.quad(a.pt(x,.29f,3.157f),l,r,b.pt(y,.29f,3.157f),cloth);
        w.quad(l,a.pt(x,1.129f,2.661f),b.pt(y,1.129f,2.661f),r,cloth);
        w.pole(l,r,.021f,rim,6);
    };
    fold(s,-edge+.052f,s,edge);
    fold(s,edge,end,0);
    w.select(s.base,1);
    // The upper colour return is visible from the west. Its lettering
    // and the extent of the upper tenant are not assigned here.
    s.panel(edge-.638f,.151f,4.602f,1.276f,.232f,.156f,{0x87aa79,Panels});
    s.panel(edge-.638f,.144f,4.758f,1.276f,.228f,.314f,{0x609593,Panels});
    s.plate(-edge+.411f,.274f,1.035f,.69f,.301f,{0x883655,Panels});
    s.plate(-edge+.608f,.274f,1.383f,.288f,.264f,{0xbab3af,Panels});
    float paper=(-edge+.876f+f.jamb(-1)-.158f)*.5f;
    s.plate(paper,.193f,.875f,.548f,.818f,{0xd2d0cb,Panels});
    s.plate(paper,.202f,1.471f,.473f,.046f,{0x776e7d,Panels});
    s.plate(paper,.202f,.914f,.488f,.258f,{0x8c96a3,Panels});
    w.select(s.base,2);
    for(float x:{-edge+.138f,edge-.079f})
        w.pole(s.pt(x,.28f,2.658f),s.pt(x,1.077f,2.78f),.016f,coal,6);
    s.plate(-edge+.034f,.273f,.123f,.018f,2.986f,{0x52505a,Steel});
    s.plate(-edge+.44f,.293f,.084f,.849f,.015f,{0x645348,Wood});
    for(int j=0;j<3;++j)
        s.plate(paper-.022f*j,.202f,1.374f-.061f*j,.425f-.044f*j,.015f,{0x65646a,Steel});
}

// North face, from east to west. Keep both original leaves and sill
// positions, including the inset at the phone shop's left-hand door.
inline void northShop(const Wall& s,const Front& f,bool pink){
    auto& w=s.w;
    constexpr Paint stone(0xcdada2,Granite),lip(0xcb538d,Steel),cream(0xeceaea,Panels),
                    shade(0x413034,Steel),bronze(0x795c49,Metal);
    float c=(f.left+f.right)*.5f;
    w.select(s.base);
    if(pink){
        s.panel(c,.168f,3.102f,7.45f,.257f,1.409f,stone);
        plaque(w,s.at(c,.326f),s.along,4.586f,s.level+3.372f,.771f,TowerPink);
        // Each top corner has three adjoining surfaces. The straight
        // returns meet the rolled edge at the exact ends of the arc.
        constexpr float run=2.542f,r=.56f,t=.144f,y=2.395f,z=.306f;
        for(float side:{-1.f,1.f}){
            float edge=c+side*run;
            auto at=[&](int j,float radius,float d){
                float a=.5f*pi*j/8;
                return s.pt(edge+side*radius*cosf(a),d,y+radius*sinf(a));
            };
            auto face=[&](P a,P b,P d,P e,Paint m){
                if(side>0)w.quad(a,b,d,e,m);else w.quad(e,d,b,a,m);
            };
            for(int j=0;j<8;++j){
                face(at(j,r,z),at(j,r+t,z),at(j+1,r+t,z),at(j+1,r,z),lip);
                face(at(j,r,.212f),at(j,r,z),at(j+1,r,z),at(j+1,r,.212f),shade);
                float x=edge+side*(r+t);
                P corner=s.pt(x,.288f,y+r+t);
                if(side>0)w.tri(at(j,r+t,.288f),corner,at(j+1,r+t,.288f),stone);
                else w.tri(at(j+1,r+t,.288f),corner,at(j,r+t,.288f),stone);
            }
            s.panel(edge+side*(r+t*.5f),.259f,-.345f,t,.094f,y+.345f,lip);
            s.panel(c+side*3.485f,.189f,-.345f,.477f,.198f,3.447f,stone);
        }
        s.panel(c,.259f,y+r,2*run,.094f,t,lip);
        w.select(s.base,1);
        s.panel(c+3.452f,.314f,3.356f,.293f,.072f,.351f,shade);
        s.plate(c+2.485f,.186f,1.141f,.725f,.869f,{0xdfdcd6,Panels});
        for(int i=0;i<3;++i)services::disc(s,c+2.29f+.189f*i,.194f,1.56f+.088f*(i%2),
                                           .096f,{i==1?0xcd9772u:0xbc718bu,Panels},10);
        w.select(s.base,2);
        for(int i=0;i<7;++i)s.plate(c+3.452f,.354f,3.385f+.044f*i,.245f,.017f,bronze);
    }else{
        // The gold lettering is a generic description, not a tenant ID.
        s.panel(-.894f,.164f,2.817f,5.228f,.266f,1.694f,cream);
        plaque(w,s.at(-.894f,.326f),s.along,4.852f,s.level+3.394f,.612f,TowerPhone);
        s.panel(2.575f,.166f,3.12f,1.685f,.261f,1.391f,{0x35343c,Steel});
        w.select(s.base,1);
        s.panel(-3.041f,.19f,-.282f,.786f,.189f,3.136f,cream);
        s.panel(1.655f,.204f,-.29f,.152f,.152f,3.148f,cream);
        s.plate(.695f,.183f,.53f,1.381f,1.771f,{0xc5c8ca,Panels});
        s.plate(.695f,.189f,1.966f,1.07f,.037f,bronze);
        w.select(s.base,2);
        for(int i=0;i<4;++i){
            s.plate(-3.041f,.291f,.291f+.563f*i,.674f,.505f,{0x352e2c,Panels});
            s.plate(-3.041f,.298f,.362f+.563f*i,.553f,.125f,{i%2?0x997054u:0xbe985bu,Steel});
        }
        for(int i=0;i<7;++i)
            services::disc(s,.695f+.32f*cosf(2.4f*i),.20f,1.365f+.183f*sinf(2.4f*i),
                           .132f,{i%2?0x738872u:0xbd9686u,Panels},9);
    }
    // A shallow stone riser follows each fixed pane, not the door.
    w.select(s.base,1);
    for(float side:{-1.f,1.f}){
        float outer=side<0?f.left:f.right;
        float inside=f.jamb(side)+side*.093f;
        float mid=(outer+inside)*.5f,span=fabsf(outer-inside);
        s.panel(mid,.205f,-.393f,span,.148f,.469f,pink?stone:cream);
        s.plate(mid,.285f,.031f,span,.022f,pink?bronze:shade);
    }
}

#if __has_include("../mobility/northshops.hpp")
// In the verge beyond the last crossing post, facing the parked cars.
// Take the normal from the actual kerb, not from the distant shop wall.
struct NorthVerge {
    V box,u,trunk;
    explicit NorthVerge(const mobility::northshops::Lane& lane):
        box(lane.kerb(20.33f,-1,.682f)),
        u((lane.kerb(20.38f,-1)-lane.kerb(20.28f,-1)).unit()),
        trunk(lane.kerb(23.68f,-1,.70f)){}
};

inline void cabinet(const Wall& s){
    auto& w=s.w;
    constexpr Paint alloy(0x999fa9,Steel),joint(0x484c55,Metal),edge(0xb6b9be,Metal);
    w.select(s.base,1);
    auto body=[&](float h,float width,float depth,float height,Paint m){
        w.box(s.base,s.along,width,depth,s.level+h,height,m);
    };
    body(-.209f,1.69f,.817f,.39f,{0x938d80,Granite});
    body(.181f,1.603f,.716f,.055f,joint);
    body(.236f,1.559f,.674f,1.378f,alloy);
    body(1.614f,1.59f,.695f,.018f,joint);
    body(1.632f,1.619f,.716f,.043f,edge);
    s.panel(0,.341f,.25f,1.231f,.017f,1.346f,{0x9299a3,Steel});
    for(float x:{-.624f,.624f})s.plate(x,.352f,.253f,.015f,1.341f,joint);
    for(int i=0;i<8;++i){
        float x=(i-3.5f)*.195f;
        float z=i==0||i==7?.345f:.357f;
        for(float y:{.328f,1.004f}){
            s.plate(x,z,y,.119f,.514f,{0x555c65,Steel});
            w.select(s.base,2);
            for(int j=0;j<14;++j){
                float h=y+.008f+.036f*j;
                w.quad(s.pt(x-.061f,z+.021f,h),s.pt(x+.061f,z+.021f,h),
                       s.pt(x+.061f,z+.004f,h+.022f),s.pt(x-.061f,z+.004f,h+.022f),edge);
            }
            w.select(s.base,1);
        }
    }
    w.select(s.base,2);
    for(float x:{-.568f,.568f}){
        for(float h:{.298f,.916f,1.533f})services::disc(s,x,.358f,h,.018f,joint,8);
        s.panel(x*.751f,.361f,1.613f,.091f,.034f,.034f,joint);
    }
    // Bleached top coat and a darker, irregular lower seam.
    for(int i=0;i<7;++i)
        s.plate(-.647f+.216f*i,.416f,.038f,.182f,.032f+.021f*(i%3),
                {i%2?0x736d62u:0x827b6du,Granite});
}

inline void northVerge(World& w){
    const mobility::northshops::Lane lane(w);
    NorthVerge pad(lane);
    V a=pad.u*.527f;
    w.block(pad.box-a,pad.box+a,.419f);
    cabinet({w,pad.box,-pad.u,w.ground(pad.box)});
    // Use a single deciduous crown without advancing the RNG or
    // painting a second pavement mask over the continuous guide.
    V base=pad.trunk;
    float h=w.ground(base);
    Pose m;
    m.x={pad.u*6.65f,0};m.y={0,7.42f,0};m.z={pad.u.left()*6.36f,0};
    m.p={base,h-.024f};m.shade=.98f;m.tint=1.03f;
    w.grove.push_back({m,0});
    w.block(base,base,.172f);
    w.select(base,1);
    // The corner pavement slopes in both directions. Seat the frame on
    // the ground at each mitre so the uphill rail is not buried halfway.
    auto rim=[&](int i,bool inner,float y){
        V p=base+pad.u*((i==0||i==3?-1:1)*(inner?.513f:.56f))+
                 pad.u.left()*((i<2?-1:1)*(inner?.398f:.447f));
        return P{p,w.ground(p)+y};
    };
    const Paint iron(0x574f45,Steel);
    for(int i=0;i<4;++i){
        int j=(i+1)%4;
        w.quad(rim(i,false,.046f),rim(j,false,.046f),rim(j,true,.046f),rim(i,true,.046f),iron);
        for(bool in:{false,true})
            w.quad(rim(i,in,-.06f),rim(j,in,-.06f),rim(j,in,.046f),rim(i,in,.046f),iron);
    }
}
#endif
}
