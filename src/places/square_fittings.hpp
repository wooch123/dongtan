#pragma once
#include "services.hpp"
#include "storefront.hpp"

namespace village::places {
// The photo-lab corner has a ribbed riser with a reducer at the foot.
// Treat it as a fixture, without identifying its use or the current tenant.
inline void squareRiser(const services::Wall& s){
    auto& w=s.w;
    V axis=s.at(.57f,.385f);
    float floor=w.ground(axis);
    const Paint steel(0x7e8a8d,Steel),shell(0x586368,Steel),iron(0x25282b,Metal);
    auto ring=[&](float h,float height,float r,Paint m,float taper=1.f){
        w.pole({axis,floor+h},{axis,floor+h+height},r,m,12,taper);
    };
    w.select(axis,1);
    ring(1.24f,3.44f,.141f,shell);
    w.box(axis,s.along,.39f,.374f,floor-.134f,.53f,iron);
    ring(.39f,.117f,.086f,iron);
    ring(.50f,.172f,.088f,steel,1.875f);
    ring(.67f,.434f,.165f,steel);
    ring(1.104f,.14f,.166f,shell,.861f);
    for(float h:{.478f,.682f,1.016f,1.071f,1.24f})
        ring(h,.025f,h<.5f?.103f:h>1.2f?.153f:.174f,iron);
    for(float h:{1.94f,3.73f}){
        ring(h,.044f,.153f,steel);
        w.box(axis+s.along.left()*.143f,s.along,.114f,.124f,floor+h,.05f,iron);
    }
    // Recess is blind. Keep the walking strip between the two service walls.
    w.block(axis-s.along*.116f,axis+s.along*.116f,.178f);
    w.select(axis,2);
    for(int i=0;i<36;++i){
        float h=1.33f+i*.093f;
        if(fabsf(h-1.96f)>.055f&&fabsf(h-3.75f)>.055f)ring(h,.012f,.149f,steel);
    }
    services::Wall end{w,axis,-s.along.left(),floor};
    services::disc(end,0,.203f,.205f,.126f,shell,14);
    services::disc(end,0,.213f,.205f,.097f,iron,14);
    services::pipe(w,{s.pt(.39f,.207f,4.46f),s.pt(.383f,.255f,1.32f),
                      s.pt(.383f,.343f,.69f),s.pt(.406f,.38f,.27f)},.012f,iron,5);
}

// Dark tilted louvres on the opposite return. Follow the local ground
// for the two low modules, not the ground height at the shop corner.
inline void squareVents(const services::Wall& s){
    auto& w=s.w;
    const Paint iron(0x292b2b,Steel),lip(0x545855,Steel);
    for(float x:{-.94f,-1.96f}){
        V mid=s.at(x,.385f);
        float g=w.ground(mid);
        services::Wall l{w,mid,s.along,g};
        w.select(mid,1);
        l.panel(0,-.012f,-.21f,.996f,.352f,.611f,iron);
        auto grill=[&](float offset,float t,float d=.0f){
            return l.pt(offset,.163f-t*.282f+d,.399f+t*.61f);
        };
        w.quad(grill(-.493f,0),grill(.493f,0),grill(.493f,1),grill(-.493f,1),{0x1a1d1e,Grate});
        for(float e:{-.497f,.497f}){
            P a=grill(e,0),b=grill(e,1);
            w.tri(a,b,l.pt(e,-.182f,.4f),iron);
            w.pole(a,b,.023f,lip,6);
        }
        l.panel(0,-.117f,.961f,1.01f,.183f,.067f,lip);
        w.block(l.at(-.39f,0),l.at(.39f,0),.17f);
        w.select(mid,2);
        for(int j=1;j<=8;++j){
            float t=j*.108f;
            w.quad(grill(-.475f,t,.034f),grill(.475f,t,.034f),
                   grill(.475f,t+.032f,.01f),grill(-.475f,t+.032f,.01f),iron);
        }
    }
    V base=s.at(-3.47f,.382f);
    float g=w.ground(base);
    w.select(base,1);
    s.panel(-3.47f,.404f,g-s.level-.19f,.877f,.454f,.286f,lip);
    services::cooler(s,-3.47f,.193f,g-s.level+.096f,.792f,.783f,0);
    w.block(base-s.along*.29f,base+s.along*.29f,.232f);
    w.select(base,2);
    services::pipe(w,{s.pt(-2.59f,.207f,3.41f),s.pt(-2.59f,.32f,3.41f),
                      s.pt(-2.59f,.368f,3.364f),s.pt(-2.59f,.368f,.88f),s.pt(-2.59f,.209f,.88f)},.028f,lip,6);
    services::pipe(w,{s.pt(-3.13f,.524f,g-s.level+.91f),s.pt(-3.02f,.542f,g-s.level+.95f),
                      s.pt(-2.94f,.513f,g-s.level+1.1f),s.pt(-2.94f,.199f,g-s.level+1.28f)},.021f,iron,6);
}

// The timber uprights belong under the burgundy awning, not across
// the shop door. Clip both the toe board and its cap at the jambs.
inline void squareTimber(const services::Wall& s,const Front& f,float span,float depth){
    auto& w=s.w;
    const Paint oak(0x69412c,Wood),end(0x42261a,Wood),trim(0x866048,Wood);
    const float left=.08f-span*.5f,right=.08f+span*.5f;
    w.select(s.base);
    s.panel(.08f,.267f,2.635f,span,.185f,.288f,end);
    for(float sign:{-1.f,1.f}){
        float a=sign<0?left:f.jamb(1)+.044f,b=sign<0?f.jamb(-1)-.044f:right;
        float width=b-a;
        if(width<.15f)continue;
        float x=(a+b)*.5f;
        s.panel(x,.218f,-.22f,width,.16f,.319f,oak);
        s.panel(x,.255f,.099f,width,.20f,.041f,trim);
        int count=max(1,int(roundf((width-.117f)/.704f)));
        for(int j=0;j<=count;++j){
            float t=a+.058f+(width-.116f)*j/count;
            s.panel(t,.251f,.138f,.113f,.158f,2.499f,oak);
        }
        w.select(s.base,2);
        for(float t=a+.185f;t<b-.06f;t+=.187f)
            s.plate(t,.306f,-.217f,.009f,.309f,end);
        for(int j=0;j<=count;++j){
            float t=a+.058f+(width-.116f)*j/count;
            s.plate(t-.046f,.337f,.16f,.012f,2.451f,trim);
            s.panel(t,.271f,.14f,.124f,.152f,.055f,end);
        }
        w.select(s.base);
    }
    w.select(s.base,1);
    // Shallow timber support on grey coursework, no invented lettering.
    s.panel(.08f,.449f,3.586f,span*.68f,.244f,.142f,end);
    s.plate(.08f,.578f,3.704f,span*.68f,.026f,trim);
    s.panel(.08f,depth+.304f,2.897f,span,.036f,.033f,{0x956d63,Steel});
    w.select(s.base,2);
    for(int i=1;i<=6;++i){
        float x=left+span*i/7;
        w.pole(s.pt(x,.306f,3.165f),s.pt(x,depth+.25f,2.882f),.018f,{0x52403d,Metal},5);
    }
    // The small pendant is unlit geometry. No dynamic light contribution.
    const float x=right-.293f;
    w.pole(s.pt(x,.628f,2.664f),s.pt(x,.628f,3.08f),.011f,{0x2d2928,Steel},5);
    w.pole(s.pt(x,.628f,2.364f),s.pt(x,.628f,2.68f),.111f,{0xc8914f,Plain},10);
    for(float h:{2.346f,2.67f})
        w.pole(s.pt(x,.628f,h),s.pt(x,.628f,h+.028f),.113f,{0x382a1f,Metal},10);
}

inline void squareBracket(const services::Wall& s,float span){
    auto& w=s.w;
    const Paint iron(0x282326,Metal);
    const float x=.08f-span*.5f+.137f;
    w.select(s.base,1);
    // Side view of the red hanging board. The captured copy dates to 2022.
    w.box(s.at(x,.657f),s.along,.117f,.574f,s.level+3.022f,.883f,iron);
    for(float side:{-1.f,1.f}){
        services::Wall plate{w,s.at(x+side*.067f,.657f),s.along.left()*side,s.level};
        plate.plate(0,0,3.051f,.52f,.822f,{0xa52d25,Panels});
    }
    s.panel(x,.361f,3.43f,.073f,.105f,.897f,iron);
    services::pipe(w,{s.pt(x,.373f,4.206f),s.pt(x,.96f,4.206f),
                      s.pt(x,1.002f,4.164f),s.pt(x,1.002f,4.054f)},.024f,iron,6);
    services::pipe(w,{s.pt(x,.4f,3.691f),s.pt(x,.458f,3.873f),s.pt(x,.55f,3.978f),
                      s.pt(x,.779f,4.045f),s.pt(x,.953f,4.185f)},.016f,iron,6);
    for(float d:{.486f,.851f})w.pole(s.pt(x,d,3.894f),s.pt(x,d,4.202f),.014f,iron,5);
    w.select(s.base,2);
    services::pipe(w,{s.pt(x-.013f,.398f,4.252f),s.pt(x+.44f,.399f,4.24f),
                      s.pt(x+.775f,.426f,4.148f),s.pt(x+1.18f,.421f,4.228f),
                      s.pt(x+span-.38f,.412f,4.228f),s.pt(x+span-.38f,.315f,4.216f)},.016f,iron,6);
}
}
