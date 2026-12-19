#pragma once
#include "estate.hpp"

namespace village::mobility {
template<class Point,class Box>
inline void castleLetters(World& w,Point at,Box box,float y,bool twin){
    // Raised plain lettering, no borrowed signage texture or emblem.
    constexpr Paint bronze(0x342b29,Steel);
    float x=twin?2.80f:2.658f;
    for(char letter:std::string("LOTTE CASTLE")){
        auto bar=[&](float dx,float dy,float width,float height){
            box(x-dx,-.489f,width,.088f,7.22f+dy,height,bronze);
        };
        if(letter=='O'||letter=='C'){
            int start=letter=='C'?2:0;
            for(int i=start;i<16-start;i++){
                auto end=[&](int j){
                    float a=j*pi/8;
                    return P(at(x-.16f*cosf(a),-.492f),y+7.467f+.212f*sinf(a));
                };
                w.pole(end(i),end(i+1),.047f,bronze,6);
            }
        }else if(letter=='T'){
            bar(0,0,.092f,.454f);bar(0,.404f,.394f,.082f);bar(0,0,.194f,.036f);
        }else if(letter=='L'||letter=='E'){
            bar(-.137f,0,.091f,.488f);bar(0,0,.367f,.076f);
            if(letter=='E'){bar(0,.41f,.365f,.077f);bar(-.023f,.209f,.319f,.065f);}
            else bar(-.137f,.454f,.174f,.035f);
        }else if(letter=='A'){
            for(float s:{-1.f,1.f})w.pole({at(x+s*.17f,-.491f),y+7.231f},
                {at(x,-.491f),y+7.696f},.046f,bronze,6);
            bar(0,.147f,.25f,.052f);
        }else if(letter=='S'){
            for(int i=0;i<3;i++)bar(0,i*.205f,.302f,.078f);
            bar(-.132f,.246f,.084f,.206f);bar(.132f,.04f,.084f,.203f);
        }
        if(twin&&letter==' '){
            for(int k=0;k<5;k++)
                box(x,-.491f,.096f+.088f*k,.077f,7.22f+.052f*k,.056f,{0xa12d36,CarPaint});
            box(x,-.491f,.46f,.077f,7.48f,.24f,{0xa12d36,CarPaint});
            box(x,-.538f,.074f,.026f,7.36f,.26f,{0xffd385,Steel});
        }
        x-=twin&&letter==' '?.72f:.532f;
    }
}

// The side gate has two shallow archways and a common central pier.
// Leave both 3.14 m traffic lanes and the paths outside the piers free.
inline void sideGate(World& w,const Entrance& e){
    V u=e.axis.left();
    float y=w.ground(e.at(14.5f));
    auto at=[&](float x,float z){return e.at(14.5f+z,x);};
    auto box=[&](float x,float z,float width,float depth,float h,float height,Paint m){
        w.box(at(x,z),u,width,depth,y+h,height,m);
    };
    constexpr Paint cream{0xe1c9a8,Plain},edge{0xffe6c4,Plain},base{0x746559,Granite},
                    band{0xb99c7d,Plain},zinc{0xb7bcbb,Steel};
    w.select(at(0,0));
    for(float x:{-4.22f,0.f,4.22f}){
        float floor=min(w.ground(at(x,0)),y)-y-.22f;
        box(x,0,.78f,1.25f,floor,5.71f-floor,cream);
        box(x,0,.87f,1.36f,floor,.53f-floor,base);
        box(x,0,.88f,1.42f,3.94f,.16f,band);
        box(x,0,.97f,1.53f,4.1f,.118f,edge);
        w.solid(at(x,0),u,.87f,1.39f);
        for(int i=1;i<8;i++)box(x,-.63f,.772f,.022f,.51f+i*.421f,.014f,band);
    }
    for(float s:{-1.f,1.f}){
        auto sample=[&](int i,float z,float dy){
            float t=(i-10)*.1f;
            float h=4.73f-.58f*t*t;
            return P{at(2.11f*s+1.74f*t,z),y+(dy<0?5.77f:h+dy)};
        };
        for(int i=0;i<20;i++){
            for(float z:{-.617f,.617f}){
                w.quad(sample(i,z,0),sample(i+1,z,0),sample(i+1,z,-1),sample(i,z,-1),cream);
                z*=1.07f;
                w.quad(sample(i,z,0),sample(i+1,z,0),sample(i+1,z,.122f),sample(i,z,.122f),edge);
            }
            w.quad(sample(i,-.66f,0),sample(i+1,-.66f,0),sample(i+1,.66f,0),sample(i,.66f,0),band);
        }
        box(2.11f*s,0,.31f,1.38f,4.695f,.27f,edge);
    }
    box(0,0,9.51f,1.45f,5.71f,.15f,edge);
    box(0,0,9.65f,1.57f,5.86f,.08f,band);
    box(0,0,9.84f,1.67f,5.94f,.116f,zinc);
    w.select(at(0,0),1);
    auto front=[&](float x,float z){return at(x,z-.176f);};
    auto letter=[&](float x,float z,float a,float b,float h,float d,Paint m){
        box(x,z-.176f,a,b,h-2.19f,d,m);
    };
    castleLetters(w,front,letter,y-2.19f,true);
}

// Metapolis-ro gateway, seen from the main road. All dimensions are fitted
// to the two game lanes and the footpaths, independent of the lot outlines.
inline void stoneGate(World& w,const Entrance& e){
    constexpr float station=14.55f,span=6.13f,half=.55f;
    auto at=[&](float x,float z=0){return e.at(station+z,x);};
    V u=e.axis.left();
    float y=w.ground(at(0));
    w.select(at(0));
    constexpr Paint cream(0xe0c8ac,Plain),trim(0xeedabf,Plain),shade(0xbca389,Plain),
                    basalt(0x7c7065,Granite),iron(0x29272b,Steel);
    auto box=[&](float x,float z,float width,float depth,float h,float height,Paint m){
        w.box(at(x,z),u,width,depth,y+h,height,m);
    };
    // Independently curved top and soffit. The thickness is real, including
    // the underside visible while walking through and looking back.
    auto section=[&](float l,float r,float bottomL,float bottomR,float topL,float topR,
                     float z,float depth,Paint m){
        P a(at(l,z-depth),y+bottomL),b(at(r,z-depth),y+bottomR);
        P c(at(r,z-depth),y+topR),d(at(l,z-depth),y+topL);
        P v(e.axis*(2*depth),0);
        w.quad(a,b,c,d,m);w.quad(b+v,a+v,d+v,c+v,m);
        w.quad(d,c,c+v,d+v,m);w.quad(a+v,b+v,b,a,m);
    };
    for(int i=0;i<32;i++){
        float a=i/16.f-1,b=a+1/16.f;
        float l=a*span,r=b*span;
        float h=5.43f-.72f*a*a,k=5.43f-.72f*b*b;
        section(l,r,h,k,6.57f,6.57f,0,half,cream);
        section(l,r,h,k,h+.155f,k+.155f,0,.646f,trim);
        section(l,r,h+.18f,k+.18f,h+.224f,k+.224f,0,.608f,shade);
        if(i%2==0)box(l,0,.014f,1.113f,h+.22f,6.551f-h-.22f,shade);
        float p=8.67f-1.47f*a*a,q=8.67f-1.47f*b*b;
        section(4*a,4*b,6.99f,6.99f,p,q,0,.44f,{0xf2eadc,Plain});
        section(4*a,4*b,p,q,p+.148f,q+.148f,0,.535f,cream);
        section(4*a,4*b,p+.148f,q+.148f,p+.231f,q+.231f,0,.597f,trim);
    }
    box(0,0,12.44f,1.21f,6.48f,.32f,cream);
    box(0,0,12.52f,1.48f,6.77f,.13f,shade);
    box(0,0,12.68f,1.61f,6.9f,.145f,trim);
    box(0,0,.53f,1.405f,5.38f,.65f,trim);
    box(0,0,.68f,1.48f,5.93f,.124f,cream);
    for(float s:{-1.f,1.f}){
        float x=s*(span+.69f);
        float bottom=min(w.ground(at(x)),y)-.28f;
        w.box(at(x),u,1.37f,1.26f,bottom,y+6.9f-bottom,cream);
        w.solid(at(x),u,1.48f,2.14f);
        box(x,0,1.46f,1.39f,0,.22f,basalt);
        box(x,0,1.59f,1.63f,5.96f,.27f,trim);
        box(x,0,1.68f,1.77f,6.54f,.31f,shade);
        box(x,0,1.86f,1.92f,6.83f,.19f,cream);
        box(x,0,1.98f,2.01f,7.02f,.112f,trim);
        box(s*5.164f,0,2.33f,1.05f,7.04f,.252f,cream);
        box(s*5.164f,0,2.35f,1.19f,7.28f,.119f,trim);
        // Two columns on the street face, a plinth and a flared capital.
        for(float delta:{-.345f,.345f}){
            V b=at(x+delta,-.736f);
            w.pole({b,bottom},{b,y+.205f},.331f,shade,14);
            w.pole({b,y+.204f},{b,y+.337f},.312f,trim,14,.84f);
            w.pole({b,y+.33f},{b,y+5.48f},.264f,trim,16,.885f);
            w.pole({b,y+5.47f},{b,y+5.58f},.266f,shade,14);
            w.pole({b,y+5.58f},{b,y+5.98f},.266f,trim,14,1.32f);
        }
        // Keep the full footpath inside the opening. Stop the fence before
        // a conflicting structure in either the preview or local layout.
        for(int j=0;j<2;j++){
            float c=s*(span+2.76f+2.76f*j);
            bool clear=true;
            for(float dx=-1.2f;dx<=1.25f;dx+=.4f)
                if(!w.validSpawn(at(c+dx))||!w.clear(at(c+dx),.45f))clear=false;
            if(!clear)break;
            float floor=min(y,w.ground(at(c)))-.34f;
            w.solid(at(c),u,2.76f,.54f);
            w.box(at(c),u,2.76f,.54f,floor,y+.26f-floor,basalt);
            for(float side:{-1.f,1.f}){
                float a=c+side*1.24f;
                w.box(at(a),u,.28f,.54f,floor,y+2.27f-floor,cream);
                box(a,0,.39f,.62f,2.18f,.14f,trim);
            }
            for(int i=0;i<14;i++){
                float a=pi*i/14,b=pi*(i+1)/14;
                float l=c-1.106f*cosf(a),r=c-1.106f*cosf(b);
                float h=2.24f+1.12f*sinf(a),k=2.24f+1.12f*sinf(b);
                section(l,r,h,k,3.85f,3.85f,0,.26f,cream);
                section(l,r,h,k,h+.109f,k+.109f,0,.312f,trim);
            }
            box(c,0,2.76f,.56f,3.84f,.288f,cream);
            box(c,0,2.76f,.73f,4.12f,.109f,trim);
            for(int i=-6;i<=6;i++)box(c+.17f*i,0,.044f,.044f,.23f,1.92f-.007f*i*i,iron);
            for(float h:{.51f,1.73f,1.86f})box(c,0,2.24f,.07f,h,.053f,iron);
        }
    }
    w.select(at(0),1);
    for(float s:{-1.f,1.f}){
        for(int i=0;i<8;i++)
            box(s*(span+.075f+i*.176f),-.841f,.099f,.096f,6.23f,.308f,trim);
        for(int i=1;i<=3;i++)for(int j=-1;j<=1;j++)
            box(s*(i*1.552f+j*.084f),-.555f,.034f,.036f,6.01f,.44f,shade);
        w.light({at(6.53f*s,-1.21f),y+.29f},5.7f,4.1f,{1,.78f,.52f});
    }
    castleLetters(w,at,box,y,false);
    constexpr Paint bronze(0x342b29,Steel);
    // A small stepped shield above the inscription.
    for(int i=0;i<5;i++)box(0,-.485f,.134f+.111f*i,.085f,7.887f+.061f*i,.063f,bronze);
    box(0,-.485f,.578f,.085f,8.19f,.264f,bronze);
    for(int i=-1;i<=1;i++)box(i*.109f,-.542f,.073f,.037f,8.102f,i?.162f:.243f,{0xc99c57,Steel});
}
}
