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

// Use the low step-through frame. Only this parked copy is refinished;
// keep the source mesh, standard scooters and the animated fleet intact.
void courierTrim(World& w,size_t start,V p,V u,float h,ParkingTrim style){
    const bool plaza=style==ParkingTrim::PlazaScooter;
    const bool blackCase=style==ParkingTrim::BlackCourier||plaza,civic=style==ParkingTrim::CivicBike;
    constexpr Paint wine(0x962736,CarPaint),cream(0xeae2d2,CarPaint);
    V v=u.left();
    auto& verts=w.active->vert;
    for(size_t i=start;i<verts.size();i++){
        auto& a=verts[i];
        if((a.color>>24)!=48+8)continue;
        V d=a.p.flat()-p;
        float z=dot(d,u),x=fabsf(dot(d,v)),y=a.p.y-h;
        float axle=z>0?.746f:-.634f;
        float r=hypotf(z-axle,y-.232f);
        Paint finish{0x1b2030,CarPaint};
        if(r<.242f&&x<.101f)finish=r<.145f?Paint{0x535560,Steel}:rubber;
        else if((y>.748f&&z<.037f)||(z>.19f&&x>.26f&&y>1))finish={0x25242b,Plain};
        else if(y>1.2f||y<.23f)finish={0x39393d,Steel};
        else if(y<.43f&&z>-.27f&&z<.32f)finish={0x33363e,Plain};
        else if(civic)finish=z>.06f&&y>.405f?cream:wine;
        a.color=finish.code();
    }
    auto at=[&](float z,float x,float y){return P{p+u*z+v*x,h+y};};
    // Rubber footboard, inset treads and a raised passenger step.
    for(float side:{-1.f,1.f}){
        V foot=p+v*(side*.205f);
        w.box(foot+u*.012f,u,.572f,.105f,h+.32f,.042f,rubber);
        for(int i=0;i<3;i++)
            w.box(foot+u*.032f+v*(side*(i-1)*.031f),u,.421f,.012f,h+.361f,.006f,{0x56575d});
        w.pole(at(-.395f,.218f*side,.452f),at(-.252f,.233f*side,.35f),.029f,rubber);
        w.pole(at(.42f,.143f*side,1.01f),at(.491f,.164f*side,1.19f),.012f,alloy);
        w.pole(at(-.83f,.145f*side,.815f),at(-.83f,.145f*side,.90f),.017f,rubber);
    }
    V pipe=p-v*.228f;
    w.pole({pipe-u*.37f,h+.253f},{pipe-u*.847f,h+.348f},.066f,rubber,10);
    w.pole({pipe-u*.453f-v*.028f,h+.267f},{pipe-u*.812f-v*.028f,h+.343f},.06f,alloy,10,.76f);
    w.pole({pipe-u*.85f,h+.349f},{pipe-u*.88f,h+.355f},.034f,{0x171820,Metal},8);

    // Raked, curved windscreen with a narrow rim and a small lower cowl.
    constexpr Paint smoke(0x384756,CarPaint),rim(0x9da6a9,Steel);
    Paint shell=civic?cream:Paint(0x141925,CarPaint);
    auto screen=[&](int i,int row){
        float t=i*.25f;
        if(row==0)return at(.656f-.124f*t*t,.216f*t,.923f);
        if(row==1)return at(.607f-.089f*t*t,.245f*t,1.136f-.04f*t*t);
        return at(.388f-.063f*t*t,.215f*t,1.419f-.084f*t*t);
    };
    auto neck=[&](int i){return at(.51f-.095f*i*i/16,.046f*i,.784f);};
    for(int i=-4;i<4;i++){
        for(int k=0;k<2;k++)
            w.quad(screen(i,k),screen(i,k+1),screen(i+1,k+1),screen(i+1,k),k?smoke:shell);
        w.pole(screen(i,2),screen(i+1,2),.005f,rim,5);
        w.pole(screen(i,1),screen(i+1,1),.009f,rubber,5);
        w.quad(neck(i),screen(i,0),screen(i+1,0),neck(i+1),shell);
    }
    for(int i:{-4,4})w.pole(screen(i,1),screen(i,2),.006f,rim,5);
    for(float sign:{-1.f,1.f}){
        int i=sign>0?4:-4;
        P grip=at(.308f,sign*.174f,1.039f);
        w.quad(screen(i,0),screen(i,1),grip,neck(i),shell);
        w.tri(screen(i,1),grip,at(.422f,0,1.068f),rubber);
        w.quad(at(.656f,sign*.019f,.953f),at(.643f,sign*.023f,1.008f),
               at(.564f,sign*.195f,1.06f),at(.578f,sign*.18f,1.025f),{0xf6eddd,Steel});
        w.pole(at(.65f,sign*.05f,.929f),at(.619f,sign*.13f,.96f),.011f,{0xcb712e,CarPaint});
    }
    // The street-side panel has a recessed dark insert and a pale
    // edge on the lid. Keep all case fittings on the axle plane.
    V box=p-u*.73f;
    const bool redCase=style==ParkingTrim::RedCourier;
    const Paint shellPaint(redCase?0xab2634:civic?0x97313b:blackCase?0x23232b:0x43454b,Steel),
                dark(redCase?0x9a1e2b:civic?0x822636:0x222328,Plain),
                edge(redCase?0xca3841:civic?0x702334:blackCase?0x34323a:0x858589,Steel);
    w.box(box,u,.63f,.62f,h+.886f,.408f,shellPaint);
    w.box(box,u,.642f,.634f,h+1.292f,.045f,edge);
    w.box(box,u,.615f,.609f,h+1.337f,.012f,shellPaint);
    if(redCase){
        // Chipped top edge and two latches.
        for(float sign:{-1.f,1.f}){
            V end=box-u*.325f+v*(sign*.213f);
            w.box(end,u,.018f,.053f,h+1.248f,.072f,{0x55565c,Metal});
            for(int i=0;i<3;++i)
                w.box(end+v*(.021f*i),u,.014f,.027f,h+1.316f+.003f*i,.008f,{0xd59386,Steel});
        }
    }
    if(blackCase){
        // Small pale pad behind the rider and a worn strip on the lid.
        w.box(box+u*.325f,u,.039f,.421f,h+1.01f,.158f,{0x9c9793,Cloth});
        for(int i=0;i<3;++i)
            w.box(box-v*(.201f-i*.073f),u,.538f,.018f,h+1.349f,.005f,{0x323136,Plain});
    }
    for(float sign:{-1.f,1.f}){
        V side=box+v*(sign*.312f);
        w.box(side,u,.565f,.014f,h+.913f,.352f,dark);
        w.box(side,u,.471f,.017f,h+1.256f,.012f,{0x414245,Metal});
        for(float t:{-.208f,.208f}){
            V corner=side+u*t;
            w.box(corner,u,.058f,.018f,h+1.279f,.026f,shellPaint);
            w.box(corner,u,.032f,.02f,h+.895f,.027f,{0x2d2c2b,Steel});
        }
    }
    w.box(box-u*.318f,u,.015f,.109f,h+1.17f,.122f,dark);
    w.box(box-u*.33f,u,.014f,.079f,h+1.181f,.066f,edge);
    if(civic){
        // Pale reflective band and two ties on the red cargo case. Do
        // not attach the short rear rails to any of the moving models.
        for(float side:{-1.f,1.f}){
            V flank=box+v*(side*.321f),end=box+u*(side*.319f);
            w.box(flank,u,.613f,.008f,h+1.021f,.127f,{0xd7ccc1,Cloth});
            w.box(end,u,.011f,.631f,h+1.021f,.127f,{0xd7ccc1,Cloth});
            w.pole({end-v*.3f,h+1.357f},{end+v*.3f,h+1.357f},.013f,rubber,6);
            w.box(box+u*(side*.182f),u,.029f,.622f,h+1.349f,.012f,rubber);
            for(float k:{-1.f,1.f})
                w.box(flank+u*(k*.182f)+v*(side*.006f),u,.029f,.009f,h+.91f,.448f,rubber);
            w.pole(at(.371f,side*.22f,1.064f),at(.459f,side*.37f,1.325f),.009f,alloy,6);
            w.oval(at(.46f,side*.38f,1.336f),.065f,.056f,.077f,rim,9,4);
        }
    }
    if(plaza){
        // A pale lid edge and two reflectors catch the light through
        // the gap between the kiosks. Keep the closed stand on the pavers.
        w.box(box-u*.322f,u,.011f,.615f,h+1.318f,.021f,{0xa8a39a,Steel});
        for(float side:{-1.f,1.f}){
            w.box(box-u*.32f+v*(side*.226f),u,.014f,.101f,h+.96f,.049f,{0xa1373d,CarPaint});
            w.pole(at(-.207f,side*.081f,.234f),at(-.31f,side*.162f,.021f),.014f,rubber,6);
            w.box(p-u*.31f+v*(side*.162f),u,.084f,.049f,h+.004f,.015f,{0x232125,Metal});
        }
    }else if(civic||redCase){
        w.pole(at(-.19f,.091f,.249f),at(-.316f,.269f,.023f),.014f,rubber,6);
        w.box(p-u*.316f+v*.269f,u,.088f,.047f,h+.005f,.019f,rubber);
    }
    for(int i=0;i<4;i++)
        w.box(box+u*(.11f-i*.073f)-v*.319f,u,.028f+.012f*i,.004f,h+1.30f,.006f,{0xb4afaa,Metal});
    // The squared top case overhangs the rounded tyre collision shape.
    if(!plaza)w.solid(box,u,.66f,.64f);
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
        // The lower SUV valance recedes by 78 mm at the corners.
        // Keep the whole plate backing on the straight part of the bumper.
        float rearHeight=commercial&&model==5?.642f:low[model];
        plate(w,p-u*(tail[model]*length/4.69f),-u,y+rearHeight,id,commercial);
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
