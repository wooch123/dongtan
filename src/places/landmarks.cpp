#include "landmarks.hpp"
#include "trim.hpp"

namespace village::places {
namespace {
constexpr Paint granite(0xa27168,Granite),soffit(0xcbbfb4,Panels),sash(0x49535a,Steel);

// One continuous reveal, not a stack of intersecting cylinders. Keep the
// spring line and keystone identical on both sides of each segment.
void vault(World& w,V p,V u,float y,float half,float rise,float depth,bool main){
    V v=-u.left();
    const int steps=main?20:10;
    auto point=[&](int j,float border,float out){
        float a=pi*j/steps;
        return P{p-u*(cosf(a)*(half+border))+v*out,y+sinf(a)*(rise+border)};
    };
    for(int i=0;i<steps;++i){
        float edge=main?.32f:.19f;
        auto a=point(i,0,depth),b=point(i+1,0,depth);
        w.quad(a,b,point(i+1,edge,depth),point(i,edge,depth),granite);
        w.quad(point(i,0,.073f),point(i+1,0,.073f),b,a,main?soffit:sash);
        w.quad(point(i,edge,depth),point(i+1,edge,depth),
               point(i+1,edge,0),point(i,edge,0),granite);
        if(main)w.tri({p+v*.071f,y},point(i+1,0,.071f),point(i,0,.071f),{0x312828,Panels});
    }
}
void paragon(World& w,V p,V u,float width,float y,const Elevation& e){
    const float base=y+e.first,top=y+e.slab(e.base+1);
    V v=-u.left(),a=p-u*(width*.5f),b=p+u*(width*.5f);
    int n=int(width/6.5f);
    float bay=width/n;
    w.quad({a,base},{b,base},{b,top},{a,top},{0x94645d,Facade},float(n*2),float(e.base-1));
    for(int j=0;j<n;j++){
        V centre=a+u*((j+.5f)*bay);
        if(j==n/2){
            float half=bay*.46f,h=base+.17f;
            w.face(centre+v*.071f,u,2*half,base,h-base,{0x312828,Panels});
            vault(w,centre,u,h,half,min(half,2.96f),1.23f,true);
            for(float side:{-1.f,1.f}){
                V edge=centre+u*(side*(half+.16f));
                mounted(w,edge+v*.38f,u,.32f,.78f,y-.08f,h-y+.08f,granite);
                mounted(w,edge+v*.59f,u,.48f,1.28f,base-.18f,.32f,granite);
            }
        }else{
            vault(w,centre,u,base+1.24f,bay*.418f,1.71f,.35f,false);
            for(float side:{-1.f,1.f}){
                V edge=centre+u*(side*(bay*.418f+.095f));
                mounted(w,edge+v*.17f,u,.19f,.36f,base,1.24f,granite);
            }
        }
        for(int i=-1;i<=1;i++){
            V post=centre+u*(bay*.33f*i);
            mounted(w,post+v*.057f,u,.088f,.123f,base+3.69f,top-base-3.69f,sash);
        }
        mounted(w,centre-u*(bay*.5f)+v*.113f,u,.41f,.245f,base,top-base,granite);
    }
    mounted(w,p+v*.15f,u,width,.32f,base+3.59f,.23f,granite);
    mounted(w,p+v*.19f,u,width,.39f,top-.63f,.27f,granite);
}

void parkingScreen(World& w,V p,V u,float width,float base,float top){
    const V v=-u.left();
    constexpr Paint rose(0xb29a94,Granite),vent(0x33323a,Grate);
    w.face(p,u,width,base,top-base,rose);
    // Low, unevenly paired louvres are backed by solid pink stone.
    const float pitch=(top-base)/4;
    for(int j=0;j<4;j++){
        float h=base+.49f+j*pitch;
        float start=0;
        for(float ratio:{.149f,.237f,.108f,.154f,.235f,.117f}){
            float span=width*ratio-.66f;
            V q=p+u*(width*(start+ratio*.5f-.5f));
            start+=ratio;
            mounted(w,q+v*.026f,u,span,.061f,h,1.09f,vent);
            mounted(w,q+v*.056f,u,span+.04f,.125f,h-.086f,.086f,sash);
            int count=max(2,int(span/1.05f));
            for(int i=1;i<count;i++)
                mounted(w,q+v*.062f+u*(span*(float(i)/count-.5f)),u,.062f,.089f,h,1.09f,{0x9c9393,Steel});
        }
        w.select(p,1);
        mounted(w,p+v*.012f,u,width,.029f,h+1.85f,.023f,{0x635853,Stone});
        w.select(p);
    }
}

void arts(World& w,V p,V u,float width,float y,float top,bool front){
    const V v=-u.left();
    const float lip=y+1.12f;
    const Paint nickel(0xa9aeab,Steel);
    w.face(p,u,width,y,top-y,front?Paint(0x276269,CarPaint):Paint(0x838888,Cladding));
    int count=max(3,int(width/(front?1.68f:1.22f)));
    for(int i=0;i<count;i++){
        V at=p+u*(width*(float(i+.5f)/count-.5f));
        if(front&&i%3==1)
            w.face(at+v*.027f,u,width/count-.037f,lip,top-lip,{0x235259,CarPaint});
        mounted(w,at-u*(width*.5f/count)+v*.06f,u,front?.062f:.095f,.125f,y,top-y,front?sash:nickel);
    }
    if(front)for(float h=lip;h+.1f<top;h+=1.47f)
        mounted(w,p+v*.076f,u,width,.158f,h,.063f,sash);
    // Rolled silver apron, continuous across each face. Cover both the
    // underside and ends so that its silhouette survives oblique views.
    float span=width-.18f;
    V left=p-u*(span*.5f),right=p+u*(span*.5f);
    auto edge=[&](V origin,int j){
        float a=pi*.5f*j/8;
        return P{origin+v*(.146f+(front?1.69f:.67f)*sinf(a)),lip-1.51f*cosf(a)};
    };
    for(int j=0;j<8;j++){
        w.quad(edge(left,j),edge(right,j),edge(right,j+1),edge(left,j+1),nickel);
        for(auto q:{left,right})w.tri({q+v*.146f,lip},edge(q,j),edge(q,j+1),nickel);
    }
    w.quad(edge(left,8),edge(right,8),{right,lip},{left,lip},nickel);
    mounted(w,p+v*.042f,u,span,.213f,lip-1.51f,.17f,nickel);
    if(front)mounted(w,p+v*.59f,u,width,1.45f,top-.394f,.23f,nickel);
}
}

// Only the articulated public hall footprint crosses the two survey cells.
// A rectangular neighbour has the same use code. Keep its original skin.
bool hallFace(const World& w,const Feature& f,V p,V u,float width){
    return w.localBuildings&&f.name.empty()&&f.use==21999&&f.levels==3&&
        f.pts.size()>4&&width>=10&&p.x>100&&p.x<300&&p.z<100&&p.z>-300&&
        (u.z<-.75f||u.x<-.75f);
}

bool landmarkWall(World& w,const Feature& f,V p,V u,float width,float y,const Elevation& e){
    if(!w.localBuildings||width<10.f)return false;
    const float top=y+e.slab(e.base+1);
    if(f.name=="93-3"&&u.z>.92f&&width>50&&e.base>=3)
        paragon(w,p,u,width,y,e);
    else if(f.name=="93-7"&&u.z>.94f&&e.deck&&e.base==5)
        parkingScreen(w,p,u,width,y+e.first,top);
    else if(hallFace(w,f,p,u,width))
        arts(w,p,u,width,y+e.first,top,u.z<-.75f);
    else return false;
    return true;
}

bool twinPortals(const World& w,const Feature& f,V u,int count){
    return w.localBuildings&&f.name=="93-7"&&u.z>.94f&&count==4;
}

void garageFront(World& w,V p,V u,float span,float y,float top){
    const V v=-u.left();
    constexpr Paint wall(0xb29a94,Granite),inside(0x37393b,Panels);
    const float head=y+3.49f,low=y-.06f;
    w.select(p);
    mounted(w,p+v*.11f,u,span-.26f,.24f,head,top-head,wall);
    mounted(w,p+v*.133f,u,.43f,.28f,low,head-low,wall);
    // Visual recess only. The collision line and existing street remain
    // in place. No usable ramp, trigger, barrier mechanism or vehicle route.
    for(float side:{-1.f,1.f}){
        mounted(w,p+u*(side*(span*.5f-.11f))+v*.07f,u,.23f,.16f,low,head-low,wall);
        V at=p+u*(side*span*.25f);
        const float width=span*.5f-.43f;
        V left=at-u*(width*.5f),right=at+u*(width*.5f);
        w.face(at-v*1.7f,u,width,low,head-low,{0x151920,Plain});
        for(auto q:{left,right})
            w.quad({q+v*.20f,low},{q-v*1.7f,low},{q-v*1.7f,head},{q+v*.20f,head},inside);
        for(float h:{head,low})
            w.quad({left+v*.2f,h},{right+v*.2f,h},{right-v*1.7f,h},{left-v*1.7f,h},inside);
        w.face(at+v*.253f,u,.32f,head+.30f,.29f,{side>0?0x236958u:0x87352fu,Plain});
    }
}
}
