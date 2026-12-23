#pragma once
#include "parked_wheel.hpp"
#include "taxi_rank.hpp"

namespace village::mobility::northshops {
// Utility bike behind the bank hedge. The silver rear carrier and the
// swept bars belong to a second bike, south of the one at the railing.
struct RankBasketCycle {
    static constexpr float base=1.037f,r=.316f,s=.112f,c=.9937082f;
    V front,u;
    float y,grade;
    RankBasketCycle(const World& w,const TaxiRank& rank)
        :front(rank.at(15.108f,1.257f)),u(rank.line.u),
         y(w.ground(front)+.019f+.018f*s),
         grade((w.ground(front+u*base)-w.ground(front))/base){}
    // The high side of the tyre rolls up slightly as the frame leans
    // towards the hedge. Both low edges sit on the stone edging.
    P at(float x,float d,float h)const{
        return {front+u*x+u.left()*(d*c+h*s),y+x*grade+h*c-d*s};
    }
    void basket(World& w)const{
        constexpr Paint wire{0xd4dce4,Steel},rim{0xadbaca,Steel},strap{0x2a2932};
        auto ring=[&](float a,float h){
            float x=cosf(a),z=sinf(a);
            // Rounded corners, narrower at the bottom. Keep the rear wall
            // off the brake cable and the lower rim above the mudguard.
            float k=(1+.10f*h)/sqrtf(sqrtf(x*x*x*x+z*z*z*z));
            return at(-.083f+x*k*.122f,z*k*.147f-.022f,.745f+.204f*h);
        };
        for(int i=0;i<20;++i){
            float a=i*pi*.1f,b=(i+1)*pi*.1f;
            w.pole(ring(a,1),ring(b,1),.007f,rim,4);
            w.pole(ring(a,0),ring(b,0),.005f,rim,4);
            w.tri(ring(a,0),ring(b,0),at(-.083f,-.022f,.745f),rim);
            w.pole(ring(a,0),ring(a,1),.003f,wire,3);
        }
        for(float d:{-.096f,.074f}){
            w.pole(at(0,d*.55f,r),at(-.105f,d,.745f),.005f,rim,4);
            w.pole(at(.105f,0,.831f),at(.045f,d,.842f),.009f,rim,5);
        }
        w.select(front,2);
        for(int i=0;i<20;++i){
            float a=i*pi*.1f,b=(i+1)*pi*.1f;
            for(float t:{.18f,.39f,.60f,.81f})
                w.pole(ring(a,t),ring(b,t),.0028f,wire,3);
        }
        for(float a:{pi*.5f,pi*1.5f})
            w.quad(ring(a-.069f,0),ring(a+.069f,0),ring(a+.069f,1),ring(a-.069f,1),strap);
        w.pole(ring(pi*.5f,1),ring(pi*1.5f,1),.0065f,strap,5);
    }
    void draw(World& w)const{
        constexpr Paint frame{0x627484,CarPaint},silver{0xc4cbd4,Steel},alloy{0x9099a4,Metal};
        constexpr Paint rubber{0x241e23},dark{0x313338,Metal},red{0xc2333d,CarPaint};
        w.block(at(-r+.076f,0,r).flat(),at(base+r-.076f,0,r).flat(),.093f);
        w.block(at(.181f,-.247f,1.106f).flat(),at(.181f,.247f,1.106f).flat(),.045f);
        w.block(at(-.07f,-.117f,.84f).flat(),at(-.07f,.117f,.84f).flat(),.117f);
        w.block(at(.469f,-.135f,.195f).flat(),at(.72f,.135f,.373f).flat(),.045f);
        w.select(front,1);
        for(float x:{0.f,base})
            parkedWheel(w,[&](float l,float d,float h){return at(l,d,h);},x,r,silver,alloy);
        for(float side:{-1.f,1.f}){
            float d=side*.046f;
            w.pole(at(0,d,r),at(.079f,d,.691f),.016f,silver,6);
            w.pole(at(base,d,r),at(.596f,d,.284f),.012f,frame,6);
            w.pole(at(base,d,r),at(.697f,0,.658f),.010f,frame,5);
            // Rear carrier, anchored to the axle at two angles.
            w.pole(at(.795f,d*1.42f,.704f),at(1.232f,d*1.42f,.704f),.009f,silver,5);
            for(float k:{.86f,1.219f})
                w.pole(at(base,d,r),at(k,d*1.42f,.704f),.006f,alloy,4);
            w.pole(at(.795f,d*1.42f,.704f),at(.695f,0,.67f),.007f,alloy,4);
            // Raised, swept-back grips with a shallow dip in the middle.
            w.pole(at(.138f,0,1.019f),at(.148f,.121f*side,1.042f),.013f,silver,6);
            w.pole(at(.148f,.121f*side,1.042f),at(.178f,.163f*side,1.11f),.013f,silver,6);
            w.pole(at(.178f,.163f*side,1.11f),at(.233f,.264f*side,1.121f),.019f,rubber,7);
        }
        w.pole(at(.08f,-.05f,.69f),at(.08f,.05f,.69f),.022f,frame,6);
        w.pole(at(.078f,0,.68f),at(.11f,0,.844f),.027f,frame,7);
        w.pole(at(.11f,0,.832f),at(.138f,0,1.019f),.015f,silver,7);
        // Low curved step-through tube, chain stays and seat tube.
        w.pole(at(.106f,0,.823f),at(.404f,0,.446f),.027f,frame,7);
        w.pole(at(.404f,0,.446f),at(.596f,0,.284f),.026f,frame,7);
        w.pole(at(.596f,0,.284f),at(.71f,0,.734f),.022f,frame,7);
        w.pole(at(.71f,0,.734f),at(.74f,0,.846f),.015f,silver,7);
        w.oval(at(.754f,0,.865f),.115f,.037f,.098f,rubber,10,4);
        w.oval(at(.658f,0,.862f),.072f,.026f,.043f,rubber,8,3);
        w.pole(at(1.23f,0,.71f),at(1.25f,0,.628f),.016f,dark,5);
        w.oval(at(1.25f,0,.634f),.023f,.042f,.031f,red,8,3);
        basket(w);
        w.select(front,2);
        for(int i=0;i<6;++i){
            float k=.795f+i*.087f;
            w.pole(at(k,-.069f,.704f),at(k,.069f,.704f),.006f,silver,4);
        }
        for(float side:{-1.f,1.f}){
            // Levers, bowed control cables and mudguard stays.
            w.oval(at(.233f,.264f*side,1.121f),.016f,.018f,.015f,rubber,6,3);
            w.pole(at(.174f,.155f*side,1.101f),at(.182f,.17f*side,1.11f),.02f,dark,6);
            w.pole(at(.178f,side*.163f,1.106f),at(.161f,side*.243f,1.077f),.007f,alloy,4);
            w.pole(at(.178f,side*.163f,1.106f),at(.091f,side*.105f,.989f),.004f,dark,3);
            w.pole(at(.091f,side*.105f,.989f),at(.085f,side*.039f,.657f),.004f,dark,3);
            w.pole(at(base,side*.056f,r),at(base+.29f,side*.029f,r+.18f),.004f,alloy,4);
            w.pole(at(.596f,side*.065f,.284f),at(.596f+side*.126f,side*.07f,.284f+side*.089f),
                   .012f,alloy,5);
            w.pole(at(.596f+side*.126f,side*.068f,.284f+side*.089f),
                   at(.596f+side*.126f,side*.142f,.284f+side*.089f),.026f,dark,4);
        }
        w.oval(at(.17f,.15f,1.128f),.023f,.018f,.026f,silver,7,3);
        w.pole(at(.596f,-.071f,.284f),at(.596f,.071f,.284f),.028f,alloy,8);
        // A pair of bolts and the dark neck below the sprung saddle.
        for(float d:{-.047f,.047f}){
            w.pole(at(.728f,0,.806f),at(.792f,d,.841f),.007f,dark,5);
            w.oval(at(.82f,d,.877f),.006f,.006f,.006f,silver,5,2);
        }
        w.pole(at(.596f,.052f,.284f),at(.596f,.064f,.284f),.096f,alloy,16);
        for(float sign:{-1.f,1.f})
            w.pole(at(.596f,.058f,.284f+.092f*sign),at(base,.056f,r+.043f*sign),.006f,dark,4);
        for(float x:{0.f,base})for(int i=0;i<24;++i){
            float a=pi*i/12;
            w.pole(at(x,i%2?.032f:-.032f,r),at(x+(r-.043f)*sinf(a),0,r-(r-.043f)*cosf(a)),
                   .0028f,alloy,3);
        }
        V stand=at(.878f,.129f,0).flat();
        w.pole(at(.743f,.058f,.291f),{stand,w.ground(stand)+.016f},.009f,dark,5);
    }
};
}
