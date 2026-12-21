#pragma once
#if __has_include("../mobility/taxi_rank.hpp")
#include "../mobility/taxi_rank.hpp"

namespace village::places::iplaza {
// West footway near the civic centre. The rank axis points north, the
// second coordinate here is distance inland from the opposite kerb.
inline void crossingFurniture(World& w,const mobility::northshops::TaxiRank& r){
    const V n=r.line.u,west=n.left();
    auto at=[&](float t,float x){return r.at(t,-19.4f-x);};
    constexpr Paint dark(0x312e30,Steel),edge(0x888681,Metal);
    auto cabinet=[&](V p,float y){
        constexpr Paint guard(0x2d2b2c,Steel),yellow(0xeebc49,Metal);
        w.select(p,1);
        w.box(p,n,.782f,.492f,y-.019f,.854f,guard);
        // Slanted strips end at the corners of the base.
        for(float sign:{-1.f,1.f}){
            V a=p-west*(.25f*sign),b=p+n*(.395f*sign);
            for(float x:{-.373f,-.109f,.155f})
                w.quad({a+n*x,y+.052f},{a+n*(x+.118f),y+.829f},
                       {a+n*(x+.237f),y+.829f},{a+n*(x+.119f),y+.052f},yellow);
            for(float x:{-.243f,.001f})
                w.quad({b+west*x,y+.052f},{b+west*(x+.116f),y+.829f},
                       {b+west*(x+.236f),y+.829f},{b+west*(x+.12f),y+.052f},yellow);
        }
        w.box(p,n,.804f,.51f,y+.835f,.048f,yellow);
        w.box(p,n,.557f,.432f,y+.883f,.91f,{0x4a4847,Steel});
        w.box(p,n,.609f,.482f,y+1.793f,.045f,{0x686560,Steel});
        w.select(p,2);
        w.box(p-west*.221f,n,.502f,.013f,y+.923f,.831f,dark);
        w.box(p-west*.23f,n,.48f,.014f,y+.935f,.807f,{0x565350,Steel});
        w.box(p-west*.245f-n*.18f,n,.022f,.021f,y+1.268f,.133f,edge);
        for(int j=0;j<3;++j)
            w.box(p-west*.24f,n,.272f,.011f,y+1.569f+.036f*j,.015f,dark);
    };
    auto redCase=[&](V p,float y){
        constexpr Paint red(0xc63439,Metal),lip(0x972639,Metal);
        w.select(p,1);
        w.box(p,n,.43f,.46f,y-.021f,.097f,lip);
        w.box(p,n,.27f,.282f,y+.076f,.299f,red);
        w.box(p,n,.45f,.38f,y+.375f,.606f,red);
        // Rolled crown above the narrow foot. No lettering or assigned use.
        auto arch=[&](int i,float x){
            float a=i*pi/6;
            return P{p+n*(.225f*cosf(a))+west*x,y+.981f+.145f*sinf(a)};
        };
        for(int i=0;i<6;++i){
            w.quad(arch(i,-.19f),arch(i+1,-.19f),arch(i+1,.19f),arch(i,.19f),red);
            for(float x:{-.19f,.19f})
                w.tri({p+west*x,y+.981f},arch(i,x),arch(i+1,x),red);
        }
        w.select(p,2);
        for(float x:{-.072f,.072f})
            w.pole({p+n*x-west*.189f,y+.869f},{p+n*x-west*.20f,y+.869f},.026f,{0xd8c6b6,Metal},6);
        w.box(p,n,.455f,.39f,y+.397f,.025f,lip);
    };
    auto vent=[&](V p,float y){
        constexpr Paint grey(0xb9b8af,Steel),face(0xd3d0c4,Metal),slat(0x767471,Steel);
        w.select(p,1);
        w.box(p,n,1.015f,.526f,y-.024f,.182f,{0x777672,Granite});
        w.box(p,n,.959f,.475f,y+.158f,.815f,grey);
        w.box(p,n,.99f,.51f,y+.973f,.035f,face);
        for(float off:{-.233f,.233f}){
            V q=p+n*off-west*.241f;
            w.box(q,n,.458f,.016f,y+.182f,.761f,face);
            w.select(p,2);
            for(int i=0;i<10;++i)
                w.box(q-west*.012f,n,.356f,.012f,y+.241f+i*.063f,.023f,slat);
            w.select(p,1);
        }
    };

    // All four installations are scenery beyond the playable disc.
    // Leave the crossing, tactile guide and bike lane unobstructed.
    V a=at(34.56f,1.42f),b=at(35.55f,1.42f),c=at(36.86f,1.42f);
    if(a.len()>radius+.5f)cabinet(a,w.ground(a));
    if(b.len()>radius+.34f)redCase(b,w.ground(b));
    if(c.len()>radius+.59f)vent(c,w.ground(c));

    V foot=at(44.38f,2.78f),hub=at(43.31f,1.565f);
    if(foot.len()<=radius+.34f||hub.len()<=radius+1.55f)return;
    float y=w.ground(foot);
    constexpr Paint stem(0x493636,Steel),arm(0x75544c,Steel);
    w.select(foot,1);
    w.box(foot,n,.348f,.348f,y-.024f,.154f,dark);
    w.pole({foot,y+.13f},{foot,y+2.47f},.048f,stem,8);
    w.pole({foot,y+2.36f},{foot,y+2.49f},.068f,arm,8);
    V d=(foot-hub).unit();
    P joint{hub+d*.175f,y+3.111f};
    w.pole({foot,y+2.448f},joint,.034f,arm,7);
    w.pole(joint,{hub,y+3.032f},.032f,arm,7);
    w.pole({hub,y+3.032f},{hub,y+2.799f},.035f,arm,7);
    w.pole({hub,y+2.809f},{hub,y+2.907f},.134f,{0xd1c7b6,Metal},8,.91f);

    // Eight shallow scallops, each split at the raised centre of the hem.
    const P peak{hub,y+2.826f};
    auto rim=[&](int k){
        float angle=k*pi/8;
        V ray=d*cosf(angle)+d.left()*sinf(angle);
        return P{hub+ray*(k%2?1.301f:1.46f),y+(k%2?2.368f:2.294f)};
    };
    for(int j=0;j<8;++j){
        P l=rim(2*j),m=rim(2*j+1),h=rim((2*j+2)%16);
        Paint cloth(j%2?0x633f40u:0x6e4847u,Sunshade);
        w.tri(peak,m,l,cloth);
        w.tri(peak,h,m,cloth);
        w.select(foot,2);
        w.pole({hub,y+2.78f},{l.flat(),l.y-.014f},.012f,stem,5);
        w.select(foot,1);
    }
}
}
#endif
