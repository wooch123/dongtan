#include "elevations.hpp"
#include "south.hpp"

namespace village::places {
namespace {
constexpr Paint bronze(0x785644,Steel),ink(0x222b30,Steel),cream(0xd8c9ac,Stucco),
                granite(0x966d5d,Granite),warm(0xffdaa4,Illuminated);

// Both signs read the last cell of 55. The blade repeats the same five
// glyphs in vertical order without changing existing tile numbers.
void restaurantName(World& w,V p,V u,float width,float base,float height,int glyph=-1){
    V a=p-u*(width*.5f),b=p+u*(width*.5f);
    int x=glyph<0?675:675+glyph*43;
    w.quad({a,base},{b,base},{b,base+height},{a,base+height},{55,Sign},
           (glyph<0?218:42)/896.f,57/256.f,x/896.f,18/256.f);
}

void flowerBox(World& w,V p,V u,float base,float width,int n){
    V v=-u.left();
    w.box(p+v*.31f,u,width,.61f,base,.12f,cream);
    for(float y:{.28f,.49f})
        w.box(p+v*.594f,u,width,.035f,base+y,.036f,ink);
    for(int j=0;j<=n;++j)
        w.box(p+u*(width*(float(j)/n-.5f))+v*.594f,u,.026f,.029f,base+.1f,.404f,ink);
    w.select(p,2);
    constexpr uint32_t flowers[]={0xc04c37,0xcd8a99,0xeac493,0xb44656};
    for(int j=0;j<n;++j){
        V pot=p+u*(width*((j+.5f)/n-.5f))+v*.392f;
        w.pole({pot,base+.12f},{pot,base+.34f},.106f,j%2?bronze:ink,7,1.34f);
        w.pole({pot,base+.31f},{pot,base+.353f},.158f,ink,7);
        for(int i=-1;i<=1;++i){
            V stem=pot+u*(i*.113f);
            float y=base+.47f+.086f*sinf(j*5.f+i*2.4f);
            w.oval({stem,y},.12f,.119f,.101f,{0x446438,Plain},5,3);
            w.oval({stem+v*.035f,y+.077f},.082f,.063f,.069f,{flowers[(j+i+1)%4],Plain},5,3);
        }
    }
    w.select(p,1);
}

void secondFloor(World& w,V p,V u,float width,float y,float h){
    V v=-u.left();
    float span=width*.685f;
    V front=p-u*((width-span)*.5f);
    w.select(p);
    w.box(front+v*.151f,u,span,.262f,y+h-1.24f,1.19f,cream);
    restaurantName(w,front-u*(span*.126f)+v*.296f,u,min(5.9f,span*.71f),y+h-1.17f,1.04f);
    w.box(front+v*.184f,u,span,.28f,y+h-1.345f,.105f,bronze);
    // The neighbouring business on the historical image is unconfirmed.
    // Preserve the corner frame and blind without copying its advert.
    V corner=p+u*(span*.5f);
    w.box(corner+v*.133f,u,width-span,.218f,y,.26f,granite);
    w.box(corner+v*.114f,u,width-span,.21f,y+h-.45f,.42f,granite);
    w.select(p,1);
    for(int i=0;i<=2;++i){
        V post=front+u*((i-1)*span*.482f);
        w.box(post+v*.136f,u,.32f,.29f,y,h-1.24f,granite);
    }
    for(int i=0;i<2;++i){
        float width=span*.456f;
        V at=front+u*((i-.5f)*span*.48f);
        Paint frame=i?Paint(0x553639,Steel):Paint(0xd0c6ad,Steel);
        for(int j=0;j<=6;++j)
            w.box(at+u*(width*(j/6.f-.5f))+v*.121f,u,.045f,.126f,y+.18f,h-1.51f,frame);
        w.box(at+v*.117f,u,width,.126f,y+1.78f,.059f,frame);
        flowerBox(w,at,u,y+.06f,width,6);
        for(int j=-1;j<=1;++j){
            V lamp=at+u*(j*width*.348f)+v*.485f;
            w.pole({lamp-v*.26f,y+h-1.18f},{lamp,y+h-1.26f},.021f,bronze,5);
            w.pole({lamp,y+h-1.252f},{lamp,y+h-1.37f},.051f,bronze,8,2.4f);
            w.oval({lamp,y+h-1.372f},.072f,.041f,.072f,warm,6,3);
        }
    }
    V blade=front+u*(span*.5f)+v*.826f;
    w.box(blade,v,1.24f,.165f,y+.12f,h-.31f,ink);
    for(float side:{-1.f,1.f}){
        V at=blade+u*(side*.086f);
        w.face(at,-v*side,1.14f,y+.22f,h-.51f,cream);
        for(int j=0;j<5;++j)
            restaurantName(w,at+u*(side*.007f),-v*side,.67f,y+.33f+(4-j)*.574f,.562f,j);
    }
}
}

void primeUpper(World& w,const Feature& f,const Elevation& e,size_t edge,V p,V u,float width,float y){
    const Block& b=*record(f);
    const bool east=frontage(w,f,{1,0})==edge;
    bool signedSecond=false,lodging=false;
    for(auto& t:b.directory){
        signedSecond|=t.floor==2&&t.art==55&&t.signOnly;
        lodging|=t.floor==8&&t.through==9;
    }
    const float first=y+e.first,third=y+e.slab(3),eighth=y+e.slab(8),roof=y+e.slab(10);
    // Keep all slabs and the roof on the same grid. The hotel occupies only
    // the top two floors, so there is no full-height hotel tower or setback.
    w.select(p);
    V v=-u.left();
    V a=p-u*(width*.5f),d=p+u*(width*.5f);
    w.quad({a,first},{d,first},{d,third},{a,third},{0x866657,Facade},
           float(max(1,int(roundf(width/3.7f)))),1);
    w.wallSkin(f.id,p,u,width,eighth-third,third,5,Facade,0x637789);
    w.wallSkin(f.id,p,u,width,roof-eighth,eighth,2,lodging?Hotel:Facade,0x736d66);
    if(east&&signedSecond&&width>9)secondFloor(w,p,u,width,first,third-first);
    if(signedSecond&&width>9&&frontage(w,f,{0,-1})==edge)
        southCorner(w,p,u,width,third);
    w.select(p,1);
    w.box(p+v*.19f,u,width,.146f,eighth-.21f,.35f,granite);
    w.box(p+v*.261f,u,width,.035f,eighth+.045f,.029f,warm);
    if(width>4){
        for(float side:{-1.f,1.f}){
            V seam=p+u*(side*(width*.5f-.15f))+v*.092f;
            w.box(seam,u,.3f,.318f,first,roof-first,granite);
            w.box(seam+v*.17f,u,.048f,.055f,first,roof-first,bronze);
        }
    }
    if(!east)return;
    for(int floor=3;floor<=7;++floor){
        float base=y+e.slab(floor);
        w.box(p+v*.16f,u,width,.122f,base-.09f,.18f,{0xb5b0a7,Panels});
        for(float x:{-.29f,.29f}){
            V at=p+u*(x*width)+v*.216f;
            w.box(at,u,.64f,.096f,base+2.63f,.52f,{0x333e48,Grate});
            w.select(p,2);
            for(int k=0;k<4;++k)
                w.box(at+v*.057f,u,.634f,.064f,base+2.67f+k*.119f,.021f,{0x88929a,Steel});
            w.select(p,1);
        }
    }
    w.select(p);
}
}
