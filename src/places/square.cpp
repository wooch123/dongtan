#include "square.hpp"
#include "trim.hpp"

namespace village::places {
namespace {
constexpr Paint alloy(0x555258,Steel),bronze(0x705343,Steel);
void valance(World& w,V p,V u,float width,float y,uint32_t colour){
    V v=-u.left(),end=u*(width*.5f),lip=p+v*1.15f,root=p+v*.32f;
    P a(lip-end,y+2.79f),b(lip+end,y+2.79f),c(root+end,y+3.21f),d(root-end,y+3.21f);
    Paint fabric(colour,Cloth);
    w.quad(a,b,c,d,fabric);
    w.quad(d,c,b,a,fabric);
    w.box(lip,u,width,.047f,y+2.66f,.13f,fabric);
    w.select(p,1);
    for(float s:{-.46f,.46f}){
        V arm=u*(s*width);
        w.pole({root+arm,y+3.12f},{lip+arm,y+2.74f},.019f,alloy,5);
    }
    w.select(p);
}
}

// Looking north along the south face. The central directory is independent
// of the two shop fascias. The photo verifies their order, not either door.
bool squareHeader(World& w,const Feature& f,V q,V u,float bay,float y,int index,int count){
    if(!w.localBuildings||f.name!="104-11"||u.x<.92f||count!=3||index==1)return false;
    const V v=-u.left();
    const float span=bay-.35f;
    const bool west=index==0;
    mounted(w,q+v*.18f,u,span,.287f,y+3.11f,1.393f,
            west?Paint(0x372e32,Wood):Paint(0xf0e8dc,Panels));
    if(west){
        float half=span*.495f;
        for(float s:{-1.f,1.f}){
            V edge=q+u*(half*s);
            for(int i=0;i<2;i++){
                float a=y+3.32f+i*.179f,b=y+4.176f+i*.179f;
                V l=(s<0?edge:q)+v*.344f,r=(s<0?q:edge)+v*.344f;
                float lo=s<0?a:b,hi=s<0?b:a;
                w.quad({l,lo},{r,hi},{r,hi+.128f},{l,lo+.128f},i?bronze:Paint(0xba967b,Wood));
            }
        }
    }else{
        mounted(w,q+v*.339f,u,span-.06f,.035f,y+4.39f,.063f,bronze);
    }
    valance(w,q,u,span,y,west?0x988d86:0xab3346);
    return true;
}

bool squareUpper(World& w,const Feature& f,V p,V u,float width,float y,const Elevation& e){
    if(!w.localBuildings||width<15.f||e.retail<4)return false;
    const bool plaza=f.name=="104-11"&&u.x>.92f;
    const bool valley=f.name=="107-2"&&u.x<-.92f;
    const bool south=f.name=="106-3"&&u.z<-.91f;
    const bool north=f.name=="106-2"&&u.z<-.91f;
    const bool corner=f.name=="106-5"&&(u.z<-.91f||u.x<-.91f);
    if(!(plaza||valley||south||north||corner))return false;
    // A single continuous skin supplies lit interiors. The outer strips
    // replace generic fins, which otherwise cut through the window films.
    V v=-u.left(),l=p-u*(width*.5f),r=p+u*(width*.5f);
    const int rows=valley?4:e.retail-1;
    float bottom=y+e.first,top=y+e.slab(rows+2);
    int bays=valley?6:6+(north||south);
    float span=width/bays;
    w.select(p);
    uint32_t stone=plaza?0x895953:valley?0xbca98e:north?0x696d72:0xb7a38d;
    w.quad({l,bottom},{r,bottom},{r,top},{l,top},{stone,Facade},float(bays),float(rows));
    for(int i=0;i<rows;i++){
        float h=y+e.slab(i+2);
        unsigned col=plaza&&i==0?0x83534a:plaza&&i>0?0xcec2b5:stone;
        if(south||north||corner){
            constexpr uint32_t strip[]={0x33446b,0x572f35,0x283244,0x597385,0xc8a24d};
            if(i<5)col=corner&&i==0?0xc89537:north&&i==4?0x517446:strip[i];
        }
        mounted(w,p+v*.072f,u,width-.04f,.146f,h,.723f,{col,Panels});
        if(i<5)mounted(w,p+v*.094f,u,width-.045f,.19f,h+.718f,.064f,alloy);
    }
    for(int i=0;i<=bays;i++){
        V at=l+u*(span*i);
        float wide=valley?(i%2?.17f:.68f):north?.264f:.23f;
        mounted(w,at+v*.08f,u,wide,.18f,bottom,top-bottom,{stone,Granite});
    }
    if(valley){
        // Wall-hung condenser, clear of the lobby, glazing and floor.
        V at=l+u*(width*.39f);
        float low=bottom+.19f;
        mounted(w,at+v*.354f,u,.97f,.442f,low,.586f,{0xc2c1b8,Panels});
        w.face(at+v*.596f,u,.72f,low+.073f,.435f,{0x575c60,Grate});
        w.select(at,1);
        for(float s:{-.36f,.36f})
            w.box(at+u*s+v*.342f,u,.042f,.521f,low-.052f,.052f,alloy);
        w.select(p);
    }
    if(plaza){
        for(int row=0;row<2;row++){
            // The western half has two floors of coloured films, split
            // at the actual glazing divisions. No lettering inferred.
            for(int i=0;i<3;i++){
                V at=l+u*((i+.5f)*span)+v*.029f;
                w.face(at,u,span-.18f,y+e.slab(row+2)+.763f,2.24f,
                       {row?0x79a540u:0xb22b70u,CarPaint});
            }
        }
    }
    w.select(p,1);
    for(int j=0;j<bays;++j){
        V q=l+u*(span*(j+.5f));
        mounted(w,q+v*.052f,u,.047f,.076f,bottom,top-bottom,alloy);
        for(int i=0;i<min(rows,4);i++)
            mounted(w,q+v*.044f,u,span-.19f,.049f,y+e.slab(i+2)+2.73f,.051f,alloy);
    }
    w.select(p);
    return true;
}
}
