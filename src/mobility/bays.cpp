#include "estate.hpp"
#include "streets.hpp"
#include "manoeuvre.hpp"
#include "mallramp.hpp"

namespace village::mobility {
namespace {
constexpr V east={1,0},north={0,1};

// Use one stencil for the full bay, its threshold and the upright sign.
template<class Stroke,class Disc>
void wheelchair(Stroke line,Disc head){
    V o{-.217f,-.462f};
    V a=o+dir(.62f*pi)*.548f;
    for(int j=1;j<=20;j++){
        V b=o+dir(.62f*pi+(1.856f*pi-.62f*pi)*j/20)*.548f;
        line(a,b);a=b;
    }
    head(V{-.28f,.774f});
    line({-.27f,.525f},{-.164f,-.133f});
    line({-.239f,.235f},{.259f,.235f});
    line({-.228f,-.111f},{.349f,-.111f});
    line({.3f,-.067f},{.592f,-.73f});
    line({.53f,-.693f},{.853f,-.58f});
}
}
void accessible(World& w,V p,V transfer,V along,float width,uint32_t blue){
    // A blue transfer aisle, hatch marks and the wheelchair pictogram.
    const V across=-along.left();
    transfer=transfer*(width/3.762f);
    auto field=[&](V c,float width,float depth){
        V u=transfer*(width*.5f),v=along*(depth*.5f);
        w.select(c,1);
        auto at=[&](V t){return P{t,w.ground(t)+.009f};};
        w.quad(at(c-u-v),at(c+u-v),at(c+u+v),at(c-u+v),{blue,RoadPaint});
    };
    for(int j=-1;j<=1;j++){
        field(p+along*(1.68f*j),2.52f,1.68f);
        field(p+transfer*1.952f+along*(1.68f*j),1.1f,1.68f);
    }
    for(int i=0;i<8;i++){
        V a=p+transfer*1.41f+along*(i*.621f-2.42f);
        w.marking(a,a+transfer*1.071f+along*.52f,.114f);
    }
    auto toWorld=[&](V q){return p+across*q.x+along*q.z;};
    auto line=[&](V a,V b){w.marking(toWorld(a),toWorld(b),.137f);};
    wheelchair(line,[&](V centre){
        V head=toWorld(centre);
        w.select(head,1);
        auto point=[&](V a){return P{a,w.ground(a)+.021f};};
        for(int j=0;j<16;j++)w.tri(point(head),point(head+dir(j*pi/8)*.156f),
                                   point(head+dir((j+1)*pi/8)*.156f),{0xfffdf1,RoadPaint});
    });
}
void civicBaySigns(World& w,V post,V threshold,V right){
    V back=right.left();
    float y=w.ground(post);
    Paint pole{0x999a94,Steel},clamp{0x747675,Metal},ink{0xfff6e6};
    // The post is in line with the left wheel stop, behind the stall.
    w.select(post,1);
    w.solid(post,right,.162f,.124f);
    w.box(post,right,.162f,.124f,y-.015f,.048f,clamp);
    w.pole({post,y+.024f},{post,y+1.968f},.038f,pole,10);
    for(float s:{-1.f,1.f}){
        for(float k:{-1.f,1.f})
            w.box(post+right*(s*.061f)+back*(k*.043f),right,.019f,.019f,y+.033f,.015f,pole);
        w.box(post,right,.146f,.098f,y+.788f+s*.055f,.028f,clamp);
        w.box(post-back*.035f,right,.58f,.042f,y+1.715f+s*.185f,.035f,pole);
    }
    // Keep the printed face separate from the metal edge. A metal sheet
    // directly behind the ink bleeds through from across the street.
    V plate=post-back*.071f;
    w.box(plate,right,.736f,.032f,y+1.43f,.598f,{0x434793});
    for(float s:{-1.f,1.f}){
        w.box(plate+right*(s*.372f),right,.008f,.034f,y+1.43f,.598f,clamp);
        w.box(plate,right,.752f,.034f,y+1.725f+s*.303f,.008f,clamp);
    }
    V face=post-back*.096f;
    mallramp::lettering(w,face,right,y+1.991f,.054f,L"장애인 전용 주차구역",ink);
    mallramp::lettering(w,face-right*.172f,right,y+1.904f,.309f,L"P",ink);
    // The narrow print below the symbols is illegible in the panorama.
    for(int j=0;j<4;++j)
        w.box(face,right,j==3?.55f:.66f,.003f,y+1.57f-.03f*j,.012f,{0x9394b2});

    // The small repeat crosses the original paint stripe. Seat each layer
    // on the slope and leave the red cycle track and transfer hatching clear.
    auto square=[&](float r,float h,Paint color){
        auto corner=[&](float a,float b){
            V p=threshold+right*a+back*b;
            return P{p,w.ground(p)+h};
        };
        w.quad(corner(-r,-r),corner(-r,r),corner(r,r),corner(r,-r),color);
    };
    w.select(threshold,1);
    square(.272f,.025f,{0xe0dccb,RoadPaint});
    square(.238f,.029f,{0x5f849a,RoadPaint});
    auto icon=[&](auto point,Paint color){
        wheelchair([&](V a,V b){
            V v=(b-a).unit().left()*.079f;
            w.quad(point(a-v),point(a+v),point(b+v),point(b-v),color);
        },[&](V head){
            for(int j=0;j<12;++j)w.tri(point(head),point(head+dir((j+1)*pi/6)*.156f),
                                       point(head+dir(j*pi/6)*.156f),color);
        });
    };
    icon([&](V q){
        V p=threshold+(right*q.x+back*q.z)*.189f;
        return P{p,w.ground(p)+.034f};
    },{0xe9e1d6,RoadPaint});
    w.select(post,1);
    icon([&](V q){return P{face+right*(.148f+q.x*.139f),y+1.758f+q.z*.139f};},ink);
}
void wheelStop(World& w,V p,V axis){
    w.select(p,2);
    float y=w.ground(p);
    // Low rubber wedge, sloped shoulders and two inset retroreflective bands.
    auto at=[&](float x,float z,float h){return P{p+axis*x+axis.left()*z,y+h};};
    Paint rubber(0x292929);
    for(float s:{1.f,-1.f}){
        w.quad(at(-.331f,.089f*s,0),at(.331f,.089f*s,0),
               at(.288f,.052f*s,.103f),at(-.288f,.052f*s,.103f),rubber);
        w.quad(at(.331f*s,.089f,0),at(.331f*s,-.089f,0),
               at(.288f*s,-.052f,.103f),at(.288f*s,.052f,.103f),rubber);
        for(float k:{-1.f,1.f}){
            float x=.183f*k;
            w.quad(at(x-.054f,.086f*s,.02f),at(x+.054f,.086f*s,.02f),
                   at(x+.054f,.053f*s,.103f),at(x-.054f,.053f*s,.103f),{0xf1b434,CarPaint});
        }
        w.box(p+axis*(s*.183f),axis,.11f,.104f,y+.101f,.006f,{0xf1b434,CarPaint});
    }
    w.quad(at(-.288f,-.052f,.103f),at(.288f,-.052f,.103f),
           at(.288f,.052f,.103f),at(-.288f,.052f,.103f),rubber);
    w.box(p,axis,.04f,.04f,y+.1f,.008f,{0x8c8170,Steel});
    w.roadMask(p-axis*.28f,p+axis*.28f,.114f,2,.57f);
}

void parkingLot(World& w){
    // The bay is on the west (southbound) side. Taper into the regular lane
    // without painting through the crosswalk or the median opening.
    V busEdge=busBay::center+east*1.489f;
    for(float s:{-1.f,1.f}){
        V end=busEdge+north*(s*6.83f);
        w.marking(busEdge,end,.124f,0xf4ead9,2.2f);
        w.marking(end,end-east*2.71f+north*(s*2.68f),.136f);
    }
    // A short cycle corral on the shop side, away from the tactile strip.
    V bicycle={-34.62f,18.03f};
    for(float s:{-1.f,1.f}){
        V edge=bicycle+V{-1.411f,s*1.053f};
        w.marking(edge-east*2.077f,edge+east*2.077f,.064f);
        V wheel=bicycle+east*(s*.327f)-north*.148f;
        for(int j=0;j<16;j++)
            w.marking(wheel+dir(j*pi/8)*.213f,wheel+dir((j+1)*pi/8)*.213f,.036f);
    }
    auto bar=[&](V a,V b){w.marking(bicycle+a,bicycle+b,.041f);};
    bar({-.327f,-.148f},{.014f,-.148f});
    bar({-.327f,-.148f},{-.12f,.163f});
    bar({.014f,-.148f},{-.14f,.236f});
    bar({-.12f,.163f},{.238f,.163f});
    bar({.014f,-.148f},{.238f,.163f});
    bar({.327f,-.148f},{.194f,.298f});
    bar({.177f,.298f},{.325f,.298f});
    bar({-.217f,.236f},{-.064f,.236f});
    for(float x:{-38.08f,-35.67f,-33.97f})w.marking({x,16.98f},{x,19.08f},.064f);
    for(float side:{1.f,-1.f}){
        V axis=north*side;
        V origin={-37.4f,side>0?-8.1f:-29.9f};
        w.marking(origin,origin+east*21.28f,.092f);
        for(int i=0;i<=8;i++){
            V a=origin+east*(2.66f*i),end=a-axis*5.21f;
            w.marking(a,end,.101f);
            w.marking(end-east*(i?.34f:0),end+east*(i<8?.34f:0),.116f);
            if(i==8)continue;
            if(side>0&&i==4)accessible(w,a+east*1.33f-axis*2.605f);
            if(side>0&&i==5){
                w.marking(a+east*1.23f,a+east*1.23f-axis*5.21f,.105f);
                for(int j=0;j<7;j++){
                    V q=a+east*1.3f-axis*(.76f*j+.66f);
                    w.marking(q,q+east*1.31f+axis*.573f,.103f,0xebbd4a);
                }
                continue;
            }
            if(side<0&&i==5)continue;
            for(float x:{.585f,2.075f})wheelStop(w,a+east*x-axis*.78f);
        }
    }
    // Connect the transfer path to the pedestrian refuge in the south row.
    // Leave the narrow strip beside the wheelchair symbol free of furniture.
    for(int i=0;i<13;i++){
        V p{lot2::walkX,-13.87f-i*.855f};
        w.marking(p-east*.92f,p+east*.92f,.37f,0xf0ede1);
    }
    for(float sign:{1.f,-1.f}){
        float z=sign>0?lot2::inZ:lot2::outZ;
        V bar{lot2::walkX+sign*1.66f,z};
        w.marking(bar-north*1.29f,bar+north*1.29f,.173f,0xf3eee3);
        for(int i=-1;i<=1;i++){
            V nose=bar+east*(sign*.48f)+north*(i*.74f);
            for(float s:{1.f,-1.f})
                w.marking(nose,nose+east*(sign*.52f)+north*(s*.248f),.092f);
        }
    }
    arrow(w,{-18.2f,lot2::inZ},-east,0,true,.63f);
    arrow(w,{-18.25f,lot2::outZ},east,0,true,.68f);
    w.marking({-16.21f,-20.03f},{-16.21f,-23.19f},.186f);
    for(int i=0;i<4;i++){
        V a{-15.97f-i*1.376f,-19.39f};
        w.marking(a,a-east*.76f,.108f,0xe1af38);
    }
    for(float sign:{1.f,-1.f}){
        V p{lot2::walkX+sign*1.04f,-26.57f};
        w.marking(p-north*1.68f,p+north*1.68f,.108f,0xe8b339);
    }
    for(int i=0;i<5;i++){
        V a{lot2::walkX-.97f,-28.36f+i*.7f};
        w.marking(a,a+V{1.94f,.65f},.098f,0xe8b339);
    }
    for(float z:{-17.16f,-21.73f})for(float s:{-1.f,1.f}){
        V p={-15.16f,z+s*.77f};
        w.roadMask(p,p-east*16,-.335f,2,.955f);
    }
    // Keep the middle of the driveway open. Edge the two existing tree pits
    // in the asphalt with raised stone and a radial cast-iron frame.
    for(int i=0;i<2;i++){
        V u=V{.9f,-40}.unit(),v=u.left();
        V p=V{-14.11f,-10}+u*(i?lot2::secondPit:0.f);
        w.select(p,2);
        float y=w.ground(p);
        for(float s:{-1.f,1.f}){
            w.box(p+u*(s*.76f),v,1.23f,.123f,y-.025f,.132f,{0xa29a8a,Granite});
            w.box(p+v*(s*.55f),u,1.432f,.121f,y-.025f,.132f,{0xa29a8a,Granite});
        }
        w.box(p,u,1.43f,.997f,y,.054f,{0x504331,Grate});
        for(int j=0;j<20;j++){
            V d=dir(j*pi*.1f);
            w.box(p+d*.356f,d,.24f,.021f,y+.053f,.012f,{0x6c6656,Steel});
        }
    }
}
namespace {
constexpr Paint charcoal(0x363f41,Steel),silver(0x929998,Steel),ivory(0xece8dc,CarPaint);
void kiosk(World& w,V p,V u){
    float y=w.ground(p);
    V out=-u.left();
    w.select(p,1);
    w.box(p,u,.97f,.76f,y-.07f,.2f,{0x95928e,Granite});
    w.box(p,u,.746f,.58f,y+.13f,1.86f,ivory);
    w.box(p,u,.809f,.65f,y+1.94f,.149f,{0x1f5770,CarPaint});
    w.box(p+out*.314f,u,.65f,.071f,y+.716f,1.127f,charcoal);
    w.box(p+out*.355f,u,.49f,.023f,y+1.23f,.379f,{0x5e9299,Illuminated});
    w.box(p+out*.37f,u,.59f,.237f,y+1.65f,.044f,charcoal);
    w.box(p+out*.378f+u*.137f,u,.167f,.088f,y+.91f,.135f,silver);
    w.box(p+out*.431f+u*.137f,u,.129f,.024f,y+.966f,.024f,{0x83d893,Illuminated});
    w.box(p+out*.374f-u*.116f,u,.187f,.068f,y+.819f,.052f,silver);
    w.solid(p,u,.97f,.76f);
    w.select(p,2);
    for(int j=0;j<4;j++)w.box(p+out*.369f-u*.105f,u,.201f,.014f,y+1.306f+j*.061f,.012f,ivory);
    for(int j=0;j<3;j++)for(int k=0;k<4;k++)
        w.box(p+out*.36f+u*(-.201f+j*.063f),u,.051f,.026f,y+.89f+k*.056f,.037f,silver);
}
void poleLight(World& w,V p,V head){
    float y=w.ground(p);
    w.select(p,1);
    w.pole({p,y-.05f},{p,y+.55f},.173f,{0x8f8c83,Granite},8);
    w.pole({p,y+.5f},{p,y+4.69f},.089f,charcoal,8,.67f);
    w.pole({p,y+4.46f},{p+head*.74f,y+4.71f},.041f,silver);
    w.box(p+head*.81f,head,.717f,.298f,y+4.67f,.109f,charcoal);
    w.box(p+head*.86f,head,.559f,.269f,y+4.63f,.045f,{0xffedcb,Illuminated});
    w.light({p+head*.86f,y+4.54f},12,7,{1,.85f,.69f});
    w.block(p,p,.177f);
}
void stripeDrain(World& w,V from,V to){
    V u=(to-from).unit();
    for(float j=.5f;j<(to-from).len();j+=1){
        V p=from+u*j;
        w.select(p,2);
        float y=w.ground(p);
        w.box(p,u,.981f,.209f,y-.028f,.042f,{0x5e6261,Grate});
        for(float side:{-.106f,.106f})w.box(p+u.left()*side,u,.995f,.014f,y,.02f,silver);
    }
}
void parked(World& w,V p,V u,int id,int model){
    if(model<0)return;
    // Within the stall, wheel alignment and reversing vary by driver.
    V axis=(u+u.left()*(.004f*((id*7)%5-2))).unit();
    p=p+u.left()*(.013f*(id%5-2));
    parkCar(w,p,id%3?-axis:axis,model);
}
void parkingSign(World& w,V p,V face){
    float y=w.ground(p);
    V u=face.left();
    w.select(p,1);
    w.pole({p,y-.06f},{p,y+2.76f},.066f,silver);
    w.box(p,u,.87f,.1f,y+1.89f,.91f,ivory);
    for(float s:{-1.f,1.f}){
        V a=p+face*(s*.057f);
        w.box(a,u,.805f,.021f,y+1.925f,.839f,{0x1e5482,CarPaint});
        auto line=[&](float x,float h,float width,float height){
            w.box(a+u*(x*s)+face*(.016f*s),u,width,.016f,y+1.925f+h,height,ivory);
        };
        line(-.151f,.113f,.105f,.619f);line(.025f,.631f,.329f,.101f);
        line(.025f,.349f,.329f,.099f);line(.174f,.406f,.092f,.273f);
    }
    w.block(p,p,.071f);
}
}

void parkBays(World& w){
    // The original road fans out into a paved hillside pad. Leave a splayed
    // entrance from the south-west and a full turning head at the far end.
    constexpr int upper[]={4,-1,-1,0,2,-1,5,1,-1,3,5,-1,0,4};
    constexpr int lower[]={-1,3,1,-1,5,2};
    auto row=[&](V corner,V back,int count,const int* cars){
        constexpr float pitch=2.66f;
        w.marking(corner,corner+east*(pitch*count),.113f);
        for(int i=0;i<=count;i++){
            V a=corner+east*(pitch*i),b=a-back*5.26f;
            w.marking(a,b,.098f);
            w.marking(b-east*(i?.33f:0),b+east*(i<count?.33f:0),.123f);
            if(i==count)break;
            V centre=a+east*1.33f-back*2.63f;
            if(back.z>0&&i==2){
                for(int k=1;k<=7;k++){
                    V q=a+V{1.21f,-.64f*k-.19f};
                    w.marking(q,q+V{1.37f,.59f},.1f,0xe5b344);
                }
                continue;
            }
            if(back.z>0&&i==1)accessible(w,centre);
            for(float x:{.58f,2.08f})wheelStop(w,a+east*x-back*.807f);
            parked(w,centre,back,i+(back.z>0?0:15),cars[i]);
        }
    };
    row({115.5f,29.95f},north,int(std::size(upper)),upper);
    row({136.6f,10.57f},-north,int(std::size(lower)),lower);
    stripeDrain(w,{115.5f,24.28f},{153.5f,24.28f});
    stripeDrain(w,{136.6f,16.23f},{152.6f,16.23f});
    kiosk(w,{114.1f,26.65f},east);
    parkingSign(w,{123.5f,11.36f},-east);
    poleLight(w,{128.5f,31.22f},-north);
    poleLight(w,{153.31f,10.79f},north);
    for(int i=0;i<9;i++){
        V p{122.12f,16.48f+i*.869f};
        w.marking(p-east*1.14f,p+east*1.14f,.365f);
    }
    for(int i=0;i<11;i++){
        V p{156,10.94f+i*1.945f};
        float y=w.ground(p);
        w.select(p,1);
        w.box(p,north,1.94f,.34f,y-.137f,1.08f,{0x959287,Granite});
        w.box(p,north,1.948f,.411f,y+.934f,.098f,{0xbab8ae,Granite});
        w.pole({p,y+1},{p,y+1.76f},.034f,charcoal);
        for(float h:{1.32f,1.67f})w.box(p,north,1.95f,.044f,y+h,.046f,charcoal);
        w.box(p-east*.189f,north,.224f,.045f,y+.48f,.119f,{0xebad38,CarPaint});
    }
    w.block({156,9.95f},{156,31.37f},.182f);
    arrow(w,{129,15.9f},V{1,.5f}.unit(),0,true,.66f);
    arrow(w,{140,18.7f},east,0,true,.7f);
    arrow(w,{135,22.28f},-east,0,true,.7f);
    for(float x:{113.86f,116.f,118.f,120.f,124.f,126.f,130.f}){
        V p{x,30.61f};float y=w.ground(p);w.select(p,1);
        w.pole({p,y},{p,y+.747f},.072f,charcoal);
        w.pole({p,y+.546f},{p,y+.633f},.074f,ivory);
        w.block(p,p,.074f);
    }
}

void parkingDetails(World& w){
    kiosk(w,{-38.14f,-14.85f},north);
    // In the local street view this space carries the tactile guide
    // between the tree pit and the first parked car.
    if(!w.localBuildings)parkingSign(w,{-15.5f,-13.84f},east);
    stripeDrain(w,{-15.83f,-23.2f},{-15.83f,-14.2f});
    // Keep the blue transfer aisle and the delivery vehicle clear.
    parked(w,{-30.62f,-10.68f},north,2,3);
    parked(w,{-20.11f,-10.68f},north,6,5);
    // Keep the two active stalls and their outer door sweep clear.
    // This sedan now faces the aisle west of the delivery vehicle.
    parked(w,{-36.24f,-10.68f},-north,9,1);
    parked(w,{-20.11f,-27.17f},-north,8,0);
}

void residentialParking(World& w){
    auto link=entrance(w,1274);
    V a=link.at(link.length)+V{2,-25};
    V end=entrance(w,1269).at(entrance(w,1269).length)+V{0,-14};
    V u=(end-a).unit(),back=u.left();
    constexpr int cars[]={2,0,-1,4,-1,5,1,3,-1,4};
    for(float offset:{19.f,97.f}){
        V start=a+u*offset;
        bool clear=true;
        for(int i=0;i<28&&clear;i++)for(float k=3.7f;k<9.9f;k+=1.23f){
            V p=start+u*float(i)+back*k;
            if(!w.validSpawn(p)||!w.clear(p,.83f)){clear=false;break;}
        }
        if(!clear)continue;
        w.roadMask(start+u*2.8f+back*5.7f,start+u*23.8f+back*5.7f,3.03f,0,.33f);
        w.roadMask(start+back*9.46f,start+u*26.6f+back*9.46f,1.02f,3,.34f);
        w.marking(start+back*8.49f,start+u*26.6f+back*8.49f,.112f);
        for(int i=0;i<=10;i++){
            V p=start+u*(2.66f*i);
            w.marking(p+back*3.26f,p+back*8.49f,.101f);
            if(i==10)break;
            int id=i+(offset>50?3:0);
            parked(w,p+u*1.33f+back*5.87f,back,id,cars[id%10]);
            for(float dx:{.57f,2.09f})wheelStop(w,p+u*dx+back*7.69f);
        }
        poleLight(w,start+u*13+back*8.84f,-back);
    }
}
}
