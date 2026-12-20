#pragma once
#include "storefront.hpp"
#include "trim.hpp"
#include "mall_fittings.hpp"

namespace village::places {
// Map features and parcel keys are different namespaces. The anonymous
// preview has neither of these surveyed returns.
inline bool terraceBlock(const World& w,const Feature& f,bool north){
    return w.localBuildings && (north ? f.id==95&&f.name=="96"&&f.pts.size()==23
                                      : f.id==69&&f.name=="98"&&f.pts.size()==13);
}

// One folded skin, including returns. y is common to neighbouring bays,
// independent of their sills on the sloping terrain. Keep the main profile
// in the coarse mesh and only drop the thin joint covers at distance.
enum class TerraceFinish { Fold, Curve, Inbound };
inline void terraceSkin(World& w,V p,V u,float span,float y,TerraceFinish finish,bool left,bool right){
    V v=-u.left();
    bool north=finish==TerraceFinish::Fold;
    const int rows=north?3:10;
    auto profile=[&](int i){
        float t=float(i)/rows;
        float reach=north?(i==0?.42f:i==1?1.78f:1.83f):1.92f-1.31f*sinf(rad*131.f*t);
        return P{p+v*reach,y+(north?5.22f:6.60f)*t};
    };
    auto panel=[&](P a,P b,V offset,float width,Paint paint){
        V du=u*(width*.5f);
        w.quad({a.flat()+offset-du,a.y},{a.flat()+offset+du,a.y},
               {b.flat()+offset+du,b.y},{b.flat()+offset-du,b.y},paint);
    };
    w.select(p);
    for(int i=0;i<rows;++i){
        P a=profile(i),b=profile(i+1);
        panel(a,b,{},span,{north&&!i?0x747a7eu:0xc4c8cau,Panels});
        for(int sign:{-1,1}){
            if((sign<0&&!left)||(sign>0&&!right))continue;
            V d=u*(sign*span*.5f),back=p+d;
            P x{a.flat()+d,a.y},z{b.flat()+d,b.y};
            if(sign<0)w.quad({back,a.y},x,z,{back,b.y},{0x898d90,Cladding});
            else w.quad(x,{back,a.y},{back,b.y},z,{0x898d90,Cladding});
        }
    }
    P a=profile(0),b=profile(rows);
    panel({p,y},a,{},span,{0x626467,Cladding});
    panel(b,{p,b.y},{},span,{0x9c9b97,Metal});
    if(finish==TerraceFinish::Curve)
        mounted(w,p+v*1.03f,u,span-.014f,1.01f,b.y-.76f,.79f,{0x334779,Steel});
    w.select(p,1);
    for(int i=0;i<rows;++i){
        P x=profile(i),z=profile(i+1);
        int cols=max(1,int(roundf(span/(north?1.62f:1.01f))));
        for(int j=0;j<cols;++j)
            panel(x,z,v*.018f+u*(span*(float(j)/cols-.5f)),.029f,{0x93999c,Metal});
        if(i)mounted(w,x.flat()+v*.012f,u,span,.058f,x.y,.026f,{0x959b9e,Metal},Fit::BetweenPosts);
    }
}

inline bool terraceBay(World& w,const Feature& f,const Front& front,V q,V u,float bay,
                       int index,int count,unsigned params){
    const bool north=f.id==95;
    if(!terraceBlock(w,f,north))return false;
    auto matches=[&](int k){
        V a=f.pts[k],b=f.pts[k+1];
        return dot((b-a).unit(),u)>.9999f&&(nearest(q,a,b)-q).len()<.025f;
    };
    const bool side=north&&matches(16);
    int first=side?count-2:0;
    if(index<first||(!side&&!matches(north?17:7)))return false;

    V v=-u.left();
    float sill=w.ground(q+u*front.centre+v*leafOffset)+.036f;
    // Keep the existing bays, handles, widths and collision line. No
    // attribution of the dated brand, tenant, gate number or destination.
    storefront(w,front,q,u,sill,-1,(params&~255u)|9u,0x48565e,false,0,false,false);
    w.select(q);
    const float y=w.ground(f.pts[north?17:7])+3.92f;
    for(float s:{-1.f,1.f}){
        float x=front.jamb(s),end=s<0?front.left:front.right;
        float mid=(end+x)*.5f,width=fabsf(end-x)-.09f;
        V pane=q+u*mid;
        if(width>.06f){
            w.face(pane+v*.183f,u,width,sill+.19f,2.38f,{0x24363e,Glass});
            int panes=max(1,int(roundf(width/1.16f)));
            for(int j=1;j<panes;++j)
                mounted(w,pane+u*(width*(float(j)/panes-.5f))+v*.213f,u,.049f,.075f,
                        sill+.19f,2.38f,{0x889197,Metal},Fit::BetweenRails);
            mounted(w,pane+v*.242f,u,width,.042f,sill+2.07f,.046f,{0x909599,Steel});
            if(!north)mounted(w,pane+v*.242f,u,width,.042f,sill+1.63f,.046f,{0x909599,Steel});
        }
        mounted(w,q+u*x+v*.186f,u,.096f,.177f,sill-.09f,2.76f,{0xadb3b6,Metal});
        if(!north)mounted(w,q+u*(x+s*.086f)+v*.224f,u,.079f,.103f,sill-.09f,2.81f,
                          {0xb2a18c,Panels});
    }
    mounted(w,q+v*.166f,u,bay-.016f,.306f,sill+2.67f,y-sill-2.61f,{0x323c41,Steel});
    mounted(w,q+u*front.centre+v*.336f,u,front.width+.26f,.096f,sill+2.66f,.39f,
            {north?0x616b71u:0x97745eu,Metal});
    terraceSkin(w,q,u,bay,y,north?TerraceFinish::Fold:TerraceFinish::Curve,index==first,index==count-1);
    if(!north){
        // A light return around the darker header and glass. Keep the
        // existing leaves, room UVs, projections and clear central view.
        w.select(q,1);
        const Paint satin(0xc4c0b5,Steel);
        V mid=q+u*front.centre;
        mounted(w,mid+v*.356f,u,front.width+.337f,.104f,sill+2.556f,.11f,satin);
        for(float sign:{-1.f,1.f}){
            V post=mid+u*(sign*(front.width*.5f+.109f));
            mounted(w,post+v*.287f,u,.061f,.052f,sill+.055f,2.51f,satin);
            mounted(w,post+v*.311f,u,.074f,.042f,sill+.013f,.24f,{0x787d7c,Steel});
        }
        // Circular recesses under the silver skin, no new emitters.
        w.select(q,2);
        for(float t:{-.33f,0.f,.33f}){
            V light=q+u*(bay*t)+v*1.25f;
            w.pole({light,y-.033f},{light,y+.006f},.094f,{0x48494a,Metal},10);
            for(int k=0;k<10;++k)
                w.tri({light,y-.029f},{light+dir(k*pi*.2f)*.091f,y-.029f},
                      {light+dir((k+1)*pi*.2f)*.091f,y-.029f},{0xe1dfd6,Plain});
        }
    }
    return true;
}

// The joined model supplies the ramp frames. Only add exterior finishes
// and service fittings. Preserve the existing signs and traffic geometry.
inline void terraceReturns(World& w){
#if __has_include("../mobility/mallnorth.hpp")
    if(!w.localBuildings)return;
    if(terraceBlock(w,w.find(95),true)){
        mobility::mallnorth::Entry e(w);
        float y=w.ground(e.at(17.8f))+6.85f+1.86f;
        gardenEquipment(w,e,y-1.86f);
        V u=-e.road.u.left(),p=e.at(17.84f,-4.12f);
        w.select(p);
        w.box(e.at(25.7f,-4.12f),u,9.35f,15.66f,y-.035f,4.895f,{0xbaaa9b,Panels});
        for(int i=1;i<6;++i)
            mounted(w,p-e.road.u*.012f,u,9.41f,.049f,y+i*.81f,.032f,{0x928378,Metal});
        mounted(w,p-e.road.u*.07f,u,9.67f,.34f,y+4.69f,.26f,{0xcdcdca,Cladding});
        // Fold the silver corner into the upper wall, leaving the gap
        // at sidewalk level entirely open to the two existing doors.
        const auto& corner=w.find(95).pts[17];
        float end=-e.across(corner)+.23f,begin=8.80f;
        float face=e.along(corner)-1.76f;
        if(end>begin&&end-begin<4.f&&face>18.f&&face<26.f){
            V at=e.at(face,-(begin+end)*.5f);
            w.box(at+e.road.u*4.4f,u,end-begin,8.8f,y-1.24f,5.98f,{0xbfc4c6,Panels});
            for(int i=1;i<6;++i)
                mounted(w,at-e.road.u*.012f,u,end-begin,.048f,y-1.24f+i,.034f,{0x93999b,Metal});
        }
    }
    if(terraceBlock(w,w.find(69),false)){
        mobility::mallramp::Mouth e(w);
        V p=e.at(mobility::mallramp::entrance-5.02f),u=-e.north.left();
        float y=mobility::mallramp::roof(w,e)+.82f+.91f;
        exhaustEquipment(w,e,mobility::mallramp::roof(w,e));
        terraceSkin(w,p,u,14.9f,y,TerraceFinish::Inbound,true,true);
        w.select(p);
        w.box(p+e.north*2.55f,u,14.84f,5.04f,y-.035f,6.635f,{0xabafaf,Panels});
    }
#else
    (void)w;
#endif
}
}
