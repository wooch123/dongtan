#pragma once
#include "west_apron.hpp"

namespace village::mobility::northshops {
// Reuse the same plates and mounting brackets in either vertical order.
// The shield reference is its lower edge, the circle uses its centre.
inline void crossingPlates(World& w,V pole,V n,float bottom,float centre){
    V right=n.left();
    float y=bottom-2.17f,rise=centre-y;
    auto pt=[&](float a,float h,float d){return P{pole+right*a+n*d,y+h};};
    Paint steel{0x898681,Steel},ivory{0xf2eee0},blue{0x293c94},red{0xb32633};
    for(float h:{2.31f,2.64f,rise-.17f,rise+.10f}){
        w.box(pole+n*.094f,right,.29f,.032f,y+h,.041f,steel);
        w.pole(pt(0,h,0),pt(0,h+.034f,0),.084f,steel,12);
    }
    // Metal back, edge and white inset of the blue crossing plate.
    auto shield=[&](float h,float b,float d,float r,Paint m){
        P l=pt(-r,b,d),a=pt(r,b,d),s=pt(-r,b+.135f,d),e=pt(r,b+.135f,d);
        if(d<.115f){
            w.quad(a,e,s,l,m);
            w.tri(e,pt(0,h,d),s,m);
        }else{
            w.quad(l,s,e,a,m);
            w.tri(s,pt(0,h,d),e,m);
        }
    };
    shield(2.966f,2.17f,.109f,.379f,steel);
    shield(2.966f,2.17f,.119f,.379f,ivory);
    shield(2.936f,2.186f,.123f,.362f,blue);
    mallramp::lettering(w,pole+n*.129f,right,y+2.296f,.091f,L"횡단보도",ivory);
    auto mark=[&](V a,V b,float width,float d,Paint ink){
        V v=(b-a).unit().left()*(width*.5f);
        auto vertex=[&](V p){return pt(p.x,p.z,d);};
        w.quad(vertex(a-v),vertex(a+v),vertex(b+v),vertex(b-v),ink);
    };
    for(int j=-2;j<=2;++j)
        mark({j*.092f,2.342f},{j*.075f,2.385f},.064f,.128f,ivory);
    mark({-.112f,2.403f},{-.011f,2.568f},.038f,.129f,ivory);
    mark({-.011f,2.568f},{.115f,2.401f},.04f,.129f,ivory);
    mark({-.016f,2.557f},{.023f,2.704f},.067f,.129f,ivory);
    mark({-.109f,2.532f},{-.061f,2.629f},.026f,.129f,ivory);
    mark({-.066f,2.625f},{.018f,2.694f},.028f,.129f,ivory);
    mark({.018f,2.69f},{.135f,2.571f},.028f,.129f,ivory);
    auto disk=[&](float a,float h,float radius,float d,Paint m){
        for(int i=0;i<32;++i){
            V l=dir(i*pi/16)*radius,r=dir((i+1)*pi/16)*radius;
            P q=pt(a+l.x,h+l.z,d),s=pt(a+r.x,h+r.z,d);
            if(d<.115f)w.tri(pt(a,h,d),q,s,m);
            else w.tri(pt(a,h,d),s,q,m);
        }
    };
    disk(.041f,2.756f,.043f,.13f,ivory);
    disk(0,rise,.321f,.109f,steel);
    disk(0,rise,.321f,.119f,red);
    disk(0,rise,.267f,.124f,blue);
    for(float s:{1.f,-1.f})mark({-.195f,rise-s*.195f},{.195f,rise+s*.195f},.036f,.13f,red);
    mallramp::lettering(w,pole+n*.137f,right,centre+.038f,.076f,L"주정차금지",ivory);
}

// The brown post at the street end of the warning course carries both
// road signs. Use the parking lettering so no shop atlas slot is needed.
inline void civicPost(World& w,const WestApron& side){
    V pole=side.at(24.11f,.38f);
    V n=side.edge.u*.8f-side.edge.u.left()*.6f,right=n.left();
    float y=w.ground(pole);
    auto pt=[&](float a,float h,float d){return P{pole+right*a+n*d,y+h};};
    Paint base{0x554241,Metal},steel{0x898681,Steel};
    w.select(pole,1);
    w.box(pole,side.edge.u,.437f,.432f,y-.007f,.038f,{0xa9a195,Granite});
    w.block(pole,pole,.152f);
    auto sleeve=[&](float lo,float hi,float r,Paint m){
        w.pole(pt(0,lo,0),pt(0,hi,0),r,m,16);
        for(int i=0;i<16;++i){
            V a=dir(i*pi/8)*r,b=dir((i+1)*pi/8)*r;
            w.tri(pt(0,hi,0),pt(a.x,hi,a.z),pt(b.x,hi,b.z),m);
        }
    };
    sleeve(.023f,.069f,.152f,base);
    sleeve(.055f,2.13f,.101f,base);
    Paint bronze{0x524746,Metal};
    sleeve(2.12f,8.73f,.073f,bronze);
    // The upper arm projects out across the street, independently of
    // the oblique signs. It shares their mast and their single footing.
    V road=-side.edge.u.left();
    auto arm=[&](float reach,float h){return P{pole+road*reach,y+h};};
    w.pole(arm(0,8.64f),arm(2.64f,8.45f),.049f,bronze,9,.74f);
    w.pole(arm(0,7.91f),arm(2.06f,8.49f),.032f,bronze,8);
    for(float h:{7.87f,8.60f})w.pole(arm(0,h),arm(0,h+.085f),.086f,base,12);
    w.pole(arm(2.48f,8.46f),arm(2.75f,8.44f),.056f,steel,8);
    w.oval(arm(2.88f,8.44f),.30f,.092f,.235f,steel,10,4);
    w.oval(arm(2.88f,8.397f),.25f,.077f,.202f,{0xffeac6,Illuminated},10,4);
    w.light(arm(2.88f,8.28f),15,9,{1,.86f,.72f});
    sleeve(2.08f,2.14f,.109f,{0x7f6d63,Metal});
    for(int i=0;i<16;++i){
        V l=dir(i*pi/8);
        w.pole(pt(l.x*.101f,.087f,l.z*.101f),pt(l.x*.101f,2.08f,l.z*.101f),
               .007f,{i%3?0x443536u:0x705043u,Steel},4);
        if(i%4==0){
            V p=l*.128f;
            w.pole(pt(p.x,.068f,p.z),pt(p.x,.096f,p.z),.015f,steel,6);
        }
    }
    crossingPlates(w,pole,n,y+2.17f,y+3.39f);
}
}
