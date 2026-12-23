#pragma once
#include "district.hpp"

namespace village::mobility::district {
// The raised bed stops short of the end posts. Keep the earth inside the
// coping and leave the shoes on the lower concrete strip on both sides.
inline void medianBed(World& w,Axis axis,float start,float finish,bool south){
    auto at=[&](float t,float x,float h){
        V p=axis.at(t,x);
        return P{p,w.ground(p)+h};
    };
    auto pave=[&](float a,float b,float x,float z,float h,Paint m){
        w.quad(at(a,x,h),at(a,z,h),at(b,z,h),at(b,x,h),m,z-x,b-a,x,a);
    };
    int slabs=int(ceilf(finish-start));
    float length=(finish-start)/slabs;
    for(int i=0;i<slabs;++i){
        float a=start+i*length,b=a+length;
        w.select(axis.at(a),1);
        for(float side:{-1.f,1.f}){
            float x=side*.231f,z=side*.178f;
            auto edge=[&](float p,float q,Paint m){
                pave(p,q,min(x,z),max(x,z),.168f,m);
                if(side<0)std::swap(p,q);
                w.quad(at(p,x,.008f),at(q,x,.008f),at(q,x,.168f),at(p,x,.168f),m);
                w.quad(at(q,z,.132f),at(p,z,.132f),at(p,z,.168f),at(q,z,.168f),m);
            };
            edge(a,b-.008f,{i%5?0xb0aba1u:0xa7a29au,Granite});
            edge(b-.008f,b,{0x665e53,Granite});
        }
        if(i==0||i==slabs-1){
            float t=i==0?a:b,dx=i==0?.231f:-.231f;
            w.quad(at(t,-dx,.008f),at(t,dx,.008f),at(t,dx,.168f),at(t,-dx,.168f),
                   {0x938d83,Granite});
            if(i==0){pave(a,a+.06f,-.178f,.178f,.168f,{0xb0aba1,Granite});a+=.06f;}
            else {pave(b-.06f,b,-.178f,.178f,.168f,{0xb0aba1,Granite});b-=.06f;}
        }
        for(int k=0;k<4;++k){
            float t=a+(b-a)*k*.25f;
            pave(t,t+(b-a)*.25f,-.178f,.178f,.145f,{k==i%4?0x655341u:0x574839u,Granite});
        }
        w.select(axis.at(a),2);
        for(int j=0;j<12;++j){
            int n=i*12+j;
            float t=a+(b-a)*(j+.5f)/12,x=.143f*sinf(n*2.37f);
            P p=at(t,x,.149f);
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
        P root{p,y+.139f},fork{p,y+.32f};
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
            P base{p+rise*.24f,y+.234f+.053f*cosf(angle*2)};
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
