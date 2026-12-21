#pragma once
#include "station_drive.hpp"

namespace village::mobility::jiseong {
// The west frontage has less than a hand's width beyond the inner walk
// track. Use the return by the end panel instead. All distances follow
// the access road, with the front wheel facing the pavement.
struct BankCycle {
    V front,u;
    float y,grade;
    static constexpr float base=.953f,r=.256f;
    explicit BankCycle(const World& w,const RearDrive& road)
        :front(road.bank(4.009f,2.648f)),u(road.axis.u),y(w.ground(front)),
         grade((w.ground(front+u*base)-y)/base){}
    P at(float x,float z,float h)const{
        return {front+u*x+u.left()*z,y+grade*x+h};
    }
    static bool fits(const World& w,const RearDrive& road){
        if(!w.localBuildings)return false;
        const auto& f=w.find(93).pts;
        return f.size()==5&&(f[3]-road.bank(5.05f,2.5f)).len()<.06f&&
               (f[4]-f[3]).unit().x>.9f;
    }
    void draw(World& w)const{
        const Paint tyre{0x252733,Plain},alloy{0xb0b6bc,Steel},aqua{0x39c5c0,CarPaint};
        const Paint dark{0x393a40,Metal},ivory{0xd4d6d3,CarPaint};
        w.block(at(-r+.073f,0,0).flat(),at(base+r-.073f,0,0).flat(),.088f);
        w.block(at(.18f,-.206f,0).flat(),at(.18f,.206f,0).flat(),.046f);
        w.select(front,1);
        for(float x:{0.f,base}){
            auto rim=[&](float a,float rad,float z){return at(x+sinf(a)*rad,z,r-cosf(a)*rad);};
            for(int i=0;i<24;++i){
                float a=2*pi*i/24,b=2*pi*(i+1)/24;
                w.quad(rim(a,r,-.018f),rim(a,r,.018f),rim(b,r,.018f),rim(b,r,-.018f),tyre);
                for(float side:{-.018f,.018f}){
                    w.quad(rim(a,r,side),rim(b,r,side),rim(b,r-.037f,side),rim(a,r-.037f,side),tyre);
                    w.quad(rim(a,r-.037f,side),rim(b,r-.037f,side),
                           rim(b,r-.051f,side),rim(a,r-.051f,side),alloy);
                }
                if(i>=7&&i<=(x==0?12:16))
                    w.quad(rim(a,r+.033f,-.033f),rim(b,r+.033f,-.033f),
                           rim(b,r+.033f,.033f),rim(a,r+.033f,.033f),x==0?ivory:aqua);
            }
            w.pole(at(x,-.058f,r),at(x,.058f,r),.033f,dark,8);
        }
        // The two stays clear the rear tyre and meet the low step-through.
        for(float side:{-1.f,1.f}){
            float s=.048f*side;
            w.pole(at(0,s,r),at(.095f,s,.687f),.018f,aqua,5);
            w.pole(at(base,s,r),at(.69f,s,.692f),.014f,ivory,5);
            w.pole(at(base,s,r),at(.563f,s,.267f),.019f,aqua,5);
            w.pole(at(.123f,0,1.014f),at(.182f,s*4.87f,1.044f),.014f,alloy,5);
            w.pole(at(.155f,3*s,1.028f),at(.182f,s*4.87f,1.044f),.021f,tyre,6);
        }
        w.pole(at(.09f,0,.631f),at(.143f,0,.863f),.034f,aqua,7);
        w.pole(at(.139f,0,.844f),at(.123f,0,1.014f),.018f,alloy,6);
        w.pole(at(.104f,0,.699f),at(.431f,0,.292f),.042f,aqua,7);
        w.pole(at(.407f,0,.302f),at(.582f,0,.271f),.039f,aqua,7);
        w.pole(at(.562f,0,.269f),at(.704f,0,.736f),.024f,ivory,7);
        w.pole(at(.703f,0,.721f),at(.742f,0,.83f),.018f,alloy,6);
        w.oval(at(.735f,0,.854f),.118f,.042f,.093f,tyre,9,4);
        V foot=at(.737f,.184f,0).flat();
        w.pole(at(.592f,.036f,.263f),{foot,w.ground(foot)},.014f,dark,5);
        w.select(front,2);
        for(float x:{0.f,base})for(int i=0;i<12;++i){
            float a=2*pi*i/12;
            w.pole(at(x,i%2?.026f:-.026f,r),at(x+(r-.048f)*sinf(a),0,r-(r-.048f)*cosf(a)),.003f,alloy,4);
        }
        w.pole(at(.563f,-.073f,.266f),at(.563f,.073f,.266f),.074f,dark,10);
        for(float s:{-1.f,1.f}){
            float x=.56f+s*.107f,h=.266f+s*.12f;
            w.pole(at(.563f,s*.075f,.266f),at(x,s*.075f,h),.013f,alloy,5);
            w.box(at(x,s*.121f,0).flat(),u,.075f,.11f,y+grade*x+h-.014f,.028f,dark);
        }
        for(float s:{-.037f,.037f}){
            w.pole(at(base,s,r),at(base+.234f,s,.425f),.007f,alloy,4);
            w.pole(at(.145f,4*s,1.025f),at(-.038f,3*s,.898f),.005f,tyre,4);
            w.pole(at(-.038f,3*s,.898f),at(.096f,s,.692f),.005f,tyre,4);
        }
        w.pole(at(.574f,-.059f,.337f),at(base,-.052f,r+.04f),.022f,ivory,5);
        w.box(at(base+.21f,0,0).flat(),u,.034f,.052f,y+grade*(base+.21f)+.447f,.045f,{0xbc352c,CarPaint});
    }
};
}
