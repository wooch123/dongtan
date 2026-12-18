#include "shopper.hpp"

namespace village::mobility {
namespace {
// Convex cut through the exterior skin. Each triangle crossing a seam
// keeps its UVs, normals and material on both sides of the hinge.
struct Polygon {
    Vertex v[12];
    int n=0;
    void emit(Batch& mesh)const{
        if(n<3)return;
        auto start=uint32_t(mesh.vert.size());
        mesh.vert.insert(mesh.vert.end(),v,v+n);
        for(int i=2;i<n;i++)mesh.idx.insert(mesh.idx.end(),{start,start+i-1,start+i});
    }
    template<class Plane>
    void cut(Batch& shell,Plane plane){
        Polygon outside,inside;
        for(int i=0;i<n;i++){
            auto& a=v[i];auto& b=v[(i+1)%n];
            float da=plane(a.p),db=plane(b.p);
            auto& half=da>=0?inside:outside;
            half.v[half.n++]=a;
            if((da<0)==(db<0))continue;
            float t=da/(da-db);
            Vertex q{a.p+(b.p-a.p)*t,(a.n+(b.n-a.n)*t).unit(),a.uv+(b.uv-a.uv)*t,a.color};
            inside.v[inside.n++]=outside.v[outside.n++]=q;
        }
        outside.emit(shell);
        n=inside.n;
        std::copy_n(inside.v,n,v);
    }
};

constexpr Paint seal(0x171921),leather(0x363435,CarPaint),fabric(0x494646,Cloth),metal(0xa1adb8,Steel);
constexpr V north{0,1},east{1,0};

void upholstery(World& w,float belt,float sill){
    w.box({0,.35f},north,1.66f,1.56f,sill-.055f,.05f,seal);
    w.box({-.773f,.39f},north,1.17f,.117f,sill-.073f,.063f,leather);
    w.box({-.788f,.39f},north,.86f,.041f,sill-.011f,.009f,metal);
    w.box({0,.986f},east,1.63f,.296f,belt-.343f,.274f,leather);
    w.box({0,.12f},north,1.06f,.21f,sill,.221f,leather);
    w.box({0,.57f},north,.23f,.151f,sill+.218f,.013f,seal);
    for(float x:{-.427f,.427f}){
        w.box({x,.154f},north,.49f,.445f,sill+.022f,.107f,leather);
        for(float s:{-1.f,1.f}){
            w.oval({x+s*.2f,sill+.124f,.175f},.061f,.054f,.221f,leather,10,6);
            w.pole({x+s*.20f,sill+.13f,.006f},{x+s*.171f,belt+.088f,-.107f},.059f,leather,9,.81f);
            w.pole({x+s*.061f,belt+.051f,-.1f},{x+s*.061f,belt+.186f,-.117f},.011f,metal);
        }
        w.oval({x,belt+.208f,-.139f},.14f,.111f,.078f,leather,12,7);
        w.oval({x,belt-.121f,-.057f},.206f,.33f,.092f,fabric,12,6);
        for(int i=0;i<4;i++)w.pole({x-.15f,sill+.131f,.12f+i*.071f},
                                     {x+.15f,sill+.131f,.12f+i*.071f},.005f,seal);
    }
    P hub{-.42f,belt-.168f,.62f};
    auto rim=[&](float a){return hub+P{.173f*cosf(a),.159f*sinf(a),.067f*sinf(a)};};
    for(int k=0;k<24;k++)w.pole(rim(k*pi/12),rim((k+1)*pi/12),.018f,seal,7);
    for(float a:{0.f,pi,1.5f*pi})w.pole(hub,rim(a),.026f,leather);
    w.oval(hub,.084f,.064f,.032f,leather,10,6);
    w.pole(hub,hub+P{0,-.056f,.33f},.039f,seal);
}
}

void splitDoor(World& w,int model){
    auto source=w.active;
    auto& shell=w.batches[templatesBase+cabinMesh(model)];
    auto& door=w.batches[templatesBase+cabinMesh(model)+1];
    shell.detail=door.detail=10;
    bool suv=model==2||model==5;
    float height=cars[model].height,belt=suv?1.04f:.925f,sill=suv?.39f:.306f;
    shell.vert=source->vert;
    shell.idx.reserve(source->idx.size());
    for(size_t j=0;j<source->idx.size();j+=3){
        const auto* indices=&source->idx[j];
        Polygon p;
        for(int k=0;k<3;k++)p.v[p.n++]=source->vert[indices[k]];
        // Keep both wheel masks and trim outside the door in the
        // original indexed mesh. Only process candidate triangles.
        auto outside=[&](auto plane){
            return plane(p.v[0].p)&&plane(p.v[1].p)&&plane(p.v[2].p);
        };
        if((p.v[0].color&255)<3||outside([](P q){return q.x>-.53f;})||
           outside([](P q){return q.z<latch.z;})||outside([](P q){return q.z>hinge.z;})||
           outside([&](P q){return q.y<sill;})){
            shell.idx.insert(shell.idx.end(),indices,indices+3);continue;
        }
        p.cut(shell,[](P q){return -.541f-q.x;});
        p.cut(shell,[&](P q){return q.y-sill;});
        p.cut(shell,[&](P q){return height-.103f-q.y;});
        p.cut(shell,[](P q){return q.z-latch.z;});
        p.cut(shell,[](P q){return hinge.z-q.z;});
        p.cut(shell,[&](P q){return hinge.z-q.z-(q.y-belt)*(suv?.94f:1.34f);});
        p.emit(door);
    }
    w.active=&shell;
    upholstery(w,belt,sill);
    // Recessed jamb, rubber seals and the inner pull handle are visible
    // from the opposite side of the panel while the door is open.
    w.box({-.778f,latch.z-.043f},north,.082f,.135f,sill-.06f,belt-sill+.071f,seal);
    w.box({-.751f,hinge.z+.045f},north,.086f,.164f,sill-.06f,belt-sill+.046f,seal);
    w.active=&door;
    w.box({-.762f,.392f},north,1.105f,.071f,sill+.016f,belt-sill-.035f,leather);
    w.box({-.715f,.341f},north,.59f,.103f,belt-.235f,.056f,seal);
    w.box({-.691f,.526f},north,.146f,.044f,belt-.147f,.021f,metal);
    w.box({-.794f,latch.z+.033f},north,.047f,.13f,sill+.02f,belt-sill-.018f,seal);
    w.box({-.788f,latch.z+.007f},north,.015f,.046f,belt-.281f,.074f,metal);
    w.pole({-.799f,belt,latch.z+.019f},{-.64f,height-.129f,latch.z+.019f},.022f,seal);
    w.active=source;
}
}
