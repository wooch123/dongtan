#include "hanbitlot.hpp"
#include "streets.hpp"
#include "autos.hpp"

namespace village::mobility::hanbitlot {
namespace {
// Widen the footway at Days Hotel. Preserve both corner returns.
constexpr V east[]={{3,-3.30f},{16,-3.68f},{28,-3.44f},{36,-2.75f},{44,-1.35f},
                    {58,-.87f},{63,-.78f},{77,-2.97f},{93,-3.25f},{104,-3.30f}};
constexpr V west[]={{5.87f,3.30f},{6.08f,7.86f},{6.56f,8.69f},
                    {100.75f,8.69f},{101.42f,8.04f},{101.78f,3.30f}};
template<size_t N> float section(const V(&points)[N],float s){
    V a=points[0];
    for(size_t i=1;i<N;i++){
        V b=points[i];
        if(s<=b.x)return a.z+(b.z-a.z)*clamp((s-a.x)/(b.x-a.x),0.f,1.f);
        a=b;
    }
    return a.z;
}
struct Mouth {float s,half;};
constexpr Mouth entries[]={{18.73f,2.14f},{27.17f,2.29f},{49.8f,4.42f},{101.37f,3.18f}};
}
float Site::kerb(float s)const{return section(east,s);}
float Site::left(float s)const{return section(west,s);}
float Site::lip(V p,int curb)const{
    float s=along(p),z=across(p);
    float h=.122f;
    auto drop=[&](float at,float half){
        float d=fabsf(s-at)-half;
        h=min(h,.008f+.114f*clamp((d-.26f)/.93f,0.f,1.f));
    };
    if(curb==1582&&fabsf(z-kerb(s))<.56f){
        for(auto e:entries)drop(e.s,e.half);
        drop(shopwalk,3.16f);
    }
    if(curb==1583&&fabsf(z-left(s))<.48f)drop(shopwalk,3.16f);
    return h;
}
bool Site::opening(V p)const{
    return across(p)>27&&across(p)<35.7f&&fabsf(along(p)-throat)<3.96f;
}
void fit(World& w){
    if(!w.localBuildings)return;
    Site lot(w);
    for(auto& f:w.data)if(f.type=='C'&&(f.id==1582||f.id==1583)){
        for(size_t i=1;i<f.pts.size();i++){
            V a=f.pts[i-1],b=f.pts[i];
            if(fabsf(lot.across(a))>3.5f||fabsf(lot.across(b))>3.5f||
               fabsf(lot.along(a)-lot.along(b))<95)continue;
            vector<V> add;
            if(f.id==1582){for(auto p:east)add.push_back(lot.at(p.x,p.z));}
            else {for(auto p:west)add.push_back(lot.at(p.x,p.z));}
            if(lot.along(b)<lot.along(a))std::reverse(add.begin(),add.end());
            f.pts.insert(f.pts.begin()+i,add.begin(),add.end());
            break;
        }
    }
    // Reclaim the trunk of the former cul-de-sac for the entry lanes.
    // Keep a continuous walkway from the two zebras to the central aisle.
    constexpr float scale=maskN/1280.f;
    auto px=[](float v){return clamp(int((v+640)*(maskN/1280.f)),0,maskN-1);};
    V lo=lot.at(0,36),hi=lot.at(107,-9);
    for(int j=px(lot.at(0,-10).z);j<=px(lot.at(107,37).z);j++)
        for(int i=px(lo.x);i<=px(hi.x);i++){
            V p={(i+.5f)/scale-640,(j+.5f)/scale-640};
            float s=lot.along(p),z=lot.across(p);
            if(s<2.95f||s>104||z< -8.34f||z>35.45f)continue;
            auto& mask=w.mask[j*maskN+i];
            auto road=[&](float d){mask.asphalt=uint8_t(255*clamp(.5f+scale*d,0.f,1.f));};
            if(z<3.18f||(s>=5.87f&&s<=101.78f&&z<9.7f)){
                float d=min(z-lot.kerb(s),lot.left(s)-z);
                road(d);
                if(d<.38f)mask.path=255;
                continue;
            }
            if(s<5.f||s>101.74f||z<9.66f)continue;
            if(z>34.33f)continue;
            if(z>29.05f&&!lot.opening(p)){
                // Continue the path behind the two gate posts. The old
                // bulb of the cul-de-sac left two grass wedges here.
                if(s>45.25f&&s<59.1f&&z<33.61f)mask.path=255;
                continue;
            }
            float edge=min(min(s-6.29f,100.85f-s),min(z-10.52f,(s<47.9f?27.48f:28.48f)-z));
            if(z<16.05f)edge=min(edge,fabsf(s-shopwalk)-3.23f);
            if(z>22.80f)edge=min(edge,fabsf(s-walk)-3.24f);
            if(z>18.32f)edge=max(edge,3.83f-fabsf(s-throat));
            road(edge);
            if(edge<.23f)mask.path=255;
        }
}

vector<Bay> layout(){
    vector<Bay> bays;
    auto row=[&](int group,float z,float s,int count,float pitch,int accessible=-1){
        for(int j=0;j<count;j++){
            float span=j==accessible?3.68f:pitch;
            bays.push_back({s+.5f*span,z,span,group==1?1:-1,group,j==accessible});
            s+=span;
        }
    };
    // The public count of sixty excludes the on-street spaces.
    row(1,13.32f,6.96f,22,2.61f);
    row(1,13.32f,73.69f,10,2.61f);
    row(2,24.78f,7.23f,15,2.54f,14);
    row(2,25.78f,64.75f,13,2.54f,0);
    row(0,5.913f,6.81f,22,2.579f,0);
    row(0,5.913f,73.82f,10,2.58f);
    return bays;
}
namespace {
void panel(World& w,const Site& lot,float a,float b,float l,float r,float height,Paint mat){
    auto pt=[&](float s,float z){V p=lot.at(s,z);return P{p,w.ground(p)+height};};
    w.select(lot.at(a,l),1);
    w.quad(pt(a,l),pt(b,l),pt(b,r),pt(a,r),mat,b-a,r-l,a,l);
}
void bollard(World& w,V p,bool blue=false){
    float h=w.ground(p);
    w.select(p,1);
    w.pole({p,h},{p,h+.78f},.079f,{blue?0x305687u:0x272828u,Steel},9);
    for(float y:{.54f,.68f})w.pole({p,h+y},{p,h+y+.05f},.081f,{0xeac44e,Metal},9);
    w.block(p,p,.079f);
}
// Rounded white stall dividers point towards the one-way running lane.
void divider(World& w,const Site& lot,float s){
    auto point=[&](float x,float z){return lot.at(s+x,z);};
    for(float side:{-1.f,1.f})w.marking(point(.133f*side,3.66f),point(.133f*side,8.51f),.088f);
    V previous=point(.133f,3.66f);
    for(int i=1;i<=8;i++){
        float a=i*pi/8;
        V p=point(.133f*cosf(a),3.66f-.169f*sinf(a));
        w.marking(previous,p,.088f);
        previous=p;
    }
}
void rows(World& w,const Site& lot){
    int i=0;
    float last=-5;
    for(auto b:layout()){
        float x=b.s-b.pitch*.5f,y=b.s+b.pitch*.5f;
        auto side=[&](float t){
            if(!b.group)divider(w,lot,t);
            else w.marking(lot.at(t,b.z-2.54f),lot.at(t,b.z+2.54f),.097f);
        };
        if(fabsf(x-last)>.01f)side(x);
        side(y);last=y;
        if(b.group)for(float k:{-1.f,1.f})
            w.marking(lot.at(x,b.z+k*2.54f),lot.at(y,b.z+k*2.54f),.097f);
        // Transfer space stays on the side facing the nearest pedestrian exit.
        int access=b.s<walk?1:-1;
        if(b.accessible){
            accessible(w,lot.at(b.s-access*.617f,b.z),lot.r.u*float(access),lot.r.u.left()*float(b.front),b.pitch);
            ++i;continue;
        }
        if(b.group==0&&b.s>73&&b.s<79){
            panel(w,lot,x+.21f,y-.21f,3.76f,8.50f,.012f,{0x49836b,RoadPaint});
            w.marking(lot.at(b.s-.24f,6.93f),lot.at(b.s+.3f,6.07f),.21f);
            w.marking(lot.at(b.s+.31f,6.07f),lot.at(b.s-.31f,6.07f),.21f);
            w.marking(lot.at(b.s-.3f,6.07f),lot.at(b.s+.29f,5.03f),.21f);
        }
        for(float dx:{-.731f,.731f})wheelStop(w,lot.at(b.s+dx,b.z-1.96f*b.front),lot.r.u);
        ++i;
        if(i%6==3||i==23||i==32||i==64)continue;
        constexpr int types[]={3,1,0,5,0,4,1,2,3,0,4,1,5,2,1,0,5};
        constexpr uint32_t colors[]={0xf7f7f4,0xe4e7ec,0x393939,0xffffff,0x5b6570,
                                    0x26292d,0xeaeae6,0x868789,0xeef1f4,0x374357,0xffffff};
        int type=types[(i+3*b.group)%std::size(types)];
        auto spec=cars[type];
        auto p=lot.at(b.s+.049f*((i*3)%5-2),b.z+.029f*((i*5)%7-3));
        V v=lot.r.u.left()*float(b.front);
        if(i%11==2)v=-v;
        w.vehicle(p,v,type,spec.length,spec.width,spec.height,colors[(i*7)%std::size(colors)]);
    }
}

// On-street bays read 노상주차장, vertically in the direction of travel.
void parkingStencil(World& w,const Site& lot,float s){
    for(int i=0;i<5;i++){
        auto p=[&](float x,float y){return lot.at(s-i*1.72f+1.42f*y,2.72f-x);};
        auto ink=[&](float x,float y,float a,float b){w.marking(p(x,y),p(a,b),.102f,district::ivory);};
        auto ring=[&](){
            for(int n=0;n<14;n++){
                V a=dir(2*pi*n/14),b=dir(2*pi*(n+1)/14);
                ink(a.x*.276f,-.28f+.185f*a.z,b.x*.276f,-.28f+.185f*b.z);
            }
        };
        if(i==0){
            ink(-.37f,.44f,-.37f,.03f);ink(-.4f,.03f,.36f,.03f);
            ink(0,-.08f,0,-.38f);ink(-.48f,-.39f,.48f,-.39f);
        }else if(i==2){
            ink(-.36f,.45f,.36f,.45f);
            for(float k:{-1.f,1.f})ink(0,.45f,.38f*k,.06f);
            ink(-.48f,-.11f,.48f,-.11f);ink(0,-.12f,0,-.48f);
        }else{
            float top=i==3?.25f:.44f;
            if(i!=1)ink(-.45f,top,.11f,top);
            if(i==3)ink(-.26f,.46f,-.087f,.46f);
            for(float k:{-1.f,1.f})ink(-.17f,top,-.17f+.28f*k,i==3?-.32f:.041f);
            ink(.269f,.481f,.269f,i==3?-.48f:0.f);ink(.27f,.18f,.468f,.18f);
            if(i!=3)ring();
        }
    }
}
void serviceLane(World& w,const Site& lot){
    for(float s=3;s<104;s+=.5f){
        float end=s+.5f,mid=s+.25f;
        // Close the gaps in the private setbacks without running a tactile
        // line across the four service drives seen in the panoramas.
        auto strip=[&](float d,float back,Paint mat,float y){
            auto at=[&](float x,float z){V p=lot.at(x,lot.kerb(x)-z);return P{p,w.ground(p)+y};};
            w.select(lot.at(s),1);
            w.quad(at(s,d),at(end,d),at(end,back),at(s,back),mat,.5f,back-d,s,d);
        };
        bool drive=false,broken=false;
        for(auto e:entries){
            if(fabsf(mid-e.s)<e.half)drive=true;
            if(fabsf(mid-e.s)<e.half+.87f)broken=true;
        }
        float back=mid>63&&mid<77?7.9f:mid<32?4.72f:3.78f;
        strip(.107f,.28f,{drive?0x958f83u:0x989083u,Granite},.015f);
        strip(.28f,1.6f,{drive?0x8c8a85u:0xaaa29au,Granite},.014f);
        strip(1.6f,back,{drive?0x9a9892u:0xaeaaa3u,Granite},.013f);
        if(fabsf(mid-shopwalk)<3.3f||mid>97.8f||(broken&&int(s*2)%3))continue;
        w.marking(lot.at(s,lot.kerb(s)+.414f),lot.at(end,lot.kerb(end)+.414f),.115f,district::amber);
    }
    // The northern garage beside the cafe has a single segmented
    // yellow and black threshold. The separate cafe recess stays paved.
    for(int j=-5;j<=5;j++){
        float s=entries[3].s+j*.552f;
        float z=lot.kerb(s);
        panel(w,lot,s-.276f,s+.276f,z-.51f,z+.28f,.031f,
              {j%2?0xe5b137u:0x353638u,RoadPaint});
    }
    for(float s:{13.5f,32.18f,86.94f}){
        float z=(lot.kerb(s)+3.2f)*.5f;
        district::oneWay(w,{lot.at(s,z),lot.r.u});
        arrow(w,lot.at(s+4.56f,z),lot.r.u,0,true,.90f);
    }
    parkingStencil(w,lot,25.f);
    parkingStencil(w,lot,51.61f);
    parkingStencil(w,lot,93.22f);
    // Two banks of stripes cross both the running lane and a break
    // in the curbside row. Flexible posts keep the landing clear.
    float s=shopwalk,z=lot.kerb(s);
    for(int j=0;j<12;j++)for(float d:{-1.f,1.f}){
        float t=z+.69f+j*.802f;
        w.marking(lot.at(s+d*.17f,t),lot.at(s+d*3.01f,t),.359f);
    }
    w.marking(lot.at(s-4.17f,lot.kerb(s-4.17f)+.36f),lot.at(s-4.17f,3.1f),.284f);
    for(float d:{-2.46f,-1.12f,1.12f,2.46f}){
        bollard(w,lot.at(s+d,4.35f),true);
        bollard(w,lot.at(s+d,lot.kerb(s+d)-.27f));
    }
    for(float x:{s-3.08f,s+2.99f}){
        V p=lot.at(x,8.62f);w.select(p,1);
        float h=w.ground(p);
        w.pole({p,h},{p,h+.654f},.052f,{0xd66437,Metal},8);
        for(float t:{.34f,.49f})w.pole({p,h+t},{p,h+t+.067f},.054f,{0xf2f0e3,Metal},8);
        w.block(p,p,.052f);
    }
}
void island(World& w,const Site& lot){
    // The two paths meet the parking aisle at different stations.
    // Rails separate the western sidewalk from the backs of the cars.
    for(float s=5;s<101.5f;s+=.5f){
        panel(w,lot,s,s+.5f,8.81f,10.49f,.013f,{0xa9a293,BrickGrey});
        panel(w,lot,s,s+.5f,10.45f,10.61f,.018f,{0xaba69d,Granite});
        if(fabsf(s-throat)>4.95f&&fabsf(s-walk)>3.47f)
            panel(w,lot,s,s+.5f,s<47.9f?27.52f:28.52f,30.8f,.014f,{0xa5a298,BrickGrey});
    }
    auto passage=[&](float center,float start,float end){
        for(int i=-5;i<5;i++)for(float z=start;z<end;z+=.625f)
            panel(w,lot,center+.625f*i,center+.625f*(i+1),z,min(z+.625f,end),.022f,
                  {i==-4||i==3?0x928c81u:0xb3afa4u,Granite});
    };
    passage(walk,22.86f,31.33f);
    passage(shopwalk,8.85f,16.03f);
    for(float sign:{-1.f,1.f}){
        for(float d:{1.12f,2.6f})bollard(w,lot.at(walk+sign*d,29.66f),true);
        for(int i=0;i<2;i++){
            float z=24.3f+2.21f*i;
            V p=lot.at(walk+sign*2.83f,z);
            w.select(p,1);
            w.box(p,lot.r.u,.47f,2.2f,w.ground(p),.28f,{0x948f85,Granite});
            w.landscaping(lot.at(walk+sign*2.83f,z-.84f),lot.at(walk+sign*2.83f,z+.96f),.48f,.948f,true);
            w.block(p-lot.r.u.left(),p+lot.r.u.left(),.24f);
        }
    }
    for(float s:{8.03f,11.94f,15.84f,19.77f,23.72f,27.6f,31.49f,35.32f,39.26f,43.15f,65.94f,
                 69.41f,72.90f,76.39f,79.88f,83.37f,86.86f,90.35f,93.84f,97.33f}){
        float z=27.68f+1.58f*clamp((s-8.f)/25.f,0.f,1.f);
        V a=lot.at(s-.914f,z),b=lot.at(s+.914f,z);
        float ha=w.ground(a),hb=w.ground(b);
        w.select(a,1);
        Paint rubber(0x232a30,Metal);
        for(V p:{a,b})w.pole({p,w.ground(p)},{p,w.ground(p)+.587f},.049f,rubber,7);
        w.pole({a,ha+.58f},{b,hb+.58f},.051f,rubber,7);
        for(float x:{.17f,.78f}){
            auto at=[&](float t){return P{a+(b-a)*t,ha+.58f+t*(hb-ha)};};
            w.pole(at(x),at(x+.075f),.053f,{0xe4ac39,Metal},7);
        }
        w.block(a,b,.05f);
    }
}
// Two separate arched roof panels flank the control hut on the
// median. Entry is on the south side, exit on the north side.
void booth(World& w,const Site& lot){
    auto u=lot.r.u,v=u.left();
    float z=27.81f;
    auto mid=lot.at(throat,z);
    w.select(mid,1);
    float h=w.ground(mid);
    Paint stone(0x51575b,Granite),dark(0x363d40,Metal),cream(0xb2afa6,Steel),windows(0x28383a,Glass);
    auto box=[&](float x,float y,float a,float dx,float dy,float da,Paint mat){
        w.box(mid+u*x+v*y,u,dx,dy,h+a,da,mat);
    };
    box(0,0,-.11f,1.64f,6.21f,.29f,stone);
    box(0,0,.152f,1.47f,2.22f,1.16f,dark);
    box(0,0,1.31f,1.31f,2.12f,1.056f,windows);
    box(0,0,2.35f,1.56f,2.3f,.162f,cream);
    box(0,0,1.28f,1.54f,2.25f,.07f,cream);
    for(float side:{1.f,-1.f}){
        for(float k:{-1.f,0.f,1.f})box(side*.68f,k*1.045f,1.28f,.055f,.055f,1.13f,cream);
        box(.723f*side,0,.89f,.054f,.97f,.19f,{0x285189,Metal});
        for(int i=-3;i<=3;i++)box(i*.208f,3.107f*side,.002f,.208f,.064f,.18f,
                                 {i%2?0x262729u:0xe6b742u,Metal});
        float t=-1.979f*side;
        box(side*.557f,t,.165f,.44f,.62f,1.29f,cream);
        box(side*.79f,t,.98f,.038f,.45f,.34f,dark);
        box(side*.817f,t,1.15f,.022f,.256f,.12f,{0x476c72,Glass});
        box(side*.56f,t,1.43f,.51f,.693f,.145f,dark);
        for(float k:{-1.f,1.f})box(k*.733f,t,.16f,.092f,.107f,2.89f,dark);
        for(int j=0;j<9;j++){
            V p=lot.at(throat+side*(.885f+.337f*(j+.5f)),z+t);
            w.box(p,u,.339f,.083f,h+1.08f,.104f,{j%2?0xc54133u:0xf0e8d7u,Metal});
        }
        V from=lot.at(throat+.81f*side,z+t),end=lot.at(throat+3.94f*side,z+t);
        w.block(from,end,.052f);
        for(float k:{-2.79f,2.79f}){
            auto point=[&](int i,float a){
                float angle=pi*i/14;
                return P{lot.at(throat+side*(2.39f-2.341f*cosf(angle)),z+a),
                         h+2.92f+.846f*sinf(angle)};
            };
            for(int i=0;i<14;i++){
                if(k>0)w.quad(point(i,-k),point(i+1,-k),point(i+1,k),point(i,k),
                              {0x507971,Glass},.50f,5.58f);
                w.pole(point(i,k),point(i+1,k),.052f,dark,7);
                if(i%2==0&&k>0)w.pole(point(i,k),point(i,-k),.038f,dark,6);
            }
        }
        for(float k:{-1.71f,1.71f}){
            V p=lot.at(throat+side*4.43f,z+k);
            w.pole({p,w.ground(p)},{p,h+3.27f},.082f,dark,9);
            w.block(p,p,.082f);
        }
        arrow(w,lot.at(throat+side*2.55f,side<0?32.49f:23.21f),v*side,0,true,.58f);
    }
    w.block(mid-v*3.01f,mid+v*3.01f,.783f);
}
}
void park(World& w){
    if(!w.localBuildings)return;
    Site lot(w);
    rows(w,lot);
    serviceLane(w,lot);
    island(w,lot);
    booth(w,lot);
}
}
