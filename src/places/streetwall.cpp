#include "streetwall.hpp"
#include "trim.hpp"
#include "../buildings.hpp"

namespace village::places {
namespace {
// Match the two observed facing rows by their order and heights. The three
// four-storey facades are useful anchors. Do not use a nearest-address join.
bool laneUse(const Feature& f){
    return f.type=='B'&&f.name.empty()&&(f.use==1001||f.use==1003||f.use==4001);
}
V centroid(const Feature& f){
    V c{};
    for(V t:f.pts)c=c+t;
    return c*(1.f/f.pts.size());
}
bool inLane(const Feature& f,V c){
    if(c.x<100||c.z>-300)return false;
    V a=f.pts.back();
    for(V b:f.pts){
        if(nearest({},a,b).len()<=radius)return true;
        a=b;
    }
    return false;
}

Skin laneSkin(const World& w,const Feature& f,V v){
    struct Member { const Feature* building; V c; };
    vector<Member> row,anchors;
    for(const auto& g:w.data){
        if(!laneUse(g)||g.pts.empty())continue;
        V c=centroid(g);
        if(!inLane(g,c))continue;
        row.push_back({&g,c});
        if(g.levels==4)anchors.push_back(row.back());
    }
    if(anchors.size()!=3)return Skin::Generic;
    std::sort(anchors.begin(),anchors.end(),[](Member a,Member b){return a.c.x<b.c.x;});
    V across{};
    const auto& west=*anchors[0].building;
    V a=west.pts.back();
    for(V b:west.pts){
        V d=-(b-a).unit().left();
        if(d.x>across.x)across=d;
        a=b;
    }
    if(across.x<.8f)return Skin::Generic;
    V north=across.left();
    std::sort(row.begin(),row.end(),[&](Member a,Member b){return dot(a.c,north)>dot(b.c,north);});
    auto column=[&](const Feature& ref){
        float lo=1e6f,hi=-1e6f;
        for(V p:ref.pts){lo=min(lo,dot(p,across));hi=max(hi,dot(p,across));}
        vector<const Feature*> result;
        for(auto item:row){
            float x=dot(item.c,across);
            if(x>lo&&x<hi)result.push_back(item.building);
        }
        return result;
    };
    auto left=column(west),right=column(*anchors[1].building);
    auto storeys=[](const vector<const Feature*>& r){
        std::string s;
        for(auto g:r)s+=std::to_string(g->levels);
        return s;
    };
    if(storeys(left)!="333343"||storeys(right)!="3441"||right!=column(*anchors[2].building))
        return Skin::Generic;
    for(auto l:left)for(auto r:right)if(l==r)return Skin::Generic;
    constexpr Skin westSide[]={Skin::BrickHouse,Skin::Noodles,Skin::Sill,Skin::Sill,Skin::Pantry,Skin::Corner};
    constexpr Skin eastSide[]={Skin::Sill,Skin::Steam,Skin::Slate,Skin::Yellow};
    for(size_t j=0;j<left.size();j++)if(left[j]==&f){
        if(j==5&&dot(v,north)<-.83f)return Skin::Corner;
        return dot(v,across)>.91f?westSide[j]:Skin::Generic;
    }
    for(size_t j=0;j<right.size();j++)if(right[j]==&f){
        if(!j&&dot(v,north)>.85f)return Skin::Sill;
        return dot(v,across)<-.91f?eastSide[j]:Skin::Generic;
    }
    // The next bend has a mix of stone and brick. No shop assignment.
    if(f.levels==3&&dot(v,across)>.91f&&f.use==1001)return Skin::BrickHouse;
    return Skin::Generic;
}
}
Skin streetSkin(const World& w,const Feature& f,V c,V v,float width){
    if(!w.localBuildings||!f.name.empty()||width<4.f||
       buildings::role(f)!=buildings::Role::Places)return Skin::Generic;
    // Include the north edge even when the centre is beyond the walk circle.
    if(f.use==3101&&f.levels==3&&c.z>300&&v.x>.53f&&v.z<.05f)return Skin::Civic;
    if(f.use==3104&&f.levels==2&&c.z>300&&v.x<-.82f)return Skin::Station;
    if(f.use==3999&&f.levels==1&&c.z>300&&fabsf(c.x)<100&&v.x>.62f)return Skin::Parade;
    if(f.use==19006&&f.levels==3&&c.z>100&&v.x>.85f)return Skin::Blue;
    if(f.use==6999&&f.levels==1&&c.z>100&&v.x<-.83f)return Skin::Screen;
    if(f.use==5506&&f.levels==3&&c.x>100&&c.x<300&&v.x<-.55f)
        return c.z>100?Skin::Zinc:Skin::Gallery;
    if(f.use==3999&&f.levels==1&&c.x<-100&&c.z<-100&&c.z>-300&&v.x>.85f)
        return Skin::Parade;
    if(f.use==16001&&f.levels==1&&fabsf(c.x)<100&&c.z<-100&&c.z>-300&&
       (v.z<-.84f||fabsf(v.x)>.88f))return Skin::Court;
    if(c.z<-300&&f.levels==2){
        if(f.use==3999&&c.x<-100&&v.x>.4f)return Skin::WestShops;
        if(f.use==4199&&fabsf(c.x)<100&&v.x<-.4f)return Skin::EastShops;
    }
    if(laneUse(f)&&inLane(f,c))return laneSkin(w,f,v);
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
    void window(float x,float width,float top,unsigned room)const{
        // A continuous closed shop window. Keep the cropped UV range away
        // from the full-height door leaves used by the approach checker.
        float sill=lo+.14f;
        V q=p+u*x+v*.049f,l=q-u*(width*.5f),r=q+u*(width*.5f);
        unsigned params=room|(min(255u,unsigned(width*16))<<8);
        w.quad({l,sill},{r,sill},{r,top},{l,top},{params,Shop},1,.92f,0,.04f);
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
        a.window(x,span,head,9);
        a.grid(3,x,span,a.lo+.17f,head,frame);
        a.trim(x,span,head,head+.68f,{i%3==1?0x9f3b36u:0xe4ded0u,Cladding},.172f);
        a.trim(x,span,head-.083f,head,frame,.206f);
    }
}

void canopy(const Wall& a,float x,float span,float head,Paint m){
    V p=a.p+a.u*x,h=a.u*(span*.5f);
    V front=p+a.v*.74f,back=p+a.v*.09f;
    a.w.quad({back-h,head},{front-h,head-.29f},{front+h,head-.29f},{back+h,head},m);
    a.w.face(front,a.u,span,head-.421f,.131f,m);
    for(float s:{-1.f,1.f})
        a.w.tri({back+h*s,head},{front+h*s,head-.29f},{back+h*s,head-.29f},m);
}

void legend(const Wall& a,int offset,float x,float span,float head){
    const int label=survey().streetText+offset;
    if(label<0||label>=int(survey().labels.size()))return;
    float height=min(.61f,(span-.28f)/7.7f);
    plaque(a.w,a.p+a.u*x+a.v*.206f,a.u,7.7f*height,head+(.82f-height)*.5f,height,label);
}

void lane(const Wall& a,Skin skin,const Elevation& e){
    const bool dark=skin==Skin::Pantry||skin==Skin::Slate;
    const bool brick=skin==Skin::BrickHouse;
    const bool red=skin==Skin::Steam;
    float w=a.span,head=a.lo+2.59f;
    int bays=max(2,int(w/3.8f+.5f));
    float pitch=w/bays;
    a.sheet(0,w,a.lo,a.hi,brick?Paint(0xb18b75,Brick):Paint(red?0x948c89:0xd1c5b9,Granite),.018f);
    if(skin==Skin::Slate)for(float side:{-1.f,1.f})
        a.sheet(w*.4f*side,w*.2f,a.lo+e.first,a.hi,{0x273143,Cladding});
    if(skin==Skin::Yellow){
        a.sheet(0,w,a.lo,a.hi,{0xe1b555,Panels},.039f);
        a.trim(0,w,a.hi-.4f,a.hi-.26f,nickel,.19f);
        return;
    }
    for(int i=0;i<bays;i++){
        float x=(i+.5f)*pitch-w*.5f;
        a.window(x,pitch-.26f,head,dark?2u:9u);
        a.grid(3,x,pitch-.26f,a.lo+.18f,head,red?Paint(0x903a34,Steel):frame);
        for(int level=2;level<=e.base;++level){
            float floor=a.lo+e.slab(level);
            float sill=floor+(dark?.5f:.91f),top=floor+2.61f;
            float glass=pitch*(dark?.76f:.59f);
            if(skin==Skin::Pantry)
                a.trim(x,pitch-.036f,floor+2.87f,floor+3.06f,frame,.154f);
            a.sheet(x,glass+.14f,sill-.067f,top+.067f,dark?frame:nickel,.062f);
            a.sheet(x,glass,sill,top,{i%2?0x45626bu:0x38515cu,CarPaint},.089f);
            a.trim(x,.068f,sill,top,dark?frame:nickel,.126f);
            a.trim(x,glass+.23f,sill-.14f,sill,frame,.19f);
            if(dark)a.trim(x,glass,sill+.66f,sill+.737f,frame,.128f);
            if(skin==Skin::Corner||(red&&(i==0||i==bays-1))||(skin==Skin::Sill&&i==bays/2)){
                a.trim(x,glass+.14f,sill+.582f,sill+.634f,nickel,.272f);
                for(int j=0;j<=7;++j)
                    a.sheet(x+glass*(j/7.f-.5f),.027f,sill,sill+.58f,nickel,.237f);
                if(red||skin==Skin::Sill){
                    float side=x+glass*.23f;
                    a.trim(side,.78f,sill-.59f,sill-.057f,{0xd8d6cc,Steel},.39f);
                    a.sheet(side,.58f,sill-.53f,sill-.12f,{0x697174,Grate},.411f);
                }
            }
        }
    }
    if(brick)return;
    a.trim(0,w-.09f,head,head+.82f,{red?0x61282cu:0x383839u,Cladding},.181f);
    if(skin==Skin::Pantry)legend(a,0,0,w,head);
    if(skin==Skin::Slate)legend(a,1,0,w,head);
    if(red)legend(a,2,0,w,head);
    if(skin==Skin::Noodles){
        a.sheet(-w*.23f,w*.49f,head+.02f,head+.8f,{0xe8e0d8,Panels},.205f);
        legend(a,3,w*.245f,w*.46f,head);
    }
    if(skin==Skin::Corner)canopy(a,0,w-.31f,head+.19f,{0x853644,Sunshade});
}

void arcadeWall(const Wall& a,Skin skin){
    float w=a.span;
    const bool red=skin==Skin::EastShops;
    const bool court=skin==Skin::Court;
    float head=a.lo+(court?2.21f:2.49f);
    a.sheet(0,w,a.lo,a.hi,red?Paint(0x986750,Brick):Paint(0xb9a899,Granite),.017f);
    int n=max(1,int(w/4.85f));
    float bay=w/n;
    for(int i=0;i<n;++i){
        float x=bay*(i+.5f)-w*.5f,b=bay-.27f;
        a.window(x,b,head,red?10u:9u);
        a.grid(3,x,b,a.lo+.14f,head,frame);
        a.trim(x,b,head,head+.82f,{court?0x3b3837u:0xcdc2aeu,Panels},.181f);
        if(court){
            a.sheet(x,.29f,a.hi-.57f,a.hi-.34f,{0x383b3f,Grate},.056f);
            if(i%3==0)canopy(a,x,b,head+.18f,{0x764447,Sunshade});
        }else{
            a.sheet(x,b-.16f,head+1.34f,a.hi-.85f,{0x344953,CarPaint},.05f);
            a.grid(3,x,b-.16f,head+1.34f,a.hi-.85f,nickel);
            a.trim(x,b,head+1.04f,head+1.33f,nickel,.136f);
        }
    }
    if(red&&a.v.x<-.4f&&a.v.z<-.35f){
        float b=min(7.f,w*.68f),x=(b-w)*.5f+.17f;
        a.sheet(x,b,head+.04f,head+.78f,{0x1e5590,Cladding},.209f);
        // June view from the gate: the GS25 fascia is on the long road
        // return. This is signage only, never an entrance or a pilot door.
        float half=min(1.19f,b*.46f);
        V q=a.p+a.u*x+a.v*.233f,l=q-a.u*half,r=q+a.u*half;
        a.w.quad({l,head+.07f},{r,head+.07f},{r,head+.75f},{l,head+.75f},{0,Sign},1,1);
        canopy(a,x,b,head+.03f,{0x224d82,Sunshade});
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
    case Skin::Court: case Skin::WestShops: case Skin::EastShops: arcadeWall(a,skin);break;
    case Skin::Generic:return false;
    default: lane(a,skin,e);break;
    }
    return true;
}
}
