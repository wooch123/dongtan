#pragma once
#include "district.hpp"

namespace village::mobility::district {
// The flower bed is offset towards the civic centre. Only the east side
// carries the rail, so the western kerb forms the other solid boundary.
inline void medianBed(World& w,Axis axis,float start,float finish,bool south){
    axis.p=axis.at(0,.062f);
    auto at=[&](float t,float x,float h){
        V p=axis.at(t,x);
        return P{p,w.ground(p)+h};
    };
    auto pave=[&](float a,float b,float x,float z,float h,Paint m){
        w.quad(at(a,x,h),at(a,z,h),at(b,z,h),at(b,x,h),m,z-x,b-a,x,a);
    };
    // Follow the semicircular return on the crossing side. The outer
    // wall has two courses with a small setback above the base.
    constexpr float outer=.293f,inner=.211f;
    constexpr Paint course{0x928e87,Granite},cap{0xb8b6b0,Granite};
    auto rim=[&](P a,P b,P c,P d,Paint stone){
        auto level=[](P p,float h){p.y+=h;return p;};
        P u=level(a,.125f),v=level(b,.125f);
        P l=a+(d-a)*.12f,r=b+(c-b)*.12f;
        P k=level(l,.132f),j=level(r,.132f);
        P topL=level(l,.256f),topR=level(r,.256f);
        w.quad(level(a,.008f),level(b,.008f),v,u,course);
        w.quad(u,v,j,k,cap);
        w.quad(k,j,topR,topL,stone);
        w.quad(topL,topR,level(c,.256f),level(d,.256f),cap);
        w.quad(level(c,.212f),level(d,.212f),level(d,.256f),level(c,.256f),course);
    };
    float end=south?finish:start,sign=south?1.f:-1.f;
    float center=end+sign*(south?.38f:.22f);
    w.select(axis.at(end),1);
    for(float side:{-1.f,1.f}){
        float a=min(center,end),b=max(center,end);
        if(side<0)std::swap(a,b);
        rim(at(a,side*outer,0),at(b,side*outer,0),at(b,side*inner,0),at(a,side*inner,0),cap);
    }
    constexpr Paint fill{0x594d36,Granite};
    pave(min(center,end),max(center,end),-inner,inner,.228f,fill);
    auto circle=[&](int i,float r,float h){
        float angle=i*(pi/16);
        return at(center+sign*r*sinf(angle),sign*r*cosf(angle),h);
    };
    for(int i=0;i<16;++i){
        rim(circle(i,outer,0),circle(i+1,outer,0),circle(i+1,inner,0),circle(i,inner,0),
            {i<8?0xb0ada6u:0xa9a7a1u,Granite});
        w.tri(at(center,0,.228f),circle(i,inner,.228f),circle(i+1,inner,.228f),fill);
    }
    // Low ground cover leaves the curved stone lip visible.
    w.select(axis.at(center),2);
    for(int i=0;i<84;++i){
        float a=i*2.39996f,r=.154f*sqrtf((i+.5f)/84.f);
        float t=center+(end-center)*(i%5)*.25f+sign*r*sinf(a);
        P p=at(t,r*cosf(a),.226f);
        V stem=dir(a)*.038f;
        P top=p+P{stem,.081f+.048f*sinf(a*3)};
        P wing{stem.left(),0};
        w.quad(p-wing,p+wing,top+wing,top-wing,{i%3?0xabba56u:0x87943bu,Sprig},1,1);
    }
    int slabs=int(ceilf(finish-start));
    float length=(finish-start)/slabs;
    for(int i=0;i<slabs;++i){
        float a=start+i*length,b=a+length;
        w.select(axis.at(a),1);
        for(float side:{-1.f,1.f}){
            float x=side*outer,z=side*inner;
            auto edge=[&](float p,float q,Paint m){
                if(side<0)std::swap(p,q);
                rim(at(p,x,0),at(q,x,0),at(q,z,0),at(p,z,0),m);
            };
            edge(a,b-.008f,{i%5?0xb0aba1u:0xa7a29au,Granite});
            edge(b-.008f,b,{0x665e53,Granite});
        }
        if(south?i==0:i==slabs-1){
            float t=i==0?a:b,dx=i==0?outer:-outer;
            w.quad(at(t,-dx,.008f),at(t,dx,.008f),at(t,dx,.256f),at(t,-dx,.256f),
                   {0x938d83,Granite});
            if(i==0){pave(a,a+.06f,-inner,inner,.256f,cap);a+=.06f;}
            else {pave(b-.06f,b,-inner,inner,.256f,cap);b-=.06f;}
        }
        for(int k=0;k<4;++k){
            float t=a+(b-a)*k*.25f;
            pave(t,t+(b-a)*.25f,-inner,inner,.228f,{k==i%4?0x655341u:0x574839u,Granite});
        }
        w.select(axis.at(a),2);
        for(int j=0;j<12;++j){
            int n=i*12+j;
            float t=a+(b-a)*(j+.5f)/12,x=.143f*sinf(n*2.37f);
            P p=at(t,x,.232f);
            V u=dir(n*1.17f)*(.011f+.004f*(n%4));
            w.tri(p-P{u,0},p+P{u.left()*.46f,.005f},p+P{u,0},
                  {n%3?0x826745u:0xa49066u,Granite});
        }
    }
    // Sprig is an alpha cutout with clamped texture coordinates. Give
    // every spray the full texture and layer them around each branch.
    int plants=int((finish-start)/.32f);
    for(int i=0;i<plants;++i){
        float t=start+(finish-start)*(i+.5f)/plants;
        float phase=i*2.39f+(south?.3f:1.9f);
        float x=.021f*sinf(phase);
        bool thin=south&&(fabsf(t-30.4f)<.92f||fabsf(t-9.75f)<.56f);
        float top=.813f+.041f*sinf(t*1.81f)+.032f*cosf(phase)-(thin?.159f:0);
        if(i==0||i==plants-1)top-=.09f;
        V p=axis.at(t,x);
        float y=w.ground(p);
        w.select(p,1);
        P root{p,y+.225f},fork{p,y+.32f};
        w.pole(root,fork,.014f,{0x57432f,Bark},4,.72f);
        for(float side:{-1.f,1.f}){
            P tip=at(t+.076f*side,x+.048f*side,top-.152f);
            w.pole(fork,tip,.009f,{0x72563c,Bark},4,.3f);
        }
        for(int j=0;j<(thin?9:14);++j){
            float angle=phase+j*2.4f,s=sinf(angle),c=cosf(angle);
            float h=top+.044f*sinf(angle*3);
            float spread=(thin?.282f:.333f)+.032f*sinf(angle*2+phase);
            V delta=axis.u*(c*spread)+axis.u.left()*(s*.139f);
            V rise=axis.u*(-s*.128f)+axis.u.left()*(c*.095f);
            P base{p+rise*.24f,y+.284f+.049f*cosf(angle*2)};
            P crown{p+rise,y+h};
            unsigned color=j%3==0?0x91a44bu:j%3==1?0x7f953eu:0xb6bf5eu;
            w.quad(base-P{delta*.94f,0},base+P{delta*.94f,0},
                   crown+P{delta,.023f*s},crown-P{delta,.023f*s},{color,Sprig},1,1);
        }
        w.select(p,2);
        for(int j=0;j<6;++j){
            float a=phase+j*1.04f;
            V stem=axis.u*(.237f*sinf(a))+axis.u.left()*(.128f*cosf(a));
            V wing=axis.u*(-.115f*cosf(a))+axis.u.left()*(.103f*sinf(a));
            P end{p+stem,y+top+.038f*cosf(a*3)};
            P startLeaf{p,y+top-.083f};
            w.quad(startLeaf-P{wing,0},startLeaf+P{wing,0},end+P{wing,0},end-P{wing,0},
                   {i%3?0xb2c75du:0xc8ce68u,Sprig},1,1);
        }
        // A few taller grasses and white flower heads break the clipped
        // profile at the sparse patch beside the southern approach.
        if(!thin)continue;
        for(int j=0;j<7;++j){
            float a=phase+2.4f*j;
            V shift=axis.u*(.113f*sinf(a))+axis.u.left()*(.131f*cosf(a));
            P tip{p+shift,y+.78f+.206f*cosf(phase+j*.81f)};
            w.pole(root,tip,.0037f,{0x919646,CarPaint},3,.38f);
            if(j==0&&t>29.f){
                for(int k=0;k<4;++k){
                    P flower=tip+P{dir(a+k*1.58f)*.023f,.012f+.012f*sinf(k*2.2f)};
                    w.pole(tip,flower,.0014f,{0x8e9a51,CarPaint},3);
                    w.oval(flower,.009f,.006f,.01f,{0xe6e3bd,CarPaint},5,2);
                }
            }
        }
    }
}
}
