#include "trim.hpp"

namespace village::mobility {
namespace {
constexpr Paint rubber(0x222429),alloy(0xbebdb7,Steel),red(0xd33428,CarPaint);
}

// A single rigid contact plane through the axle samples. Apply it to the whole
// vehicle including hubs, mirrors, decals and plates, never to individual wheels.
void seatOnGround(World& w,size_t start,V p,V u,float halfAxle,float track,float offset){
    float origin=w.ground(p);
    p=p+u*offset;
    V a=u*halfAxle,b=u.left()*track;
    float fl=w.ground(p+a+b),fr=w.ground(p+a-b),rl=w.ground(p-a+b),rr=w.ground(p-a-b);
    float base=(fl+fr+rl+rr)*.25f-origin-.004f;
    V slope=u*((fl+fr-rl-rr)/(4*halfAxle))+u.left()*((fl-fr+rl-rr)/(4*track));
    auto& vertices=w.active->vert;
    for(size_t i=start;i<vertices.size();i++){
        auto& v=vertices[i];
        v.p.y+=base+dot(v.p.flat()-p,slope);
        v.n=P{v.n.flat()-slope*v.n.y,v.n.y}.unit();
    }
}

// Fictional fleet numbers. The letter and numerals are short strokes, so
// there is no texture atlas or extra draw call per vehicle.
void plate(World& w,V p,V front,float y,unsigned id,bool commercial){
    V r=front.left();
    w.box(p-front*.011f,front,.044f,.553f,y-.072f,.144f,rubber);
    w.box(p+front*.013f,front,.009f,.521f,y-.056f,.112f,{commercial?0xf7b82eu:0xf5f4eau,CarPaint});
    auto ink=[&](float x,float z,float width,float h,Paint c=rubber){
        w.face(p+front*.019f+r*x,r,width,y+z-h*.5f,h,c);
    };
    if(!commercial){
        ink(-.241f,0,.036f,.112f,{0x183a78});
        ink(-.241f,0,.015f,.016f,{0xbcd5d8});
    }
    constexpr int bits[]={0x3f,6,0x5b,0x4f,0x66,0x6d,0x7d,7,0x7f,0x6f};
    auto digit=[&](float x,int n){
        int mask=bits[n];
        if(mask&1)ink(x,.034f,.036f,.01f);
        if(mask&2)ink(x+.016f,.017f,.01f,.039f);
        if(mask&4)ink(x+.016f,-.017f,.01f,.039f);
        if(mask&8)ink(x,-.034f,.036f,.01f);
        if(mask&16)ink(x-.016f,-.017f,.01f,.039f);
        if(mask&32)ink(x-.016f,.017f,.01f,.039f);
        if(mask&64)ink(x,0,.036f,.01f);
    };
    unsigned number=1000000+(id*324791u+87133u)%9000000;
    for(int j=0;j<7;j++,number/=10)digit(j<4?.216f-j*.055f:.135f-j*.055f,number%10);
    // 가
    ink(-.026f,.019f,.029f,.009f);
    ink(-.015f,0,.008f,.044f);
    ink(.001f,-.004f,.008f,.062f);
    ink(.009f,0,.015f,.008f);
}

void trim(World& w,V p,V u,int model,float length,float y,unsigned id,bool commercial){
    V v=u.left();
    if(model<6){
        // Bumpers in the normalized bodies are asymmetric about the pivot.
        constexpr float nose[]={2.334f,2.334f,2.334f,2.346f,2.345f,2.336f};
        constexpr float tail[]={2.342f,2.344f,2.328f,2.341f,2.33f,2.35f};
        constexpr float high[]={.474f,.473f,.555f,.439f,.456f,.545f};
        constexpr float low[]={.531f,.479f,.513f,.486f,.555f,.534f};
        plate(w,p+u*(nose[model]*length/4.69f),u,y+high[model],id,commercial);
        plate(w,p-u*(tail[model]*length/4.69f),-u,y+low[model],id,commercial);
        return;
    }
    if(model==6){
        // Bicycle asset has its handlebar on the negative local Z side.
        V basket=p-u*.532f;
        if(id%2){
            w.box(basket,u,.261f,.325f,y+.774f,.021f,rubber);
            for(float s:{-1.f,1.f}){
                V a=basket+v*(s*.17f)+u*.147f;
                w.pole({a,y+.972f},{a-u*.294f,y+.972f},.009f,rubber,5);
                w.pole({a,y+.972f},{a-v*(.34f*s),y+.972f},.009f,rubber,5);
                for(int i=-4;i<=4;i++){
                    V b=basket+u*(i*.033f)+v*(s*.17f);
                    V c=basket+v*(i*.038f)+u*(s*.147f);
                    w.pole({b-v*(s*.018f),y+.78f},{b,y+.97f},.004f,rubber,4);
                    w.pole({c-u*(s*.018f),y+.78f},{c,y+.97f},.004f,rubber,4);
                }
            }
        }
        w.box(p+u*.793f,u,.033f,.071f,y+.513f,.044f,red);
        for(float s:{-1.f,1.f})w.box(p+u*(s*.569f),u,.035f,.042f,y+.414f,.073f,{0xffa436,CarPaint});
        return;
    }
    if(model==10){
        V carrier=p-u*.73f;
        for(float h:{.856f,1.274f})w.box(carrier,u,.562f,.578f,y+h,.039f,rubber);
        for(float s:{-1.f,1.f}){
            V side=carrier+v*(s*.285f),end=carrier+u*(s*.279f);
            w.box(side,u,.496f,.014f,y+.921f,.059f,{0xffcb54,CarPaint});
            w.box(end,u,.016f,.537f,y+.921f,.059f,red);
            w.box(side,u,.08f,.02f,y+1.21f,.114f,alloy);
            for(float t:{-1.f,1.f})w.box(end+v*(t*.273f),u,.027f,.037f,y+.889f,.404f,rubber);
        }
        V back=carrier-u*.295f;
        w.box(back,u,.019f,.119f,y+1.196f,.127f,alloy);
        w.box(back-u*.011f,u,.014f,.064f,y+1.229f,.034f,rubber);
        for(int j=-2;j<=2;j++)w.box(back+v*(j*.095f),u,.011f,.044f,y+.922f,.056f,{0xffe9af});
    }else{
        // A wire luggage platform on the mint scooter.
        V rack=p-u*.723f;
        for(float s:{-1.f,1.f}){
            V a=rack+v*(s*.142f);
            w.pole({a+u*.115f,y+.66f},{a-u*.127f,y+.834f},.013f,alloy);
            w.pole({a+u*.118f,y+.834f},{a-u*.15f,y+.834f},.013f,alloy);
        }
        for(int j=-2;j<=2;j++){
            V a=rack+u*(j*.062f);
            w.pole({a-v*.144f,y+.834f},{a+v*.144f,y+.834f},.009f,alloy);
        }
    }
    V back=p-u*(model==10?.936f:.891f);
    w.box(back+u*.04f,u,.094f,.204f,y+.474f,.118f,rubber);
    w.face(back-u*.011f,v,.182f,y+.482f,.098f,{0xf3efdf});
    for(int i=-2;i<=2;i++)w.face(back-u*.013f+v*(i*.028f),v,.015f,y+.499f,.051f,{0x29416c});
    w.box(back+u*.022f,u,.045f,.135f,y+.61f,.057f,red);
}
}
