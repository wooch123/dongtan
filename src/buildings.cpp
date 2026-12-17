#include "buildings.hpp"

namespace village {
// Geometry shared by the two authors. Neither facade selection nor placement
// depends on which PC built the executable.
void World::wallSkin(int id,V p,V u,float w,float h,float base,int n,int kind,uint32_t col){
    V a=p-u*(.5f*w),b=p+u*(.5f*w);
    quad({a,base},{b,base},{b,base+h},{a,base+h},{col,kind},float(max(1,int(roundf(w/(kind==Tower?3.05f:kind==Hotel?2.4f:4.05f))))),float(n));
    if(w>2.79f&&h>3.2f&&p.len()<538){
        auto saved=active;
        facadeDetail(id,p,u,w,base,h,n,kind,col);
        active=saved;
    }
}

void World::wallPanel(V p,V u,float w,float base,float h,int sign){
    V v=-u.left();box(p+v*.113f,u,w,.236f,base,h,{0x252729,Steel});
    face(p+v*.247f,u,w-.04f,base+.02f,h-.04f,{uint32_t(sign),Sign});
    if(p.len()<170){
        box(p+v*.24f,u,w+.016f,.061f,base+h-.04f,.051f,{0x484747,Steel});
        box(p+v*.24f,u,w+.016f,.061f,base-.012f,.056f,{0x383438,Steel});
    }
}

void World::tower(int id,const buildings::Podium& podium,V at,V u,float width,float depth,int levels,int style){
    const int floors=podium.floors;
    if(levels<=floors)return;
    float base=podium.top+.06f,h=(levels-floors)*(style==Hotel?3.21f:2.99f);
    V v=u.left();V a=u*(width*.5f),b=v*(depth*.5f);
    V outline[]={at-a-b,at+a-b,at+a+b,at-a+b};
    uint32_t paint=style==Hotel?0x6f777b:choose({0xe3e4dd,0xd1d5d6,0xe6ded3,0xc5cacc});
    select(at);
    for(int j=0;j<4;j++){
        V l=outline[j],r=outline[(j+1)%4],d=(r-l).unit(),p=(l+r)*.5f;
        float w=(r-l).len();
        wallSkin(id,p,d,w,h,base,levels-floors,style,paint);
        box(l,d,.74f,.79f,base,h+.9f,{paint,Panels});
        if(style==Hotel){
            if(j==3||j==0)wallPanel(p,d,12,base+h-4.5f,2.36f,7);
        }else if(w>17){
            box(p,d,w*.167f,.78f,base,h+1,{0xa4afb7,Panels});
            for(float s:{-1.f,1.f})box(p+d*(s*w*.36f),d,.74f,.55f,base,h+.5f,{0xeaebe6,Panels});
        }
    }
    box(at,u,width+.48f,depth+.48f,base+h,.81f,{0xd9dbda,Granite});
    box(at,u,width*.58f,depth*.54f,base+h+.7f,3.42f,{0x999d99,Panels});
}
}
