#pragma once
#include "station_drive.hpp"
#include "northshops.hpp"

namespace village::mobility::jiseong {
// The west guide turns past the chamfer before it divides at the
// south landing on Jungsimsangga 2-gil. Use the same three metre
// landing as the zebra, even where the two road axes are not square.
struct BankTurn {
    const RearDrive& drive;
    const northshops::Lane& lane;
    static constexpr float mid=northshops::crossings[0].station;
    V walk(int i)const{
        if(i==0)return drive.bank(RearDrive::bankEnd,1.374f);
        if(i==1)return drive.bank(26.94f,1.374f);
        return lane.kerb(i==2?13.75f:i==3?mid:i==4?18.f:northshops::towerJoin,-1,northshops::cornerInset);
    }
    void paint(World& w)const{
        auto point=[&](V p,float h){return P{p,w.ground(p)+h};};
        // Continue the light and dark stone inserts into the wider
        // corner. The inner side meets the existing shop forecourt.
        auto start=[](float x){return 23.6f+.48f*max(0.f,x-2.52f);};
        auto stop=[&](float x){
            // Clip each strip against the curved inner edge, then
            // follow the straight section of the north kerb.
            float a=max(0.f,1.56f-x);
            float radius=31.36f+sqrtf(max(0.f,1.45f*1.45f-a*a));
            V v=drive.bank(31,x)-drive.bank(30,x);
            float end=30+(-3.44f-lane.across(drive.bank(30,x)))/dot(v,lane.base.u.left());
            return min(radius,end);
        };
        for(int j=0;j<27;++j){
            float x=.12f+j*.30f;
            int count=int(roundf((stop(x+.15f)-start(x+.15f))/.30f));
            auto edge=[&](float u,int i){
                float d=start(u)+(stop(u)-start(u))*(float(i)/count);
                return drive.bank(d,u);
            };
            for(int i=0;i<count;++i){
                V a=edge(x,i),b=edge(x+.30f,i);
                V c=edge(x+.30f,i+1),e=edge(x,i+1);
                int k=(i+3*j)%13;
                unsigned col=k==1?0xc8c9c5u:k==7?0x80868du:(i+2*j)%7?0xa3a9afu:0x9ca0a7u;
                bool rim=i==count-1||j==26||(i==0&&j>=8);
                w.select((a+c)*.5f,1);
                w.quad(point(a,.019f),point(b,.019f),point(c,.019f),point(e,.019f),
                       rim?Paint(0x969590,Granite):Paint(col,BrickGrey),.30f,.30f,x,.30f*i);
            }
        }
        auto direction=[&](int i){return (walk(i+1)-walk(i)).unit();};
        auto side=[&](int i){
            V a=direction(max(0,i-1)),b=direction(min(4,i));
            return (a+b).left()*(.15f/(1+dot(a,b)));
        };
        float dist=0;
        for(int i=0;i<5;++i){
            V a=walk(i),b=walk(i+1),va=side(i),vb=side(i+1);
            float length=(b-a).len();
            int count=int(ceilf(length/.3f));
            for(int j=0;j<count;++j){
                auto edge=[&](int n,float sign){
                    float f=float(n)/count;
                    return point(a+(b-a)*f+(va+(vb-va)*f)*sign,.034f);
                };
                w.select(a+(b-a)*(float(j)/count),1);
                w.quad(edge(j,-1),edge(j+1,-1),edge(j+1,1),edge(j,1),
                       {0xe5b340,Guide},length/count,.3f,dist,0);
                dist+=length/count;
            }
        }
        V branch=walk(3),u=lane.base.u*.30f,v=u.left();
        w.select(branch,1);
        w.quad(point(branch-u-v,.039f),point(branch+u-v,.039f),
               point(branch+u+v,.039f),point(branch-u+v,.039f),{0xdfad3c,Tactile},.6f,.6f);

        // The double yellow arcs stop short of the first white bar.
        // Offset both strokes from the same curve as the stone gutter.
        auto bend=[&](float t){
            V a=drive.bank(30.66f,0),b=drive.bank(33.07f,0),c=lane.kerb(12.5f,-1);
            return (a+(b-a)*t)*(1-t)+(b+(c-b)*t)*t;
        };
        auto path=[&](int i){
            if(i<0)return drive.bank(30.66f+.30f*i,0);
            if(i>12)return lane.kerb(12.5f+(i-12)*.30f,-1);
            return bend(i/12.f);
        };
        for(int i=-31;i<15;++i){
            auto strip=[&](float inner,float outer,float h,Paint paint){
                auto p=[&](int j,float x){
                    return point(path(j)+(path(j+1)-path(j-1)).unit().left()*x,h);
                };
                w.select(path(i),1);
                w.quad(p(i,inner),p(i+1,inner),p(i+1,outer),p(i,outer),
                       paint,(path(i+1)-path(i)).len(),outer-inner);
            };
            if(i>=-23)strip(.10f,.39f,.013f,{i%6?0x989894u:0x908d85u,Granite});
            strip(.41f,.53f,.024f,{district::amber,RoadPaint});
            strip(.61f,.694f,.024f,{i%5?0xd3a13bu:0xbf9a53u,RoadPaint});
        }

        // Two pairs of round lids. The rims meet, and interrupt, the
        // worn paint along the southwest end of the crossing.
        auto lid=[&](float s,float z,float r){
            V p=lane.kerb(s,-1,-z);
            w.select(p,1);
            for(float h:{.029f,.033f}){
                auto q=[&](float x,float y){
                    return point(p+(lane.base.u*x+lane.base.u.left()*y)*r,h);
                };
                w.quad(q(-1,-1),q(1,-1),q(1,1),q(-1,1),
                       {h<.03f?0x413c3au:0x584d49u,Cover},2,2,-1,-1);
                r-=.026f;
            }
        };
        lid(12.13f,2.37f,.32f);
        lid(12.18f,1.21f,.3f);
        lid(16.98f,2.12f,.332f);
        lid(17.88f,1.18f,.27f);
    }
};
}
