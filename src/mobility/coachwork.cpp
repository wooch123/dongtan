#include "trim.hpp"
#include "streets.hpp"

namespace village::mobility {
void coachwork(World& w,V p,V u,float length,float y,bool bus){
    V v=u.left(),front=p+u*(length*.5f),rear=p-u*(length*.5f);
    Paint trim(0x242729),silver(0xc3c3bd,Steel),cream(0xffedc7,CarPaint);
    Paint ruby(0xb62b1d,CarPaint),amber(0xffad26,CarPaint);
    // Seal the corners and fit the glass into its surround instead of leaving
    // a strip of daylight between the windscreen and the side windows.
    for(float s:{-1.f,1.f}){
        V out=v*s,a=front+out*1.072f;
        w.box(a-u*.054f,u,.128f,.11f,y+1.32f,bus?1.398f:.95f,trim);
        w.box(a-u*.167f,u,.058f,.107f,y+1.35f,bus?1.34f:.89f,silver);
        V fog=front+out*.826f+u*.067f;
        w.box(fog,u,.042f,.236f,y+.369f,.109f,trim);
        w.box(fog+u*.024f,u,.021f,.173f,y+.385f,.066f,cream);
        for(int i=0;i<3;i++)w.box(front+u*.106f+out*(.753f+i*.064f),u,.014f,.033f,y+.736f,.098f,cream);
        V side=p+out*1.149f;
        if(bus){
            w.box(rear+u*.055f+out*1.074f,u,.139f,.113f,y+1.315f,1.39f,trim);
            w.box(side,u,length-.08f,.029f,y+2.302f,.057f,trim);
            w.box(side,u,length-.08f,.032f,y+2.673f,.061f,trim);
            w.box(side,u,length-.08f,.022f,y+.365f,.101f,trim);
            // A tapered two-colour stripe over the rear power compartment.
            auto panel=[&](float x,float h,float d){return P{side+out*d+u*x,y+h};};
            for(float k:{0.f,.144f}){
                Paint ink=k==0?Paint(0x74342c,CarPaint):cream;
                w.quad(panel(-5.384f,.824f+k,.028f),panel(-3.23f,.824f+k,.028f),
                       panel(-3.23f,.945f+k,.028f),panel(-5.384f,.945f+k,.028f),ink);
                w.quad(panel(-3.23f,.824f+k,.028f),panel(-1.653f,.437f+k,.028f),
                       panel(-1.653f,.558f+k,.028f),panel(-3.23f,.945f+k,.028f),ink);
                w.quad(panel(-1.653f,.437f+k,.028f),panel(-.21f,.437f+k,.028f),
                       panel(-.21f,.558f+k,.028f),panel(-1.653f,.558f+k,.028f),ink);
            }
            for(int i=0;i<6;i++)w.box(side-u*4.73f+out*.038f,u,1.116f,.021f,y+.465f+i*.056f,.023f,trim);
            for(float k:{1.06f,2.18f,3.15f}){
                V latch=side+out*.021f+u*k;
                w.box(latch,u,.15f,.017f,y+.892f,.044f,trim);
                w.box(latch+out*.012f,u,.108f,.01f,y+.91f,.016f,silver);
            }
            for(float k:{-4.28f,-2.86f,0.f,1.43f,2.86f,4.28f})if(s>0||fabsf(k)>1){
                w.box(side+u*k,u,.062f,.028f,y+1.365f,1.312f,trim);
            }
            if(s<0)for(float offset:busBay::doors){
                V door=side+u*offset+out*.094f;
                w.box(door,u,1.237f,.078f,y+.262f,.125f,trim);
                w.box(door+out*.046f,u,1.09f,.021f,y+.332f,.033f,amber);
                for(float k:{-1.f,1.f}){
                    V bar=door+u*(k*.487f);
                    w.box(bar,u,.033f,.021f,y+.78f,.915f,amber);
                    w.box(bar-u*(k*.177f),u,.414f,.019f,y+1.04f,.026f,amber);
                    w.box(door+u*(k*.045f),u,.046f,.024f,y+.392f,2.218f,trim);
                }
            }
            V lights=rear+out*.989f-u*.079f;
            w.box(lights,u,.041f,.133f,y+.558f,.706f,trim);
            for(int i=0;i<4;i++)w.box(lights-u*.024f,u,.018f,.107f,y+.586f+i*.167f,.13f,i==2?amber:i==1?cream:ruby);
            w.box(front+out*.78f+u*.016f,u,.044f,.16f,y+2.886f,.063f,amber);
        }else{
            V box=side-u*.86f;
            w.box(box,u,3.567f,.052f,y+1.283f,.122f,silver);
            for(int i=-3;i<=3;i++){
                w.box(box+u*(.449f*i)+out*.028f,u,.36f,.015f,y+1.306f,.046f,i%2?cream:ruby);
                w.box(box+u*(.449f*i)+out*.01f,u,.034f,.022f,y+1.419f,1.271f,{0xb6b6ac,Metal});
            }
            w.box(side+u*1.864f,u,1.034f,.165f,y+.286f,.078f,trim);
            w.box(side+u*1.864f+out*.089f,u,.88f,.039f,y+.32f,.023f,silver);
            V door=rear-u*.08f+out*.511f;
            for(float j:{1.37f,2.755f})w.box(door,u,.088f,1.046f,y+j,.076f,silver);
            for(float j:{1.51f,1.97f,2.55f}){
                w.box(door+out*.431f-u*.05f,u,.043f,.262f,y+j,.086f,silver);
                w.box(door+out*.515f-u*.07f,u,.061f,.067f,y+j-.036f,.167f,trim);
            }
            w.box(door-u*.078f,u,.048f,.221f,y+1.618f,.151f,trim);
            w.box(door-u*.114f+out*.039f,u,.044f,.278f,y+1.709f,.038f,silver);
            w.box(door,u,.103f,.914f,y+1.231f,.06f,ruby);
            w.box(door+out*.451f,u,.099f,.157f,y+2.859f,.069f,ruby);
        }
    }
    if(bus){
        for(int i=0;i<5;i++)w.box(rear-u*.067f,u,.051f,1.41f,y+1.032f+.048f*i,.027f,trim);
        w.box(rear-u*.043f,u,.038f,.791f,y+2.822f,.071f,ruby);
        w.box(front+u*.034f,u,.069f,2.25f,y+1.722f,.072f,trim);
        w.box(front+u*.038f,u,.07f,.054f,y+1.316f,.895f,trim);
        for(float x:{-1.41f,1.41f}){
            V fan=p+u*x;
            w.pole({fan,y+3.344f},{fan,y+3.392f},.531f,silver,20);
            for(int k=0;k<10;k++)w.box(fan,dir(k*pi/10),1.04f,.026f,y+3.359f,.037f,trim);
        }
    }else{
        w.box(front+u*.027f,u,.057f,1.986f,y+1.218f,.057f,trim);
        for(int i=0;i<3;i++)w.box(front+u*.024f,u,.066f,1.576f,y+.348f+i*.049f,.026f,trim);
    }
    for(float s:{1.f,-1.f})for(float k:{1.f,-1.f}){
        V tire=p+u*(s*length*.329f)+v*(k*.98f);
        w.roadMask(tire-u*.163f,tire+u*.163f,.243f,2,.39f);
    }
}
}
