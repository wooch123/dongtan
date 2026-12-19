#include "district.hpp"
#include "streets.hpp"

namespace village::mobility::district {
namespace {
constexpr Paint zinc{0xafb9b9,Steel},base{0x888987,Plain},shade{0x35373a,Steel},
                blue{0x225aab,CarPaint},sky{0x4a86cd,CarPaint},cap{0xdae0df,Metal};

// Repeated frosted pyramids on the concrete dividers over the greenway.
// Pitches are fitted to the length between expansion joints in the game.
void divider(World& w,Axis r,float length){
    int n=int(roundf(length/1.43f));
    float pitch=length/n;
    V u=r.u,v=u.left();
    for(int j=0;j<n;j++){
        V p=r.at((j+.5f)*pitch);
        float y=w.ground(p);
        w.select(p);
        w.box(p,u,pitch,1.13f,y-.043f,.557f,base);
        w.box(p,u,pitch-.015f,1.19f,y+.504f,.058f,{0x897a70,Steel});
        P tip{p,y+1.337f};
        const V a=u*(pitch*.474f),b=v*.535f;
        V ring[]={p-a-b,p+a-b,p+a+b,p-a+b};
        for(int i=0;i<4;i++){
            P left{ring[i],y+.566f},right{ring[(i+1)%4],y+.566f};
            w.tri(left,right,tip,{i%2?0x94b6bcu:0xb1d0d0u,CarPaint});
            w.select(p,1);
            w.pole(left,tip,.014f,zinc,4);
            w.select(p);
        }
    }
    w.block(r.p,r.at(length),.58f);
    w.roadMask(r.p,r.at(length),.4f,2,.75f);
}
void deck(World& w,Axis a,float len,float edge){
    for(float side:{1.f,-1.f}){
        V p=a.at(0,side*edge),q=a.at(len,side*edge);
        railing(w,p,q,true);
        // Narrow silver crash rail backed by the vertical guard.
        Axis r{p-a.u.left()*(side*.21f),a.u};
        for(float d=0;d<len;d+=1.92f){
            V u=r.at(d),v=r.at(min(d+1.92f,len));
            w.select(u,1);
            w.pole({u,w.ground(u)+.54f},{v,w.ground(v)+.54f},.077f,cap,6);
            w.pole({u,w.ground(u)+.368f},{v,w.ground(v)+.368f},.056f,zinc,6);
        }
    }
    for(float z:{0.f,len})for(float d:{-.074f,.074f})
        w.marking(a.at(z+d,edge-.3f),a.at(z+d,-edge+.3f),.064f,0x535153);
}

void blueArch(World& w){
    // The walkway follows F1026 across the paired Nojak-ro carriageways.
    constexpr float span=45.54f,mid=span*.5f;
    V u=footbridge.u,v=u.left(),center=footbridge.at(mid);
    float y=w.ground(center);
    for(float s:{-15.f,15.f})y=max(y,w.ground(center+u*s));
    float floor=y+6.26f;
    w.select(center);
    w.box(center,u,span,4.38f,floor-.74f,.68f,{0xb8b7b0,Granite});
    w.box(center,u,span,4.67f,floor-.102f,.17f,cap);
    for(float s:{-1.f,1.f}){
        V end=center+u*(s*21.07f);
        float h=w.ground(end);
        w.box(end,u,2.7f,4.48f,h-.08f,floor-h-.6f,base);
        w.solid(end,u,2.7f,4.48f);
        w.box(end,u,3.23f,4.64f,floor-.98f,.29f,shade);
        V edge=center+v*(s*2.18f);
        w.box(edge,u,span,.16f,floor+.05f,.138f,zinc);
        w.box(edge,u,span,.105f,floor+1.246f,.095f,cap);
        for(int i=-28;i<=28;i++){
            V p=edge+u*(i*.799f);
            w.box(p,u,.054f,.066f,floor+.152f,1.106f,zinc);
            if(i%4==0)w.box(p,u,.105f,.105f,floor+1.32f,.042f,{0xffeccc,Lantern});
        }
        // Canted arches spring from the abutments and meet above the deck.
        auto curve=[&](float t){
            return P{center+u*(t*20.98f)+v*(s*(.37f+2.4f*t*t)),
                     floor+10.21f-13.96f*(.22f*fabsf(t)+.78f*t*t)};
        };
        for(int i=-24;i<24;++i){
            P a=curve(i/24.f),b=curve((i+1)/24.f);
            w.pole(a,b,.48f,blue,8);
            w.pole(a+P{0,.34f,0},b+P{0,.34f,0},.182f,sky,6);
            if(i%6==0&&abs(i)<=18)
                w.pole(a,{edge+u*(20.98f*i/24.f),floor+.08f},.041f,shade,5);
        }
        // The short approach flight lands on the verge, clear of traffic.
        V start=end+u*(s*1.68f);
        for(int i=0;i<32;i++){
            V p=start+v*(s*(i*.342f+2.27f));
            float ground=w.ground(p),top=floor+(ground-floor)*(i/32.f);
            w.box(p,v,.346f,2.41f,top-.32f,.32f,base);
            if(i%4==0)for(float side:{-1.f,1.f})
                w.box(p+u*(side*1.145f),u,.068f,.07f,top-.02f,1.08f,zinc);
            if(i==16)w.box(p,u,1.46f,.64f,ground-.04f,max(.05f,top-ground),base);
        }
        V a=start+v*(s*2.27f),b=a+v*(s*10.94f);
        for(float side:{-1.f,1.f}){
            V d=u*(side*1.145f);
            w.pole({a+d,floor+1.04f},{b+d,w.ground(b)+1.04f},.062f,zinc,7);
        }
        w.block(a,b,1.14f);
    }
    w.roadMask(center-u*18,center+u*18,1.1f,2,4.8f);
}
}
void bridges(World& w){
    deck(w,creative,71.75f,9.98f);
    divider(w,{creative.at(5),creative.u},61.7f);
    deck(w,meeting,65.4f,7.69f);
    railing(w,meeting.at(1.4f),meeting.at(63));
    deck(w,parkway,50.1f,12.74f);
    divider(w,{parkway.at(1.2f),parkway.u},47.7f);
    blueArch(w);
}
}
