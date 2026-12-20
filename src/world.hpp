#pragma once
#include "mobility/levels.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <map>
#include <memory>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

namespace village {
using std::min;
using std::max;
using std::clamp;
using std::vector;
constexpr float pi=3.141592654f;
constexpr float rad=pi/180;
constexpr float radius=500.f;
constexpr int maskN=4096;
struct V { // east, north, in metres
    float x=0,z=0;
    V operator+(V b)const{return {x+b.x,z+b.z};}
    V operator-(V b)const{return {x-b.x,z-b.z};}
    V operator*(float s)const{return {x*s,z*s};}
    V operator-()const{return {-x,-z};}
    V left()const{return {-z,x};}
    float len()const{return sqrtf(x*x+z*z);}
    V unit()const{return *this*(1/max(.00001f,len()));}
};
inline float dot(V a,V b){return a.x*b.x+a.z*b.z;}
inline float cross(V a,V b){return a.x*b.z-a.z*b.x;}
inline V dir(float angle){return {cosf(angle),sinf(angle)};}
inline V nearest(V p,V a,V b){
    V u=b-a;return a+u*clamp(dot(p-a,u)/max(.00001f,dot(u,u)),0.f,1.f);
}
struct P {
    float x=0,y=0,z=0;
    P()=default;
    P(float x_,float y_,float z_):x(x_),y(y_),z(z_){}
    P(V p,float h):x(p.x),y(h),z(p.z){}
    V flat()const{return {x,z};}
    P operator+(P b)const{return {x+b.x,y+b.y,z+b.z};}
    P operator-(P b)const{return {x-b.x,y-b.y,z-b.z};}
    P operator*(float s)const{return {x*s,y*s,z*s};}
    float len()const{return sqrtf(x*x+y*y+z*z);}
    P unit()const{return *this*(1/max(.00001f,len()));}
};
inline P cross(P a,P b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
struct Paint {
    uint32_t rgb;
    int kind;
    constexpr Paint(uint32_t c=0xffffff,int m=0):rgb(c),kind(m){}
    uint32_t code()const{return rgb|(kind<<24);}
};
enum Material {Plain,Ground,Brick,Stucco,Metal,Glass,Wood,Tile,Stone,Water,Leaf,
    RoadPaint,Shingles,Steel,Deck,Groove,Stripe,Bark,Granite,Cladding,BrickGrey,Grate,Sunshade,CarPaint,Plank,Twig,Sprig,Fern,Grass,Lotus,Cover,Lantern,Sign=32,Poster=33,Tactile,Guide,
    Tread=39,Cloth=60,Bulb,Petal,Calico,Swallow,Firefly,Facade,Tower,Shop,Illuminated,Panels,Hotel,Signal};
struct Vertex { P p,n; V uv; uint32_t color; };
// Opaque surfaces and alpha-tested leaves use independent pixel programs.
enum SurfaceGroup { Walls, Objects, Streets, Plants, GroupCount };
struct Batch {
    uint32_t coarseFirst=0,coarseCount=0;
    bool parked=false;
    vector<Vertex> vert;
    vector<uint32_t> idx;
    int detail=0;
    V center;
    P lo{1e6f,1e6f,1e6f},hi{-1e6f,-1e6f,-1e6f};
    uint32_t first=0,count=0;
    std::array<uint32_t,GroupCount+1> ranges{};
    struct Part {P lo,hi;uint32_t first,end;};
    vector<Part> parts;
    std::array<uint32_t,GroupCount+1> boundaries{};
};
// Basis vectors can include non-uniform scale. Instance rows are streamed
// in draw order while the high-resolution mesh stays resident on the GPU.
struct Pose {
    P x;float shade=1;
    P y;float tint=1;
    P z;float motion=0;
    P p;float flags=0;
};
static_assert(sizeof(Pose)==64);
constexpr int templatesBase=1000000;
struct Plant {Pose pose; int index;};
struct Lane {
    vector<V> nodes;
    vector<float> arc,stops;
    float speed=8;
    bool horizontal=false,turn=false;
    V point(float s)const;
    float onRoad(V p)const;
};
struct Driver {
    int id,route,model;
    float start,s,speed,preferred,brake=0,travel=0;
    Pose pose;
    bool hidden=false;
    V center()const{return pose.p.flat();}
    V forward()const{return pose.z.flat();}
    bool reversing()const{return (int(pose.flags*.25f)&1)!=0;}
    bool parked()const{return (int(pose.flags*.25f)&8)!=0;}
    V fromBody(V p)const{
        V u=forward(),d=p-center();
        return d-u*clamp(dot(d,u),-2.345f,2.345f)-u.left()*clamp(cross(u,d),-.96f,.96f);
    }
};
struct Feature {
    char type=' ';
    int id=0,levels=0,use=0;
    float width=0;
    std::string name;
    vector<V> pts;
};
struct Barrier {V a,b; float r;};
struct Pixel {uint8_t asphalt=0,gravel=0,shade=0,path=0;};
struct Lamp {P p;float range;P color;float energy;};
struct Spot {V p; float yaw; const wchar_t* name;};
inline constexpr Spot spots[]={
    {{0,0},348,L"메타폴리스로"},{{-10,9},168,L"파라곤 앞"},{{46,3},276,L"스타프라자"},
    {{77,6},183,L"에코스쿨삼거리"},{{-170,8},267,L"동탄반석로"},{{-6.1f,61},171,L"신라스테이"},
    {{-80,-115},87,L"남광장"},{{-293,4},302,L"메타폴리스"},{{123,6},255,L"반석산 입구"}
};
namespace buildings {struct Podium;}
namespace mobility {struct Crowd;}
struct World {
    World();
    ~World();
    std::unique_ptr<mobility::Crowd> crowd;
    vector<Feature> data;
    bool localBuildings=false;
    vector<Lamp> lights;
    void light(P p,float range,float power,P c={1,.48f,.17f}){lights.push_back({p,range,c,power});}
    void landscaping(V a,V b,float spacing,float height,bool hedge=false);
    void parkedVehicles();
    void entranceParking();
    void streetFurniture();
    void sidewalks();
    void median();
    void cameras();
    void streetTrees();
    void speedLimits();
    void entranceObjects();
    void terraces();
    void parkland();
    void vehicle(V p,V u,int model,float length,float width,float height,uint32_t tint=0xffffff,bool moving=false);
    vector<float> terrain, distanceHills;
    vector<Pixel> mask;
    std::map<int,Batch> batches;
    Batch* active=nullptr;
    int parkedCount=0;
    std::mt19937 rng{45125};
    vector<Barrier> barriers;
    struct Footprint {V p,u;float w,d;};
    vector<Footprint> interiors;
    bool validSpawn(V p)const;
    static constexpr int bins=80;
    std::array<vector<int>,bins*bins> grid;
    float rand(float a=0,float b=1){return a+(b-a)*float(rng()>>8)/16777216.f;}
    uint32_t choose(std::initializer_list<uint32_t> c){return *(c.begin()+rng()%c.size());}
    float ground(V p)const;
    float foot(V p)const;

    const Feature& find(int id)const;
    float lineDistance(V p,const Feature& f)const;
    void block(V a,V b,float r=0);
    void solid(V p,V u,float w,float d);
    V step(V pos,V delta)const;
    bool clear(V p,float r)const;
    void load();
    void build();
    void select(V p,int level=0);
    void quad(P a,P b,P c,P d,Paint m,float du=0,float dv=0,float u0=0,float v0=0);
    void tri(P a,P b,P c,Paint m);
    void box(V p,V u,float w,float d,float base,float height,Paint m);
    void pole(P a,P b,float r,Paint m,int sides=7,float taper=1);
    void oval(P p,float w,float h,float d,Paint m,int sides=7,int rings=4);
    void face(V p,V u,float w,float y,float h,Paint m);
    void roadMask(V a,V b,float r,int ch,float fade);
    Pixel pixel(V p)const;
    void land();
    void roads();
    void house(const Feature& f);
    void apartment(const Feature& f);
    void apartmentTowers(const Feature& f,const buildings::Podium& podium);
    void wallSkin(int id,V p,V u,float w,float h,float base,int n,int kind,uint32_t col);
    void wallPanel(V p,V u,float w,float base,float h,int sign);
    void tower(int id,const buildings::Podium& podium,V at,V u,float width,float depth,int levels,int style);
    void facadeDetail(int id,V p,V u,float w,float y,float h,int rows,int style,uint32_t color);
    void marking(V a,V b,float width,uint32_t color=0xf2f0e1,float gap=0);
    void car(V p,V u,uint32_t color,bool van=false);
    void utilities();
    void tree(V p,float h,bool pine=false,int lod=0);
    void landscape();
    vector<Plant> grove;
    void crowns();
    vector<Lane> lanes;
    vector<Driver> fleet;
    vector<int> nearCars;
    float lastTime=-1;
    V lastObserver;
    bool live=true;
    void motorPool();
    void simulate(float time,V observer);
    void drive(float dt,float now,V observer);
    bool touchesCar(V p)const;

};
struct Player {
    V p,velocity;
    mobility::levels::Layer layer=mobility::levels::Layer::street;
    void simulate(World& w,float time)const{mobility::levels::follow(w,time,layer,p);}
    float feet(const World& w)const{return mobility::levels::floor(w,layer,p);}
    void approach(bool bridge){
        reset(0);
        p=mobility::levels::approach(bridge);
        V look=mobility::levels::direction(bridge);
        yaw=atan2f(look.x,look.z);
        pitch=(bridge?20.f:-8.f)*rad;
    }
    int seasonLight=0,weather=0;
    float fps=0;
    float yaw=0,pitch=0,stride=0,bob=0,speed=0;
    void reset(int i){
        int time=seasonLight,sky=weather;*this={};seasonLight=time;weather=sky;p=spots[i].p;yaw=spots[i].yaw*rad;pitch=i==7?.19f:i==4?.16f:i==6?.09f:.086f;
    }
    V forward()const{return {sinf(yaw),cosf(yaw)};}
    void move(const World& w,float dt,float f,float s,bool run){
        V want=(forward()*f-forward().left()*s).unit()*(run?5.6f:1.72f);
        int n=max(1,int(ceilf(dt*120)));
        for(int i=0;i<n;i++){
            float t=dt/n;
            velocity=velocity+(want-velocity)*(1-expf(-t*15));
            V q=mobility::levels::step(w,layer,p,velocity*t);
            speed=(q-p).len()/t;
            stride+=(q-p).len()*(run?3.55f:5.7f);
            bob+=(min(1.f,speed/1.4f)*(.019f+.005f*speed)-bob)*(1-expf(-t*10));
            p=q;
        }
    }
};
}
