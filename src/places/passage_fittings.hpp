#pragma once
#include "services.hpp"
#include "storefront.hpp"

namespace village::places {

// North elevation. Looking south, positive x is towards the west (right).
// Keep the existing portal plane as the limit of the lane. Set the case
// and the visible length of its wiring back into the side, above the sill.
inline void passagePlant(World& w,V jamb,V run,float y){
    using namespace services;
    V axis=run.unit(),in=-axis.left();
    Wall s{w,jamb+axis*(run.len()*.75f)-in*.557f,axis,y};
    w.select(jamb,1);
    cooler(s,0,.039f,1.078f,.837f,.724f,1);
    w.select(jamb,2);
    pipe(w,{s.pt(.309f,.259f,1.824f),s.pt(.416f,.259f,2.055f),
            s.pt(.407f,.224f,2.475f),s.pt(.354f,.179f,2.731f),
            s.pt(.203f,.122f,2.868f),s.pt(-.067f,.076f,2.973f),
            s.pt(-.077f,.0f,3.009f)},.016f,{0x978979,Metal},6);
    pipe(w,{s.pt(-.018f,.026f,1.135f),s.pt(-.38f,.119f,1.126f),
            s.pt(-.498f,.232f,1.189f),s.pt(-.552f,.334f,1.341f),
            s.pt(-.556f,.319f,1.508f),s.pt(-.476f,.26f,1.591f),
            s.pt(-.391f,.19f,1.579f)},.026f,{0xb3b3a6,Metal},6);
    w.select(jamb);
}

inline void passageSide(World& w,V jamb,V run,float y,float head,float bottom){
    V axis=run.unit(),in=-axis.left(),mid=jamb+run*.75f;
    constexpr float depth=.557f;
    const Paint side(0x302f33,Panels);
    // Replace the two rear wall tiles. Keep an unbroken cap,
    // no opening to the next building or through the back of the portal.
    const float width=run.len()*.50f;
    w.face(mid,axis,width,bottom,y+1.078f-bottom,side);
    w.face(mid-in*depth,axis,width,y+1.078f,head-y-1.078f,{0x1d1e24,Panels});
    for(float sign:{-1.f,1.f}){
        V end=mid+axis*(sign*width*.5f);
        w.face(end-in*(depth*.5f),in*sign,depth,y+1.078f,head-y-1.078f,side);
    }
    V a=jamb+run*.5f,b=jamb+run;
    for(float level:{y+1.078f,head})
        w.quad({a,level},{b,level},{b-in*depth,level},{a-in*depth,level},side);
    passagePlant(w,jamb,run,y);
}

// Small housings above the jambs. No dynamic light or camera behaviour.
inline void passageHead(const services::Wall& s,float x,float z,float h,float side){
    auto& w=s.w;
    Paint silver(0xbcb9ae,Steel);
    auto point=[&](float t){return s.pt(x-side*(t*.52f),z+.112f+t,h-.54f*t);};
    w.pole(s.pt(x,z,h),point(0),.025f,{0x545458,Steel},6);
    w.pole(point(-.02f),point(.149f),.066f,silver,8);
    w.pole(point(.148f),point(.16f),.053f,{0x1f242b,Steel},8);
    const P p=point(.16f);
    V heading=(p-point(.14f)).flat().unit();
    float tilt=.54f/sqrtf(1+.52f*.52f);
    P d{heading,-tilt},e{heading.left(),0},up=cross(d,e).unit();
    for(int i=0;i<8;++i){
        float a=pi*i/4,b=pi*(i+1)/4;
        auto edge=[&](float t){return p+(e*cosf(t)+up*sinf(t))*.054f;};
        w.tri(p,edge(a),edge(b),{0x15181c,Steel});
    }
}

// The small red rim and grey neck are visible below the blade in both
// seasons. End at the black facing, without inferring a stand below it.
inline void greenPierFinish(const services::Wall& s){
    auto& w=s.w;
    constexpr Paint sleeve(0x787677,Steel),lip(0x98463b,Steel),shadow(0x372e32,Steel);
    constexpr float x=.608f;
    w.select(s.base,1);
    w.pole(s.pt(x,.056f,.964f),s.pt(x,.088f,1.169f),.029f,sleeve,8,1.17f);
    w.pole(s.pt(x,.088f,1.169f),s.pt(x,.088f,1.184f),.034f,shadow,8,1.23f);
    w.pole(s.pt(x,.088f,1.184f),s.pt(x,.088f,1.237f),.042f,lip,8);
    w.pole(s.pt(x,.088f,1.237f),s.pt(x,.088f,1.249f),.042f,{0x753932,Steel},8,.83f);

    // Uneven patches on the dark tiles beside and below the alarm.
    // Keep the lettering and the edge rails clear at both viewing angles.
    w.select(s.base,2);
    constexpr Paint pale(0xb1a894,Panels),stain(0x524a46,Granite),joint(0x17191d,Panels);
    for(float a:{.221f,.614f})
        for(float h:{.401f,.819f})
            s.plate(a,.081f,h,.120f,.008f,joint);
    s.plate(.225f,.085f,.647f,.098f,.059f,{0x887644,Panels});
    s.plate(.201f,.091f,.66f,.049f,.026f,{0xb7a46a,Panels});
    s.plate(.241f,.093f,.475f,.054f,.041f,pale);
    s.plate(.184f,.093f,.454f,.011f,.035f,stain);
    s.plate(.569f,.084f,.26f,.105f,.093f,{0x96908a,Panels});
    s.plate(.578f,.091f,.273f,.074f,.063f,pale);
    for(int j=0;j<6;++j){
        float a=.515f+.019f*j,h=.013f*(1+(j*3)%5);
        s.plate(a,.094f,.282f-h,.012f,h,stain);
    }
    s.plate(.416f,.082f,.159f,.516f,.008f,joint);
    for(int j=0;j<3;++j)
        s.plate(.221f+.153f*j,.084f,.169f,.022f,.013f+.009f*j,stain);
}

// The returns are separated by a much greater setback in the model.
// Keep each fitting attached to its own wall. The seasonal bins and
// loose packing between them are deliberately absent.
inline void passagePier(World& w,V face,V u,float y,float half,bool high){
    using namespace services;
    Wall s{w,face+u*(high?-half:half),u,y};
    constexpr Paint nickel(0x8a8c89,Steel),edge(0x363840,Metal),
                    faded(0x777375,Granite),dust(0x676569,Granite);
    auto* saved=w.active;
    w.select(face,1);
    if(high){
        // Slim vertical run to the left of the black P blade.
        constexpr float x=-.658f;
        w.pole(s.pt(x,.062f,1.126f),s.pt(x,.062f,3.331f),.024f,nickel,7);
        s.panel(x,.047f,1.013f,.082f,.112f,.15f,{0xb3aea4,Steel});
        s.plate(x,.115f,1.05f,.059f,.058f,edge);
        for(float h:{1.4f,2.42f,3.276f})s.panel(x,.047f,h,.085f,.096f,.041f,edge);
        // Pale patch and marks left behind the placards. No notices or
        // copy of the warning lamp on the traffic equipment.
        s.plate(-.505f,.016f,.478f,.181f,.23f,{0xaaa7a4,Panels});
        s.plate(-.197f,.016f,.293f,.146f,.173f,faded);
        w.select(face,2);
        for(float a:{-.466f,-.054f}){
            s.plate(a,.207f,.91f,.01f,1.41f,edge);
            for(float h:{.874f,1.326f,2.547f,3.21f})
                disc(s,a,.208f,h,.012f,nickel,6);
        }
        for(int j=0;j<4;++j)
            s.plate(-.524f+j*.023f,.028f,.445f,.009f,.058f+.022f*(j%3),dust);
    }else{
        // Short dark return below the 3F sign. Retain the light edging
        // and the two small worn areas seen from across the drive.
        // The low alarm seats between the rails. A solid pad behind the
        // whole case would push the sign into the nearest rolling bin.
        const Paint black(0x292832,Steel);
        s.panel(.416f,.033f,.04f,.625f,.083f,.335f,black);
        for(float side:{-1.f,1.f})
            s.panel(.416f+side*.224f,.033f,.375f,.177f,.083f,.959f,black);
        s.plate(.416f,.019f,.375f,.271f,.959f,black);
        for(float a:{.139f,.691f})
            s.panel(a,.08f,.055f,.027f,.039f,1.258f,edge);
        s.plate(.319f,.087f,.256f,.245f,.114f,dust);
        s.plate(.217f,.087f,.463f,.09f,.077f,{0x9b9788,Panels});
        s.panel(.414f,.079f,1.275f,.611f,.081f,.046f,nickel);
        w.select(face,2);
        for(float a:{.139f,.691f}){
            for(float h:{.174f,.63f,1.208f})disc(s,a,.108f,h,.013f,nickel,6);
        }
        for(int i=0;i<4;++i)s.plate(.267f+.04f*i,.098f,.301f,.022f,.037f,faded);
        greenPierFinish(s);
    }
    float dir=high?-1.f:1.f;
    for(int i=0;i<7;++i){
        float x=dir*(.176f+.076f*i);
        s.plate(x,high?.014f:.084f,high?.018f:.046f,.063f,.044f+.013f*((i*7)%5),i%3?dust:faded);
    }
    w.active=saved;
}

inline void passageWiring(World& w,V face,V u,float y,float half,bool high){
    using namespace services;
    Wall s{w,face,u,y};
    Paint metal(0x97958c,Steel),wrap(0x363636,Metal);
    w.select(face,2);
    if(high){
        for(float side:{-1.f,1.f}){
            float x=side*(half+.101f);
            s.panel(x,.043f,3.48f,.151f,.085f,.159f,metal);
            passageHead(s,x,.08f,3.627f,side);
        }
    }else{
        // 3F blade to the right, with a bent metal arm, two dark lines
        // over the top, and a compact housing facing the street.
        float x=half+.424f;
        s.panel(x,.038f,3.52f,.18f,.079f,.41f,wrap);
        pipe(w,{s.pt(x,.07f,3.711f),s.pt(x,.275f,3.711f),
                s.pt(x-.065f,.326f,3.717f),s.pt(half+.257f,.327f,3.748f),
                s.pt(half+.166f,.264f,3.75f),s.pt(half+.035f,.137f,3.75f),
                s.pt(half-.01f,.137f,3.75f)},.03f,metal,8);
        for(float z:{.127f,.17f})
            pipe(w,{s.pt(x-.018f,z,3.467f),s.pt(x+.074f,z+.033f,3.622f),
                    s.pt(x+.032f,z+.076f,3.791f),s.pt(x-.117f,z+.08f,3.811f),
                    s.pt(x-.166f,z+.073f,3.67f),s.pt(x-.104f,z+.057f,3.573f),
                    s.pt(x-.042f,z,3.543f),s.pt(x,.018f,3.582f)},.013f,wrap,5);
        passageHead(s,x,.064f,3.905f,1);
    }
    w.select(face);
}

// Retain the recessed glass and the original handle. Each rail stops
// at its own sash, behind the depth of the adjacent masonry posts.
inline void timberFascia(World& w,V q,V u,float y,const Front& f){
    using namespace services;
    Wall s{w,q,u,y};
    const Paint trim(0x604333,Wood),base(0x492f25,Wood);
    w.select(q,1);
    for(float side:{-1.f,1.f}){
        float end=side<0?f.left:f.right;
        float post=f.jamb(side);
        float x=(post+end)*.5f,width=fabsf(post-end)-.089f;
        s.panel(x,.212f,.056f,width,.047f,.327f,base);
        for(float h:{.711f,1.20f,1.705f,2.201f})
            s.panel(x,.19f,h,width,.04f,.051f,trim);
        s.panel(post,.231f,.02f,.068f,.031f,f.head-.02f,trim);
        s.panel(end,.237f,.012f,.087f,.032f,f.head-.012f,trim);
    }
    s.panel(f.centre,.095f,.066f,f.width-.086f,.037f,.307f,base);
    for(float h:{.711f,1.20f,1.705f,2.201f})
        s.panel(f.centre,.061f,h,f.width-.086f,.038f,.046f,trim);
    s.panel((f.left+f.right)*.5f,.219f,f.head,f.right-f.left+.073f,.036f,.072f,trim);
    w.select(q);
}

// Low timber shop. The colour transition on the lower folds is visible
// from both ends of the street. It does not establish the cause of wear.
inline void foldedAwning(World& w,V mid,V u,float half,float y){
    using namespace services;
    Wall s{w,mid,u,y};
    auto point=[&](float x,float t,float raise=0.f){
        return s.pt(x,.332f+.545f*t,3.128f-.293f*t+raise);
    };
    // Three panels share their edges. Each raised rib meets the same
    // folded edge, without a second coplanar sheet under the coloured end.
    const Paint pale(0xb6b7b0,Sunshade),warm(0x966054,Sunshade);
    w.select(mid);
    for(int j=0;j<3;++j){
        float l=half*(2.f*j/3-1),r=half*(2.f*(j+1)/3-1);
        float t=j==1?.938f:.616f;
        w.quad(point(l,0),point(l,t),point(r,t),point(r,0),pale);
        w.quad(point(l,t),point(l,1),point(r,1),point(r,t),warm);
    }
    s.plate(0,.877f,2.792f,half*2,.043f,warm);
    w.select(mid,2);
    for(int j=0;j<48;++j){
        float cx=half*((j+.5f)/24-1.f);
        float t=(j>=16&&j<32?.92f:.57f)+((j*7)%11)*.005f;
        for(float side:{-1.f,1.f}){
            const float l=side<0?cx-.017f:cx,r=side<0?cx:cx+.017f;
            float dl=side<0?0:.018f,dr=.018f-dl;
            w.quad(point(l,.003f,dl),point(l,t,dl),point(r,t,dr),point(r,.003f,dr),
                   {side<0?0xd6d5cbu:0x8e9090u,Steel});
            w.quad(point(l,t,dl),point(l,1,dl),point(r,1,dr),point(r,t,dr),
                   {side<0?0xb1796bu:0x7d534bu,Steel});
        }
    }
    for(float sign:{-1.f,1.f}){
        float x=sign*.43f;
        w.pole(s.pt(x,.307f,3.795f),s.pt(x,.456f,3.695f),.021f,{0x43352e,Steel},5);
        w.pole(s.pt(x,.315f,3.12f),s.pt(x,.479f,3.183f),.024f,{0x52463b,Steel},5);
    }
    w.select(mid);
}
}
