#pragma once
#include "plaza_corner.hpp"

namespace village::places::iplaza {
// West face in the direction of the existing bays, north to south.
// Keep the actual leaf centres. The striped sunshade is the adjoining
// frontage, not a second door into the bank.
inline void curvedShade(const Wall& s,float a,float b){
    auto& w=s.w;
    constexpr int bands=13,steps=6;
    w.select(s.base,1);
    auto edge=[&](float x,int j){
        float t=(pi*.5f/steps)*j;
        return s.pt(x,.237f+sinf(t)*1.02f,2.556f+cosf(t)*.68f);
    };
    for(int k=0;k<bands;++k){
        float x=a+(b-a)*k/bands,y=a+(b-a)*(k+1)/bands;
        Paint cloth(k%2?0x9f492eu:0xd37445u,Sunshade);
        for(int j=0;j<steps;++j)
            w.quad(edge(x,j),edge(x,j+1),edge(y,j+1),edge(y,j),cloth,y-x,.214f);
        s.panel((x+y)*.5f,1.252f,2.463f,y-x-.002f,.035f,.095f,cloth);
    }
    w.select(s.base,2);
    for(float x:{a,b}){
        for(int j=0;j<steps;++j)w.pole(edge(x,j),edge(x,j+1),.017f,iron,5);
        w.pole(s.pt(x,.242f,2.276f),edge(x,steps),.021f,iron,6);
    }
}

inline void shopShade(const Wall& s,float left,float right,float height){
    float c=(left+right)*.5f,b=right-left;
    auto& w=s.w;
    constexpr Paint teal(0x13556d,Sunshade);
    w.select(s.base,1);
    w.quad(s.pt(left,.24f,height+.41f),s.pt(left,1.06f,height),
           s.pt(right,1.06f,height),s.pt(right,.24f,height+.41f),teal,b,.92f);
    s.panel(c,1.059f,height-.107f,b,.037f,.12f,teal);
    w.select(s.base,2);
    for(float x:{left+.042f,right-.042f}){
        w.pole(s.pt(x,.24f,height-.361f),s.pt(x,1.048f,height-.06f),.019f,iron,6);
        w.pole(s.pt(x,.24f,height+.371f),s.pt(x,1.048f,height-.025f),.016f,silver,5);
    }
}

// Black and red weather screen on a fixed pane, with a roll-down
// window, piping, a low perimeter rail and two seats beside it.
inline void screen(const Wall& s){
    auto& w=s.w;
    constexpr Paint red(0xa8344f,Cloth),seam(0x702b3b,Sunshade);
    w.select(s.base,1);
    for(float x:{-1.26f,1.26f}){
        s.panel(x,1.011f,-.146f,.045f,.047f,2.266f,iron);
        s.panel(x,.623f,.055f,.041f,.773f,1.91f,red);
    }
    s.panel(0,1.003f,.036f,2.474f,.042f,1.972f,red);
    s.panel(0,1.047f,.601f,2.145f,.037f,1.06f,{0x748183,Glass});
    s.panel(0,1.091f,1.964f,2.66f,.05f,.161f,seam);
    w.quad(s.pt(-1.33f,.214f,2.435f),s.pt(-1.33f,1.112f,2.125f),
           s.pt(1.33f,1.112f,2.125f),s.pt(1.33f,.214f,2.435f),red,2.66f,.95f);
    for(float x:{-1.265f,0.f,1.265f})s.panel(x,1.139f,-.195f,.041f,.041f,1.119f,iron);
    for(float h:{.207f,.52f,.882f})s.panel(0,1.139f,h,2.586f,.038f,.032f,iron);
    w.select(s.base,2);
    for(float h:{.557f,1.66f})s.plate(0,1.072f,h,2.166f,.044f,seam);
    for(int i=-6;i<=6;++i)s.plate(i*.191f,1.121f,1.981f,.025f,.104f,seam);
    for(float x:{-2.186f,-1.687f}){
        constexpr Paint seat(0xe4dfcd,Panels);
        w.box(s.at(x,.532f),s.along,.407f,.37f,s.level+.464f,.059f,seat);
        s.panel(x,.365f,.51f,.382f,.053f,.35f,seat);
        for(float side:{-.156f,.156f})for(float d:{.394f,.683f}){
            V foot=s.at(x+side,d);
            w.pole({foot,w.ground(foot)+.021f},{foot,s.level+.47f},.016f,silver,5);
        }
    }
}

inline void westShop(const Wall& s,const Front& f,float width,int j){
    auto& w=s.w;
    constexpr Paint pale(0xc29d95,Granite),cool(0x9eb2b2,Steel);
    w.select(s.base);
    s.panel(0,.162f,3.126f,width-.04f,.253f,1.403f,j==0?wood:pale);
    if(j==0){
        s.panel(-.09f,.328f,3.282f,6.657f,.121f,1.051f,wood);
        plaque(w,s.at(-.09f,.414f),s.along,4.32f,s.level+3.429f,.73f,IpMini);
        for(float x:{-2.68f,2.50f})for(int k=0;k<3;++k){
            constexpr uint32_t inks[]={0xd33827,0x0e8452,0xe4872c};
            s.panel(x,.401f,3.484f+.22f*k,1.111f,.041f,.165f,{inks[k],Panels});
        }
        shopShade(s,-3.72f,3.13f,2.758f);
        Wall blind{w,s.at(-1.355f,0),s.along,s.level};
        screen(blind);
        w.block(blind.at(-1.067f,.725f),blind.at(1.063f,.725f),.459f);
        w.block(blind.at(-2.19f,.53f),blind.at(-1.69f,.53f),.222f);
        w.select(s.base,1);
        s.panel(3.551f,.174f,-.284f,.803f,.193f,3.419f,stone);
        s.panel(3.55f,.299f,1.746f,.65f,.052f,.417f,blue);
        w.tri(s.pt(3.225f,.325f,2.163f),s.pt(3.875f,.325f,2.163f),
              s.pt(3.55f,.325f,2.238f),blue);
        plaque(w,s.at(3.55f,.35f),s.along,.628f,s.level+1.773f,.36f,Ip196);
        w.select(s.base,2);
        for(int i=0;i<5;++i)s.plate(3.551f,.278f,.31f+i*.68f,.79f,.012f,{0x79665f,Granite});
        for(float h:{.097f,.159f})s.plate(3.54f,.279f,h,.784f,.045f,{0x85635a,Granite});
        return;
    }
    if(j==1){
        // Self-service glazing at grade. The office is one storey above.
        const float x=f.centre;
        s.panel(x+1.235f,.365f,3.224f,5.483f,.133f,1.013f,blue);
        plaque(w,s.at(x+1.235f,.465f),s.along,5.19f,s.level+3.372f,.737f,IpCash);
        s.panel(x+1.236f,.411f,3.18f,5.49f,.074f,.053f,cool);
        w.select(s.base,1);
        for(float dx:{-1.f,1.f})s.panel(x+dx*1.143f,.184f,-.226f,.217f,.182f,3.353f,pale);
        s.panel(x,.278f,2.988f,2.173f,.366f,.087f,iron);
        for(int k=0;k<2;++k){
            float m=x+2.026f+1.449f*k;
            s.panel(m,.176f,.085f,1.413f,.092f,2.96f,{k?0x2761b4u:0x22519cu,Panels});
            for(int h=0;h<3;++h)
                s.plate(m-.22f,.235f,2.376f-.113f*h,.703f-.12f*h,.044f,cool);
        }
        s.panel(x+2.746f,.227f,.014f,.045f,.059f,3.122f,iron);
        s.panel(3.659f,.158f,-.266f,.584f,.201f,3.39f,pale);
        // Keep the wooden edge below the shade clear of the existing leaf.
        s.panel(-3.053f,.593f,-.285f,1.361f,.745f,.41f,wood);
        w.block(s.at(-3.47f,.651f),s.at(-2.72f,.651f),.328f);
        curvedShade(s,-3.919f,f.jamb(-1)-.085f);
    }else{
        shopShade(s,f.centre-2.1f,f.right-.32f,2.679f);
        w.select(s.base,1);
        for(float x:{-3.348f,-1.55f,.02f}){
            s.panel(x,.172f,-.21f,.085f,.102f,3.326f,cool);
            s.panel(x,.174f,3.116f,.088f,.092f,.219f,cool);
        }
        s.panel(-1.665f,.216f,2.278f,3.432f,.054f,.073f,cool);
        s.panel(1.586f,.315f,3.402f,4.295f,.15f,.744f,{0xd3d6d5,Panels});
        s.plate(.054f,.411f,3.49f,.608f,.545f,{0xcd3537,Panels});
        s.panel(3.358f,.176f,-.236f,.707f,.218f,3.36f,stone);
    }
    bankBand(s,width,-1);
}
}
