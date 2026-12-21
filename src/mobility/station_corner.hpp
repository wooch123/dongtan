#pragma once
#include "station_drive.hpp"
#include "northshops.hpp"
#include "civic_post.hpp"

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
    // Three distinct posts on the kerb side of the guidance strip.
    // Only reproduce the verified crossing, prohibition and right arrow.
    void signs(World& w)const{
        V u=(drive.bank(24,0)-drive.bank(23,0)).unit();
        V n=-u*.96f+u.left()*.28f,right=n.left();
        const Paint steel{0x888c8d,Steel},dark{0x433334,Metal},nut{0x6e6d68,Metal};
        auto mast=[&](V p,float r,float top,Paint m){
            w.select(p,1);
            float y=w.ground(p);
            float pad=r+.059f;
            w.block(p,p,pad);
            w.box(p,u,2*pad,2*pad,y-.01f,.063f,nut);
            w.pole({p,y+.046f},{p,y+top},r,m,12,.79f);
            w.pole({p,y+.048f},{p,y+.215f},r+.022f,m,12,.89f);
            for(float a:{-.81f,.81f})for(float b:{-.81f,.81f}){
                V q=p+(right*a+n*b)*pad;
                w.pole({q,y+.053f},{q,y+.072f},.014f,steel,6);
            }
            w.oval({p,y+top},r*.84f,.024f,r*.84f,steel,10,3);
            return y;
        };
        V main=drive.bank(24.61f,.432f);
        float y=mast(main,.101f,5.94f,dark);
        for(int i=0;i<14;++i){
            V v=dir(2*pi*i/14);
            w.pole({main+v*.099f,y+.163f},{main+v*.094f,y+2.03f},
                   .006f,{i%3==0?0x735142u:0x322628u,Steel},4);
        }
        northshops::crossingPlates(w,main,n,y+3.411f,y+2.681f);
        // The high blue blade projects over the road. Its lettering is
        // cut off in the reference. Keep the visible arrow and frame.
        V out=u.left(),face=-u;
        auto arm=[&](float x,float h,float z=0.f){return P{main+out*x+face*z,y+h};};
        for(float h:{5.04f,5.53f}){
            w.pole(arm(0,h),arm(2.19f,h),.033f,steel,7);
            w.pole(arm(0,h-.046f),arm(0,h+.046f),.106f,nut,12);
        }
        w.pole(arm(.085f,5.058f),arm(.405f,5.52f),.026f,nut,6);
        w.box(main+out*1.388f+face*.06f,out,1.704f,.057f,y+4.891f,.751f,steel);
        w.quad(arm(2.21f,4.92f,.091f),arm(2.21f,5.611f,.091f),
               arm(.566f,5.611f,.091f),arm(.566f,4.92f,.091f),{0x283f89,Plain});
        Paint stripe{0xe6e4d8,Plain};
        w.quad(arm(1.974f,5.166f,.095f),arm(1.974f,5.268f,.095f),
               arm(1.04f,5.268f,.095f),arm(1.04f,5.166f,.095f),stripe);
        w.tri(arm(1.04f,5.067f,.095f),arm(1.04f,5.371f,.095f),arm(.785f,5.217f,.095f),stripe);
        mast(drive.bank(27.49f,.461f),.092f,6.42f,steel);
        V arrow=drive.bank(22.865f,.449f);
        y=mast(arrow,.047f,2.514f,steel);
        w.box(arrow+n*.068f,right,.663f,.041f,y+1.808f,.646f,steel);
        auto pt=[&](float x,float h,float z){return P{arrow+n*z+right*x,y+h};};
        const Paint white{0xf1eee7,Plain},blue{0x314699,Plain};
        auto sheet=[&](float d,float a,float b,Paint paint){
            w.quad(pt(-.319f,a,d),pt(-.319f,b,d),pt(.319f,b,d),pt(.319f,a,d),paint);
        };
        sheet(.092f,1.815f,2.446f,white);
        sheet(.095f,2.046f,2.439f,blue);
        w.quad(pt(-.257f,2.193f,.099f),pt(-.257f,2.29f,.099f),
               pt(.074f,2.29f,.099f),pt(.074f,2.193f,.099f),white);
        w.tri(pt(.074f,2.088f,.099f),pt(.074f,2.392f,.099f),pt(.267f,2.24f,.099f),white);
        mallramp::lettering(w,arrow+n*.099f,right,y+1.991f,.126f,L"일방통행",{0x262527,Plain});
    }
    void paint(World& w)const{
        signs(w);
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
