#pragma once
#include "northshops.hpp"
#include "street_grade.hpp"

namespace village::mobility::northshops {
// The two ends belong to the chamfered crossing and the garage apron.
// The kerb diverges from the shop wall as it approaches the crossing.
struct TowerWalk {
    const Lane& lane;
    const Cut& garage;
    V west,east;
    TowerWalk(const World& w,const Lane& l,const Cut& c):
        lane(l),garage(c),west(w.find(93).pts[1]),east(w.find(93).pts[0]){}
    V at(float s,float d)const{return lane.kerb(s,-1,d);}
    float depth(float s)const{
        float t=(s-lane.along(west))/dot(east-west,lane.base.u);
        return dot(at(s,0)-(west+(east-west)*t),lane.base.u.left());
    }
    float end()const{return garage.s-towerApron;}
    // Preserve the existing levels on both edges. Take the samples
    // before editing the grid so the result is independent of scan order.
    void grade(World& w)const{
        struct Profile {float edge,fall;};
        constexpr int start=17,finish=32;
        Profile profile[finish-start+1];
        for(int i=0;i<=finish-start;i++){
            float s=float(start+i),d=depth(s);
            float a=w.ground(at(s,0)),b=w.ground(at(s,d));
            profile[i]={a,(b-a)/d};
        }
        auto fade=[](float x){x=clamp(x,0.f,1.f);return x*x*(3-2*x);};
        gradeLand(w,at(23,4),18,[&](V p,float& h){
            float s=lane.along(p);
            if(s<=start||s>=finish)return;
            float d=dot(at(s,0)-p,lane.base.u.left());
            if(d<=0||d>=depth(s))return;
            int i=int(s)-start;
            auto y=[&](int j){return profile[j].edge+profile[j].fall*d;};
            float line=y(i)+(y(i+1)-y(i))*(s-start-i);
            // Carry the raised crossing landing into the guide. Going
            // straight to the chord here steepens the west approach.
            line+=.060f*fade(d/2.2f)*fade((depth(s)-d)/3.2f)*fade((31-s)/11);
            float weight=fade((s-start)/4)*fade((finish-s)/6)*fade((depth(s)-d)/1.5f);
            h+=weight*(line-h);
        });
    }

    float offset(float s)const{
        float t=clamp((s-towerJoin)/(end()-towerJoin),0.f,1.f);
        return cornerInset+(apronInset-cornerInset)*t*t*(3-2*t);
    }
    V guide(float s)const{return at(s,offset(s));}
    void paint(World& w)const{
        auto point=[&](V p,float h){return P{p,w.ground(p)+h};};
        auto pave=[&](float a,float b,float l,float r,float u,float v,Paint m,float h){
            V p=at(a,l),q=at(b,r),x=at(b,v),y=at(a,u);
            w.select(p,1);
            w.quad(point(p,h),point(q,h),point(x,h),point(y,h),m,b-a,u-l,a,l);
        };
        // The ashlar at the windows follows the facade. The smaller
        // blocks below it stagger by half a block along the parking bays.
        float from=lane.along(west)+.12f,to=end();
        constexpr float riser=.16f,stone=1.12f;
        for(int row=0;;row++){
            float d=.39f+row*.215f;
            if(d>depth(from)-stone)break;
            for(int j=0;;j++){
                float s=from+.315f*(j-(row%2)*.5f);
                if(s>=to)break;
                float a=max(s,from)+.003f,b=min(s+.315f,to)-.003f;
                if(b-a<.01f)continue;
                float l=min(d+.209f,depth(a)-stone),r=min(d+.209f,depth(b)-stone);
                if(min(l,r)<d+.006f)continue;
                unsigned k=(j*733u+row*211u+row*j*11u)*2654435761u;
                k=(k^(k>>13))*2246822519u;
                unsigned tone=k%37<3?0x656e7cu:k%37<5?0x9fa9b4u:0x788597u;
                // Dirt lodges along the verge and the joints beside
                // the pale stone. Break up the edge of each stain.
                float wear=(k%11)*.027f;
                if(d<1.05f+wear||d>depth(a)-stone-.17f-wear)tone-=0x0b0b0bu;
                if(fabsf(d-offset(a))<.27f+wear)tone+=0x050403u;
                pave(a,b,d,d,l,r,{tone+((k>>18)%16)*0x010101u,Granite},.022f);
            }
        }
        int count=int(roundf((to-from)/.60f));
        for(int j=0;j<count;j++){
            float a=from+(to-from)*j/count+.004f,b=from+(to-from)*(j+1)/count-.004f;
            float l=depth(a),r=depth(b);
            for(int i=0;i<2;i++){
                float t=stone-(stone-riser)*.5f*i;
                float h=t-(stone-riser)*.5f+.008f;
                unsigned tone=(j*11+i*7)%19==0?0xa5a9abu:0xb7bfc7u;
                pave(a,b,l-t,r-t,l-h,r-h,{tone+((j*5+i*3)%10)*0x010101u,Granite},.026f);
            }
            pave(a,b,l-stone-.032f,r-stone-.032f,l-stone,r-stone,{0x746e69,Granite},.027f);
        }
        // The first transverse edge matches the normal at the end of
        // BankTurn. Finish square against the existing driveway strip.
        V first=(guide(towerJoin)-guide(18.f)).unit().left()*.15f;
        V last=lane.base.u.left()*.15f;
        float length=0;
        int n=int(ceilf((to-towerJoin)/.30f));
        for(int j=0;j<n;++j){
            auto edge=[&](int i,float sign){
                float t=float(i)/n,s=towerJoin+(to-towerJoin)*t;
                V p=guide(s)+(first+(last-first)*t)*sign;
                return point(p,.034f+.002f*t);
            };
            auto a=edge(j,-1),b=edge(j+1,-1);
            float run=(b-a).len();
            unsigned tone=(j*7)%19<3?0xaf9253u:0xc2a455u;
            w.select(a.flat(),1);
            w.quad(a,b,edge(j+1,1),edge(j,1),{tone,Guide},run,.30f,length,0);
            length+=run;
        }
    }
};
}
