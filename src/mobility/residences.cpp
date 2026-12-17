#include "../buildings.hpp"
#include "../places/storefront.hpp"

namespace village {
void World::apartment(const Feature& f){
    int id=f.id;
    auto& pts=f.pts; V c={}; float bottom=1e5f,y=0;
    for(auto p:pts){c=c+p;float t=ground(p);y+=t;bottom=min(bottom,t);}
    c=c*(1.f/pts.size());y/=pts.size();
    const bool meta=id==90||id==100||id==122||id==159;
    const int floors=max(1,f.levels);
    const float first=3.65f,top=y+first+(floors-1)*2.91f;
    uint32_t color=choose({0xe5e1d8,0xf5f3ef,0xd2d4cd,0xdee0db});
    if(meta)color=0xc6d0d3;
    for(size_t k=0;k<pts.size();k++){
        V a=pts[k],b=pts[(k+1)%pts.size()],u=(b-a).unit(),p=(a+b)*.5f,v=-u.left();
        float w=(a-b).len();if(w<.02f)continue;
        select(p);block(a,b,.065f);roadMask(a,b,.25f,2,1.62f);
        float base=bottom-1.3f;
        face(p,u,w,base,y+first-base,{color,Panels});
        tri({a,top},{b,top},{c,top},{0x888a86,Granite});
        if(floors>1)wallSkin(id,p,u,w,top-y-first,y+first,floors-1,Tower,color);
        if(w>3){
            box(p,u,w,.31f,top-.28f,.66f,{0x9c9f9c,Steel});
            if(meta)box(p,u,w,.46f,top-8,.43f,{0xf3f4ea,Steel});
            if(floors>12)box(a,u,.47f,.57f,y,top-y+.58f,{0xc8cbcd,Panels});
        }
        if(id==45&&w>7&&(v.x>.4f||v.z>.4f))wallPanel(p,u,5.5f,max(y+.24f,top-12),3,26);
        if(w>5)wallSkin(id,p+v*.02f,u,w-.42f,2.7f,y+.54f,1,Tower,0xadb0b2);
    }
    select(c);
    if(!meta)places::roofPlant(*this,f,c,top);
    else{
        pole({c,top},{c,top+11},10.7f,{0x9eacb0,Cladding},30);
        pole({c,top+9},{c,top+12},14.f,{0xd6dad9,Steel},32);
        pole({c,top+11},{c,top+18},.16f,{0xc7ced1,Metal});
    }
}

void World::apartmentTowers(const Feature& f,const buildings::Podium& podium){
    const int id=f.id;
    const V c=podium.centre;
    if(id==1)tower(id,podium,{31,-25},{1,0},34,15,38,Tower);
    else if(id==4)tower(id,podium,{-48,42},{1,0},33,14,19,Tower);
    else if(id==15){tower(id,podium,{-131,48},{1,0},19,29,38,Tower);tower(id,podium,{-102,57},{1,0},24,19,29,Tower);}
    else if(id==43||id==58){
        for(float s:{-1.f,1.f})tower(id,podium,c+V{s*19,0},dir(-.22f),21,25,f.levels,Tower);
    }else tower(id,podium,c,dir(-.091f),26,16,f.levels,Tower);
}
}
