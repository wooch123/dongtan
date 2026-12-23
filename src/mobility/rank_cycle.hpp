#pragma once
#include "parked_wheel.hpp"
#include "taxi_rank.hpp"

namespace village::mobility::northshops {
// Small folding bicycle beside the short rail. Keep its front wheel
// south of the tree, with the handlebar on the footway side.
struct RankCycle {
    V front,u;
    float y,grade;
    static constexpr float base=.812f,r=.184f;
    RankCycle(const World& w,const TaxiRank& rank)
        :front(rank.at(23.873f,1.051f)),u(rank.line.u),
         y(w.ground(front)+.017f),grade((w.ground(front+u*base)+.017f-y)/base){}
    P at(float x,float d,float h)const{return {front+u*x+u.left()*d,y+x*grade+h};}
    void frontBag(World& w)const{
        // A soft check bag hangs below the levers. The narrow bottom
        // clears the front mudguard and the open top has a folded hem.
        constexpr Paint cloth{0x4d4c60},lining{0x171c29},seam{0x303447};
        constexpr V outline[]={{-1,-.78f},{-.76f,-1},{.76f,-1},{1,-.78f},
                               {1,.78f},{.76f,1},{-.76f,1},{-1,.78f}};
        auto point=[&](V p,float t,float lift=0.f){
            return at(-.034f-.021f*t+p.x*(.082f+.027f*t+lift),
                      p.z*(.118f+.033f*t+lift),.512f+.293f*t);
        };
        for(int i=0;i<8;++i){
            V a=outline[i],b=outline[(i+1)%8];
            auto strip=[&](float x,float dx,float t,float dt,float lift,Paint m){
                V l=a+(b-a)*x,h=l+(b-a)*dx;
                w.quad(point(l,t,lift),point(h,t,lift),point(h,t+dt,lift),point(l,t+dt,lift),m);
            };
            strip(0,1,0,.94f,0,cloth);
            strip(0,1,.94f,.06f,0,seam);
            w.quad(point(a,1),point(b,1),point(b,1,-.012f),point(a,1,-.012f),seam);
            w.quad(point(a,1,-.012f),point(b,1,-.012f),point(b,.16f,-.012f),point(a,.16f,-.012f),lining);
            w.tri(point(a,0),point(b,0),point({},0),seam);
            w.tri(point(a,.16f,-.012f),point(b,.16f,-.012f),point({},.16f),lining);
            for(int j=0;j<5;++j)strip(0,1,.064f+.19f*j,.058f,.003f,{0x655968});
            if(i%2==0)continue;
            int count=(i==3||i==7)?5:3;
            for(int j=0;j<count;++j)
                strip((j+.24f)/count,.50f/count,.02f,.92f,.0015f,{0x25263a});
        }
        for(float h:{.618f,.746f})
            w.pole(at(.045f,0,h),at(.13f,0,h),.021f,seam,5);
    }
    void rearPad(World& w)const{
        constexpr Paint cover{0x292d39},welt{0x414556};
        constexpr V corner[]={{-.133f,-.052f},{-.10f,-.085f},{.10f,-.085f},{.133f,-.052f},
                              {.133f,.052f},{.10f,.085f},{-.10f,.085f},{-.133f,.052f}};
        auto seat=[&](V d,float h,float k){return at(base+d.x*k,d.z*k,h);};
        for(int i=0;i<8;++i){
            V a=corner[i],b=corner[(i+1)%8];
            w.quad(seat(a,.464f,.90f),seat(b,.464f,.90f),seat(b,.487f,1),seat(a,.487f,1),welt);
            w.quad(seat(a,.487f,1),seat(b,.487f,1),seat(b,.539f,.96f),seat(a,.539f,.96f),cover);
            w.tri(seat(a,.539f,.96f),seat(b,.539f,.96f),seat({},.553f,1),cover);
            w.tri(seat(a,.464f,.9f),seat(b,.464f,.9f),seat({},.464f,1),cover);
        }
    }
    void draw(World& w)const{
        const Paint black{0x26282f,Metal},rubber{0x171921},rim{0x717880,Steel};
        const Paint hinge{0x777d90,Steel},frame{0xe9edf2,CarPaint};
        w.block(at(-r+.085f,0,0).flat(),at(base+r-.085f,0,0).flat(),.107f);
        w.block(at(.137f,-.181f,0).flat(),at(.137f,.181f,0).flat(),.054f);
        w.block(at(-.055f,-.082f,0).flat(),at(-.055f,.082f,0).flat(),.117f);
        w.select(front,1);
        for(float x:{0.f,base})
            parkedWheel(w,[&](float s,float d,float h){return at(s,d,h);},x,r,black,black);
        for(float sign:{-1.f,1.f}){
            float d=sign*.045f;
            w.pole(at(0,d,r),at(.083f,d,.498f),.019f,black,6);
            w.pole(at(base,d,r),at(.464f,d,.208f),.017f,frame,6);
            w.pole(at(base,d,r),at(.716f,d,.434f),.014f,black,6);
            w.pole(at(.132f,0,.982f),at(.14f,sign*.212f,1.017f),.016f,rim,5);
            w.pole(at(.137f,sign*.121f,1.002f),at(.14f,sign*.219f,1.017f),.024f,rubber,6);
        }
        w.pole(at(.077f,0,.468f),at(.106f,0,.617f),.037f,frame,7);
        w.pole(at(.106f,0,.606f),at(.132f,0,.981f),.022f,black,6);
        w.pole(at(.115f,0,.696f),at(.121f,0,.753f),.033f,hinge,6);
        w.pole(at(.094f,0,.543f),at(.532f,0,.48f),.031f,frame,7);
        w.pole(at(.271f,0,.518f),at(.319f,0,.51f),.042f,hinge,7);
        w.pole(at(.468f,0,.214f),at(.556f,0,.593f),.026f,frame,7);
        w.pole(at(.553f,0,.581f),at(.597f,0,.761f),.019f,black,6);
        w.oval(at(.596f,0,.774f),.119f,.046f,.095f,rubber,9,4);
        frontBag(w);
        rearPad(w);
        // Dark pack directly behind the seat tube. The white stays
        // wrap around it and support the short passenger cushion.
        w.pole(at(.545f,0,.21f),at(.625f,0,.568f),.081f,{0x212634},8);
        w.oval(at(.625f,0,.566f),.079f,.031f,.078f,{0x212634},8,2);
        w.pole(at(.46f,-.052f,.224f),at(.46f,.052f,.224f),.032f,black,9);
        w.select(front,2);
        for(float side:{-1.f,1.f}){
            w.pole(at(.804f,side*.052f,r),at(.926f,side*.052f,.472f),.009f,rim,5);
            w.pole(at(.535f,0,.488f),at(.607f,side*.088f,.431f),.016f,frame,5);
            w.pole(at(.607f,side*.088f,.431f),at(.801f,side*.057f,.476f),.016f,frame,5);
            w.pole(at(.46f,side*.077f,.224f),at(.46f+side*.089f,side*.077f,.223f+side*.106f),.014f,rim,5);
            w.box(at(.46f+side*.089f,side*.118f,0).flat(),u,.073f,.091f,y+.209f+side*.106f,.028f,black);
            w.pole(at(.129f,side*.146f,.995f),at(-.042f,side*.099f,.861f),.005f,rubber,4);
            w.pole(at(-.042f,side*.099f,.861f),at(.105f,side*.035f,.567f),.005f,rubber,4);
            w.pole(at(.137f,side*.116f,1.005f),at(.064f,side*.201f,1.036f),.009f,black,3,.55f);
        }
        w.pole(at(.432f,0,.231f),at(.376f,0,.495f),.017f,frame,5);
        // Slack in the harness below the hinge, clear of the tyre.
        const P wire[]={at(.09f,.034f,.53f),at(.134f,.045f,.396f),at(.214f,.046f,.372f),
                        at(.322f,.044f,.432f),at(.384f,.013f,.482f)};
        for(int i=1;i<5;++i)w.pole(wire[i-1],wire[i],.006f,rubber,3);
        w.pole(at(.466f,.078f,.30f),at(base,.062f,r+.042f),.011f,black,6);
        w.pole(at(.466f,.078f,.168f),at(base,.062f,r-.042f),.009f,rubber,4);
        w.pole(at(.46f,-.081f,.224f),at(.46f,.081f,.224f),.018f,rim,5);
        V foot=at(.6f,-.15f,0).flat();
        w.pole(at(.504f,-.039f,.215f),{foot,w.ground(foot)+.016f},.012f,black,5);
        for(float x:{0.f,base})for(int i=0;i<5;++i){
            float a=pi*.4f*i;
            w.pole(at(x,0,r),at(x+(r-.045f)*sinf(a),0,r-(r-.045f)*cosf(a)),.018f,black,4,.69f);
        }
        auto crank=[&](float a,float rad){return at(.46f+rad*sinf(a),.069f,.224f+rad*cosf(a));};
        for(int i=0;i<15;++i){
            float a=2*pi*i/15,b=2*pi*(i+1)/15;
            w.quad(crank(a,.086f),crank(b,.086f),crank(b,.067f),crank(a,.067f),black);
            if(i%3==0)w.quad(crank(a,.068f),crank(b,.068f),crank(b,.012f),crank(a,.012f),black);
        }
    }
};
}
