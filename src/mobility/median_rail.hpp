#pragma once
#include "../world.hpp"

namespace village::mobility::district {
// Each section has its own pair of uprights. Leave the short dark
// gap between the adjacent sockets visible at the ends of two sections.
inline void medianRail(World& w,V p,V q,V axis,V out,bool first,bool last){
    constexpr Paint tube{0x414548,Steel},socket{0x54575a,Steel};
    constexpr Paint band{0xe5ae39,CarPaint},stripe{0xf0c46a,CarPaint};
    V a=p+out*.303f+axis*(first?.045f:.109f);
    V b=q+out*.303f-axis*(last?.045f:.109f);
    float low=w.ground(a),high=w.ground(b);
    auto post=[&](V center,float y,V direction,bool end){
        w.select(center,1);
        w.box(center,axis,.182f,.116f,y+.015f,.028f,{0x68625c,Steel});
        w.pole({center,y+.041f},{center,y+.785f},.046f,tube,10);
        for(float h:{.292f,.563f})
            w.pole({center,y+h},{center,y+h+(h<.4f?.049f:.039f)},.0475f,band,10);
        // Sloping cap and a round amber insert facing the lane.
        P top{center,y+.838f};
        P crossbar{out.left(),0},slope{out*.84f,-.5426f};
        auto cap=[&](int i){
            float angle=i*(2*pi/12),x=cosf(angle),z=sinf(angle);
            V d=(out*x+out.left()*z)*.048f;
            return std::array<P,3>{P{center+d,y+.782f},top+P{d,-.031f*x},
                                   top+(slope*x+crossbar*z)*.0395f};
        };
        auto prev=cap(0);
        for(int i=1;i<=12;++i){
            auto row=cap(i);
            w.quad(row[0],prev[0],prev[1],row[1],tube);
            w.quad(row[1],prev[1],prev[2],row[2],socket);
            w.tri(top,row[2],prev[2],{0xffcf60,CarPaint});
            prev=row;
        }
        w.select(center,2);
        w.pole({center,y+.042f},{center,y+.065f},.052f,{0x514d49,Steel},8,.9f);
        for(float s:{-1.f,1.f}){
            V bolt=center+axis*(.072f*s);
            w.pole({bolt,y+.043f},{bolt,y+.054f},.009f,{0x766456,Steel},6);
            w.oval({bolt,y+.054f},.009f,.002f,.009f,{0x908374,Steel},6,2);
        }
        for(float h:{.20f,.463f,.726f}){
            P origin{center,y+h};
            w.pole(origin+P{direction*(end?-.032f:-.094f),0},
                   origin+P{direction*.106f,0},.035f,socket,8);
            V pin=center+direction*.078f+out*.035f;
            w.oval({pin,y+h},.007f,.007f,.007f,{0x93908b,Steel},5,2);
        }
    };
    post(a,low,axis,first);
    post(b,high,-axis,last);
    w.select((a+b)*.5f,1);
    for(float h:{.20f,.463f,.726f}){
        P l{a,low+h},r{b,high+h};
        w.pole(l,r,.029f,tube,8);
        P d{axis*.112f,0},v{out*.0295f,0},up{0,.0105f,0};
        P x=l+d+v,z=r-d+v;
        if(dot(axis.left(),out)<0)std::swap(x,z);
        w.quad(x-up,z-up,z+up,x+up,stripe);
    }
}
}
