#include "streetwall.hpp"
#include "trim.hpp"
#include "../buildings.hpp"

namespace village::places {
Skin streetSkin(const World& w,const Feature& f,V c,V v,float width){
    if(!w.localBuildings||!f.name.empty()||width<4.f||
       buildings::role(f)!=buildings::Role::Places)return Skin::Generic;
    // Include the north edge even when the centre is beyond the walk circle.
    if(f.use==3101&&f.levels==3&&c.z>300&&v.x>.53f&&v.z<.05f)return Skin::Civic;
    if(f.use==3104&&f.levels==2&&c.z>300&&v.x<-.82f)return Skin::Station;
    if(f.use==3999&&f.levels==1&&c.z>300&&v.x>.62f)return Skin::Parade;
    if(f.use==19006&&f.levels==3&&c.z>100&&v.x>.85f)return Skin::Blue;
    if(f.use==6999&&f.levels==1&&c.z>100&&v.x<-.83f)return Skin::Screen;
    if(f.use==5506&&f.levels==3&&c.x>100&&c.x<300&&v.x<-.55f)
        return c.z>100?Skin::Zinc:Skin::Gallery;
    return Skin::Generic;
}

namespace {
constexpr Paint nickel(0xced1cc,Steel),frame(0x383f46,Steel);
struct Wall {
    World& w;
    V p,u,v;
    float span,lo,hi;
    void sheet(float x,float width,float bottom,float top,Paint m,float depth=.036f)const{
        w.face(p+u*x+v*depth,u,width,bottom,top-bottom,m);
    }
    void trim(float x,float width,float bottom,float top,Paint m,float front=.105f)const{
        mounted(w,p+u*x+v*(front*.5f),u,width,front,bottom,top-bottom,m);
    }
    void grid(int n,float x,float width,float bottom,float top,Paint m)const{
        for(int i=1;i<n;i++)trim(x+width*(float(i)/n-.5f),.068f,bottom,top,m);
    }
};

void civic(const Wall& a,bool blue){
    const float w=a.span,h=a.hi-a.lo,base=a.lo;
    // The ground-level shop generator retains its own piers and collision.
    a.sheet(0,w,base,a.hi,{0xbac0c3,Panels},.016f);
    const float width=w*(blue?.97f:.73f),x=blue?0:-w*.045f;
    float sill=base+(blue?.14f:0.f),head=a.hi-(blue?1.15f:.42f);
    a.sheet(x,width,sill,head,{blue?0x204566u:0x40717du,CarPaint});
    a.grid(max(3,int(width/(blue?1.94f:1.31f))),x,width,sill,head,blue?frame:nickel);
    if(blue){
        a.sheet(x,width,base+h*.21f,base+h*.49f,{0x263f5a,Grate},.065f);
        a.trim(0,w,head,head+.16f,frame,.29f);
    }
    for(int j=1;j<4;++j){
        float y=sill+(head-sill)*j/4;
        a.trim(x,width,y-.04f,y+.04f,blue?frame:nickel,.128f);
    }
    if(!blue){
        a.trim(-w*.43f,.31f,base,a.hi,nickel,.24f);
        a.trim(w*.34f,.31f,base,a.hi,nickel,.24f);
        a.trim(0,w,a.hi-.42f,a.hi-.19f,nickel,.32f);
    }
}

void station(const Wall& a,float second){
    float w=a.span;
    a.sheet(0,w,a.lo,a.hi,{0xafa8a0,Panels},.018f);
    a.sheet(-w*.31f,w*.38f,second,a.hi,{0x414952,Cladding});
    a.sheet( w*.31f,w*.38f,second,a.hi,{0x414952,Cladding});
    int n=max(2,int(w/3.25f));
    for(int i=0;i<n;++i){
        float x=w*((i+.5f)/n-.5f);
        for(float floor:{a.lo,second}){
            float s=floor+1.13f;
            a.sheet(x,1.47f,s,s+1.36f,nickel,.061f);
            a.sheet(x,1.32f,s+.066f,s+1.29f,{0x315059,CarPaint},.085f);
            a.trim(x,1.34f,s+.43f,s+.489f,nickel,.121f);
        }
    }
}

void parade(const Wall& a){
    const float w=a.span,head=a.lo+2.48f;
    int n=max(1,int(w/4.48f));
    float bay=w/n;
    a.sheet(0,w,a.lo,a.hi,{0xc8b9a6,Granite},.018f);
    for(int i=0;i<n;i++){
        float x=bay*(i+.5f)-w*.5f,span=bay-.24f;
        a.sheet(x,span,a.lo+.17f,head,{0x26363a,CarPaint},.042f);
        a.grid(3,x,span,a.lo+.17f,head,frame);
        a.trim(x,span,head,head+.68f,{i%3==1?0x9f3b36u:0xe4ded0u,Cladding},.172f);
        a.trim(x,span,head-.083f,head,frame,.206f);
    }
}

void parkWing(const Wall& a,bool north){
    const float w=a.span;
    if(north){
        a.sheet(0,w,a.lo,a.hi,{0x324453,Cladding},.016f);
        a.grid(max(2,int(w/.96f)),0,w,a.lo,a.hi,{0x273848,Steel});
        a.trim(0,w,a.hi-.32f,a.hi-.12f,frame,.17f);
    }else{
        a.sheet(0,w,a.lo,a.hi,{0x958886,Panels},.016f);
        float sill=a.lo+.49f,head=a.lo+(a.hi-a.lo)*.8f;
        a.sheet(0,w-.48f,sill,head,{0x39545c,CarPaint},.042f);
        a.grid(max(3,int(w/1.53f)),0,w-.48f,sill,head,nickel);
        a.trim(0,w,head,head+.22f,nickel,.23f);
        float mid=(sill+head)*.5f;
        a.trim(0,w,mid-.12f,mid+.12f,frame,.137f);
    }
}
}

bool streetWall(World& w,const Feature& f,V centre,V p,V u,float width,float y,const Elevation& e){
    V v=-u.left();
    auto skin=streetSkin(w,f,centre,v,width);
    if(skin==Skin::Generic)return false;
    // Keep the lower weatherproof wall and foundation. Start above it if
    // this building already has a row of interactive street-level shops.
    const Wall a{w,p,u,v,width,y+(e.retail?e.first:0.f),y+e.slab(e.base+1)};
    if(e.base>1)w.face(p,u,width,y+e.first,a.hi-y-e.first,{0x787c7e,Panels});
    switch(skin){
    case Skin::Civic: case Skin::Blue: civic(a,skin==Skin::Blue);break;
    case Skin::Station: station(a,y+e.first);break;
    case Skin::Parade: parade(a);break;
    case Skin::Zinc: case Skin::Gallery: parkWing(a,skin==Skin::Zinc);break;
    case Skin::Screen:
        a.sheet(0,width,a.lo,a.hi,{0xdbdbd4,Cladding},.025f);
        a.grid(max(2,int(width/2.45f)),0,width,a.lo,a.hi,nickel);
        break;
    default:return false;
    }
    return true;
}
}
