#pragma once
#include "parked_wheel.hpp"
#include "taxi_rank.hpp"

namespace village::mobility::northshops {
// Small dark bicycle beside the short rail. Keep its front wheel
// south of the tree, with the handlebar on the footway side.
struct RankCycle {
    V front,u;
    float y,grade;
    static constexpr float base=.812f,r=.184f;
    RankCycle(const World& w,const TaxiRank& rank)
        :front(rank.at(23.873f,1.051f)),u(rank.line.u),
         y(w.ground(front)+.017f),grade((w.ground(front+u*base)+.017f-y)/base){}
    P at(float x,float d,float h)const{return {front+u*x+u.left()*d,y+x*grade+h};}
    void draw(World& w)const{
        const Paint black{0x26282f,Metal},rubber{0x171921},rim{0x717880,Steel};
        const Paint hinge{0x4e5971,Steel},blue{0x29466b,CarPaint};
        w.block(at(-r+.085f,0,0).flat(),at(base+r-.085f,0,0).flat(),.107f);
        w.block(at(.137f,-.181f,0).flat(),at(.137f,.181f,0).flat(),.054f);
        w.select(front,1);
        for(float x:{0.f,base})
            parkedWheel(w,[&](float s,float d,float h){return at(s,d,h);},x,r,black,rim);
        for(float sign:{-1.f,1.f}){
            float d=sign*.045f;
            w.pole(at(0,d,r),at(.083f,d,.498f),.019f,black,6);
            w.pole(at(base,d,r),at(.464f,d,.208f),.019f,black,6);
            w.pole(at(base,d,r),at(.54f,d,.489f),.016f,black,6);
            w.pole(at(.132f,0,.982f),at(.14f,sign*.212f,1.017f),.016f,rim,5);
            w.pole(at(.137f,sign*.121f,1.002f),at(.14f,sign*.219f,1.017f),.024f,rubber,6);
        }
        w.pole(at(.077f,0,.468f),at(.106f,0,.617f),.041f,black,7);
        w.pole(at(.106f,0,.606f),at(.132f,0,.981f),.022f,rim,6);
        w.pole(at(.115f,0,.696f),at(.121f,0,.753f),.033f,hinge,6);
        w.pole(at(.094f,0,.543f),at(.522f,0,.341f),.041f,black,7);
        w.pole(at(.271f,0,.46f),at(.329f,0,.432f),.053f,hinge,7);
        w.pole(at(.468f,0,.214f),at(.556f,0,.593f),.03f,black,7);
        w.pole(at(.553f,0,.581f),at(.597f,0,.761f),.019f,rim,6);
        w.oval(at(.596f,0,.774f),.119f,.046f,.095f,rubber,9,4);
        // Short rear pad bolted to the stays and a narrow front bag.
        w.box(at(.812f,0,0).flat(),u,.252f,.167f,y+grade*.812f+.472f,.061f,rubber);
        w.box(at(-.014f,0,0).flat(),u,.193f,.287f,y+.56f,.211f,black);
        w.box(at(-.014f,0,0).flat(),u,.204f,.298f,y+.756f,.042f,rubber);
        w.pole(at(.46f,-.052f,.224f),at(.46f,.052f,.224f),.082f,black,9);
        w.select(front,2);
        for(float side:{-1.f,1.f}){
            w.pole(at(.804f,side*.052f,r),at(.926f,side*.052f,.472f),.009f,rim,5);
            w.pole(at(.551f,side*.033f,.505f),at(.779f,side*.063f,.482f),.013f,black,5);
            w.pole(at(.46f,side*.077f,.224f),at(.46f+side*.089f,side*.077f,.223f+side*.106f),.014f,rim,5);
            w.box(at(.46f+side*.089f,side*.118f,0).flat(),u,.073f,.091f,y+.209f+side*.106f,.028f,black);
            w.pole(at(.129f,side*.146f,.995f),at(-.042f,side*.099f,.861f),.005f,rubber,4);
            w.pole(at(-.042f,side*.099f,.861f),at(.105f,side*.035f,.567f),.005f,rubber,4);
        }
        w.pole(at(.466f,.078f,.28f),at(base,.062f,r+.042f),.022f,blue,6);
        w.pole(at(.466f,.078f,.168f),at(base,.062f,r-.042f),.009f,rubber,4);
        w.pole(at(.46f,-.081f,.224f),at(.46f,.081f,.224f),.018f,rim,5);
        V foot=at(.6f,-.15f,0).flat();
        w.pole(at(.504f,-.039f,.215f),{foot,w.ground(foot)+.016f},.012f,black,5);
        for(float x:{0.f,base})for(int i=0;i<8;++i){
            float a=pi*.25f*i;
            w.pole(at(x,i%2?.024f:-.024f,r),at(x+(r-.048f)*sinf(a),0,r-(r-.048f)*cosf(a)),.004f,rim,4);
        }
    }
};
}
