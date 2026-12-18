#include "../draw.hpp"
#include "south.hpp"

namespace village::places {
namespace {
// Shading on the printed produce panels is baked once. A local coordinate
// hash keeps the ad art independent of the street and tree generators.
void printProduce(Canvas& c,int x,int y,int kind){
    uint32_t* dst=c.pixels+y*c.w+x;
    auto noise=[](int x,int y){
        unsigned a=unsigned(x)*84163u+unsigned(y)*30593u;
        a=(a^(a>>16))*0x7feb352du;
        return float((a^(a>>13))&255)/255.f;
    };
    auto colour=[](unsigned rgb,float light,float sheen=0.f){
        auto channel=[&](int k){
            return uint32_t(clamp(float((rgb>>k)&255)*light+sheen,0.f,255.f))<<k;
        };
        return channel(16)|channel(8)|channel(0);
    };
    // Ellipsoids in print space. Use different grain and highlight profiles
    // for waxy skin, marbling, fish scales and leafy produce.
    enum Pattern{Skin,Melon,Meat,Fish,Leafy,Cabbage};
    auto stamp=[&](int cx,int cy,int rx,int ry,float slope,unsigned base,Pattern type=Skin){
        int ext=ry+int(rx*fabsf(slope))+3;
        for(int j=max(0,cy-ext);j<min(96,cy+ext);++j)for(int i=max(0,cx-rx);i<min(224,cx+rx);++i){
            float a=float(i-cx)/rx,b=(float(j-cy)-slope*(i-cx))/ry;
            float r=a*a+b*b;
            if(r>=1.f)continue;
            float z=sqrtf(1.f-r),n=noise(i,j);
            float l=.31f+.69f*z-.23f*a-.24f*b;
            float sheen=powf(max(0.f,.87f*z-.38f*a-.31f*b),32)*74;
            unsigned tint=base;
            if(type==Melon){
                float stripe=sinf(18*atan2f(a,z)+.44f*sinf(b*17)+.65f*n);
                tint=stripe>.1f?0x26652b:stripe>-.25f?0x7c9b31:0xa9c64b;
            }else if(type==Meat){
                float vein=fabsf(sinf((b+.27f*a+.06f*sinf(a*11)+n*.021f)*12));
                if(r>.88f||vein<.11f)tint=0xffd3b0;
                else if(vein<.34f)tint=0xdf7763;
                sheen*=.16f;
            }else if(type==Fish){
                tint=b<-.27f?0x42687c:b<.1f?0x89a6a4:0xffe5c3;
                if(a<-.58f&&a>-.76f&&fabsf(b+.09f)<.29f)tint=0x0e1c1f;
                sheen+=10*sinf(i*.62f+j*.41f);
            }else if(type==Leafy||type==Cabbage){
                float fibre=type==Leafy?b*8:r*25+1.6f*sinf(atan2f(a,b)*6);
                if(sinf(fibre+n)>.62f)tint=type==Leafy?0x91b744:0xe9cd75;
                sheen*=.23f;
            }
            dst[j*c.w+i]=colour(tint,l*(.94f+.12f*n),sheen);
        }
    };
    for(int j=0;j<96;++j)for(int i=0;i<224;++i)
        dst[j*c.w+i]=colour(kind==2?0x223749:0x274117,.7f+.3f*noise(i,j));
    if(kind==5){
        for(int i=0;i<98;++i){
            int cx=int(noise(33,i)*229),cy=int(noise(i,37)*99);
            stamp(cx,cy,19,11,.035f,cx<116?(i%2?0x63365d:0x57304e):i%2?0x99b535:0xbbcb4a);
        }
    }else if(kind==3){
        for(int j=0;j<8;++j)stamp(j%2?207:14,j*15,45,26,.09f,j%3?0xef8d15:0xe8c738);
        stamp(108,52,88,42,.03f,0,Melon);
    }else if(kind==1){
        for(int i=0;i<3;++i)stamp(48+55*i,57-9*i,56,39,-.28f,i==1?0xcf271a:0xb12319,Meat);
        for(int i=0;i<3;++i)stamp(164+22*i,87-6*i,23,13,.1f,0xc92213);
    }else if(kind==2){
        for(int i=0;i<4;++i)stamp(88+i*11,12+i*24,91,15,-.12f,0,Fish);
        stamp(191,72,31,19,0,0xeeb731);
    }else if(kind==4){
        for(int i=0;i<3;++i)stamp(21+i*89,18,70,36,0,0xffefbe,Cabbage);
        for(int i=0;i<9;++i)stamp(77,42+i*4,96,6,.14f,0x5d9130,Leafy);
        for(int i=0;i<6;++i)stamp(145+i*13,58+i*6,33,12,-.21f,0xeed396);
        stamp(49,85,46,8,-.29f,0xc82012);
    }else{
        for(int i=0;i<4;++i)stamp(60+i*38,6+i*14,93,14,-.16f,0x619f2c,Leafy);
        for(int j=0;j<3;++j)for(int i=0;i<3;++i)
            stamp(15+j*76+18*i,67-j*7,23,22,.18f,j==1?0xffa20f:0xd6200e);
        for(int i=0;i<20;++i)stamp((i*57)%224,98-i%4*4,13,8,.23f,i%2?0x669728:0x335c1d);
    }
}
void menuCard(Canvas& c,int x,int y){
    auto spot=[&](int a,int b,int w,int h,int color){c.oval(x+a,y+b,w,h,color);};
    c.rect(x,y,223,95,0x392420);
    spot(81,53,72,42,0x19110f);
    spot(81,51,64,35,0xb94419);
    for(int i=0;i<32;++i)spot(40+i*13%86,34+i*19%33,9,5,i%3?0xdc6827:0xffdaa1);
    for(int i=0;i<2;++i){
        spot(183,26+46*i,31,22,0xf2e4ca);
        spot(183,26+46*i,23,16,i?0xaf3015:0x847833);
    }
    spot(80,42,20,14,0xffecd7);
    spot(79,43,11,9,0xf4ad24);
}
}
void southSigns(Canvas& c){
    // Keep the legacy 64 tile numbers and the 69-pixel headers untouched.
    const int x=896,y=13*256;
    // Keep the CU ID. A shallow lime lightbox surrounds raised lettering.
    const int cu=5*256;
    c.rect(x,cu,895,255,0x77594b);
    for(int i=0;i<2;++i){
        int start=x+18+i*568;
        c.rect(start,cu+64,290,141,0x402650,96);
        c.rect(start+3,cu+52,284,139,0x98c539,96);
    }
    c.text(L"Nice to",x+162,cu+73,65,0x573280,true,900);
    c.text(L"CU",x+449,cu+3,177,0x3b1c60,true,900);
    c.text(L"CU",x+442,cu-4,177,0xe2d6fc,true,900);
    c.rect(x,y+70,895,132,0xc74120);
    for(int j=82;j<200;j+=23)c.line(x,y+j,x+895,y+j,0xa8351c,5);
    c.rect(x+54,y+82,113,107,0xf6eee0,8);
    c.rect(x+67,y+93,86,58,0xc12514,7);
    c.text(L"FUTURE",x+110,y+97,19,0xfff9ef,true,900);
    c.text(L"market",x+110,y+119,17,0xffffed,true);
    for(int a:{84,137})c.oval(x+a,y+169,9,9,0xbb2011);
    c.text(L"미 래 마 켓 24",x+515,y+84,88,0x2a2020,true,900);
    c.text(L"미 래 마 켓 24",x+510,y+78,88,0xfffcf1,true,900);
    c.rect(x,y+203,895,52,0x732713);
    c.text(L"매장 입구   ➜",x+448,y+202,38,0xffe7a5,true,900);
    for(int i=0;i<2;++i){
        int left=x+(i+1)*896;
        c.rect(left,y+70,895,87,i?0xf4ead5:0x3f2922);
        c.oval(left+100,y+114,37,36,i?0x272627:0xeee5cc);
        c.oval(left+100,y+113,29,28,0xa82d22);
        c.text(i?L"제주":L"북",left+100,y+95,i?21:29,0xfff6e6,true);
        c.text(i?L"제주은희네해장국":L"북 창 동 순 두 부",left+485,y+72,63,
               i?0xb61b11:0xfff5e2,true,900);
    }
    menuCard(c,x+2*896+448,y+160);
    // Last cell of tile 55. Individual glyphs also feed the blade sign.
    int board=x+2*896+672;
    c.rect(board,y+160,223,95,0xd4c8ab);
    const wchar_t* shop=L"교대이층집";
    for(int j=0;j<5;++j){
        wchar_t glyph[]={shop[j],0};
        c.text(glyph,board+25+j*43,y+189,38,0x938670,true,900);
        c.text(glyph,board+23+j*43,y+187,38,j<2?0x11606b:0x201d19,true,900);
    }
    // Bake the print falloff and grain here, not in the per-frame shader.
    GdiFlush();
    for(int i=0;i<6;++i)printProduce(c,x+896+i*224,y+160,i);
    unsigned seed=57;
    for(int j=0;j<96;++j)for(int i=0;i<7*224;++i){
        uint32_t& pixel=c.pixels[(y+160+j)*c.w+x+896+i];
        float dx=(i%224-96)/111.f,dy=(j-40)/48.f;
        seed=seed*1664525u+1013904223u;
        // Coarser, quieter print on the six full-height food panels.
        float grain=i<6*224?.072f:.20f;
        float shade=.96f-.26f*(dx*dx+dy*dy)+grain*((seed>>24)/255.f-.5f);
        auto channel=[&](int shift){return min(255u,unsigned(((pixel>>shift)&255)*shade))<<shift;};
        pixel=channel(0)|channel(8)|channel(16);
    }
}
}
