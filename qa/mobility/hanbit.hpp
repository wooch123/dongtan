#pragma once
#include "../../src/mobility/hanbit.hpp"
#include <iostream>

namespace village::mobility::hanbit {
// Single right turn from the near lane. Track the rear axle through
// an arc tangent to both the street and the slightly skew hotel passage.
inline bool hotelTurn(const World& w,const Street& street){
    const auto& a=street.arms[0];
    V curb=a.at(street.hotel,1),south=-a.road.u;
    V in=(a.at(street.throat(6),1,6)-curb).unit();
    constexpr float radius=4.10f,offset=2.15f;
    float depth=radius*(1+dot(in,a.road.u))-offset;
    V pivot=a.at(street.throat(depth),1,depth)-in.left()*radius;
    float angle=acosf(dot(south,in));
    vector<Barrier> nearLane;
    for(auto& b:w.barriers)
        if((nearest(curb,b.a,b.b)-curb).len()<16+b.r)nearLane.push_back(b);
    // The 4.90 x 2.08 m body extends 1.04 m behind the rear axle.
    // Even the outermost corner moves less than 22 mm per half step.
    float gap=100,lipMax=0,frontDepth=0,grade=0;
    int samples=0,tyres=0;
    V last[4]{};
    for(int k=-100;k<=320;k++){
        float t=angle*clamp(k/240.f,0.f,1.f);
        V u=south*cosf(t)-south.left()*sinf(t);
        V axle=pivot+u.left()*radius+u*((k-clamp(k,0,240))*.04f);
        if(a.across(axle+u*3.86f)-a.half>7.6f)break;
        V body=axle+u*1.41f;
        for(auto& b:nearLane){
            V half=(b.b-b.a)*.5f,d=b.a+half-body;
            auto sep=[&](V v){
                return fabsf(dot(d,v))-fabsf(dot(half,v))-2.45f*fabsf(dot(u,v))-1.04f*fabsf(cross(u,v));
            };
            float separation=max(sep(u),sep(u.left()));
            if(half.len()>.0001f)separation=max(separation,sep(half.left().unit()));
            gap=min(gap,separation-b.r);
        }
        int i=0;
        for(float x:{-.86f,.86f})for(float z:{0.f,2.82f}){
            V p=axle+u*z+u.left()*x;
            if(samples){
                V q=last[i];
                grade=max(grade,fabsf(w.ground(p)-w.ground(q))/(p-q).len());
                float d=a.across(p)-a.half,e=a.across(q)-a.half;
                if(e<0&&d>=0){
                    lipMax=max(lipMax,street.lip(q+(p-q)*(-e/(d-e)),a.left));
                    ++tyres;
                }
            }
            last[i++]=p;
        }
        frontDepth=a.across(axle+u*3.86f)-a.half;
        ++samples;
    }
    float lower=gap-.022f;
    std::cout<<"Hotel turn poses "<<samples<<" depth "<<frontDepth<<" tyres "<<tyres<<" lip "<<lipMax
             <<" grade "<<grade<<" gap "<<gap<<" lower "<<lower<<"\n";
    return tyres==4&&lipMax<.009f&&grade<.065f&&frontDepth>7.55f&&lower>.09f;
}
inline bool inspect(const World& w){
    if(!w.localBuildings)return true;
    Street street(w);
    int failed=0,steps=0,probes=0,drive=0,close=0;
    auto fail=[&](const char* issue,int i,V p){
        auto& a=street.arms[i];
        if(failed++<12)std::cout<<"Hanbit "<<issue<<" link "<<i<<" at "<<a.along(p)<<" side "<<a.across(p)<<"\n";
    };
    auto walk=[&](int i,V p,V q,bool foot){
        if(!w.validSpawn(q)||(w.step(p,q-p)-q).len()>.003f)fail("walk",i,q);
        if(foot&&(w.pixel(q).asphalt>127||w.pixel(q).path<128))fail("path",i,q);
        ++steps;
    };
    for(int i=0;i<4;i++){
        auto& a=street.arms[i];
        for(float side:{-1.f,1.f}){
            for(float inset:{1.46f,1.93f,2.40f})for(float dir:{-1.f,1.f}){
                float start=dir>0?a.start+.22f:a.finish-.22f;
                auto path=[&](float s){return a.at(s,side,street.walkDepth(i,side,s,inset));};
                V p=path(start);
                for(float s=start+dir*.08f;s>a.start+.20f&&s<a.finish-.2f;s+=dir*.08f){
                    V q=path(s);
                    walk(i,p,q,true);p=q;
                }
            }
            for(float s=a.start;s<=a.finish;s+=.08f){
                if(w.lineDistance(a.at(s,side),w.find(side>0?a.left:a.right))>.174f)
                    fail("edge",i,a.at(s,side));
                V p=a.road.at(s,i==3?0.f:side*1.63f);
                if(!w.clear(p,1.04f))fail("traffic",i,p);
                for(float gap:{1.04f,-1.04f})if(w.pixel(p+a.road.u.left()*gap).asphalt<128)fail("lane",i,p);
                ++probes;
            }
        }
    }
    auto& approach=street.arms[0];
    if(!hotelTurn(w,street))fail("hotel turn",0,approach.at(street.hotel,1));
    int slots=0,bars=0,ends=0;
    V curb=approach.at(street.hotel,1);
    Axis in=district::line(curb,approach.at(street.throat(6),1,6));
    int covers=0,repaired=0,joint=0;
    for(auto& [key,b]:w.batches)if(b.detail==1||b.detail==2){
        for(auto& v:b.vert){
            V p=v.p.flat();
            if((p-curb).len()>6.3f)continue;
            float s=approach.along(p)-street.hotel,d=approach.across(p)-approach.half;
            float h=v.p.y-w.ground(p);
            if(v.color==Paint(0x786c60,Cover).code()){
                covers++;
                if(s<1.64f||s>2.33f||d<4.14f||d>5.06f||fabsf(h-.031f)>.001f)
                    fail("corner lid",0,p);
            }else if(v.color==Paint(0x524f4d,Granite).code()){
                repaired++;
                if(s>1.90f||d>-.037f||d<-.3f||fabsf(h-.020f)>.001f)
                    fail("gutter mortar",0,p);
            }else if(v.color==Paint(0x514d52,Plain).code()){
                joint++;
                if(s<1||s>1.45f||d<2.08f||d>3.29f||fabsf(h-.033f)>.001f)
                    fail("approach crack",0,p);
            }
        }
    }
    std::cout<<"Hotel lid vertices "<<covers<<" repairs "<<repaired<<" seam "<<joint<<"\n";
    if(covers!=8||repaired!=76||joint!=28)fail("hotel wear",0,curb);
    for(auto& [key,b]:w.batches){
        if(b.detail!=1)continue;
        for(size_t j=1;j<b.vert.size();++j){
            const auto& v=b.vert[j-1];
            V p=v.p.flat(),q=b.vert[j].p.flat();
            if((p-curb).len()>6.5f)continue;
            auto match=[&](V x,V y){return (p-x).len()<.003f&&(q-y).len()<.003f;};
            if(v.color==Paint(0x232529,Metal).code()){
                for(int k=0;k<8;k++){
                    float s=street.hotel+1.924f+k*.062f;
                    if(match(approach.at(s,1,-.291f),approach.at(s+.045f,1,-.291f)))slots|=1<<k;
                }
            }else if(v.color==Paint(0x56585d,Steel).code()){
                for(int k=0;k<5;k++){
                    float d=5.824f+k*.05f;
                    if(match(in.at(d,-1.32f),in.at(d+.016f,-1.32f)))bars|=1<<k;
                }
            }else if(v.color==Paint(0xe0aa3d,Guide).code()){
                float x=approach.along(p)-street.throat(2.24f);
                // Both raised strips must clear the last new paver before
                // joining the lower guide texture on the older footway.
                if(fabsf(fabsf(x)-1.504f)<.01f&&fabsf(approach.across(p)-approach.half-2.24f)<.002f&&
                   (approach.along(q)-street.hotel)*(x<0?-1.f:1.f)>6.44f&&
                   min(v.p.y-w.ground(p),b.vert[j].p.y-w.ground(q))>.03f)
                    ends|=x<0?1:2;
            }
        }
    }
    std::cout<<"Hotel drain slots "<<slots<<" channel "<<bars<<" tactile ends "<<ends<<"\n";
    if(slots!=255||bars!=31||ends!=3)fail("hotel details",0,curb);
    float spare=10;
    for(float x:{-1.04f,0.f,1.04f}){
        float s=street.hotel+x;
        for(float z=-2.4f;z<7.6f;z+=.06f){
            V p=approach.at(street.throat(z)+x,1,z);
            // Check the actual 2.08 m body and record the remaining distance
            // to the pillars and side walls on either side of the throat.
            float gap=10;
            for(const auto& b:w.barriers)gap=min(gap,(p-nearest(p,b.a,b.b)).len()-b.r);
            spare=min(spare,gap);
            if(gap<.132f)++close;
            if(gap<.10f)fail("hotel",0,p);
            ++drive;
        }
        if(street.lip(approach.at(s,1),approach.left)>.009f||
           street.lip(approach.at(s,-1),approach.right)<.121f)
            fail("hotel kerb",0,approach.at(s,1));
    }
    for(auto c:zebras){
        auto& a=street.arms[c.arm];
        for(float d:{-1.f,1.f})for(float delta:{-.85f,0.f,.85f}){
            float s=c.station+delta;
            V p=a.at(s,d,2.43f),end=a.at(s,-d,2.43f);
            if(street.lip(a.at(s,d),d>0?a.left:a.right)>.009f)fail("lip",c.arm,p);
            for(int j=1;j<=160;j++){
                V q=p+(end-p)*(1.f/(161-j));
                walk(c.arm,p,q,false);p=q;
            }
        }
    }
    std::cout<<"Hanbit steps "<<steps<<" through "<<probes<<" hotel "<<drive<<" margin "<<spare<<" m, below 132 mm "<<close<<", errors "<<failed<<"\n";
    return failed==0;
}
}
