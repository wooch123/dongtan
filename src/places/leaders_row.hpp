#pragma once
#include "rolling_bin.hpp"
#if __has_include("../mobility/northshops.hpp")
#include "../mobility/northshops.hpp"
#endif

namespace village::places::leaders {
using services::Wall;

// The blue stacks move between photographs. Keep a short return next
// to the case and one under the brown cover, never on a door mat.
inline void cases(World& w,V p,V u,int count){
    Wall s{w,p,u,w.ground(p)};
    constexpr Paint rim(0x315f92,Plain),inside(0x101e32,Plain);
    w.block(p-u*.037f,p+u*.037f,.17f);
    for(int j=0;j<count;++j){
        float h=.241f*j;
        const Paint color((j&1)?0x254f7eu:0x1b3560u,Plain);
        w.select(p,1);
        w.box(p,u,.346f,.296f,s.level+h,.211f,color);
        w.box(p,u,.368f,.32f,s.level+h+.211f,.030f,rim);
        w.select(p,2);
        s.plate(0,.154f,h+.135f,.135f,.041f,inside);
        for(float x:{-.138f,-.076f,.076f,.138f})
            s.panel(x,.151f,h+.008f,.012f,.015f,.196f,rim);
        s.plate(0,.156f,h+.027f,.27f,.056f,{0x324a6c,Grate});
    }
    // The dark lip and cross piece hide the solid top when seen from above.
    w.box(p,u,.323f,.28f,s.level+count*.241f,.006f,inside);
    w.box(p,u,.017f,.283f,s.level+count*.241f+.006f,.009f,rim);
}

inline void returnDuct(const Wall& s,float x,float height){
    auto& w=s.w;
    const Paint skin(0xaaaead,Steel),ring(0xd0d1cc,Steel);
    w.select(s.base,1);
    services::pipe(w,{s.pt(x,.24f,height),s.pt(x,.54f,height),
        s.pt(x,.63f,height+.033f),s.pt(x,.697f,height+.096f),
        s.pt(x,.73f,height+.194f),s.pt(x,.73f,height+.567f),
        s.pt(x,.765f,height+.681f),s.pt(x,.841f,height+.75f),
        s.pt(x,.955f,height+.779f),s.pt(x,1.046f,height+.779f)},.118f,skin,10);
    services::disc(s,x,1.047f,height+.779f,.115f,{0x242930,Plain},10);
    w.select(s.base,2);
    for(float h:{height+.219f,height+.364f,height+.531f})
        w.pole(s.pt(x,.73f,h),s.pt(x,.73f,h+.023f),.126f,ring,10);
    w.pole(s.pt(x,1.022f,height+.779f),s.pt(x,1.052f,height+.779f),.127f,ring,10);
}

// June, immediately to the left of the ramp. The pale cover and the
// paired ends are visible, but their function and hidden route are not.
inline void pierCover(const Wall& s,float x){
    auto& w=s.w;
    constexpr Paint enamel(0xd3d0bf,Steel),edge(0x888679,Metal),red(0x88443a,Metal);
    w.select(s.base,1);
    s.panel(x,.289f,-.073f,.381f,.044f,.754f,enamel);
    s.panel(x,.294f,.681f,.408f,.062f,.032f,{0xe3dece,Steel});
    s.panel(x,.285f,1.126f,.227f,.033f,.249f,edge);
    s.plate(x,.306f,1.139f,.204f,.224f,enamel);
    s.panel(x-.024f,.315f,1.213f,.017f,.021f,.078f,{0x514f48,Metal});
    services::disc(s,x,.316f,.461f,.104f,red,12);
    w.pole(s.pt(x-.076f,.323f,.461f),s.pt(x+.076f,.323f,.461f),.043f,edge,8);
    for(float side:{-1.f,1.f}){
        const float tap=x+side*.071f;
        w.pole(s.pt(tap,.334f,.461f),s.pt(tap,.371f,.461f),.04f,red,8);
        services::disc(s,tap,.372f,.461f,.04f,red,8);
        services::disc(s,tap,.374f,.461f,.027f,{0x382e2e,Metal},8);
    }
    w.select(s.base,2);
    for(float side:{-1.f,1.f}){
        s.plate(x+side*.167f,.315f,.038f,.009f,.616f,{0xb6b2a3,Steel});
        s.plate(x+.103f,.312f,1.243f+side*.074f,.014f,.039f,edge);
    }
}

// Two June views show the notice case in front of the jamb. Keep it
// against the shop here, separate from the kerb meter and the pipe cover.
inline void noticeCase(const Wall& s,float pier){
    auto& w=s.w;
    const float x=pier-.393f;
    const V front=s.at(x,.364f);
    const float foot=w.ground(front)-s.level;
    constexpr Paint enamel(0xd8dad6,Steel),edge(0x939899,Metal),paper(0xe9e7dd,Panels);
    w.select(s.base,1);
    w.box(s.at(x,.232f),s.along,.331f,.224f,s.level+foot-.021f,1.365f,enamel);
    s.panel(x,.279f,foot+1.344f,.344f,.170f,.026f,paper);
    s.panel(x,.301f,foot-.017f,.344f,.126f,.080f,edge);
    s.panel(x,.346f,foot+.286f,.295f,.012f,.899f,{0xc9cdca,Steel});
    s.plate(x,.356f,foot+.661f,.266f,.286f,paper);
    s.plate(x,.359f,foot+.662f,.266f,.026f,{0x49765b,Panels});
    // The menu is represented only by the frame, colour fields and
    // broad plate shapes. No text, brand or photographs.
    const float m=pier-.022f;
    s.panel(m,.284f,1.516f,.520f,.046f,.682f,{0xd4cebf,Steel});
    s.plate(m,.312f,1.542f,.485f,.628f,{0xbc8a76,Panels});
    s.plate(m,.316f,2.101f,.485f,.069f,paper);
    for(float side:{-1.f,1.f}){
        const float a=m+side*.114f,h=1.808f+side*.052f;
        services::disc(s,a,.317f,h,.118f,{0xd5c4b2,Panels},12);
        services::disc(s,a,.320f,h,.093f,{side<0?0x745348u:0x955943u,Panels},12);
    }
    w.select(s.base,2);
    for(float side:{-1.f,1.f})for(int j=0;j<3;++j){
        const float a=x+side*.083f,h=foot+.969f+j*.053f;
        s.plate(a,.355f,h,.061f,.018f,{0x494f50,Metal});
        s.panel(a,.357f,h+.016f,.067f,.014f,.009f,enamel);
    }
    for(int i=0;i<3;++i)
        s.plate(x,.360f,foot+.719f+i*.074f,i==1?.214f:.176f,.020f,
                {i==0?0x9c5047u:0x575355u,Panels});
    s.plate(x-.133f,.356f,foot+.329f,.007f,.238f,edge);
    s.plate(x+.133f,.356f,foot+.436f,.006f,.114f,edge);
    w.block(front-s.along*.172f,front+s.along*.172f);
}

// The cream strip on the lower glazing is separate from the notice on
// the pier. Fit it to the fixed pane, behind the blue cases and clear of
// the leaf. The round shapes describe the layout, not the menu text.
inline void windowStrip(const Wall& s,float left,float right){
    const float width=min(1.68f,right-left);
    if(width<1.2f)return;
    const float x=right-width*.5f;
    constexpr Paint rim(0x24232a,Steel),paper(0xd9cfb9,Panels);
    s.w.select(s.base,1);
    // The existing mullion ends at .208 and the glass collision at .219.
    s.panel(x,.210f,.189f,width,.004f,.865f,rim);
    s.plate(x,.214f,.221f,width-.052f,.772f,paper);
    s.plate(x,.215f,.196f,width-.032f,.012f,{0x858181,Steel});
    for(int j=0;j<3;++j)for(float side:{-1.f,1.f}){
        const float a=x+side*width*.25f,h=.352f+j*.254f;
        const float bowl=a-width*.123f;
        services::disc(s,bowl,.216f,h,.098f,{0x373133,Panels},8);
        s.plate(bowl,.218f,h+.009f,.124f,.041f,
                {j==1?0xb77956u:0xb79872u,Panels});
        s.plate(a+width*.072f,.217f,h+.010f,width*.196f,.022f,{0x847568,Panels});
        s.plate(a+width*.055f,.217f,h-.040f,width*.162f,.013f,{0xb4a694,Panels});
    }
}

// The timber shade and pale return share the last model bay. They are
// finishes only, with no new lease boundary, lettering or second entry.
inline void shopEnd(const Wall& s,float bay){
    auto& w=s.w;
    float left=-bay*.5f+.157f,split=-.23f,right=bay*.5f-.15f;
    float x=(left+split)*.5f,r=(split+right)*.5f;
    constexpr Paint wood(0x5b453b,Wood),trim(0xb8b3a9,Steel),cream(0xdad6c8,Panels);
    w.select(s.base);
    s.panel(x,.173f,3.10f,split-left,.29f,1.402f,wood);
    s.panel(r,.178f,3.10f,right-split,.31f,1.402f,cream);
    s.panel(r,.392f,2.915f,right-split,.544f,.177f,{0xa8a59c,Steel});
    s.panel(0,.158f,4.514f,bay-.25f,.30f,.151f,{0x57595a,Steel});
    // Both returns stop outside the existing leaf. Only the visible
    // fixtures on the jamb are modelled, without identifying their use.
    s.panel(split-.062f,.199f,-.115f,.128f,.136f,3.214f,cream);
    const float pier=right-.309f;
    s.panel(pier,.198f,-.115f,.606f,.145f,3.028f,cream);
    // Each faded strip has its own area on the fabric, not a decal.
    const float a=left+.06f,b=split-.049f;
    // The old pavement climbs toward the lip. Adjust the cloth pitch
    // rather than moving either sill or the attachments on the wall.
    float lift=0;
    for(float l:{a,x,b})for(float z:{1.07f,1.21f,1.35f})
        lift=max(lift,w.ground(s.at(l,z))-s.level-.13f);
    auto roof=[&](float l,float h){return s.pt(l,.325f+h,3.136f-h*(.406f-lift));};
    for(int i=0;i<12;++i){
        float l=a+(b-a)*i/12,f=a+(b-a)*(i+1)/12;
        const Paint shade(i%3==1?0x907569u:0x806458u,Sunshade);
        w.quad(roof(l,0),roof(l,1),roof(f,1),roof(f,0),shade);
    }
    s.panel((a+b)*.5f,1.329f,2.643f+lift,b-a,.044f,.089f,{0x72584f,Sunshade});
    w.select(s.base,1);
    for(float l:{a,b}){
        w.pole(roof(l,0),roof(l,1),.019f,trim,6);
        w.pole(s.pt(l,.212f,2.49f),s.pt(l,1.292f,2.68f+lift),.019f,trim,6);
    }
    s.plate(r,.676f,2.93f,right-split-.04f,.032f,{0x827b71,Steel});
    s.panel(pier,.316f,2.502f,.247f,.111f,.046f,{0x45464a,Steel});
    s.plate(pier,.284f,2.35f,.166f,.141f,{0xbfb8a8,Panels});
    s.plate(pier+.023f,.284f,2.28f,.082f,.07f,{0xcac4b7,Panels});
    pierCover(s,pier);
    noticeCase(s,pier);
    windowStrip(s,left+.22f,split-.71f);
    w.select(s.base,1);
    for(float edge:{a,b})
        s.panel(edge,.316f,3.037f,.066f,.111f,.121f,trim);
    for(float y:{3.28f,3.56f,3.85f,4.17f,4.35f})
        s.plate(x,.327f,y,split-left-.02f,.017f,{0x43352d,Wood});
    for(int j=0;j<9;++j){
        float at=split+.12f+.222f*j;
        s.plate(at,.341f,3.12f,.102f+.037f*(j%3),.053f+.032f*(j%4),{0xc5bca9,Panels});
    }
    w.select(s.base,2);
    for(int i=1;i<12;++i){
        float l=a+(b-a)*i/12;
        P t=roof(l,0),z=roof(l,1);
        t.y+=.008f;z.y+=.008f;
        w.pole(t,z,.009f,{0xab9382,Sunshade},4);
    }
    // Blue cases sit under the shade against the side of the display.
    cases(w,s.at(-.795f,.436f),s.along,3);
#if !__has_include("../mobility/leaders_bins.hpp")
    // Only older builds need the two fixed bins and their collision lines.
    for(int i:{0,1}){
        V p=s.at(bay*.5f-(i?.118f:.73f),i?.72f:.67f);
        services::BinFinish finish{{0x404149,Plain},{0x36373a,Plain},{0x4d4b48,Steel},
                                   {i?0x5a5b5fu:0xbe6e42u,Plain},{i?0x717170u:0xdf9462u,Plain}};
        w.block(p-s.along*.046f,p+s.along*.046f,.265f);
        services::wheelBin({w,p,s.along,w.ground(p)},finish,i?.04f:0);
    }
#endif
}

inline float blueLift(const Wall& s,float bay){
    float lift=0;
    for(float side:{-1.f,0.f,1.f}){
        V p=s.at(.083f+(bay-.34f)*.5f*side,1.33f);
        lift=max(lift,s.w.ground(p)-s.level-.056f);
    }
    return lift;
}

inline void fittings(const Wall& s,float bay,int index){
    if(index==1){
        cases(s.w,s.at(1.93f,.472f),s.along,2);
        // Trim on the blue valance below the existing lettering.
        s.w.select(s.base,1);
        s.plate(.083f,1.347f,2.557f+blueLift(s,bay),bay-.39f,.028f,{0x234572,Sunshade});
    }else if(index==2){
        // Outside the existing fascia text and projecting lobby marker.
        returnDuct(s,-bay*.5f+.224f,3.355f);
        returnDuct(s,bay*.5f-.303f,3.294f);
    }else if(index==3)shopEnd(s,bay);
}

#if __has_include("../mobility/northshops.hpp")
inline void streetTrees(World& w,const mobility::northshops::Lane& lane){
    // Leave the rails, access to the delivery scooter and tactile strip open.
    for(float station:{53.62f,59.23f}){
        const bool corner=station>55;
        V u=lane.frame(station).u,p=lane.kerb(station,1,corner?.52f:.63f);
        w.block(p,p,.157f);
        Pose m;
        m.x={u*5.14f,0};m.y={0,corner?7.61f:7.25f,0};m.z={u.left()*5.31f,0};
        m.p={p,w.ground(p)-.019f};m.shade=corner?.93f:.98f;m.tint=1.01f;
        w.grove.push_back({m,0});
    }
}
#endif
}
