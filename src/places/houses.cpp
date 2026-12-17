#include "elevations.hpp"
#include "places.hpp"
#include "../buildings.hpp"

namespace village {
namespace {
bool shopfronts(const Feature& f,V c){
    if(places::record(f)||buildings::role(f)==buildings::Role::Mixed)return true;
    return f.id==3||(f.levels>2&&f.levels<16&&c.x<104&&c.x>-164&&c.z>-270);
}
bool accessible(const World& w,V q,V u,float x){
    // 1.22 m clear width, counting the player's collision radius on both sides.
    for(int j=0;j<=10;++j)for(int i=-4;i<=4;++i)
        if(!w.clear(q+u*(x+.08f*i)-u.left()*(.598f+.10f*j),.30f))return false;
    return true;
}
void positionDoor(const World& w,V q,V u,places::Front& f){
    if(!f.width)return;
    for(int i=0;i<=int((f.right-f.left)*5);++i){
        for(float side:{1.f,-1.f}){
            float x=f.centre+i*.20f*side;
            if(x-f.width*.5f<f.left+.174f||x+f.width*.5f>f.right-.174f)continue;
            if(accessible(w,q,u,x)){f.centre=x;return;}
        }
    }
    f.width=0;
}
}
void World::house(const Feature& f){
    const int id=f.id;
    const auto& pts=f.pts;
    V c={};float bottom=1e5f,y=0;
    for(V p:pts){c=c+p;float grade=ground(p);y+=grade;bottom=min(bottom,grade);}
    c=c*(1.f/pts.size());y/=pts.size();
    const bool mixed=buildings::role(f)==buildings::Role::Mixed;
    const bool shops=shopfronts(f,c);
    const auto e=places::elevation(f,shops);
    const float top=y+e.slab(e.base+1);
    auto saved=rng;
    rng.seed(0x91b74a55u^uint32_t(id)*2654435761u);
    uint32_t color=choose({0xcbc9c2,0x726562,0x889596,0xbeb1a7,0x8995a0});
    if(id==1)color=0x9b6553;
    if(id==2)color=0xd4cac2;
    if(id==4)color=0x565e65;
    if(e.hotel)color=0x454247;
    if(e.office)color=0x7a8083;
    places::upperWalls(*this,f,e,c,y,color);

    for(size_t k=0;k<pts.size();++k){
        V a=pts[k],end=pts[(k+1)%pts.size()],u=(end-a).unit(),p=(a+end)*.5f,v=-u.left();
        float width=(a-end).len();
        if(width<.02f)continue;
        select(p);block(a,end,.065f);roadMask(a,end,.25f,2,1.62f);
        face(p,u,width,bottom-1.3f,y+e.first-bottom+1.3f,{color,id==1?BrickGrey:Panels});
        if(!shops||width<2.3f){
            if(width>5)wallSkin(id,p+v*.02f,u,width-.42f,2.7f,y+.54f,1,Tower,0xadb0b2);
            continue;
        }
        const int n=max(1,int(width/6.5f));
        const float bay=width/n;
        for(int j=0;j<n;++j){
            V q=a+u*((j+.5f)*bay);
            float floor=ground(q)+.036f;
            V pier=q-u*(bay*.5f-.13f)+v*.055f;
            box(pier,u,.32f,.44f,floor-.31f,4.92f,{color,Granite});
            block(pier,pier+v*.06f,.16f);
            V glass=q+v*.126f;
            block(glass-u*(bay*.5f-.29f),glass+u*(bay*.5f-.12f),.093f);
        }
    }
    rng=saved;
    select(c);
    if(mixed)apartmentTowers(f,{c,e.base,top});
}

// The collision shell exists before street fittings are placed. Choose the
// actual door leaf after trees, vehicles, seats and planter boxes are known.
static void glaze(World& w,const Feature& f){
    const auto& pts=f.pts;
    const int id=f.id;
    const auto* b=places::record(f);
    const auto e=places::elevation(f,true);
    const size_t entrance=b?places::frontage(w,f):pts.size();
    std::map<size_t,int> art;
    if(b)for(auto& t:b->directory)if(t.art>=0)
        art.emplace(places::frontage(w,f,t.outward),t.art);
    for(size_t k=0;k<pts.size();++k){
        V a=pts[k],end=pts[(k+1)%pts.size()],u=(end-a).unit(),p=(a+end)*.5f,v=-u.left();
        float width=(a-end).len();
        if(width<2.3f)continue;
        const int n=max(1,int(width/6.5f));
        const float bay=width/n;
        for(int j=0;j<n;++j){
            V q=a+u*((j+.5f)*bay);
            float floor=w.ground(q)+.036f;
            int label=art.count(k)&&j==n/2?art.at(k):-1;
            bool lobby=b&&k==entrance&&j==n/2&&label<0&&bay>=5.6f;
            bool display=label<0&&!lobby&&((e.hotel&&j!=n/2)||bay<3.1f||
                (id==3&&v.z>.6f&&j!=n/2));
            unsigned variant=uint32_t(id)*713u+j*127u+uint32_t(k)*31u;
            auto front=places::layout(bay,label,display,variant);
            if(lobby){
                front.left+=1.52f;
                front.centre=(front.left+front.right)*.5f;
                front.width=min(2.32f,front.right-front.left-.48f);
                front.automatic=true;
            }
            positionDoor(w,q,u,front);
            float span=front.right-front.left;
            V centre=q+u*((front.left+front.right)*.5f);
            constexpr uint32_t trims[]={0x60777c,0x765b46,0x555e5f,0x54504b,0x364445};
            uint32_t trim=trims[variant%std::size(trims)];
            if(label==1)trim=0x183c35;
            if(label==0)trim=0x202b33;
            // Use the quieter seated interior for public lobbies. Different
            // unbranded display rooms keep neighbouring windows distinct.
            constexpr unsigned interiors[]={3,6,4,3,2,6,3,1};
            const unsigned room=lobby||e.hotel?9u:label==1?1u:label==0?10u:
                interiors[(variant^(variant>>5))%std::size(interiors)];
            unsigned params=room|(min(255u,unsigned(span*16))<<8)|((variant%255u)<<16);
            w.select(q);
            V pier=q-u*(bay*.5f-.13f)+v*.055f;
            w.box(q+v*.142f,u,bay,.47f,floor+4.52f,.22f,{0x55595c,Steel});
            if(label>=0){
                w.wallPanel(centre+v*.17f,u,span,floor+3.12f,1.38f,label);
                w.select(q,1);
                places::hangingSign(w,pier,u,floor+3.36f,label,false);
            }else{
                // Recessed unlettered fascia, capping and downlight. No random
                // tenant names, freestanding price boards or fake upstairs ads.
                w.box(q+v*.164f,u,bay-.3f,.22f,floor+3.114f,1.385f,{trim,Panels});
                w.select(q,1);
                w.box(q+v*.274f,u,bay-.31f,.10f,floor+3.134f,.072f,{0x333539,Steel});
                if(!lobby&&bay>4.3f){
                    // Alternate deep ventilation grilles with metal
                    // canopies and slatted lintels at pedestrian distances.
                    if(variant%3==1){
                        w.box(centre+v*.34f,u,span*.80f,.135f,floor+3.62f,.41f,{0x34393d,Grate});
                        for(int r=-1;r<=1;++r)
                            w.box(centre+v*.42f,u,span*.79f,.07f,floor+3.8f+r*.114f,.024f,{0x969185,Steel});
                    }
                    w.box(q+v*.29f,u,bay*.62f,.047f,floor+3.21f,.027f,{0xffd79c,Illuminated});
                    if(variant%3==0)
                        for(int r=-3;r<=3;++r)
                            w.box(q+v*.29f+u*(r*.115f),u,.052f,.112f,floor+3.35f,1.f,{0x9e8263,Wood});
                }
            }
            if(bay>3.6f&&(!display||j%2==0))
                w.light({q+v*1.16f,floor+3.0f},6.4f,lobby?6.6f:4.3f,
                      label==0?P{.22f,.76f,1}:P{1,.712f,.47f});
            bool awning=label<0&&!lobby&&!e.hotel&&bay>4.6f&&variant%7==0;
            places::storefront(w,front,q,u,floor,label,params,trim,false,0,awning,false);
            if(lobby)places::lobby(w,q,u,floor,front,*b);
        }
    }
}
void places::finishFronts(World& w){
    for(const auto& f:w.data){
        if(f.type!='B'||buildings::role(f)==buildings::Role::Apartment)continue;
        V c={};for(V a:f.pts)c=c+a;
        c=c*(1.f/f.pts.size());
        if(shopfronts(f,c))glaze(w,f);
    }
}
}
