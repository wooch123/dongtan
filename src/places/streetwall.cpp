#include "streetwall.hpp"
#include "red_corner.hpp"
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
    constexpr Skin westSide[]={Skin::BrickHouse,Skin::Noodles,Skin::Frost,Skin::Grill,Skin::Pantry,Skin::Corner};
    constexpr Skin eastSide[]={Skin::Sill,Skin::Steam,Skin::Slate,Skin::Yellow};
    for(size_t j=0;j<left.size();j++)if(left[j]==&f){
        if(j==5&&dot(v,north)<-.83f)return Skin::Corner;
        return dot(v,across)>.91f?westSide[j]:Skin::Generic;
    }
    for(size_t j=0;j<right.size();j++)if(right[j]==&f){
        if(!j&&dot(v,north)>.85f)return Skin::Bars;
        return dot(v,across)<-.91f?eastSide[j]:Skin::Generic;
    }
    // Only the return at street level is identified beside the grey shop.
    // The upper stone projection does not fit the single-storey outline.
    if(f.use==1001&&f.levels==1&&f.pts.size()==8&&v.x>.84f)
        return Skin::BrickBase;
    // The detached end house faces the wooded turnaround. Do not carry
    // its circular relief onto the rounded corner across the road.
    if(f.use==1003&&f.levels==3&&f.pts.size()==4&&
       std::none_of(row.begin(),row.end(),[&](Member m){
           return m.building!=&f&&(m.c-centroid(f)).len()<32;
       })){
        if(v.x>.93f)return Skin::Roundels;
        if(v.z<-.93f)return Skin::LongGallery;
    }
    // Distinguish the chamfer at the bend from the straight brick face.
    // Keep these appearances anonymous, including the return of the awning.
    if(f.levels==3&&f.use==1001){
        if(f.pts.size()==5&&dot(v,north+across)>.76f)return Skin::Bend;
        if(dot(v,across)>.91f)return Skin::PaleBrick;
    }
    return Skin::Generic;
}
}
Skin streetSkin(const World& w,const Feature& f,V c,V v,float width){
    if(!w.localBuildings||!f.name.empty()||width<1.2f||
       buildings::role(f)!=buildings::Role::Places)return Skin::Generic;
    if(width<4.f){
        if(f.pts.size()==5&&laneUse(f)&&inLane(f,c)&&laneSkin(w,f,v)==Skin::Bend)return Skin::Bend;
        return Skin::Generic;
    }
    // Include the north edge even when the centre is beyond the walk circle.
    if(f.use==3101&&f.levels==3&&c.z>300&&v.x>.53f&&v.z<.05f)return Skin::Civic;
    if(f.use==3104&&f.levels==2&&c.z>300&&v.x<-.82f)return Skin::Station;
    if(redcorner::matches(w,f)&&dot(v.left(),redcorner::run(f,true))>.9999f)return Skin::Parade;
    if(f.use==3999&&f.levels==1&&c.z>300&&fabsf(c.x)<100&&v.x>.62f)return Skin::Parade;
    if(f.use==21999&&f.levels==2&&c.x>=100&&c.x<300&&c.z>=300&&c.z<=500&&
       (v.z>.8f||v.x<-.8f))return Skin::Museum;
    if(f.use==19006&&f.levels==3&&c.z>100&&v.x>.85f)return Skin::Blue;
    if(f.use==6999&&f.levels==1&&c.z>100&&v.x<-.83f)return Skin::Screen;
    if(f.use==5506&&f.levels==3&&c.x>100&&c.x<300&&v.x<-.55f)
        return c.z>100?Skin::Zinc:Skin::Gallery;
    if(f.use==3999&&f.levels==1&&c.x<-100&&c.z<-100&&c.z>-300&&v.x>.85f)
        return Skin::SouthRow;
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
        float end=min(w*.14f,2.7f);
        a.trim(end*.5f,w-end,base+h*.49f,base+h*.49f+.135f,{0x2b597c,Steel},.36f);
        // Light louvred return on the tower side of the low wing.
        a.trim((end-w)*.5f,end,sill,head,{0xc8bba2,Panels},.175f);
        a.sheet((end-w)*.5f,end*.71f,sill+.44f,head-.34f,{0x827867,Grate},.2f);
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
    // The building datum averages all nine corners, including the low rear.
    // One straight sill per elevation must clear the high end of the path.
    int n=max(2,int(w/3.25f));
    float sill=a.lo+1.13f;
    for(int i=0;i<n;++i){
        float x=w*((i+.5f)/n-.5f);
        for(float edge:{x-.735f,x-.66f,x,x+.66f,x+.735f})
            sill=max(sill,a.w.ground(a.p+a.u*edge+a.v*.08f)+1.015f);
    }
    // The previous road grade can rise through the nominal slab at
    // this corner. Preserve the upper row and its clear strip above the glass.
    const float upper=min(a.hi-1.51f,max(second+1.13f,sill+1.56f));
    const float rise=min(1.36f,upper-sill-.16f);
    for(int i=0;i<n;++i){
        float x=w*((i+.5f)/n-.5f);
        for(float s:{sill,upper}){
            float head=s+(s==sill?rise:1.36f);
            a.sheet(x,1.47f,s,head,nickel,.061f);
            a.sheet(x,1.32f,s+.066f,head-.07f,{0x315059,CarPaint},.085f);
            a.trim(x,1.34f,s+.43f,s+.489f,nickel,.121f);
        }
    }
    auto* saved=a.w.active;
    if(n>=6){
        // Lower guard on the last window towards the pale return.
        float x=w*(.5f-.5f/n);
        a.w.select(a.p+a.u*x,1);
        float band=w*2/n;
        float middle=w*.5f-band*.5f;
        a.sheet(middle,band,a.lo,second,{0x666970,Panels},.036f);
        for(float h=second-.55f;h>a.lo;h-=.55f)
            a.sheet(middle,band,h,h+.014f,{0x48494b,Metal},.048f);
        mounted(a.w,a.p+a.u*x+a.v*.185f,a.u,1.375f,.04f,sill+.454f,.037f,frame);
        a.trim(x,1.375f,sill+.027f,sill+.059f,frame,.203f);
        a.w.select(a.p+a.u*x,2);
        for(float side:{-1.f,1.f})
            mounted(a.w,a.p+a.u*(x+.655f*side)+a.v*.132f,a.u,.044f,.093f,sill+.451f,.035f,frame);
        for(int i=-5;i<=5;++i)
            mounted(a.w,a.p+a.u*(x+.128f*i)+a.v*.187f,a.u,.022f,.025f,sill+.059f,.395f,frame);
    }else if(n==2){
        // Small metal grille and a broken band of discolouration between
        // the two sills. The shading follows the earth, not the floor slab.
        const float x=-w*.048f;
        float y=a.w.ground(a.p+a.u*x+a.v*.05f)+.369f;
        a.w.select(a.p,1);
        a.trim(x,.411f,y,y+.298f,{0x888784,Steel},.068f);
        a.sheet(x,.341f,y+.033f,y+.265f,{0x555759,Metal},.079f);
        a.w.select(a.p,2);
        for(int i=0;i<7;++i)
            a.sheet(x,.324f,y+.048f+.032f*i,y+.065f+.032f*i,nickel,.092f);
        auto edge=[&](int j,float h){
            float t=w*(j/24.f-.5f);
            V p=a.p+a.u*t+a.v*.034f;
            return P(p,a.w.ground(p)+h);
        };
        auto crest=[](int j){return .115f+.098f*sinf(.178f*j)+.036f*cosf(1.36f*j);};
        for(int j=0;j<24;++j){
            float l=crest(j),r=crest(j+1);
            a.w.quad(edge(j,-.035f),edge(j+1,-.035f),edge(j+1,r),edge(j,l),
                     {j%5<3?0xa59b86u:0xa89e8bu,Panels});
        }
    }
    a.w.active=saved;
}

