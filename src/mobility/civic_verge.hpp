#pragma once
#include "west_apron.hpp"

namespace village::mobility::northshops {
// Street side of the civic walk, beyond the crossing pole. Everything
// in this strip is visible from the road but outside the walking radius.
struct CivicVerge {
    // The last upright ends on the south side of the signal. The
    // utility cases beyond it stand on the ordinary paving courses.
    static constexpr int first=13,end=35;
    static bool replacesTile(int row,int lane){return first<=row&&row<end&&lane<3;}
    static float along(int j){return 21.40f+j*.30f;}
    static void soil(World& w,const WestApron& side){
        auto pt=[&](float t,float x,float rise){
            V p=side.at(t,x);
            return P{p,w.ground(p)+rise};
        };
        for(int j=first;j<end;++j){
            float a=along(j),b=along(j+1);
            w.select(side.at(a,.6f),1);
            // Low, slightly hollow dirt. Join both ends to the 16 mm
            // paving surface; overlap the hidden side of the granite kerb.
            auto profile=[&](int k,float x){
                float h=x<.2f?.085f:x>.9f?.041f:.048f+.009f*sinf(1.8f*k);
                return pt(along(k),x,k==first||k==end?.016f:h);
            };
            for(float x:{.084f,.52f}){
                float y=x<.2f?.52f:.94f;
                unsigned tint=(unsigned(j*53+x*110)%8)*0x010101u;
                w.quad(profile(j,x),profile(j,y),profile(j+1,y),profile(j+1,x),
                       {0x94704au+tint,Granite},y-x,.30f,x,a);
                // Dry blades, gravel and scraps of mulch near the edge.
                for(int i=0;i<5;++i){
                    unsigned seed=(137*j+31*i+unsigned(x*100))*2654435761u;
                    float f=.08f+.21f*i,g=.13f+.0073f*((seed>>16)%100);
                    auto split=[&](int k){return profile(k,x)*(1-g)+profile(k,y)*g;};
                    P p=split(j)*(1-f)+split(j+1)*f+P{0,.007f,0};
                    V u=dir(.013f*(seed%450))*(.018f+.001f*(seed%23));
                    w.quad(p-P{u,0},p+P{u.left()*.45f,.002f},p+P{u,0},p-P{u.left()*.4f,0},
                           {seed%3?0x716039u:0xc8aa77u,Granite});
                }
            }
            auto lip=[&](int k,float x){return pt(along(k),x,k==first||k==end?.016f:.065f);};
            Paint stone{j%5?0x9c9181u:0x968878u,Granite};
            w.quad(lip(j,.94f),lip(j,1.02f),lip(j+1,1.02f),lip(j+1,.94f),stone);
            w.quad(profile(j,.94f),lip(j,.94f),lip(j+1,.94f),profile(j+1,.94f),stone);
            w.quad(lip(j,1.02f),pt(a,1.02f,.016f),pt(b,1.02f,.016f),lip(j+1,1.02f),stone);
        }
    }
    static void plants(World& w,const WestApron& side){
        for(int j=0;j<20;++j){
            bool bush=j>=14;
            if(j==2||j==7||j==13||j==17)continue;
            V p=side.at(25.78f+.301f*j,.62f+.096f*sinf(j*7.1f));
            w.select(p,1);
            float h=w.ground(p)+.043f;
            if(!bush){
                w.oval({p,h+.088f},.138f,.095f,.138f,{j%2?0x55602fu:0x47522bu},7,4);
                for(int i=0;i<9;++i){
                    V a=dir(i*2.41f+j)*(.047f+.01f*i);
                    P q{p+a,h+.225f-.008f*i};
                    P stem{p+a*.73f,h+.11f};
                    w.pole(stem,q,.004f,{0x57642b},3);
                    V l=a.unit()*.058f,r=l.left()*.36f;
                    P leaf=stem+P{l,.033f};
                    w.quad(stem,leaf+P{r,0},leaf+P{l,.018f},leaf-P{r,0},{i%2?0x737c37u:0x526333u});
                    Paint bloom{j<9?(i%2?0xcf7066u:0xf8b3b4u):i%4?0xebc34du:0xffedbdu};
                    for(int k=0;k<5;++k){
                        V r=dir(k*1.257f)*.026f,s=r.left()*.64f;
                        w.tri(q,q+P{r+s,.012f},q+P{r-s,.012f},bloom);
                    }
                    w.tri(q+P{-.009f,.008f,-.006f},q+P{0,.008f,.009f},
                          q+P{.009f,.008f,-.006f},{0xe49632});
                }
                continue;
            }
            P stem{p,h+.18f};
            w.pole({p,h-.024f},stem,.018f,{0x534331,Bark},5,.71f);
            for(int k=0;k<5;++k){
                V a=dir(k*2.4f+j)*(.12f+.025f*(k%3));
                P q{p+a,h+.58f+.108f*sinf(j*2.13f+k)};
                w.pole(stem,q,.011f,{0x594234,Bark},4,.31f);
                P tip=q+P{a.left()*.45f,.094f};
                w.pole(q,tip,.005f,{0x514538,Bark},3,.44f);
                if((j+k)%4==0||j>=18)
                    w.oval(tip,.093f,.066f,.098f,{(k+j)%3?0x61702fu:0x98943au,Sprig},6,3);
            }
        }
    }
    static void banners(World& w,const WestApron& side){
        constexpr float span=3.02f,start=25.57f,d=.242f;
        V u=side.edge.u;
        auto post=[&](int i){return side.at(start+i*span,d);};
        Paint purple{0x57516f,Metal};
        for(int i=0;i<3;++i){
            V p=post(i);
            w.select(p,1);
            float y=w.ground(p);
            w.box(p,u,.182f,.19f,y+.032f,.078f,{0x655d55,Steel});
            w.box(p,u,.143f,.158f,y+.10f,.83f,purple);
            w.box(p,u,.15f,.167f,y+.925f,.024f,{0x938cac,Metal});
            for(float s:{-1.f,1.f})
                w.box(p+u*(s*.061f)-u.left()*.08f,u,.009f,.005f,y+.19f,.725f,
                      {0x9389a0,Steel});
        }
        for(int i=0;i<2;++i){
            V p=post(i),q=post(i+1);
            w.select(p,1);
            float a=w.ground(p),b=w.ground(q);
            // The top seam pulls taut at the posts. The lower edge and
            // three shallow folds bow further on the first length of cloth.
            auto fabric=[&](float f,float v,float out=0.f){
                float bow=4*f*(1-f);
                float sag=bow*((i?.051f:.106f)+.021f*v);
                float ripple=.013f*sinf(v*19+f*2)+.008f*cosf(f*14+v*6);
                float shift=bow*(.031f+ripple)+out;
                return P{p+u*(.069f+f*(span-.138f))-u.left()*shift,
                         a+(b-a)*f+.907f-.663f*v-sag};
            };
            for(int k=0;k<16;++k)for(int j=0;j<18;++j){
                float l=k/16.f,r=(k+1)/16.f,top=j/18.f,bot=(j+1)/18.f;
                P tl=fabric(l,top),tr=fabric(r,top),bl=fabric(l,bot),br=fabric(r,bot);
                Paint white{j==17?0xc5bdafu:j==0?0xf6f3e9u:0xeae8dc,Cloth};
                w.quad(bl,tl,tr,br,white);
                w.quad(br,tr,tl,bl,{0xdad7c9,Cloth});
            }
            // Fit the legible heading one character at a time to the sag.
            // The small print is represented by broken bands of faded ink.
            auto label=[&](float x,float y,float size,std::wstring_view text,unsigned color){
                for(auto ch:text){
                    auto mark=fabric(x,y,.013f);
                    mallramp::lettering(w,mark.flat(),u,mark.y,size,{&ch,1},{color});
                    x+=size*(ch==L' '?.12f:.211f);
                }
            };
            auto ink=[&](float left,float y,float width,float height,unsigned rgb){
                int count=1+int(16*width);
                for(int k=0;k<count;++k){
                    float l=left+width*k/count,r=left+width*(k+1)/count;
                    w.quad(fabric(l,y+height,.007f),fabric(l,y,.007f),
                           fabric(r,y,.007f),fabric(r,y+height,.007f),{rgb});
                }
            };
            unsigned dye=i?0x625e91u:0x3c7478u;
            if(!i){
                label(.039f,.13f,.052f,L"화성특례시",0x586a8c);
                label(.157f,.092f,.078f,L"급변하는 AI 시대",dye);
                for(int j=0;j<13;++j)
                    ink(.146f+.022f*j,.322f,.015f,.049f+.018f*(j%3),0x554f52);
            }else{
                ink(.14f,.155f,.059f,.215f,dye);
                ink(.145f,.395f,.05f,.027f,dye);
            }
            for(int j=0;j<5;++j){
                float x=(i?.223f:.526f)+.05f*j;
                unsigned tone=i?0x746566u:dye;
                ink(x,.16f,.026f,.07f,tone);
                ink(x+.031f,.146f,.007f,.157f,tone);
                ink(x+.003f,.258f,.021f,.045f,tone);
                ink(x+.003f,.342f,.036f,.041f,tone);
            }
            for(int j=0;j<3;++j){
                float y=.545f+.137f*j;
                ink(.14f+.031f*j,y,.036f,.069f,0x708186);
                for(int k=0;k<8-j;++k)
                    ink(.186f+.031f*j+.094f*k,y+.015f,.081f-.007f*((k+i+j)%4),.037f,0x948e84);
            }
        }
    }
    static void build(World& w,const WestApron& side){
        soil(w,side);
        plants(w,side);
        banners(w,side);
    }
};
}
