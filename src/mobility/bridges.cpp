#include "sections.hpp"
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
    using namespace levels;
    V u=footbridge.u,v=u.left(),center=footbridge.at(span*.5f);
    float floor=levels::deck(w);
    w.select(center);
    w.box(center,u,span+2.44f,4.38f,floor-.81f,.68f,{0xb8b7b0,Granite});
    w.box(center,u,span+2.44f,4.67f,floor-.17f,.17f,{0xb2a89b,Granite});
    for(int j=-14;j<=14;j++)w.box(center+u*(j*1.6f),u,.028f,4.3f,floor,.004f,shade);
    w.box(center,u,span-2.4f,.29f,floor,.012f,{0xe4b548,Guide});
    for(float s:{-1.f,1.f}){
        V end=center+u*(s*21.07f);
        float h=w.ground(end);
        w.box(end,u,2.7f,4.48f,h-.08f,floor-h-.6f,base);
        w.solid(end,u,2.7f,4.48f);
        w.box(end,u,3.23f,4.64f,floor-.98f,.29f,shade);
        V edge=center+v*(s*deckHalf);
        V axis=edge-u*(s*rail);
        auto guard=[&](V p,V along,float length){
            w.box(p,along,length,.16f,floor,.138f,zinc);
            w.box(p,along,length,.105f,floor+1.18f,.095f,cap);
            int n=int(ceilf(length/.214f));
            for(int i=0;i<=n;i++){
                V q=p+along*(length*(i/float(n)-.5f));
                bool post=i%6==0;
                w.box(q,along,post?.072f:.026f,post?.085f:.036f,floor+.13f,1.06f,zinc);
                if(i%18==0)w.box(q,along,.119f,.12f,floor+1.277f,.042f,{0xffeccc,Lantern});
            }
        };
        guard(axis,u,span);
        guard(stair(s,0,s*rail),v,deckHalf*2);
        // Canted arches spring from the abutments and meet above the deck.
        auto curve=[&](float t){
            return P{center+u*(t*20.98f)+v*(s*(.37f+4.64f*t*t)),
                     floor+10.21f-13.96f*(.22f*fabsf(t)+.78f*t*t)};
        };
        for(int i=-24;i<24;++i){
            P a=curve(i/24.f),b=curve((i+1)/24.f);
            w.pole(a,b,.48f,blue,8);
            w.pole(a+P{0,.34f,0},b+P{0,.34f,0},.182f,sky,6);
            if(i%6==0&&abs(i)<=12){
                V tie=edge+u*(20.98f*i/24.f);
                P elbow{tie,floor+2.62f};
                w.pole(a,elbow,.041f,shade,5);
                w.pole(elbow,{tie,floor+.08f},.041f,shade,5);
            }
        }
        // Two flights with a flat rest. The eye follows the line through
        // the tread noses rather than jumping vertically on every riser.
        for(int k=0;k<2;k++){
            float start=deckHalf+k*(flight+rest);
            for(int i=0;i<steps;i++){
                float d=start+i*tread;
                V p=stair(s,d+tread*.5f);
                float top=stairHeight(w,s,d+tread*.5f,0);
                w.box(p,u,2.42f,tread+.003f,top-.39f,.39f,base);
                w.box(p+v*(s*.112f),u,2.28f,.046f,top,.005f,{0xe3b45b,Plain});
            }
        }
        V landing=stair(s,deckHalf+flight+rest*.5f);
        float y=stairHeight(w,s,deckHalf+flight,0);
        w.box(landing,u,2.42f,rest,y-.39f,.39f,base);
        w.box(landing,u,1.52f,.73f,w.ground(landing)-.1f,y-w.ground(landing),base);
        for(float side:{-1.f,1.f}){
            for(int i=0;i<3;i++){
                float d=deckHalf+(i?flight:0)+(i==2?rest:0);
                float len=i==1?rest:flight;
                auto pos=[&](float a,float h){return P{stair(s,a,side*rail),stairHeight(w,s,a,0)+h};};
                for(float h:{.09f,.65f,1.08f})
                    w.pole(pos(d,h),pos(d+len,h),h>1?.048f:.031f,zinc,7);
                int n=i==1?6:24;
                for(int j=0;j<=n;j++){
                    float a=d+len*j/n;
                    w.pole(pos(a,-.07f),pos(a,1.08f),j%4==0?.04f:.018f,zinc,5);
                }
            }
            w.block(stair(s,deckHalf,side*rail),stair(s,bottom,side*rail),.072f);
        }
        w.block(stair(s,deckHalf),stair(s,bottom-1.67f),1.14f);
        w.roadMask(stair(s,bottom),stair(s,bottom+3),1.14f,1,.26f);
        for(int j=0;j<5;j++){
            V p=stair(s,bottom+.39f,(j-2)*.33f);
            w.box(p,u,.32f,.38f,w.ground(p)-.041f,.054f,{0xf3bf43,Tactile});
        }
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