void canopy(const Wall&,float,float,float,Paint);

void parade(const Wall& a,bool south){
    const float w=a.span,head=a.lo+2.48f;
    int n=max(1,int(w/4.48f));
    float bay=w/n;
    a.sheet(0,w,a.lo,a.hi,{0xc8b9a6,Granite},.018f);
    for(int i=0;i<n;i++){
        float x=bay*(i+.5f)-w*.5f,span=bay-.24f;
        a.window(x,span,head,9);
        a.grid(3,x,span,a.lo+.17f,head,frame);
        // From south to north along the east fronts. Colours describe
        // groups of bays, not leases or individual doors.
        float t=(i+.5f)/n;
        unsigned colour=south?(t<.3f?0xcebaa2u:t<.64f?0x426888u:0xaa3531u)
                             :(i==0?0xe2ac3bu:t<.46f?0xe5deceu:0xb43c39u);
        a.trim(x,span,head,head+.76f,{colour,Cladding},.172f);
        a.trim(x,span,head-.083f,head,frame,.206f);
        if(south&&t<.3f){
            for(float y:{head+.22f,head+.48f})a.sheet(x,span,y,y+.06f,nickel,.198f);
        }else if(south&&t<.64f)canopy(a,x,span,head+.19f,{0xc6d4db,Sunshade});
        else if(!south&&i==0)canopy(a,x,span,head+.19f,{0xd9a333,Sunshade});
        else if(!south&&i==1)a.sheet(x,span*.6f,head+.125f,head+.61f,{0x345779,Panels},.204f);
        else if(!south&&i==n-1)canopy(a,x,span,head+.19f,{0xc5636d,Sunshade});
        if(t>=.64f)a.trim(x,span,a.lo+.08f,a.lo+.43f,{0x972f2e,Panels},.135f);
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

// Place a single caption on a continuous wall. In particular, do not
// duplicate it across the short chords of the media centre's curved front.
bool mainPanel(const Feature& f,const Wall& a,V normal){
    float best=-1e6f;
    V mid{},b=f.pts.back();
    for(V c:f.pts){
        // The museum's red bay is at the west end of its north front.
        float span=(c-b).len();
        float score=normal.z>0?-(b.x+c.x)*.5f:span;
        if(span>=4.f&&dot(-(c-b).unit().left(),normal)>.8f&&score>best){
            best=score;
            mid=(b+c)*.5f;
        }
        b=c;
    }
    return best>-1e6f&&(mid-a.p).len()<.01f;
}

void literature(const Wall& a,const Feature& f){
    float w=a.span,second=a.lo+3.65f,top=a.hi;
    a.sheet(0,w,a.lo,top,{0xe4ddd1,Granite},.018f);
    if(mainPanel(f,a,{0,1})){
        // Recessed horizontal glazing below the burgundy cladding.
        a.sheet(0,w-.33f,a.lo+.25f,second,{0x35474b,CarPaint},.05f);
        a.grid(max(3,int(w/1.55f)),0,w-.33f,a.lo+.25f,second,frame);
        a.trim(0,w,second,top,{0x803837,Cladding},.149f);
        a.sheet(0,w-.34f,second+.29f,second+1.17f,{0x26353d,CarPaint},.176f);
        a.trim(0,w,second+1.17f,second+1.27f,frame,.25f);
        float span=min(w-.2f,5.7f),x=(w-span)*.42f;
        a.trim(x,span,top-1.46f,top-.64f,{0x6f3133,Panels},.181f);
        legend(a,5,x,span,top-1.46f);
    }else{
        const bool west=a.v.x<-.8f;
        float spine=west?0:min(w*.24f,3.28f);
        int n=west?max(2,int(w/2.65f)):4;
        if(west){
            a.sheet(0,w-.28f,a.lo+.39f,second,{0xa6a5a2,Panels},.044f);
            a.trim(0,w,second,top,{0x803837,Cladding},.149f);
            a.trim(0,w,second,second+.11f,frame,.24f);
        }else{
            float x=(w-spine)*.5f;
            a.sheet(x,spine,a.lo+.34f,top-.32f,{0x374950,CarPaint},.05f);
            a.grid(3,x,spine,a.lo+.34f,top-.32f,nickel);
            a.trim(x,spine,second-.11f,second+.11f,nickel,.14f);
        }
        for(int i=0;i<n;i++){
            float x=(w-spine)*((i+.5f)/n)-w*.5f;
            float b=min(.77f,(w-spine)*.46f/n);
            a.sheet(x,b+.11f,second+.56f,top-.87f,frame,west?.173f:.036f);
            a.sheet(x,b,second+.65f,top-.95f,{0x33474d,CarPaint},west?.195f:.058f);
        }
    }
}

// East end of the forest lane. The stepped screen above the windows
// is a parapet, not evidence of a fourth occupied floor.
void roundels(const Wall& a,const Elevation& e,bool east){
    float w=a.span,y=a.lo,base=y+e.first;
    Paint pale(0xe3dfda,Panels),dark(0x4e4947,Granite);
    a.sheet(0,w,y,base,dark,.022f);
    a.sheet(0,w,base,a.hi,pale,.022f);
    if(!east){
        for(int j=-2;j<=2;++j){
            float x=w*j*.185f;
            a.sheet(x,w*.096f,base+.86f,base+2.35f,{0x4e6766,CarPaint});
            a.trim(x,w*.109f,base+.75f,base+.86f,nickel);
        }
        float top=y+e.slab(3);
        a.sheet(0,w-.22f,top+.32f,a.hi-.37f,{0x2b454c,CarPaint});
        a.grid(14,0,w-.22f,top+.32f,a.hi-.37f,nickel);
        a.trim(0,w-.22f,top+1.94f,top+2.03f,nickel,.13f);
        return;
    }
    a.window(-.119f*w,w*.69f,y+2.74f,2);
    a.grid(4,-.119f*w,w*.69f,y+.15f,y+2.74f,frame);
    canopy(a,-.119f*w,w*.72f,y+2.94f,{0x383333,Sunshade});
    a.sheet(w*.36f,w*.125f,y+.12f,y+2.71f,{0xaeb9bb,CarPaint});
    a.trim(w*.36f,.074f,y+.12f,y+2.71f,frame);
    a.trim(w*.16f,w*.68f,a.hi+.36f,a.hi+1.88f,pale,.23f);
    a.trim(w*.16f,w*.69f,a.hi+1.88f,a.hi+1.96f,frame,.28f);
    for(int row=0;row<3;++row){
        float h=row==2?a.hi+1.08f:y+e.slab(2+row)+1.68f;
        for(int j=-1;j<=1;++j){
            V c=a.p+a.u*(w*(-.302f+.213f*row+.107f*j))+a.v*(row==2?.26f:.061f);
            auto rim=[&](int i){return P{c+a.u*(w*.048f*cosf(i*pi/8)),h+w*.048f*sinf(i*pi/8)};};
            for(int k=0;k<16;++k)a.w.tri({c,h},rim(k+1),rim(k),{0x686365,Grate});
        }
        if(row==2)break;
        for(float x:{row?-.36f:.055f,.354f}){
            float middle=x*w,span=w*(x<0?.142f:.191f);
            a.sheet(middle,span,h-.71f,h+.71f,{0x4f696e,CarPaint},.057f);
            a.trim(middle,.058f,h-.71f,h+.71f,nickel);
            for(float dy:{-.8f,.71f})a.trim(middle,span+.18f,h+dy,h+dy+.09f,frame,.145f);
            if(!row){
                a.trim(middle,span+.115f,h-.22f,h-.16f,nickel,.21f);
                for(int j=-3;j<=3;++j)a.sheet(middle+j*span/6,.034f,h-.73f,h-.22f,nickel,.185f);
            }
        }
    }
}

void twinGables(const Wall& a){
    const float w=a.span,top=a.hi;
    a.sheet(0,w,a.lo,top,{0xe1b555,Panels},.039f);
    a.trim(0,w,top-.25f,top-.08f,nickel,.19f);
    // A shallow, wall-backed pair of gable fronts, well above the sidewalk.
    float rise=min(1.19f,w*.109f);
    for(float side:{-1.f,1.f}){
        float x=w*.25f*side;
        V at=a.p+a.u*x+a.v*.035f,h=a.u*(w*.25f);
        a.w.tri({at-h,top},{at+h,top},{at,top+rise},{0xddae52,Panels});
        for(float s:{-1.f,1.f}){
            V end=at+h*s+a.v*.095f,ridge=at+a.v*.095f;
            a.w.quad({end,top-.08f},{ridge,top+rise-.08f},{ridge,top+rise+.07f},{end,top+.07f},nickel);
            a.w.quad({end,top+.07f},{ridge,top+rise+.07f},{ridge-a.v*.13f,top+rise+.07f},
                     {end-a.v*.13f,top+.07f},frame);
        }
        a.trim(x,w*.23f,a.lo+.83f,a.lo+2.25f,frame);
        a.sheet(x,w*.23f-.15f,a.lo+.92f,a.lo+2.16f,{0x27393d,CarPaint},.13f);
    }
    a.sheet(0,w*.19f,a.lo+2.18f,a.lo+2.83f,{0x425a61,CarPaint},.067f);
}

void lane(const Wall& a,Skin skin,const Elevation& e){
    const bool dark=skin==Skin::Pantry||skin==Skin::Slate;
    const bool grill=skin==Skin::Grill;
    const bool brick=skin==Skin::BrickHouse||skin==Skin::PaleBrick;
    const bool bend=skin==Skin::Bend;
    const bool bars=skin==Skin::Bars;
    const bool frost=skin==Skin::Frost;
    if(skin==Skin::Yellow){twinGables(a);return;}
    const bool red=skin==Skin::Steam;
    float w=a.span,head=a.lo+2.59f;
    int bays=max(bend?1:2,int(w/3.8f+.5f));
    float pitch=w/bays;
    Paint stone(grill?0xc5b9b1:red?0x948c89:bend?0xe1dad0:0xd1c5b9,Granite);
    Paint masonry(skin==Skin::PaleBrick?0xc7c6bf:0xb18b75,Brick);
    a.sheet(0,w,a.lo,a.hi,brick?masonry:stone,.018f);
    if(grill){
        a.sheet(0,w,a.lo,head,{0x494448,Granite});
        a.sheet((pitch-w)*.5f,pitch*.73f,a.lo+e.first,a.hi,{0x925d45,Cladding});
    }
    if(bars)a.sheet(0,w,a.lo,a.lo+e.first,{0x504e51,Granite});
    if(frost)for(float side:{-1.f,1.f})
        a.trim(side*(w*.5f-.09f),.18f,a.lo+e.first,a.hi,nickel,.159f);
    if(skin==Skin::Slate)for(float side:{-1.f,1.f})
        a.sheet(w*.4f*side,w*.2f,a.lo+e.first,a.hi,{0x273143,Cladding});
    if(bars)for(float side:{-1.f,1.f}){
        float x=side*w*.25f,b=min(w*.27f,1.32f);
        a.sheet(x,b,a.lo+.82f,a.lo+1.95f,{0x233139,CarPaint},.058f);
        a.grid(6,x,b,a.lo+.82f,a.lo+1.95f,frame);
        for(float h:{.78f,1.95f})a.trim(x,b+.08f,a.lo+h,a.lo+h+.055f,frame,.157f);
    }
    for(int i=0;i<bays;i++){
        float x=(i+.5f)*pitch-w*.5f;
        if(!bars){
            if(frost)a.sheet(x,pitch-.26f,a.lo+.14f,head,{0x849496,CarPaint},.05f);
            else a.window(x,pitch-.26f,head,dark?2u:9u);
            a.grid(3,x,pitch-.26f,a.lo+.18f,head,red?Paint(0x903a34,Steel):frame);
        }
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
            if(skin==Skin::Corner||(red&&(i==0||i==bays-1))||bend||skin==Skin::PaleBrick||
               (grill&&i==(bays-1)/2&&level==2)||
               ((skin==Skin::Sill||bars||frost)&&i==bays/2)){
                a.trim(x,glass+.14f,sill+.582f,sill+.634f,nickel,.272f);
                for(int j=0;j<=7;++j)
                    a.sheet(x+glass*(j/7.f-.5f),.027f,sill,sill+.58f,nickel,.237f);
                if(red||skin==Skin::Sill||bars||frost||grill){
                    float side=x+glass*.23f;
                    a.trim(side,.78f,sill-.59f,sill-.057f,{0xd8d6cc,Steel},.39f);
                    a.sheet(side,.58f,sill-.53f,sill-.12f,{0x697174,Grate},.411f);
                }
            }
        }
    }
    if(bars)return;
    if(bend){
        a.trim(0,w,head,head+.67f,{0xbd8584,Cladding},.135f);
        canopy(a,0,w-.05f,head+.16f,{0x74646a,Sunshade});
        return;
    }
    if(brick){
        if(skin==Skin::PaleBrick)a.trim(0,w,head+.52f,head+.68f,nickel,.24f);
        return;
    }
    a.trim(0,w-.09f,head,head+.82f,{red?0x61282cu:0x383839u,Cladding},.181f);
    if(skin==Skin::Pantry)legend(a,0,0,w,head);
    if(skin==Skin::Slate)legend(a,1,0,w,head);
    if(red)legend(a,2,0,w,head);
    if(grill){
        float blade=min(w*.09f,.65f);
        a.trim(0,w,head+.82f,head+.93f,frame,.27f);
        a.trim((blade-w)*.5f,blade,head-.31f,head+1.71f,{0xece8de,Panels},.35f);
        legend(a,4,blade*.5f,w-blade,head);
    }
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
    a.sheet(0,w,a.lo,a.hi,court?Paint(0xe1d8c4,Granite):Paint(red?0x986750:0x95634e,Brick),.017f);
    if(court){
        // The square vents follow the parapet, independently of shop widths.
        int count=max(2,int(w/1.49f));
        for(int j=0;j<count;++j){
            float x=w*((j+.5f)/count-.5f);
            a.sheet(x,.32f,a.hi-.469f,a.hi-.149f,nickel);
            a.sheet(x,.25f,a.hi-.434f,a.hi-.184f,{0x34383a,Grate},.062f);
        }
        for(float s:{-1.f,1.f}){
            float x=(w-.124f)*.5f*s;
            a.trim(x,.124f,a.lo,a.hi,{0x23262a,CarPaint},.159f);
            for(int j=0;j<3;j++){
                float y=a.hi-.38f+.104f*j;
                a.sheet(x,.124f,y,y+.042f,nickel,.19f);
            }
        }
    }
    int n=max(1,int(w/4.85f));
    float bay=w/n;
    for(int i=0;i<n;++i){
        float x=bay*(i+.5f)-w*.5f,b=bay-.27f;
        a.window(x,b,head,red?10u:9u);
        a.grid(3,x,b,a.lo+.14f,head,frame);
        a.trim(x,b,head,head+.82f,{court?0x3b3837u:0xcdc2aeu,Panels},.181f);
        if(court){
            a.sheet(x,b,head-.36f,head,{0x46797b,CarPaint},.075f);
            a.trim(x,b,head-.39f,head-.333f,frame,.126f);
            a.trim(x,b,a.lo+.015f,a.lo+.175f,frame,.131f);
            if(i%3==0)canopy(a,x,b,head+.43f,{0x764447,Sunshade});
        }else{
            a.sheet(x,b-.16f,head+1.34f,a.hi-.85f,{0x344953,CarPaint},.05f);
            a.grid(3,x,b-.16f,head+1.34f,a.hi-.85f,nickel);
            a.trim(x,b,head+1.04f,head+1.33f,nickel,.136f);
            if(!red){
                a.trim(x,b,head+.84f,head+.99f,nickel,.51f);
                a.trim(x,b,a.hi-1.12f,a.hi-.43f,{0xe4ddd3,Panels},.169f);
                a.trim(x,b,a.hi-1.23f,a.hi-1.12f,{0xa33e35,Sunshade},.38f);
                a.trim(x,b,head+1.85f,head+1.92f,frame,.255f);
                for(int j=0;j<=10;j++)
                    a.sheet(x+(b-.12f)*(j/10.f-.5f),.041f,head+.99f,head+1.85f,frame,.22f);
                if(i==0){
                    a.sheet(x,b,head+.03f,head+.78f,{0xedd674,Panels},.206f);
                    for(float s:{-1.f,1.f})
                        a.trim(x+s*(b-.14f)*.5f,.14f,a.lo,head,{0x4f98bc,Steel},.167f);
                }else{
                    a.trim(x,b,head+.06f,head+.77f,{0xe9e8e0,Panels},.21f);
                }
            }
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

void parkWing(const Wall& a,const Feature& f,bool north){
    const float w=a.span;
    if(north){
        a.sheet(0,w,a.lo,a.hi,{0x324453,Cladding},.016f);
        a.grid(max(2,int(w/.96f)),0,w,a.lo,a.hi,{0x273848,Steel});
        a.trim(0,w,a.hi-.32f,a.hi-.12f,frame,.17f);
        if(mainPanel(f,a,{-1,0})){
            float span=min(w-.35f,5.84f);
            a.trim(0,span,a.hi-1.46f,a.hi-.64f,{0xdcd9ce,Panels},.181f);
            legend(a,6,0,span,a.hi-1.46f);
        }else if(a.v.z>.15f){
            a.trim(0,w,a.lo+.35f,a.hi,{0x89483e,Cladding},.14f);
            a.sheet(0,w*.74f,a.lo+1.15f,a.hi-1.1f,{0x242e35,Panels},.17f);
        }
    }else{
        a.sheet(0,w,a.lo,a.hi,{0x958886,Panels},.016f);
        float sill=a.lo+.49f,head=a.lo+(a.hi-a.lo)*.8f;
        a.sheet(0,w-.48f,sill,head,{0x39545c,CarPaint},.042f);
        a.grid(max(3,int(w/1.53f)),0,w-.48f,sill,head,nickel);
        a.trim(0,w,head,head+.22f,nickel,.23f);
        a.trim(0,w,head+.22f,head+.42f,frame,.33f);
        int piers=max(2,int(w/4.6f));
        for(int i=1;i<piers;i++)a.trim(w*(float(i)/piers-.5f),.2f,sill,head,nickel,.158f);
        float mid=(sill+head)*.5f;
        a.trim(0,w,mid-.12f,mid+.12f,frame,.137f);
    }
}
}

// One vaulted cover in the pedestrian plaza. Use the two short ends of
// the actual outline so the crown follows the skewed parapets. Preserve
// the old perimeter for collision until the parking layer owns the slope.
bool plazaVault(World& w,const Feature& f,V centre,float y,float bottom){
    if(!w.localBuildings||!f.name.empty()||f.use!=16001||f.levels!=1||
       f.pts.size()!=4||centre.z<=300||fabsf(centre.x)>=100)return false;
    const auto& p=f.pts;
    int start=0;
    for(int i=1;i<4;++i)if((p[(i+1)%4]-p[i]).len()<(p[(start+1)%4]-p[start]).len())start=i;
    auto at=[&](int i){return p[(start+i)%4];};
    if((at(1)-at(0)).len()*1.8f>(at(2)-at(1)).len())return false;
    float eave=y+2.66f;
    constexpr int facets=16;
    auto arch=[&](int end,int j){
        float x=2.f*j/facets-1;
        V l=at(end?3:0),r=at(end?2:1);
        return P{(l+r)*.5f+(r-l)*(.5f*x),eave+1.68f*(1-x*x)};
    };
    w.select(centre);
    for(int j=0;j<facets;++j){
        P l=arch(0,j),r=arch(0,j+1),s=arch(1,j+1),t=arch(1,j);
        w.quad(l,t,s,r,{0x90999d,Steel});
        for(int k=0;k<=10;++k){
            float u=k*.1f;
            if(k==0||k==10)w.pole(l+(t-l)*u,r+(s-r)*u,.083f,nickel,5);
            else{
                P d{0,.034f,0};
                P a=l+(t-l)*u+d,b=r+(s-r)*u+d;
                P strip=(t-l).unit()*.044f;
                w.quad(a-strip,a+strip,b+strip,b-strip,nickel);
            }
        }
        for(auto [a,b]:{std::pair{l,r},std::pair{s,t}}){
            P down{0,.23f,0};
            w.quad(a,b,b-down,a-down,{0x534942,Cladding});
            w.pole(a-down,b-down,.044f,nickel,5);
        }
    }
    for(int k=0;k<4;++k){
        V a=at(k),b=at(k+1),q=(a+b)*.5f,u=(b-a).unit(),v=-u.left();
        float span=(b-a).len();
        w.select(q);
        // The collision and mask arrays must retain the input edge order.
        w.roadMask(p[k],p[(k+1)%4],.25f,2,1.62f);
        w.block(p[k],p[(k+1)%4],.065f);
        if(k%2==0)continue;
        w.face(q,u,span,bottom-1.3f,y-bottom+1.54f,{0x534c46,Granite});
        w.box(q,u,span,.14f,eave-.15f,.17f,frame);
        w.box(q,u,span,.09f,y+1.15f,.09f,{0x503f36,Steel});
        for(int j=0;j<=10;++j)
            w.box(a+u*(j*span*.1f),u,.13f,.13f,y+.23f,2.3f,nickel);
        for(int j=0;j<10;++j)for(int h=1;h<8;++h)
            w.face(a+u*((j+h*.125f)*span*.1f)+v*.026f,u,.054f,y+.24f,.91f,frame);
    }
    // Dark returns mask the closed simulation boundary without a false
    // storefront, duplicate gate equipment or an invented access route.
    for(int k:{0,2}){
        V a=at(k),b=at(k+1),u=(b-a).unit(),inner=u.left();
        const float inset=3.1f;
        // The inner split canopy is visible from the southeast only.
        // It carries neither a barrier arm nor a parking trigger.
        if((-inner).x>.45f){
            V mid=(a+b)*.5f;
            w.box(mid+inner*1.64f,u,.18f,.18f,y-.21f,3.13f,nickel);
            for(float sign:{-1.f,1.f}){
                V c=mid+u*(1.52f*sign);
                auto rib=[&](int i){
                    float t=i*.25f-1;
                    return P{c+u*(1.52f*t)+inner*.11f,y+2.83f+.43f*(1-t*t)};
                };
                for(int i=0;i<8;++i){
                    P l=rib(i),r=rib(i+1),d{inner*2.92f,0};
                    w.quad(l,l+d,r+d,r,{0x4f6662,Steel});
                    w.pole(l,r,.041f,nickel,5);
                }
                w.pole({mid+inner*1.64f,y+2.02f},{c+inner*1.64f,y+3.24f},.048f,nickel,5);
                V side=mid+u*(sign*((b-a).len()*.5f-1.22f));
                w.box(side+inner*1.55f,inner,inset,.12f,y-.12f,1.27f,{0x65584e,Panels});
                w.box(side+inner*1.55f,inner,inset,.16f,y+1.15f,.059f,nickel);
            }
        }
        w.face((a+b)*.5f+inner*inset,u,(a-b).len(),bottom-1.3f,eave+3.f-bottom,{0x212324,Plain});
        for(int i=0;i<2;++i)
            w.face((i?b:a)+inner*(inset*.5f),i?inner:-inner,inset,bottom-1.3f,
                   eave-bottom+1.3f,{0x634e3e,Panels});
    }
    w.select(centre);
    return true;
}

// Beyond the taxi rank the plaza-facing windows are seen nearly head on.
// Keep the long return cooler and darker. Tile each row edge to edge so
// distance and shallow angles cannot sort a second skin through the glass.
static void crossingWindows(World& w,V p,V u,float width,float y,const Elevation& e,bool plaza){
    constexpr Paint sash{0x303e4a,Steel},sill{0x89979c,Steel};
    constexpr unsigned glass[]={0x527383,0x658a96,0x537e86,0x71939b};
    const Paint stone{plaza?0xc5c3bdu:0xa59a97u,Granite};
    const int groups=plaza?3:4;
    const float pitch=width/groups;
    for(int level=2;level<=e.base;++level){
        const float low=y+e.slab(level),high=y+e.slab(level+1);
        const float b=low+.18f*(high-low),t=high-.205f*(high-low);
        w.face(p,u,width,low,b-low,stone);
        w.face(p,u,width,b,.105f,sill);
        w.face(p,u,width,t-.115f,.115f,sash);
        w.face(p,u,width,t,high-t,stone);
        const float bottom=b+.105f,h=t-.115f-bottom;
        const float pier=.59f,bar=.091f;
        const float pane=(pitch-pier-3*bar)*.25f;
        auto strip=[&](float x,float span,Paint m){
            w.face(p+u*(x+span*.5f-width*.5f),u,span,bottom,h,m);
        };
        strip(0,pier*.5f,stone);
        for(int j=0;j<groups;++j){
            const float left=j*pitch+pier*.5f;
            // Only broad colour fields from the upper fascia and film.
            // No lettering, new tenant, storey count or illuminated sign.
            if(level==e.base)
                strip(left,pitch-pier,{0x3b4458,Panels});
            else if(plaza&&j==1&&level==e.base-2)
                strip(left,pitch-pier,{0x925973,Panels});
            else for(int k=0;k<4;++k){
                const float x=left+k*(pane+bar);
                if(k)strip(x-bar,bar,sash);
                strip(x,pane,{glass[(level+2*j+k)%4],Glass});
            }
            strip(left+pitch-pier,j+1==groups?pier*.5f:pier,stone);
        }
    }
}

bool streetWall(World& w,const Feature& f,V centre,V p,V u,float width,float y,const Elevation& e){
    V v=-u.left();
    if(w.localBuildings&&f.id==157&&f.use==4999&&f.pts.size()==5&&e.base>1&&e.base==e.levels){
        for(int k:{2,3})if(((f.pts[k]+f.pts[k+1])*.5f-p).len()<.01f){
            crossingWindows(w,p,u,width,y,e,k==3);
            return true;
        }
    }
    if(redcorner::matches(w,f)){
        bool north=dot(u,redcorner::run(f,true))>.9999f;
        if(!north&&dot(u,redcorner::run(f,false))<=.9999f)return false;
        auto s=redcorner::side(w,f,north);
        float cap=max(4.058f,y+e.slab(2)-s.level+.391f);
        if(north)redcorner::northSide(s,width,cap);
        else{
            redcorner::east(s,width,cap);
            redcorner::fold(s,redcorner::run(f,true),cap);
        }
        return true;
    }
    auto skin=streetSkin(w,f,centre,v,width);
    if(skin==Skin::Generic)return false;
    // Keep the lower weatherproof wall and foundation. Start above it if
    // this building already has a row of interactive street-level shops.
    const Wall a{w,p,u,v,width,y+(e.retail?e.first:0.f),y+e.slab(e.base+1)};
    if(e.base>1)w.face(p,u,width,y+e.first,a.hi-y-e.first,{0x787c7e,Panels});
    switch(skin){
    case Skin::Civic: case Skin::Blue: civic(a,skin==Skin::Blue);break;
    case Skin::Station: station(a,y+e.first);break;
    case Skin::Parade: case Skin::SouthRow: parade(a,skin==Skin::SouthRow);break;
    case Skin::Museum: literature(a,f);break;
    case Skin::Zinc: case Skin::Gallery: parkWing(a,f,skin==Skin::Zinc);break;
    case Skin::Screen:
        a.sheet(0,width,a.lo,a.hi,{0xdbdbd4,Cladding},.025f);
        a.grid(max(2,int(width/2.45f)),0,width,a.lo,a.hi,nickel);
        a.trim(0,width,a.lo+.05f,a.lo+.33f,frame,.135f);
        for(float d:{.24f,.41f})a.trim(width*.5f-d,.06f,a.lo+.33f,a.hi,frame,.128f);
        break;
    case Skin::Court: case Skin::WestShops: case Skin::EastShops: arcadeWall(a,skin);break;
    case Skin::BrickBase:
        a.sheet(0,width,a.lo,a.hi,{0xa97959,Brick});
        a.trim(0,width,a.hi-.42f,a.hi-.29f,{0x726f68,Granite});
        break;
    case Skin::Roundels: case Skin::LongGallery: roundels(a,e,skin==Skin::Roundels);break;
    case Skin::Generic:return false;
    default: lane(a,skin,e);break;
    }
    return true;
}
}
