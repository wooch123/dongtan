#include "../draw.hpp"
#include "south.hpp"

namespace village::places {
namespace {
// Original illustrations for the grocery panels, drawn once at atlas creation.
// Each cell has a gutter so neighbouring products stay separate at lower mips.
void produce(Canvas& c,int x,int y,int kind){
    int saved=SaveDC(c.dc);
    IntersectClipRect(c.dc,x,y,x+224,y+96);
    auto spot=[&](int a,int b,int w,int h,int color){c.oval(x+a,y+b,w,h,color);};
    auto line=[&](int a,int b,int d,int e,int color,int width){c.line(x+a,y+b,x+d,y+e,color,width);};
    c.rect(x,y,224,96,kind==1?0x773923:kind==2?0x132439:0x25401a);
    for(int i=0;i<12;++i){
        int a=i*47%233,b=i*29%97;
        spot(a,b,29,21,i%2?0x7b932e:0x376127);
        spot(a-5,b-7,17,8,0xa6bc46);
    }
    if(kind==0||kind==3){
        for(int i=0;i<8;++i){
            int a=i*61%233,b=i*27%95;
            int hue=kind==3?0xffac19:i%3?0x568b22:0xe33616;
            spot(a,b,32,27,0x582614);
            spot(a,b-3,31,26,hue);
            spot(a-12,b-12,9,4,0xffde78);
        }
        if(kind==3){
            spot(113,47,63,56,0x194122);
            for(int i=-3;i<=3;++i)for(int j=-8;j<=8;++j){
                int a=113+i*(17-j*j/9)+(i+j)%3;
                spot(a,47+j*6,6,5,j%3?0x6f9930:0x8eaf3c);
            }
            spot(92,23,13,5,0xb6cb76);
        }else{
            for(int i=0;i<3;++i){
                spot(110+17*i,54-3*i,23,28,0xb7100b);
                spot(113+17*i,48-3*i,17,23,0xf4430f);
                spot(110+17*i,39-3*i,6,4,0xffb575);
            }
            line(126,29,146,10,0x477a1e,10);
        }
    }else if(kind==1){
        for(int i=0;i<3;++i){
            int a=63+i*45,b=56-i*8;
            spot(a,b,52,38,0xffe2c1);spot(a,b,46,34,0x9e1715);
            spot(a+4,b-2,40,29,0xcb3630);
            for(int j=-2;j<=2;++j){
                line(a-21,b+9*j,a+7,b+9*j-3,0xf19b79,2);
                line(a+7,b+9*j-3,a+25,b+9*j+4,0xffb398,2);
            }
        }
    }else if(kind==2){
        spot(104,48,99,57,0x243c4c);
        for(int i=0;i<3;++i){
            int a=72+i*21,b=20+26*i;
            for(int s:{-1,1})line(a+55,b,a+82,b+s*12,0x82a2b1,9);
            spot(a,b,65,14,0x597e94);spot(a-1,b+4,61,10,0xe4d8be);
            line(a-38,b-4,a+35,b,0x9ababe,4);spot(a-47,b-2,4,4,0x121820);
        }
        spot(187,72,22,18,0xf8bb2b);spot(187,72,17,13,0xffeb7d);
    }else if(kind==4){
        for(int i=0;i<7;++i){
            int a=i*36,b=(i*51)%72;
            spot(a,b,39,32,0xcbac5a);spot(a,b,35,29,0xf3dd8b);
            for(int j=0;j<9;++j)
                line(a-26+j*6,b-19,a-18+j*4,b+20,j%2?0xfef1ac:0xe0b754,3);
        }
        for(int i=0;i<6;++i){
            line(20,21+i*7,196,72+i*4,0x315425,7);
            line(106,46+i*7,193,72+i*4,0xcbd981,6);
        }
    }else if(kind==5){
        for(int i=0;i<5;++i)for(int j=0;j<9;++j){
            int a=17+j*24+(i%2)*11,b=15+i*19;
            spot(a,b,16,13,0x321f37);
            spot(a,b-2,13,12,j<5?0x614670:0x8e9d36);
            spot(a-4,b-7,6,3,j<5?0xa393bc:0xcfe178);
        }
    }else{
        c.rect(x,y,224,96,0x392420);
        spot(81,53,72,43,0x19110f);spot(81,51,64,35,0xb94419);
        for(int i=0;i<32;++i)spot(40+i*13%86,34+i*19%33,9,5,i%3?0xdc6827:0xffdaa1);
        for(int i=0;i<2;++i){
            spot(183,26+46*i,31,22,0xf2e4ca);
            spot(183,26+46*i,23,16,i?0xaf3015:0x847833);
        }
        spot(80,42,20,14,0xffecd7);spot(79,43,11,9,0xf4ad24);
    }
    RestoreDC(c.dc,saved);
}
}
void southSigns(Canvas& c){
    // Keep the legacy 64 tile numbers and the 69-pixel headers untouched.
    const int x=896,y=13*256;
    c.rect(x,y+70,895,132,0xe4551c);
    for(int j=75;j<200;j+=17)c.line(x,y+j,x+895,y+j,0xb23b15,5);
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
    for(int i=0;i<7;++i)produce(c,x+(1+i/4)*896+i%4*224,y+160,i);
    // Bake the print falloff and grain here, not in the per-frame shader.
    GdiFlush();
    unsigned seed=57;
    for(int j=0;j<96;++j)for(int i=0;i<7*224;++i){
        uint32_t& pixel=c.pixels[(y+160+j)*c.w+x+896+i];
        float dx=(i%224-96)/111.f,dy=(j-40)/48.f;
        seed=seed*1664525u+1013904223u;
        float shade=.96f-.26f*(dx*dx+dy*dy)+.20f*((seed>>24)/255.f-.5f);
        auto channel=[&](int shift){return min(255u,unsigned(((pixel>>shift)&255)*shade))<<shift;};
        pixel=channel(0)|channel(8)|channel(16);
    }
}
}
